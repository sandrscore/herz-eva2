/* The HD pack loader, with small packs made here: matching, strips, repeats, damaged files, several packs. */
#include "../desktop/hd.c"
#undef NDEBUG
#include <assert.h>

/* A texture on the card is its pixels here. */
static unsigned *opened;
static int living;
unsigned *gpu_texture_begin(int width, int height) { return opened = malloc((size_t)width * height * 4); }
SDL_GPUTexture *gpu_texture_end(bool keep)
{
    living += keep;
    if (!keep)
        free(opened);
    return keep ? (SDL_GPUTexture *)opened : NULL;
}
void gpu_texture_free(SDL_GPUTexture *texture) { free(texture), living--; }
SDL_GPUTexture *gpu_texture(int width, int height, const unsigned *pixels) { return NULL; }
void gpu_glyph(SDL_GPUTexture *page, int x, int y, int size, const unsigned *pixels) {}

static unsigned char made[8 << 20];
static size_t length;

static void byte(unsigned n) { made[length++] = n; }
static void word(unsigned n) { for (int i = 0; i < 4; i++) byte(n >> i * 8 & 255); }

static void extra(size_t n)
{
    for (; n >= 255; n -= 255)
        byte(255);
    byte(n);
}

/* A plain LZ4 packer. It takes the first repeat it finds among short and long distances. */
static void pack_block(const unsigned char *in, size_t size)
{
    static const unsigned tries[] = {1, 2, 3, 5, 7, 8, 13, 15, 16, 17, 31, 300, 4096};
    size_t from = 0, at = 0;
    while (at + 12 < size) {
        size_t best = 0, back = 0;
        for (unsigned i = 0; i < SDL_arraysize(tries); i++) {
            size_t n = 0;
            while (tries[i] <= at && at + n + 5 < size && in[at + n] == in[at + n - tries[i]])
                n++;
            if (n > best)
                best = n, back = tries[i];
        }
        if (best < 4) {
            at++;
            continue;
        }
        size_t plain = at - from;
        byte(SDL_min(plain, 15) << 4 | SDL_min(best - 4, 15));
        if (plain >= 15)
            extra(plain - 15);
        memcpy(made + length, in + from, plain), length += plain;
        byte(back & 255), byte(back >> 8);
        if (best - 4 >= 15)
            extra(best - 4 - 15);
        from = at += best;
    }
    byte(SDL_min(size - from, 15) << 4);
    if (size - from >= 15)
        extra(size - from - 15);
    memcpy(made + length, in + from, size - from), length += size - from;
}

static unsigned pack_picture(const unsigned *pixels, unsigned w, unsigned h)
{
    size_t start = length;
    unsigned strips = (h + STRIP - 1) / STRIP;
    length += strips * 4;
    for (unsigned i = 0; i < strips; i++) {
        unsigned rows = SDL_min(STRIP, h - i * STRIP);
        unsigned char *planes = malloc(w * rows * 4), *to = planes;
        for (int c = 0; c < 4; c++)
            for (unsigned y = 0; y < rows; y++)
                for (unsigned x = 0; x < w; x++) {
                    const unsigned *p = pixels + (i * STRIP + y) * w + x;
                    unsigned char v[2] = {0};
                    for (unsigned k = 0; k < 2 && k <= y; k++)
                        v[k] = (p[-(int)(k * w)] >> c * 8) - (c == 0 || c == 2 ? p[-(int)(k * w)] >> 8 : 0);
                    *to++ = v[0] - v[1];
                }
        size_t before = length;
        pack_block(planes, w * rows * 4);
        size_t end = length;
        length = start + i * 4, word(end - before), length = end;
        free(planes);
    }
    return length - start;
}

/* Smooth areas, a repeating pattern and noise */
static unsigned *draw(unsigned w, unsigned h, unsigned seed)
{
    unsigned *p = malloc(w * h * 4);
    for (unsigned y = 0; y < h; y++)
        for (unsigned x = 0; x < w; x++) {
            unsigned n = (y * w + x + seed) * 2654435761u;
            p[y * w + x] = x < w / 3 ? seed : x < w * 2 / 3 ? (x % 7) * 0x030507 + y * 0x01010101 + seed : n ^ n >> 15;
        }
    return p;
}

typedef struct { unsigned w, h, scale; unsigned *reference, *art; } Picture;
static int format;

static void two_words(Uint64 n) { word(n), word(n >> 32); }

static void make(const Picture *pictures, unsigned n)
{
    unsigned index = 0;
    for (unsigned i = 0; i < n; i++)
        index += format == 3 ? OLD_ENTRY + pictures[i].w * 4 * SAMPLES : ENTRY;
    length = 0;
    memcpy(made, format == 3 ? "EVA2HD03" : "EVA2HD04", 8), length = 8;
    word(n), word(index), word(0), word(0), word(0);
    size_t at = length, data = length + index;
    for (unsigned i = 0; i < n; i++) {
        const Picture *p = &pictures[i];
        length = data;
        unsigned a = format == 3 ? pack_picture(p->reference, p->w, p->h) : 0, b = pack_picture(p->art, p->w * p->scale, p->h * p->scale);
        size_t end = length;
        length = at;
        word(p->w), word(p->h), word(p->scale), word(0);
        if (format == 3)
            word(0), word(a);
        word(b), word(data), word(0);
        if (format == 4)
            two_words(picture_sum(p->reference, p->w, p->w, p->h));
        for (int s = 0; s < SAMPLES && format == 4; s++)
            two_words(row_sum(p->reference + p->h * (s + 1) / (SAMPLES + 1) * p->w, p->w));
        for (int s = 0; s < SAMPLES && format == 3; s++)
            memcpy(made + length, p->reference + p->h * (s + 1) / (SAMPLES + 1) * p->w, p->w * 4), length += p->w * 4;
        at = length, length = data = end;
    }
}

static HdPack *pack;

static void reopen(const unsigned char *data, size_t size)
{
    if (pack) {
        SDL_CloseIO(pack->file);
        for (unsigned i = 0; i < pack->count; i++)
            if (pack->entries[i].page)
                gpu_texture_free(pack->entries[i].page);
        on_card = 0;
        free(pack->entries), free(pack);
        opened_packs = NULL;
    }
    SDL_IOStream *f = SDL_IOFromFile("build/native/test.hd", "wb");
    assert(f && SDL_WriteIO(f, data, size) == size && SDL_CloseIO(f));
    pack = hd_open(SDL_IOFromFile("build/native/test.hd", "rb"), "test.hd");
    hd_packs(&pack, pack != NULL);
    hd_trim();
}

static void check(void)
{
    Picture pictures[] = {
        {.w = 1, .h = 1, .scale = 2}, {.w = 5, .h = 3, .scale = 3}, {.w = 54, .h = 66, .scale = 4},
        {.w = 200, .h = 86, .scale = 4}, {.w = 512, .h = 200, .scale = 4}};
    enum { N = SDL_arraysize(pictures) };
    unsigned *screens[N];
    int widths[N], heights[N];
    for (unsigned i = 0; i < N; i++) {
        Picture *p = &pictures[i];
        p->reference = draw(p->w, p->h, i + 1), p->art = draw(p->w * p->scale, p->h * p->scale, i + 100);
        for (widths[i] = 1; widths[i] < (int)p->w; widths[i] *= 2) {}
        for (heights[i] = 1; heights[i] < (int)p->h; heights[i] *= 2) {}
        screens[i] = draw(widths[i], heights[i], 77);
        for (unsigned y = 0; y < p->h; y++)
            memcpy(screens[i] + y * widths[i], p->reference + y * p->w, p->w * 4);
    }
    make(pictures, N);
    reopen(made, length);
    assert(pack->count == N && helpers <= HELPERS);
    for (int again = 0; again < 20; again++)
        for (unsigned i = 0; i < N; i++) {
            Picture *p = &pictures[i];
            HdPicture *found = hd_find(widths[i], heights[i], screens[i]);
            assert(found && found->w == p->w && found->h == p->h && found->scale == p->scale);
            SDL_GPUTexture *page = hd_artwork(found);
            assert(page && !memcmp(page, p->art, p->w * p->h * p->scale * p->scale * 4));
            unsigned low = 255, high = 0;
            for (unsigned k = 0; k < p->w * p->h * p->scale * p->scale; k++)
                low = SDL_min(low, p->art[k] >> 24), high = SDL_max(high, p->art[k] >> 24);
            assert(found->low == low && found->high == high);
            /* What surrounds the picture may change. It stays the same artwork. */
            int last = widths[i] * heights[i] - 1;
            screens[i][last] ^= p->w < (unsigned)widths[i] || p->h < (unsigned)heights[i];
            assert(hd_find(widths[i], heights[i], screens[i]) == found && hd_artwork(found) == page);
            /* A changed pixel outside the sample rows */
            screens[i][0] ^= 1;
            assert(!hd_find(widths[i], heights[i], screens[i]) || p->h == 1);
            screens[i][0] ^= 1;
            if (again % 4 == 3)     /* load it again next time */
                gpu_texture_free(pack->entries[i].page), pack->entries[i].page = NULL, on_card -= bytes(&pack->entries[i]);
        }
    /* Too much on the card: the one not used for longest goes first. */
    assert(!living && !on_card);
    for (unsigned i = 0; i < N; i++)
        hd_artwork(&pack->entries[i].is), hd_trim();
    assert(living == N);
    hd_artwork(&pack->entries[0].is);
    size_t others = ROOM - on_card + bytes(&pack->entries[1]) + bytes(&pack->entries[2]);
    on_card += others;
    hd_trim();
    on_card -= others;
    assert(pack->entries[0].page && !pack->entries[1].page && !pack->entries[2].page && pack->entries[3].page && pack->entries[N - 1].page);
    assert(hd_artwork(&pack->entries[1].is));

    /* Switched off and on, between pictures only. What is on the card stays. */
    SDL_GPUTexture *page = pack->entries[1].page;
    assert(hd_switch() && hd_artwork(&pack->entries[1].is) == page);
    hd_trim();
    assert(!hd_artwork(&pack->entries[1].is) && hd_find(widths[1], heights[1], screens[1]) == &pack->entries[1].is);
    assert(hd_switch());
    hd_trim();
    assert(hd_artwork(&pack->entries[1].is) == page);

    /* Two packs. The first one counts, the other has what it lacks, and a change shows in hd_choice. */
    HdPack *both[2] = {pack, pack}, *const old = pack;
    Picture other = pictures[1];
    other.art = draw(other.w * other.scale, other.h * other.scale, 500);
    size_t size = length;
    unsigned char *copy = malloc(size), *whole = malloc(size);
    memcpy(whole, made, size);
    make(&other, 1);
    both[0] = hd_open(SDL_IOFromConstMem(made, length), "other");
    assert(both[0]);
    unsigned choice = hd_choice;
    hd_packs(both, 2);
    assert(hd_choice == choice && hd_find(widths[1], heights[1], screens[1]) == &old->entries[1].is);
    hd_trim();
    assert(hd_choice != choice);
    HdPicture *found = hd_find(widths[1], heights[1], screens[1]);
    assert(found == &both[0]->entries[0].is && !memcmp(hd_artwork(found), other.art, other.w * other.h * other.scale * other.scale * 4));
    assert(hd_find(widths[2], heights[2], screens[2]) == &old->entries[2].is);
    choice = hd_choice, hd_packs(both, 2), hd_trim();
    assert(hd_choice == choice);                    /* nothing new */
    hd_packs(NULL, 0), hd_trim();
    assert(!hd_pack() && !hd_on() && !hd_find(widths[1], heights[1], screens[1]));
    gpu_texture_free(both[0]->entries[0].page), both[0]->entries[0].page = NULL;

    /* Damaged packs may look wrong but must not crash or read elsewhere. */
    unsigned opened = 0;
    for (unsigned n = 0; n < 400; n++) {
        memcpy(copy, whole, size);
        size_t cut = size;
        for (unsigned k = 0; k <= n % 4; k++)
            copy[(n * 2654435761u + k * 40503u) % (n % 2 ? size : 4000)] = n * 37 + k;
        if (n % 10 == 0)
            cut = size * n / 400;
        reopen(copy, cut);
        opened += pack != NULL;
        for (unsigned i = 0; i < N; i++) {
            HdPicture *found = hd_find(widths[i], heights[i], screens[i]);
            if (found)
                hd_artwork(found);
        }
    }
    assert(opened > 100 && opened < 400);
    reopen((const unsigned char *)"EVA2HD02", 8);
    assert(!pack && !hd_switch());
}

int main(int argc, char **argv)
{
    for (format = 3; format <= 4; format++)
        check();
    puts("HD pack passed");
    return 0;
}
