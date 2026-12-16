/* config.h -- global configuration and config file handling
 *
 * Copyright (C) 2021 fgsfds, Andy Nguyen (original code for Switch)
 * Copyright (C) 2025 Jaakko Lukkari
 *
 * This software may be modified and distributed under the terms
 * of the MIT license.  See the LICENSE file for details.
 */

#ifndef __CONFIG_H__
#define __CONFIG_H__

// should be enough for pretend purposes
#define MEMORY_MB 256

#define SO_NAME "libmain.so"
#define CONFIG_NAME "conf/config.txt"
#define LOG_NAME "debug.log"

#define DEBUG_LOG 1

// actual screen size
extern int screen_width;
extern int screen_height;

typedef struct {
  int dummy;
} Config;

extern Config config;

int read_config(const char *file);
int write_config(const char *file);

#endif
