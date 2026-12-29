#ifndef EVA2_DESKTOP_ENGLISH_H
#define EVA2_DESKTOP_ENGLISH_H
#include <stdbool.h>

/* A translation made by tools/english.py: a folder with changed disc files and the
 * program's texts. Each function returns what is wrong, or NULL. */
const char *english_strings(const char *folder);    /* texts in the C source, while they are Japanese */
void english_leave(void);                           /* they are again */
const char *english_patch(const char *folder, unsigned char *ram);  /* the data tables */

#endif
