/* Read the review pack from hd/pack.py. Keep only the references in memory.
 * The drawing thread reads the corresponding artwork on a GPU cache miss. */
#include "hd.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned w, h, scale, checksum;
    Sint64 offset;
    unsigned *pixels;
    bool shown;
} Entry;

static SDL_IOStream *pack;
static Entry *entries;
static unsigned count;

void hd_open(const char *path)
{
    char tag[8];
    unsigned n;
    if (pack)
        return;
    pack = SDL_IOFromFile(path, "rb");
    if (!pack || SDL_ReadIO(pack, tag, 8) != 8 || memcmp(tag, "EVA2HD01", 8) ||
        !SDL_ReadU32LE(pack, &n) || !n || n > 4096)
        goto bad;
    entries = calloc(n, sizeof(*entries));
    if (!entries)
        goto bad;
    size_t total = 0;
    for (unsigned i = 0; i < n; i++) {
        Entry *e = &entries[i];
        unsigned crc;
        if (!SDL_ReadU32LE(pack, &e->w) || !SDL_ReadU32LE(pack, &e->h) ||
            !SDL_ReadU32LE(pack, &e->scale) || !SDL_ReadU32LE(pack, &crc) ||
            !SDL_ReadU32LE(pack, &e->checksum) || e->w < 1 || e->h < 1 ||
            e->w > 1024 || e->h > 1024 || e->scale < 2 || e->scale > 4)
            goto bad;
        size_t size = e->w * e->h * 4;
        total += size;
        if (total > 256 << 20)
            goto bad;
        e->pixels = malloc(size);
        count++;
        if (!e->pixels || SDL_ReadIO(pack, e->pixels, size) != size || SDL_crc32(0, e->pixels, size) != crc)
            goto bad;
        e->offset = SDL_TellIO(pack);
        if (e->offset < 0 || SDL_SeekIO(pack, size * e->scale * e->scale, SDL_IO_SEEK_CUR) < 0)
            goto bad;
    }
    if (SDL_TellIO(pack) != SDL_GetIOSize(pack))
        goto bad;
    fprintf(stderr, "HD: loaded %u references\n", count);
    return;
bad:
    fprintf(stderr, "HD: cannot read %s, using originals\n", path);
    while (count)
        free(entries[--count].pixels);
    free(entries);
    entries = NULL;
    if (pack)
        SDL_CloseIO(pack);
    pack = NULL;
}

static bool matches(const Entry *e, unsigned w, unsigned h, const unsigned *pixels)
{
    /* TEX0 rounds each dimension up to a power of two. The rest of the page
     * may contain unrelated uploads, so compare every visible row only. */
    if (e->w > w || e->h > h || e->w <= w/2 || e->h <= h/2)
        return false;
    for (unsigned y = 0; y < e->h; y++)
        if (memcmp(pixels + y*w, e->pixels + y*e->w, e->w*4))
            return false;
    return true;
}

unsigned *hd_lookup(int width, int height, const unsigned *pixels, int *scale)
{
    Entry *found = NULL;
    for (unsigned i = 0; i < count; i++)
        if (matches(&entries[i], width, height, pixels)) {
            if (found)
                return NULL;
            found = &entries[i];
        }
    if (!found)
        return NULL;
    Entry *e = found;
    unsigned s = e->scale, pitch = width*s, w = e->w*s, h = e->h*s;
    size_t size = w*h*4;
    unsigned *image = malloc((size_t)pitch*height*s*4);
    if (!image)
        return NULL;
    if (SDL_SeekIO(pack, e->offset, SDL_IO_SEEK_SET) < 0 || SDL_ReadIO(pack, image, size) != size ||
        SDL_crc32(0, image, size) != e->checksum) {
        free(image);
        return NULL;
    }
    /* Expand the stride backwards, retaining the GS contents outside the artwork. */
    for (int y = height*s-1; y >= 0; y--) {
        unsigned *row = image + y*pitch;
        if ((unsigned)y < h)
            memmove(row, image + y*w, w*4);
        for (unsigned x = (unsigned)y < h ? w : 0; x < pitch; x++)
            row[x] = pixels[(y/s)*width+x/s];
    }
    if (!e->shown) {
        fprintf(stderr, "HD: matched %ux%u at %ux, CRC %08x\n", e->w, e->h, s, e->checksum);
        e->shown = true;
    }
    *scale = s;
    return image;
}
