#ifndef EVA2_DESKTOP_ARCHIVE_H
#define EVA2_DESKTOP_ARCHIVE_H
#include <SDL3/SDL.h>

/* A whole file in low memory, where the game's lookup can read it. Release it
 * with platform_free. */
void *desktop_load(const char *path, size_t *bytes);

/* Hashed HGAR and indexed PSMT8 HGPT. The archive and member name must be in low
 * memory. The caller owns returned surfaces. */
SDL_Surface *desktop_texture(void *archive, size_t bytes, const char *member);
#endif
