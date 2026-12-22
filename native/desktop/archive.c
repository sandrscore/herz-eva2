#include "archive.h"
#include "platform.h"
#include <string.h>
#ifdef EVA2_MINIZ
#include <miniz_tinfl.h>
#else
#include <zlib.h>
#endif

extern CROSS int func_00113A60(char *archive, const char *name, int count);
extern CROSS unsigned short func_001139F8(const char *name);

static Uint32 word(const Uint8 *p)
{
    return p[0] | (Uint32)p[1] << 8 | (Uint32)p[2] << 16 | (Uint32)p[3] << 24;
}

static int half(const Uint8 *p) { return p[0] | p[1] << 8; }

/* Validate all matching hash candidates before using the original HiG
 * lookup. EE names sit after 2*count hash slots and start with a file ID. */
static Uint8 *entry(Uint8 *data, size_t bytes, const char *name)
{
    if (bytes < 12 || memcmp(data, "HGAR", 4) || !(half(data + 4) & 2))
        return NULL;
    int n = half(data + 6);
    size_t names = 8 + 12 * n;
    size_t first = word(data + 8);
    if (!n || n > 32767 || names > first || first > bytes ||
        (uintptr_t)data % 4 || strlen(name) > 255)
        return NULL;
    unsigned short hash = func_001139F8(name);
    for (int i = 0; i < 2 * n; i++) {
        const Uint8 *slot = data + 8 + 4 * (n + i);
        if (half(slot) != hash)
            continue;
        size_t pos = names + half(slot + 2);
        if ((pos & 1) || pos + 4 >= first || !memchr(data + pos + 4, 0, first - pos - 4))
            return NULL;
    }
    if (((uintptr_t)data | (uintptr_t)name) >> 32)
        platform_fail(__FILE__, __LINE__, "archive or name above 4 GB");
    int index = func_00113A60((char *)data, name, n);
    if (index < 0 || index >= n)
        return NULL;
    size_t offset = word(data + 8 + 4 * index);
    if (offset < first || offset > bytes || bytes - offset < 20 ||
        word(data + offset + 16) > bytes - offset - 20)
        return NULL;
    return data + offset;
}

/* A 16x16 indexed block occupies one 8x8 RGBA upload block. Undo
 * the GS column permutation directly within that block. */
static SDL_Surface *decode(const Uint8 *data, size_t bytes)
{
    if (bytes < 12 || memcmp(data, "HGPT", 4))
        return NULL;
    size_t info = half(data + 4);
    if (info + 24 > bytes || half(data + info + 2) != 0x13 ||
        memcmp(data + info + 16, "PPD\0", 4))
        return NULL;
    int w = half(data + info + 4), h = half(data + info + 6);
    int stride = half(data + info + 20), rows = half(data + info + 22);
    size_t pixels = info + 24, clut = pixels + (size_t)stride * rows * 4;
    if (!w || !h || stride > 2048 || rows > 2048 || w > stride * 2 ||
        h > rows * 2 || stride % 8 || rows % 8 || clut + 1032 > bytes ||
        memcmp(data + clut, "PPD\0\x10\0\x10\0", 8))
        return NULL;
    SDL_Surface *surface = SDL_CreateSurface(w, h, SDL_PIXELFORMAT_RGBA32);
    if (!surface)
        return NULL;
    for (int y = 0; y < h; y++) {
        Uint8 *out = (Uint8 *)surface->pixels + y * surface->pitch;
        int sy = (y / 16) * 8 + ((y & 12) >> 1) + (y & 1);
        for (int x = 0; x < w; x++) {
            int sx = (x / 16) * 8 + (x & 3) + ((x ^ y ^ (y << 1)) & 4);
            int lane = ((x & 8) >> 2) | ((y & 2) >> 1);
            int i = data[pixels + (sy * stride + sx) * 4 + lane];
            int index = (i & 0xe7) | ((i & 8) << 1) | ((i & 16) >> 1);
            const Uint8 *color = data + clut + 8 + index * 4;
            memcpy(out, color, 3);
            out[3] = color[3] >= 128 ? 255 : (color[3] * 255 + 64) / 128;
            out += 4;
        }
    }
    return surface;
}

void *desktop_load(const char *path, size_t *bytes)
{
    SDL_IOStream *f = SDL_IOFromFile(path, "rb");
    if (!f)
        return NULL;
    Sint64 size = SDL_GetIOSize(f);
    void *data = NULL;
    if (size > 0 && size <= 256 * 1024 * 1024) {
        data = platform_alloc((unsigned)size);
        if (SDL_ReadIO(f, data, size) == (size_t)size) {
            *bytes = size;
        } else {
            platform_free(data, (unsigned)size);
            data = NULL;
        }
    }
    SDL_CloseIO(f);
    return data;
}

SDL_Surface *desktop_texture(void *archive, size_t bytes, const char *member)
{
    Uint8 *file = entry(archive, bytes, member);
    if (!file)
        return NULL;
    Uint32 packed = word(file + 16);
    if (!(file[15] & 0x80))
        return decode(file + 20, packed);
    if (packed < 4)
        return NULL;
    Uint32 size = word(file + 20);
    if (!size || size > 16 * 1024 * 1024)
        return NULL;
    Uint8 *body = SDL_malloc(size);
    if (!body)
        return NULL;
    SDL_Surface *result = NULL;
#ifdef EVA2_MINIZ
    if (tinfl_decompress_mem_to_mem(body, size, file + 24, packed - 4, 0) == size)
        result = decode(body, size);
#else
    z_stream stream = {.next_in = file + 24, .avail_in = packed - 4,
                       .next_out = body, .avail_out = size};
    if (inflateInit2(&stream, -MAX_WBITS) == Z_OK) {
        if (inflate(&stream, Z_FINISH) == Z_STREAM_END && stream.total_out == size)
            result = decode(body, size);
        inflateEnd(&stream);
    }
#endif
    SDL_free(body);
    return result;
}
