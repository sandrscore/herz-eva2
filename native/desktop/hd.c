/* Read the review pack from hd/pack.py. Keep only a few rows of each reference in memory.
 * The drawing thread reads the whole reference and its artwork on a GPU cache miss. */
#include "hd.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SAMPLES = 3 };

typedef struct {
    unsigned w, h, scale, checksum;
    Sint64 offset;      /* the reference, with the artwork after it */
    unsigned *sample;   /* rows at 1/4, 2/4 and 3/4 of the height */
    bool shown;
} Entry;

static SDL_IOStream *pack;
static Entry *entries;
static unsigned count;

/* hgft glyphs are only known after hhfont.c composes the current sheet.
 * Keep the original 1-bit cells as keys. Pack a new GPU page in order of
 * first use, so common letters stay together even across sheet changes. */
enum { FONT_BUCKETS = 8192, MAX_SIDE = 22, FONT_SCALE = 4 };

typedef struct Glyph {
    struct Glyph *next;
    const unsigned char *key, *coverage;
    SDL_GPUTexture *page;
    int size, x, y;
} Glyph;

static Glyph *letters, *buckets[FONT_BUCKETS];
static unsigned char *font_data;

static unsigned bucket(const unsigned char *key, unsigned length)
{
    return SDL_crc32(0, key, length) % FONT_BUCKETS;
}

static bool read_fonts(void)
{
    unsigned n, length, checksum;
    if (!SDL_ReadU32LE(pack, &n) || !SDL_ReadU32LE(pack, &length) || !SDL_ReadU32LE(pack, &checksum) ||
        !n || n > 16384 || !length || length > 128 << 20)
        return false;
    letters = calloc(n, sizeof(*letters));
    font_data = malloc(length);
    if (!letters || !font_data || SDL_ReadIO(pack, font_data, length) != length ||
        SDL_crc32(0, font_data, length) != checksum)
        return false;
    unsigned pos = 0;
    for (unsigned i = 0; i < n; i++) {
        if (pos >= length)
            return false;
        unsigned size = font_data[pos++];
        if (size != 16 && size != 22)
            return false;
        unsigned bytes = (size * size + 7) / 8, area = size * size * FONT_SCALE * FONT_SCALE;
        if (length - pos < bytes + area)
            return false;
        Glyph *g = &letters[i];
        g->size = size;
        g->key = font_data + pos;
        g->coverage = g->key + bytes;
        for (unsigned j = 0; j < area; j++)
            if (g->coverage[j] > 128)
                return false;
        unsigned index = bucket(g->key, bytes);
        g->next = buckets[index];
        buckets[index] = g;
        pos += bytes + area;
    }
    return pos == length;
}

static Glyph *find_letter(const unsigned *sheet, int x, int y, int size)
{
    unsigned char key[(MAX_SIDE * MAX_SIDE + 7) / 8] = {0};
    int bit = 0;
    for (int row = 0; row < size; row++) {
        const unsigned *src = sheet + (y + row) * 256 + x;
        for (int col = 0; col < size; col++, bit++) {
            if (src[col] == 0x80808080)
                key[bit / 8] |= 128 >> (bit % 8);
            else if (src[col])
                return NULL;
        }
    }
    unsigned bytes = (bit + 7) / 8;
    for (Glyph *g = buckets[bucket(key, bytes)]; g; g = g->next)
        if (g->size == size && !memcmp(g->key, key, bytes))
            return g;
    return NULL;
}

static void upload_letter(Glyph *g)
{
    typedef struct { SDL_GPUTexture *page; int used; } Bank;
    static Bank banks[2];
    int size = g->size, cols = 256 / size, rows = 512 / size;
    Bank *bank = &banks[size == 22];
    if (!bank->page || bank->used == cols * rows) {
        bank->page = gpu_texture(256 * FONT_SCALE, 512 * FONT_SCALE, NULL);
        bank->used = 0;
        fprintf(stderr, "HD: opened %d px glyph page\n", size);
    }
    g->page = bank->page;
    g->x = bank->used % cols * size;
    g->y = bank->used / cols * size;
    bank->used++;
    unsigned pixels[MAX_SIDE * MAX_SIDE * FONT_SCALE * FONT_SCALE];
    int side = size * FONT_SCALE;
    for (int i = 0; i < side * side; i++)
        pixels[i] = g->coverage[i] ? 0x808080 | (unsigned)g->coverage[i] << 24 : 0;
    gpu_glyph(g->page, g->x * FONT_SCALE, g->y * FONT_SCALE, side, pixels);
}

bool hd_fonts_enabled(void) { return letters != NULL; }

SDL_GPUTexture *hd_glyph(const unsigned *sheet, GpuVertex vertices[3])
{
    if (!letters)
        return NULL;
    int start[2], size = 0;
    for (int axis = 0; axis < 2; axis++) {
        float lo = vertices[0].at[axis], hi = lo;
        for (int i = 0; i < 3; i++) {
            if (vertices[i].at[2] != 1.0f)
                return NULL;
            float at = vertices[i].at[axis];
            lo = SDL_min(lo, at);
            hi = SDL_max(hi, at);
        }
        /* A font cell omits its last column and row, with a half-texel offset. */
        if (axis == 0)
            size = hi - lo == 21 * 16 ? 22 : 16;
        if (hi - lo != (size - 1) * 16 || !(lo >= 8 && hi < (axis ? 512 : 256) * 16))
            return NULL;
        start[axis] = (int)lo / 16;
        if (lo != start[axis] * 16 + 8 || start[axis] % size)
            return NULL;
    }
    Glyph *g = find_letter(sheet, start[0], start[1], size);
    if (!g)
        return NULL;
    if (!g->page)
        upload_letter(g);
    for (int axis = 0; axis < 2; axis++) {
        int origin = (axis ? g->y : g->x) * 16;
        for (int i = 0; i < 3; i++) {
            /* Map the visible (size - 1) square by its edges. Half-width
             * letters may advance by more than two texels per screen pixel. */
            vertices[i].at[axis] += origin - start[axis] * 16 - 8;
            vertices[i].within[axis] = origin + 8.0f / FONT_SCALE;
            vertices[i].within[axis + 2] = origin + (size - 1) * 16 - 8.0f / FONT_SCALE;
        }
    }
    return g->page;
}

static unsigned sample_row(const Entry *e, int i) { return e->h * (i + 1) / (SAMPLES + 1); }

void hd_open(const char *path)
{
    char tag[8];
    unsigned n;
    if (pack)
        return;
    pack = SDL_IOFromFile(path, "rb");
    if (!pack || SDL_ReadIO(pack, tag, 8) != 8 ||
        (memcmp(tag, "EVA2HD01", 8) && memcmp(tag, "EVA2HD02", 8)) ||
        !SDL_ReadU32LE(pack, &n) || !n || n > 16384)
        goto bad;
    entries = calloc(n, sizeof(*entries));
    if (!entries)
        goto bad;
    for (unsigned i = 0; i < n; i++) {
        Entry *e = &entries[i];
        unsigned crc;   /* of the reference, which is compared in full anyway. Checking the
                         * artwork's too would stall the game for 0.1 s at a large portrait. */
        if (!SDL_ReadU32LE(pack, &e->w) || !SDL_ReadU32LE(pack, &e->h) ||
            !SDL_ReadU32LE(pack, &e->scale) || !SDL_ReadU32LE(pack, &crc) ||
            !SDL_ReadU32LE(pack, &e->checksum) || e->w < 1 || e->h < 1 ||
            e->w > 1024 || e->h > 1024 || e->scale < 2 || e->scale > 4)
            goto bad;
        size_t row = e->w * 4;
        e->sample = malloc(row * SAMPLES);
        count++;
        e->offset = SDL_TellIO(pack);
        if (!e->sample || e->offset < 0)
            goto bad;
        for (int j = 0; j < SAMPLES; j++)
            if (SDL_SeekIO(pack, e->offset + sample_row(e, j) * row, SDL_IO_SEEK_SET) < 0 ||
                SDL_ReadIO(pack, e->sample + j * e->w, row) != row)
                goto bad;
        if (SDL_SeekIO(pack, e->offset + row * e->h * (1 + e->scale * e->scale), SDL_IO_SEEK_SET) < 0)
            goto bad;
    }
    if (tag[7] == '2' && !read_fonts())
        goto bad;
    if (SDL_TellIO(pack) != SDL_GetIOSize(pack))
        goto bad;
    fprintf(stderr, "HD: loaded %u references\n", count);
    return;
bad:
    fprintf(stderr, "HD: cannot read %s, using originals\n", path);
    free(font_data);
    font_data = NULL;
    free(letters);
    letters = NULL;
    memset(buckets, 0, sizeof(buckets));
    while (count)
        free(entries[--count].sample);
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
    for (int i = 0; i < SAMPLES; i++)
        if (memcmp(pixels + sample_row(e, i)*w, e->sample + i*e->w, e->w*4))
            return false;
    size_t size = e->w*e->h*4;
    unsigned *reference = malloc(size);
    bool same = reference && SDL_SeekIO(pack, e->offset, SDL_IO_SEEK_SET) >= 0 &&
        SDL_ReadIO(pack, reference, size) == size;
    for (unsigned y = 0; same && y < e->h; y++)
        same = !memcmp(pixels + y*w, reference + y*e->w, e->w*4);
    free(reference);
    return same;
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
    if (SDL_SeekIO(pack, e->offset + e->w*e->h*4, SDL_IO_SEEK_SET) < 0 || SDL_ReadIO(pack, image, size) != size) {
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
