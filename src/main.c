/* main.c
 *
 * Copyright (C) 2021 fgsfds, Andy Nguyen (Switch port)
 * Copyright (C) 2025 Jaakko Lukkari
 *
 * This software may be modified and distributed under the terms
 * of the MIT license.  See the LICENSE file for details.
 */

#include <SDL3/SDL.h>
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_init.h>
#include <fcntl.h>
#include <linux/fb.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include "config.h"
#include "error.h"
#include "imports.h"
#include "so_util.h"
#include "util.h"

static void *heap_so_base = NULL;
static size_t heap_so_limit = 0;

// Initialize heap for ARM64 Linux
static void init_heap(void) {
  size_t heap_size = MEMORY_MB * 1024 * 1024;

  // Allocate memory for the shared library
  void *addr = mmap(NULL, heap_size, PROT_READ | PROT_WRITE,
                    MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

  if (addr == MAP_FAILED) {
    fatal_error("Failed to allocate heap memory");
    return;
  }

  heap_so_base = addr;
  heap_so_limit = heap_size;
}

int main(void) {
  debugPrintf("Max Payne for ARM64 Linux\n");

  // Initialize heap for ARM64 Linux
  init_heap();

  // try to read the config file and create one with default values if it's
  // missing
  if (read_config(CONFIG_NAME) < 0)
    write_config(CONFIG_NAME);
  // debugPrintf("Config loaded.\n");

  // debugPrintf("heap size = %u KB\n", MEMORY_MB * 1024);
  // debugPrintf(" lib base = %p\n", heap_so_base);
  // debugPrintf("  lib max = %u KB\n", heap_so_limit / 1024);

  // debugPrintf("Loading %s...\n", SO_NAME);

  // Check if file exists and is readable
  struct stat st;
  if (stat(SO_NAME, &st) != 0) {
    fatal_error("Cannot find %s. Make sure it's in the current directory.",
                SO_NAME);
  }
  // debugPrintf("Found %s (size: %ld bytes)\n", SO_NAME, st.st_size);

  if (so_load(SO_NAME, heap_so_base, heap_so_limit) < 0)
    fatal_error("Could not load\n%s.", SO_NAME);

  // won't save without it
  // debugPrintf("Creating savegames directory...\n");
  mkdir("gamedata/savegames", 0755);

  debugPrintf("Updating imports...\n");
  update_imports();

  // debugPrintf("Relocating and resolving...\n");
  debugPrintf("Relocating and resolving...\n");
  so_relocate();
  so_resolve(dynlib_functions, dynlib_numfunctions, 1);

  // Make text segment writable for patching
  debugPrintf("Making text segment writable for patching...\n");
  so_make_text_writable();

  // Restore text segment permissions
  // debugPrintf("Restoring text segment permissions...\n");
  so_make_text_executable();

  // can't set it in the initializer because it's not constant
  stderr_fake = stderr;

  debugPrintf("Finalizing ELF...\n");
  so_finalize();
  so_flush_caches();
  so_execute_init_array();

  debugPrintf("Freeing temporary memory...\n");
  so_free_temp();

  // RUN GAME!!!!!

  SDL_Quit();

  return 0;
}
