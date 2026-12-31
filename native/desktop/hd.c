/* Read packs from hd/pack.py. hd/packfile.py describes the format. A pack knows the original pictures by
 * fingerprints. The drawing thread reads the artwork on a GPU cache miss, and unpacks it with some helpers
 * so that no frame comes late. */
#include "hd.h"
#include <SDL3/SDL.h>
#include <emmintrin.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SAMPLES = 3, STRIP = 64, HELPERS = 5, SPARE = 32, HEADER = 28, ENTRY = 60, OLD_ENTRY = 36 };

typedef struct {
    HdPicture is;                   /* first, so that a pointer to it is one to the entry */
    unsigned checksum;
    unsigned packed;                /* bytes of the artwork */
    unsigned reference;             /* format 3 has the original before it, packed in this many bytes. 0 once `whole` is known */
    Sint64 offset;
    Uint64 whole, sample[SAMPLES];  /* fingerprints of the original, and of its rows at 1/4, 2/4 and 3/4 of the height */
    SDL_GPUTexture *page;           /* while it is on the card */
    unsigned used;                  /* the picture it was last drawn in */
    struct HdPack *pack;
} Entry;

typedef struct Glyph Glyph;
enum { FONT_BUCKETS = 8192 };
struct HdPack {
    SDL_IOStream *file;
    Entry *entries;
    unsigned count;
    Glyph *letters, *buckets[FONT_BUCKETS];
    HdPack *next;                   /* of all that were opened */
};

static HdPack *opened_packs;
static HdPack *packs[HD_PACKS];     /* those in use, the first counts. For the drawing thread, for a whole picture */
static int pack_count;
unsigned hd_choice = 1;
static HdPack *next_packs[HD_PACKS];        /* what hd_packs wants from the next picture on */
static SDL_AtomicInt next_count, changed;
static SDL_SpinLock choosing;
static unsigned drawn = 1;
static size_t on_card;
static SDL_AtomicInt want_off;      /* set by the player's key */
static bool off;                    /* what the drawing thread goes by, for a whole picture */
enum { ROOM = 256 << 20 };          /* for artwork on the card: about 25 large pictures */

/* Kept between pictures: new memory costs more time than unpacking into it. */
typedef struct { unsigned char *data; size_t room; } Buffer;

static unsigned char *buffer(Buffer *b, size_t size)
{
    size += SPARE;
    if (b->room < size) {
        free(b->data);
        b->data = malloc(size);
        b->room = b->data ? size : 0;
    }
    return b->data;
}

/* One LZ4 block that must fill `size` bytes exactly. Copies run up to 15 bytes past both ends,
 * into SPARE. */
static bool unpack_block(const unsigned char *in, size_t packed, unsigned char *out, size_t size)
{
    const unsigned char *end = in + packed;
    unsigned char *start = out, *stop = out + size;
    while (in < end) {
        unsigned token = *in++;
        size_t length = token >> 4;
        if (length == 15)
            for (unsigned more = 255; more == 255; length += more) {
                if (in == end)
                    return false;
                more = *in++;
            }
        if (length > (size_t)(end - in) || length > (size_t)(stop - out))
            return false;
        for (size_t i = 0; i < length; i += 16)
            _mm_storeu_si128((__m128i *)(out + i), _mm_loadu_si128((const __m128i *)(in + i)));
        in += length, out += length;
        if (in == end)
            return out == stop;     /* the last piece has nothing to repeat */
        if (end - in < 2)
            return false;
        size_t back = in[0] | in[1] << 8;
        in += 2;
        length = (token & 15) + 4;
        if ((token & 15) == 15)
            for (unsigned more = 255; more == 255; length += more) {
                if (in == end)
                    return false;
                more = *in++;
            }
        if (!back || back > (size_t)(out - start) || length > (size_t)(stop - out))
            return false;
        const unsigned char *from = out - back;
        if (back == 1) {
            memset(out, *from, length);
            out += length;
            continue;
        }
        while (back < 16 && length > back) {        /* repeat a short pattern until it is long */
            memcpy(out, from, back);
            out += back, length -= back, back *= 2;
        }
        for (size_t i = 0; i < length; i += 16)
            _mm_storeu_si128((__m128i *)(out + i), _mm_loadu_si128((const __m128i *)(from + i)));
        out += length;
    }
    return false;
}

/* Undoes the filter of packfile.py on a strip and writes its pixels. Notes the least and greatest alpha. */
static void unfilter(unsigned char *planes, unsigned w, unsigned rows, unsigned *to, size_t pitch, unsigned char range[2])
{
    __m128i least = _mm_set1_epi8(-1), most = _mm_setzero_si128();
    unsigned low = 255, high = 0;
    size_t plane = (size_t)w * rows;
    for (unsigned y = 0; y < rows; y++, to += pitch) {
        unsigned char *r = planes + (size_t)y * w, *g = r + plane, *b = g + plane, *a = b + plane;
        unsigned x = 0;
        for (; x + 16 <= w; x += 16) {
            __m128i c[4];
            for (int i = 0; i < 4; i++) {
                unsigned char *at = r + i * plane + x;
                c[i] = _mm_loadu_si128((__m128i *)at);
                if (y) {
                    c[i] = _mm_add_epi8(c[i], _mm_loadu_si128((__m128i *)(at - w)));
                    _mm_storeu_si128((__m128i *)at, c[i]);
                }
            }
            least = _mm_min_epu8(least, c[3]), most = _mm_max_epu8(most, c[3]);
            c[0] = _mm_add_epi8(c[0], c[1]);
            c[2] = _mm_add_epi8(c[2], c[1]);
            __m128i low = _mm_unpacklo_epi8(c[0], c[1]), high = _mm_unpackhi_epi8(c[0], c[1]);
            __m128i low2 = _mm_unpacklo_epi8(c[2], c[3]), high2 = _mm_unpackhi_epi8(c[2], c[3]);
            __m128i *out = (__m128i *)(to + x);
            _mm_storeu_si128(out, _mm_unpacklo_epi16(low, low2));
            _mm_storeu_si128(out + 1, _mm_unpackhi_epi16(low, low2));
            _mm_storeu_si128(out + 2, _mm_unpacklo_epi16(high, high2));
            _mm_storeu_si128(out + 3, _mm_unpackhi_epi16(high, high2));
        }
        for (; x < w; x++) {
            if (y)
                r[x] += r[(int)(x - w)], g[x] += g[(int)(x - w)], b[x] += b[(int)(x - w)], a[x] += a[(int)(x - w)];
            to[x] = (unsigned char)(r[x] + g[x]) | g[x] << 8 | (unsigned)(unsigned char)(b[x] + g[x]) << 16 | (unsigned)a[x] << 24;
            low = SDL_min(low, a[x]), high = SDL_max(high, a[x]);
        }
    }
    unsigned char lows[16], highs[16];
    _mm_storeu_si128((__m128i *)lows, least), _mm_storeu_si128((__m128i *)highs, most);
    for (int i = 0; i < 16; i++)
        low = SDL_min(low, lows[i]), high = SDL_max(high, highs[i]);
    range[0] = low, range[1] = high;
}

/* The picture being unpacked. Each thread takes the next strip until none is left. */
static struct {
    const unsigned char *lengths, *data;
    unsigned w, h, strips;
    size_t pitch;
    unsigned *to;
    unsigned char range[4096 / STRIP][2];   /* of the alpha in each strip */
} job;
static SDL_AtomicInt next_strip, damaged;
static SDL_Semaphore *wanted, *finished;
static int helpers;

static Uint32 number(const unsigned char *at)
{
    Uint32 n;
    memcpy(&n, at, 4);
    return n;
}

static void unpack_strips(Buffer *planes)
{
    const unsigned char *at = job.data;
    unsigned passed = 0;
    for (unsigned i; (i = SDL_AddAtomicInt(&next_strip, 1)) < job.strips;) {
        for (; passed < i; passed++)
            at += number(job.lengths + passed * 4);
        unsigned rows = SDL_min(STRIP, job.h - i * STRIP);
        size_t size = (size_t)job.w * rows * 4;
        unsigned char *space = buffer(planes, size);
        if (space && unpack_block(at, number(job.lengths + i * 4), space, size))
            unfilter(space, job.w, rows, job.to + i * STRIP * job.pitch, job.pitch, job.range[i]);
        else
            SDL_SetAtomicInt(&damaged, 1);
    }
}

static int SDLCALL helper(void *unused)
{
    Buffer planes = {0};
    for (;;) {
        SDL_WaitSemaphore(wanted);
        unpack_strips(&planes);
        SDL_SignalSemaphore(finished);
    }
    return 0;
}

/* Reads `packed` bytes at the current place and unpacks a w by h picture into rows of `pitch`. */
static bool read_picture(SDL_IOStream *file, unsigned packed, unsigned w, unsigned h, unsigned *to, size_t pitch)
{
    static Buffer whole, planes;
    unsigned strips = (h + STRIP - 1) / STRIP;
    unsigned char *data = buffer(&whole, packed);
    if (!data || packed < strips * 4 || SDL_ReadIO(file, data, packed) != packed)
        return false;
    Uint64 total = strips * 4;
    for (unsigned i = 0; i < strips; i++)
        total += number(data + i * 4);
    if (total != packed)
        return false;
    job.lengths = data, job.data = data + strips * 4;
    job.w = w, job.h = h, job.strips = strips, job.to = to, job.pitch = pitch;
    SDL_SetAtomicInt(&next_strip, 0);
    SDL_SetAtomicInt(&damaged, 0);
    /* Waking a thread is not worth it for a small picture. */
    int help = (size_t)w * h < 200000 ? 0 : SDL_min(helpers, (int)strips - 1);
    for (int i = 0; i < help; i++)
        SDL_SignalSemaphore(wanted);
    unpack_strips(&planes);
    for (int i = 0; i < help; i++)
        SDL_WaitSemaphore(finished);
    return !SDL_GetAtomicInt(&damaged);
}

#define FACTOR 0x9E3779B97F4A7C15ull

static Uint64 row_sum(const void *row, unsigned w)
{
    const unsigned char *at = row;
    Uint64 sum = w, two;
    for (unsigned x = 0; x + 2 <= w; x += 2)
        memcpy(&two, at + x * 4, 8), sum = (sum ^ two) * FACTOR, sum ^= sum >> 32;
    if (w & 1)
        sum = (sum ^ number(at + (w - 1) * 4)) * FACTOR, sum ^= sum >> 32;
    return sum;
}

static Uint64 picture_sum(const unsigned *pixels, size_t pitch, unsigned w, unsigned h)
{
    Uint64 sum = h;
    for (unsigned y = 0; y < h; y++)
        sum = (sum ^ row_sum(pixels + y * pitch, w)) * FACTOR, sum ^= sum >> 32;
    return sum;
}

/* hgft glyphs are only known after hhfont.c composes the current sheet.
 * Fingerprints of the original 1-bit cells are the keys. Pack a new GPU page in order of
 * first use, so common letters stay together even across sheet changes. */
enum { MAX_SIDE = 22, FONT_SCALE = 4, KEY = 64 };     /* a cell has up to 61 bytes, then zeros */

struct Glyph {
    struct Glyph *next;
    Uint64 key;
    Sint64 offset;                  /* of its coverage in the pack */
    SDL_GPUTexture *page;
    int size, x, y;
};

static bool read_fonts(HdPack *p, bool old)
{
    SDL_IOStream *const pack = p->file;
    unsigned n, length, checksum;
    if (!SDL_ReadU32LE(pack, &n) || !SDL_ReadU32LE(pack, &length) || !SDL_ReadU32LE(pack, &checksum) ||
        !n || n > 16384 || !length || length > 128 << 20)
        return false;
    p->letters = calloc(n, sizeof(*p->letters));
    if (!p->letters)
        return false;
    /* Only the keys. What the letters look like is read when they are first used. */
    unsigned pos = 0;
    const Sint64 start = SDL_TellIO(pack);
    for (unsigned i = 0; i < n; i++) {
        unsigned char size;
        if (SDL_SeekIO(pack, start + pos, SDL_IO_SEEK_SET) < 0 || !SDL_ReadU8(pack, &size) || (size != 16 && size != 22))
            return false;
        unsigned bytes = old ? (size * size + 7) / 8 : 8, area = size * size * FONT_SCALE * FONT_SCALE;
        unsigned char key[KEY] = {0};
        if (length - pos < 1 + bytes + area || SDL_ReadIO(pack, key, bytes) != bytes)
            return false;
        Glyph *g = &p->letters[i];
        g->size = size, g->key = number(key) | (Uint64)number(key + 4) << 32, g->offset = start + pos + 1 + bytes;
        if (old)
            g->key = row_sum(key, KEY / 4);
        unsigned index = g->key % FONT_BUCKETS;
        g->next = p->buckets[index];
        p->buckets[index] = g;
        pos += 1 + bytes + area;
    }
    SDL_SeekIO(pack, start + pos, SDL_IO_SEEK_SET);
    return pos == length;
}

static Glyph *find_letter(const unsigned *sheet, int x, int y, int size, HdPack **from)
{
    unsigned char key[KEY] = {0};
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
    const Uint64 sum = row_sum(key, KEY / 4);
    for (int i = 0; i < pack_count; i++)
        for (Glyph *g = packs[i]->buckets[sum % FONT_BUCKETS]; g; g = g->next)
            if (g->size == size && g->key == sum) {
                *from = packs[i];
                return g;
            }
    return NULL;
}

/* False if it can't be read */
static bool upload_letter(SDL_IOStream *file, Glyph *g)
{
    unsigned char coverage[MAX_SIDE * MAX_SIDE * FONT_SCALE * FONT_SCALE];
    const int side = g->size * FONT_SCALE, area = side * side;
    bool good = SDL_SeekIO(file, g->offset, SDL_IO_SEEK_SET) >= 0 && SDL_ReadIO(file, coverage, area) == (size_t)area;
    for (int i = 0; good && i < area; i++)
        good = coverage[i] <= 128;
    if (!good) {
        g->size = 0;                /* do not try again */
        return false;
    }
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
    for (int i = 0; i < area; i++)
        pixels[i] = coverage[i] ? 0x808080 | (unsigned)coverage[i] << 24 : 0;
    gpu_glyph(g->page, g->x * FONT_SCALE, g->y * FONT_SCALE, side, pixels);
    return true;
}

bool hd_fonts_enabled(void)
{
    for (int i = 0; i < pack_count; i++)
        if (packs[i]->letters && !off)
            return true;
    return false;
}

SDL_GPUTexture *hd_glyph(const unsigned *sheet, GpuVertex vertices[3])
{
    if (!hd_fonts_enabled())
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
    HdPack *from = NULL;
    Glyph *g = find_letter(sheet, start[0], start[1], size, &from);
    if (!g)
        return NULL;
    if (!g->page && !upload_letter(from->file, g))
        return NULL;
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

static unsigned sample_row(const Entry *e, int i) { return e->is.h * (i + 1) / (SAMPLES + 1); }

static int by_size(const void *a, const void *b)
{
    const HdPicture *x = &((const Entry *)a)->is, *y = &((const Entry *)b)->is;
    return x->w != y->w ? (int)x->w - (int)y->w : (int)x->h - (int)y->h;
}

static void start_helpers(void)
{
    int n = SDL_min(SDL_GetNumLogicalCPUCores() - 1, HELPERS);
    if (!wanted)
        wanted = SDL_CreateSemaphore(0), finished = SDL_CreateSemaphore(0);
    while (wanted && finished && helpers < n) {
        SDL_Thread *thread = SDL_CreateThread(helper, "hd", NULL);
        if (!thread)
            break;
        SDL_DetachThread(thread);
        helpers++;
    }
}

/* The checksums are for hd/audit_pack.py: SDL takes 0.4 s for those of the index and fonts.
 * Here all sizes and places are checked instead, so a damaged pack can only look wrong. */
static bool read_index(HdPack *p)
{
    SDL_IOStream *const pack = p->file;
    char tag[8];
    unsigned n, length, checksum;
    Uint64 fonts, size = SDL_GetIOSize(pack);
    if (SDL_ReadIO(pack, tag, 8) != 8)
        return false;
    const bool old = tag[7] == '3';
    if (!memcmp(tag, "EVA2HD0", 7) && tag[7] < '3')
        fputs("HD: this pack has an old format. Build it again with hd/pack.py or hd/hud.py\n", stderr);
    if (memcmp(tag, old ? "EVA2HD03" : "EVA2HD04", 8) || !SDL_ReadU32LE(pack, &n) || !SDL_ReadU32LE(pack, &length) ||
        !SDL_ReadU32LE(pack, &checksum) || !SDL_ReadU64LE(pack, &fonts) || !n || n > 16384 ||
        length > n * (OLD_ENTRY + 1024u * 4 * SAMPLES))
        return false;
    p->entries = calloc(n, sizeof(*p->entries));
    static Buffer index;
    const unsigned char *pack_index = buffer(&index, length);
    if (!p->entries || !pack_index || SDL_ReadIO(pack, index.data, length) != length)
        return false;
    const unsigned char *at = pack_index, *end = at + length;
    Uint64 next = HEADER + (Uint64)length;
    for (unsigned i = 0; i < n; i++) {
        Entry *e = &p->entries[i];
        e->pack = p;
        if (end - at < (old ? OLD_ENTRY : ENTRY))
            return false;
        e->is = (HdPicture){number(at), number(at + 4), number(at + 8), 0, 255};
        const unsigned char *more = at + (old ? 16 : 12), *sample = at + OLD_ENTRY;     /* the old one has a checksum of the reference first */
        e->checksum = number(more), e->reference = old ? number(more + 4) : 0, more += old ? 8 : 4;
        e->packed = number(more), e->offset = number(more + 4) | (Uint64)number(more + 8) << 32;
        if (e->is.w < 1 || e->is.h < 1 || e->is.w > 1024 || e->is.h > 1024 || e->is.scale < 2 || e->is.scale > 4 ||
            e->reference > 128 << 20 || e->packed > 128 << 20 || (Uint64)e->offset != next ||
            (old && (size_t)(end - sample) < (size_t)e->is.w * 4 * SAMPLES))
            return false;
        e->offset += e->reference;
        next += (Uint64)e->reference + e->packed;
        if (old) {
            for (int k = 0; k < SAMPLES; k++, sample += e->is.w * 4)
                e->sample[k] = row_sum(sample, e->is.w);
            at = sample;
        } else {
            memcpy(&e->whole, at + 28, 8), memcpy(e->sample, at + 36, sizeof(e->sample));
            at += ENTRY;
        }
    }
    free(index.data), index = (Buffer){0};
    if (at != end || (fonts && fonts != next) || SDL_SeekIO(pack, next, SDL_IO_SEEK_SET) < 0 ||
        (fonts && !read_fonts(p, old)) || (Uint64)SDL_TellIO(pack) != size)
        return false;
    SDL_qsort(p->entries, n, sizeof(*p->entries), by_size);     /* so that hd_find needs few fingerprints */
    p->count = n;
    return true;
}

HdPack *hd_open(SDL_IOStream *file, const char *name)
{
    HdPack *p = calloc(1, sizeof(*p));
    p->file = file;
    if (file && read_index(p)) {
        start_helpers();
        fprintf(stderr, "HD: loaded %u references\n", p->count);
        do
            p->next = SDL_GetAtomicPointer((void **)&opened_packs);
        while (!SDL_CompareAndSwapAtomicPointer((void **)&opened_packs, p->next, p));
        return p;
    }
    fprintf(stderr, "HD: cannot read %s, using originals\n", name);
    free(p->letters), free(p->entries);
    SDL_CloseIO(file);
    free(p);
    return NULL;
}

void hd_packs(HdPack *const *list, int count)
{
    SDL_LockSpinlock(&choosing);
    count = SDL_min(count, HD_PACKS);
    if (count != SDL_GetAtomicInt(&next_count) || memcmp(next_packs, list, count * sizeof(*list))) {
        memcpy(next_packs, list, count * sizeof(*list));
        SDL_SetAtomicInt(&next_count, count), SDL_SetAtomicInt(&changed, 1);
    }
    SDL_UnlockSpinlock(&choosing);
}

/* The fingerprints of the texture's top left corner in the size asked for last */
typedef struct { unsigned w, h; Uint64 sample[SAMPLES], whole; bool complete; } Look;

static bool matches(Entry *e, unsigned width, unsigned height, const unsigned *pixels, Look *at)
{
    /* TEX0 rounds each dimension up to a power of two. The rest of the page
     * may contain unrelated uploads, so compare every visible row only. */
    const unsigned w = e->is.w, h = e->is.h;
    if (w > width || h > height || w <= width / 2 || h <= height / 2)
        return false;
    if (at->w != w || at->h != h) {
        *at = (Look){.w = w, .h = h};
        for (int i = 0; i < SAMPLES; i++)
            at->sample[i] = row_sum(pixels + sample_row(e, i) * width, w);
    }
    if (memcmp(at->sample, e->sample, sizeof(e->sample)))
        return false;
    if (e->reference) {
        static Buffer space;
        unsigned *reference = (unsigned *)buffer(&space, w * h * 4);
        if (reference && SDL_SeekIO(e->pack->file, e->offset - e->reference, SDL_IO_SEEK_SET) >= 0 &&
            read_picture(e->pack->file, e->reference, w, h, reference, w))
            e->whole = picture_sum(reference, w, w, h);
        e->reference = 0;           /* a damaged one stays without */
    }
    if (!at->complete)
        at->whole = picture_sum(pixels, width, w, h), at->complete = true;
    return at->whole == e->whole;
}

HdPicture *hd_find(int width, int height, const unsigned *pixels)
{
    Look at = {0};
    for (int k = 0; k < pack_count; k++) {
        HdPack *p = packs[k];
        Entry *found = NULL;
        int times = 0;
        for (unsigned i = 0; i < p->count; i++)
            if (matches(&p->entries[i], width, height, pixels, &at))
                found = &p->entries[i], times++;
        if (times == 1)
            return &found->is;
    }
    return NULL;
}

static size_t bytes(const Entry *e) { return (size_t)e->is.w * e->is.h * e->is.scale * e->is.scale * 4; }

SDL_GPUTexture *hd_artwork(HdPicture *picture)
{
    if (off)
        return NULL;
    Entry *e = (Entry *)picture;
    bool first = !e->used;
    e->used = drawn;
    if (e->page || !e->packed)
        return e->page;
    unsigned w = e->is.w * e->is.scale, h = e->is.h * e->is.scale;
    unsigned *to = gpu_texture_begin(w, h);
    bool good = SDL_SeekIO(e->pack->file, e->offset, SDL_IO_SEEK_SET) >= 0 &&
        read_picture(e->pack->file, e->packed, w, h, to, w);
    e->page = gpu_texture_end(good);
    if (good) {
        on_card += bytes(e);
        e->is.low = 255, e->is.high = 0;
        for (unsigned i = 0; i < job.strips; i++)
            e->is.low = SDL_min(e->is.low, job.range[i][0]), e->is.high = SDL_max(e->is.high, job.range[i][1]);
    } else
        e->packed = 0;              /* do not try again in every frame */
    if (first)
        fprintf(stderr, "HD: %s %ux%u at %ux, CRC %08x\n", good ? "matched" : "cannot read", e->is.w, e->is.h, e->is.scale, e->checksum);
    return e->page;
}

bool hd_on(void) { return hd_pack() && !SDL_GetAtomicInt(&want_off); }

bool hd_switch(void)
{
    if (!hd_pack())
        return false;
    SDL_SetAtomicInt(&want_off, !SDL_GetAtomicInt(&want_off));
    fprintf(stderr, "HD: %s\n", SDL_GetAtomicInt(&want_off) ? "off" : "on");
    return true;
}

void hd_use(bool on) { SDL_SetAtomicInt(&want_off, !on); }
bool hd_pack(void) { return SDL_GetAtomicInt(&next_count); }

void hd_trim(void)
{
    off = SDL_GetAtomicInt(&want_off);
    if (SDL_SetAtomicInt(&changed, 0)) {
        SDL_LockSpinlock(&choosing);
        pack_count = SDL_GetAtomicInt(&next_count);
        memcpy(packs, next_packs, sizeof(packs));
        SDL_UnlockSpinlock(&choosing);
        hd_choice++;
    }
    drawn++;
    while (on_card > ROOM) {
        Entry *oldest = NULL;
        for (HdPack *p = opened_packs; p; p = p->next)
            for (unsigned i = 0; i < p->count; i++)
                if (p->entries[i].page && (!oldest || drawn - p->entries[i].used > drawn - oldest->used))
                    oldest = &p->entries[i];
        gpu_texture_free(oldest->page);
        oldest->page = NULL;
        on_card -= bytes(oldest);
    }
}
