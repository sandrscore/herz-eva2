#ifndef EVA2_DESKTOP_ARCHIVE_H
#define EVA2_DESKTOP_ARCHIVE_H
#include <SDL3/SDL.h>

/* Hashed HGAR and indexed PSMT8 HGPT. The caller owns returned surfaces. */
SDL_Surface *desktop_texture(void *archive, size_t bytes, const char *member);
#endif
