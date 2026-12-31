/* Changes to files of the disc (change.h) */
#include "change.h"
#include <SDL3/SDL.h>
#include <string.h>

enum { HEAD = 20, LARGEST = 1 << 30 };

static Uint32 number(const Uint8 *p) { return p[0] | p[1] << 8 | p[2] << 16 | (Uint32)p[3] << 24; }

bool change_sizes(const void *patch, size_t patch_size, unsigned *old_size, unsigned *new_size)
{
    const Uint8 *p = patch;
    if (!p || patch_size < HEAD || memcmp(p, "E2DISC1", 8))
        return false;
    *old_size = number(p + 8), *new_size = number(p + 12);
    return *old_size <= LARGEST && *new_size <= LARGEST;
}

void *change_apply(const void *patch, size_t patch_size, const void *old, size_t old_size)
{
    const Uint8 *p = patch, *const end = p + patch_size;
    unsigned was, size;
    if (!change_sizes(patch, patch_size, &was, &size) || was != old_size)
        return NULL;
    const Uint32 checksum = number(p + 16);
    Uint8 *out = SDL_malloc((size_t)size + 1);
    size_t at = 0;
    for (p += HEAD; out && at < size;) {
        const Uint32 fresh = end - p >= 4 ? number(p) : size + 1;
        if (fresh > size - at || (size_t)(end - p) < 12 + (size_t)fresh)
            break;
        memcpy(out + at, p + 4, fresh);
        at += fresh, p += 4 + fresh;
        const Uint32 copy = number(p), from = number(p + 4);
        if (copy > size - at || from > was || copy > was - from || (!fresh && !copy))
            break;
        memcpy(out + at, (const Uint8 *)old + from, copy);
        at += copy, p += 8;
    }
    if (out && at == size && p == end && SDL_crc32(0, out, size) == checksum)
        return out;
    SDL_free(out);
    return NULL;
}
