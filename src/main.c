/* main.c
 *
 * Copyright (C) 2021 fgsfds, Andy Nguyen (Switch port)
 * Copyright (C) 2025 Jaakko Lukkari
 *
 * This software may be modified and distributed under the terms
 * of the MIT license.    See the LICENSE file for details.
 */

#include <SDL3/SDL.h>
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
#include <AFakeNative/AFakeNative.h>
#include "glad/gles1.h"

static void *heap_so_base = NULL;
static size_t heap_so_limit = 0;

// Initialize heap for ARM64 Linux
static void init_heap(void) {
    size_t heap_size = MEMORY_MB * 1024 * 1024;

    // Allocate memory for the shared library
    void *addr = mmap(NULL, heap_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    if (addr == MAP_FAILED) {
        fatal_error("Failed to allocate heap memory");
        return;
    }

    heap_so_base = addr;
    heap_so_limit = heap_size;
}

#include <SDL3/SDL.h>
SDL_Window* sdl_window;
SDL_GLContext sdl_glcontext;
int main(void) {
    //debugPrintf("Max Payne for ARM64 Linux\n");
    
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);

        sdl_window = SDL_CreateWindow("The Fancy Pants Adventures", 1280, 720, SDL_WINDOW_OPENGL);
        sdl_glcontext = SDL_GL_CreateContext(sdl_window);

        if(!SDL_GL_MakeCurrent(sdl_window, sdl_glcontext)) {
                fprintf(stderr, "SDL_GL_MakeCurrent FAILED %s!!\n", SDL_GetError());
                abort();
        }

        SDL_SyncWindow(sdl_window);

        if(gladLoadGLES1(SDL_GL_GetProcAddress) == 0) {
                fprintf(stderr, "GLAD FAILED!!\n");
                abort();
        }
    // Initialize heap for ARM64 Linux
    init_heap();

    // try to read the config file and create one with default values if it's
    // missing
    if (read_config(CONFIG_NAME) < 0)
        write_config(CONFIG_NAME);
    // debugPrintf("Config loaded.\n");

    // debugPrintf("heap size = %u KB\n", MEMORY_MB * 1024);
    // debugPrintf(" lib base = %p\n", heap_so_base);
    // debugPrintf("    lib max = %u KB\n", heap_so_limit / 1024);

    // debugPrintf("Loading %s...\n", SO_NAME);

    // Check if file exists and is readable
    struct stat st;
    if (stat(SO_NAME, &st) != 0) {
        fatal_error("Cannot find %s. Make sure it's in the current directory.", SO_NAME);
    }
    // debugPrintf("Found %s (size: %ld bytes)\n", SO_NAME, st.st_size);

    if (so_load(SO_NAME, heap_so_base, heap_so_limit) < 0)
        fatal_error("Could not load\n%s.", SO_NAME);

    // won't save without it
    // debugPrintf("Creating savegames directory...\n");
    //mkdir("gamedata/savegames", 0755);

    debugPrintf("Updating imports...\n");
    update_imports();

    // debugPrintf("Relocating and resolving...\n");
    debugPrintf("Relocating and resolving...\n");
    so_relocate();
    so_resolve(dynlib_functions, dynlib_numfunctions, 0);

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

    int (*ANativeActivity_onCreate)(ANativeActivity *activity, void *savedState,
									size_t savedStateSize) = (void *) so_find_addr_rx("ANativeActivity_onCreate");

	ANativeActivity *activity = ANativeActivity_create();
	printf("Created NativeActivity object\n");

	ANativeActivity_onCreate(activity, NULL, 0);
	printf("ANativeActivity_onCreate() passed\n");

	AInputQueue *aInputQueue = AInputQueue_create();
	activity->callbacks->onInputQueueCreated(activity, aInputQueue);
	printf("onInputQueueCreated() passed\n");

	ANativeWindow *aNativeWindow = ANativeWindow_create();
	activity->callbacks->onNativeWindowCreated(activity, aNativeWindow);
	printf("onNativeWindowCreated() passed\n");

	activity->callbacks->onStart(activity);
	printf("onStart() passed\n");

	activity->callbacks->onResume(activity);
	printf("onResume() passed\n");

	activity->callbacks->onWindowFocusChanged(activity, 1);
	printf("onWindowFocusChanged() passed\n");

    SDL_Event e;
    bool shouldClose = false;
    while(!shouldClose) {
        while(SDL_PollEvent(&e)) {
            case SDL_EVENT_QUIT:
                activity->callbacks->onStop(activity); 
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                activity->callbacks->onNativeWindowResized(activity, aNativeWindow); 
                break;
            
        }
    }

    SDL_Quit();

    return 0;
}
