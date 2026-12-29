#ifndef EVA2_DESKTOP_DISC_H
#define EVA2_DESKTOP_DISC_H
#include <stdbool.h>
#include <stddef.h>
#include "keep.h"

/* A folder with the disc's files, SLPS_252.99 in such a folder, or a disc image. */
bool disc_open(const char *path);
void disc_replace(const char *path);    /* a folder with files to use instead. Before disc_open */
void disc_close(void);
void disc_keep(Keep *k);
void disc_read(unsigned lsn, unsigned sectors, void *buffer);
void *disc_executable(size_t *size);
extern bool disc_fixed_clock;           /* always the same date, for repeatable tests */

#endif
