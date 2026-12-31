#ifndef EVA2_DESKTOP_CHANGE_H
#define EVA2_DESKTOP_CHANGE_H
#include <stdbool.h>
#include <stddef.h>

/* disc/DIR/NAME.patch of a mod: what it changes in a file of the disc, without the file itself.
 * tools/disc_patch.py writes them and describes the format. */
bool change_sizes(const void *patch, size_t patch_size, unsigned *old_size, unsigned *new_size);
/* The new file, for SDL_free. NULL if the patch is damaged or for another file */
void *change_apply(const void *patch, size_t patch_size, const void *old, size_t old_size);

#endif
