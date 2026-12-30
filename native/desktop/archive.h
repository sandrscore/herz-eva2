#ifndef EVA2_DESKTOP_ARCHIVE_H
#define EVA2_DESKTOP_ARCHIVE_H
#include <SDL3/SDL.h>

/* A whole file in low memory, where the game's lookup can read it. Release it
 * with platform_free. */
void *desktop_load(const char *path, size_t *bytes);

/* Hashed HGAR and indexed PSMT8 HGPT. The archive and member name must be in low
 * memory. The caller owns returned surfaces. */
SDL_Surface *desktop_texture(void *archive, size_t bytes, const char *member);

/* The same without the game's lookup, so in any memory: from an archive's member, or with NULL from a file that is a picture
 * itself. The name has no spaces: "liv_02.hpt". Of members without a name, "." is the first. */
SDL_Surface *desktop_picture(const void *file, size_t bytes, const char *member);
#endif
