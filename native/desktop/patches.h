#ifndef EVA2_DESKTOP_PATCHES_H
#define EVA2_DESKTOP_PATCHES_H
#include "mods.h"

/* What mods change in the program. tools/translation/eva2_mod.py makes the files. A mod whose files are
 * damaged or do not fit changes nothing: the result is false. */
bool patches_texts(const Mod *mod);     /* texts in the C source. The first mod with a text counts. Also turns on what is in eva2.runtime */
void patches_leave(void);               /* they are the game's own again */
/* The data tables, `size` bytes from the PS2's address `from`. `original`: as they were without any mod.
 * The last mod counts here. */
bool patches_data(const Mod *mod, unsigned char *data, const unsigned char *original, unsigned from, unsigned size);

#endif
