#ifndef EVA2_DESKTOP_DISC_H
#define EVA2_DESKTOP_DISC_H
#include <stdbool.h>
#include <stddef.h>
#include "keep.h"
#include "mods.h"

/* A folder with the disc's files, SLPS_252.99 in such a folder, or a disc image. */
bool disc_open(const char *path);
void disc_replace(const ModList *mods); /* whose files to use instead. Before disc_open */
void disc_close(void);
void disc_keep(Keep *k);
void disc_read(unsigned lsn, unsigned sectors, void *buffer);
void *disc_file(const char *path, size_t *size);        /* a whole file, as "EVENT/S001.HAR", for SDL_free. NULL without it */
void *disc_executable(size_t *size);
extern bool disc_fixed_clock;           /* always the same date, for repeatable tests */

#endif
