/* The PS2's graphics chip (GS) in software.
 *
 * Its 4 MB memory is kept in the real layout, because the game reads textures
 * in other formats than it wrote them. Primitives are queued, then worker
 * threads draw them, each taking bands of lines, while the next ones are queued.
 * Textures are drawn from decoded copies, so only using memory that is still to
 * be drawn on has to wait. */
#include "platform.h"
#include "gpu.h"
#include "gs.h"
#include "keep.h"
#include "hd.h"
#include "motion.h"
#include "desktop_motion.h"
#include "desktop_place.h"
#include <SDL3/SDL.h>
#include <emmintrin.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

enum { MEMORY = 4 << 20, MASK = MEMORY - 1, PAGES = 512, BAND = 16 };
enum { CT32 = 0, CT24 = 1, CT16 = 2, CT16S = 10, T8 = 0x13, T4 = 0x14, T8H = 0x1B, T4HL = 0x24, T4HH = 0x2C,
       Z32 = 0x30, Z24 = 0x31, Z16 = 0x32, Z16S = 0x3A };

static u8 *memory;

/* Memory layout: the place of each pixel in its 8 KB page, in pixels. */
static u16 at32[32][64], at_z32[32][64], at16[64][64], at16s[64][64], at_z16[64][64], at_z16s[64][64], at8[64][128], at4[128][128];

/* `bits` for a pixel, from bit `shift` of its place. */
typedef struct { const u16 *at; u8 xs, ys, bits, shift; } Layout;       /* log2 of the page's width and height */
static const Layout layouts[64] = {
    [CT32] = {at32[0], 6, 5, 32, 0}, [CT24] = {at32[0], 6, 5, 32, 0}, [T8H] = {at32[0], 6, 5, 32, 24},
    [T4HL] = {at32[0], 6, 5, 32, 24}, [T4HH] = {at32[0], 6, 5, 32, 28}, [CT16] = {at16[0], 6, 6, 16, 0},
    [CT16S] = {at16s[0], 6, 6, 16, 0}, [T8] = {at8[0], 7, 6, 8, 0}, [T4] = {at4[0], 7, 7, 4, 0},
    [Z32] = {at_z32[0], 6, 5, 32, 0}, [Z24] = {at_z32[0], 6, 5, 32, 0}, [Z16] = {at_z16[0], 6, 6, 16, 0},
    [Z16S] = {at_z16s[0], 6, 6, 16, 0},
};

static void make_layouts(void)
{
    static const u8 b32[32] = {0, 1, 4, 5, 16, 17, 20, 21, 2, 3, 6, 7, 18, 19, 22, 23, 8, 9, 12, 13, 24, 25, 28, 29, 10, 11, 14, 15, 26, 27, 30, 31};
    static const u8 b16[32] = {0, 2, 8, 10, 1, 3, 9, 11, 4, 6, 12, 14, 5, 7, 13, 15, 16, 18, 24, 26, 17, 19, 25, 27, 20, 22, 28, 30, 21, 23, 29, 31};
    static const u8 b16s[32] = {0, 2, 16, 18, 1, 3, 17, 19, 8, 10, 24, 26, 9, 11, 25, 27, 4, 6, 20, 22, 5, 7, 21, 23, 12, 14, 28, 30, 13, 15, 29, 31};
    static const u8 c32[8] = {0, 1, 4, 5, 8, 9, 12, 13};
    static const u8 c16[16] = {0, 2, 8, 10, 16, 18, 24, 26, 4, 6, 12, 14, 20, 22, 28, 30};
    static const u8 c8[16] = {0, 4, 16, 20, 32, 36, 48, 52, 2, 6, 18, 22, 34, 38, 50, 54};
    static const u8 c4[32] = {0, 8, 32, 40, 64, 72, 96, 104, 2, 10, 34, 42, 66, 74, 98, 106,
                              4, 12, 36, 44, 68, 76, 100, 108, 6, 14, 38, 46, 70, 78, 102, 110};
    for (int y = 0; y < 32; y++)
        for (int x = 0; x < 64; x++) {
            int block = b32[y / 8 * 8 + x / 8], in = c32[x & 7] + (y & 1) * 2 + (y & 6) * 8;
            at32[y][x] = block * 64 + in, at_z32[y][x] = (block ^ 24) * 64 + in;
        }
    for (int y = 0; y < 64; y++)
        for (int x = 0; x < 64; x++) {
            int k = y / 8 * 4 + x / 16, in = c16[x & 15] + (y & 1) + (y & 6) * 16;
            at16[y][x] = b16[k] * 128 + in, at16s[y][x] = b16s[k] * 128 + in;
            at_z16[y][x] = (b16[k] ^ 24) * 128 + in, at_z16s[y][x] = (b16s[k] ^ 24) * 128 + in;
        }
    for (int y = 0; y < 64; y++)
        for (int x = 0; x < 128; x++) {
            int swap = ((y >> 1) ^ (y >> 2)) & 1;
            at8[y][x] = b32[y / 16 * 8 + x / 16] * 256 + c8[(x & 15) ^ swap * 4] + (y & 1) * 8 + (y >> 1 & 1) + (y >> 2 & 3) * 64;
        }
    for (int y = 0; y < 128; y++)
        for (int x = 0; x < 128; x++) {
            int swap = ((y >> 1) ^ (y >> 2)) & 1;
            at4[y][x] = b16[y / 16 * 4 + x / 32] * 512 + c4[(x & 31) ^ swap * 4] + (y & 1) * 16 + (y >> 1 & 1) + (y >> 2 & 3) * 128;
        }
}

static inline u32 place(const Layout *l, u32 bp, u32 bw, int x, int y)     /* in pixels of its size */
{
    u32 row = bw * 64 >> l->xs;
    u32 page = (y >> l->ys) * (row ? row : 1) + (x >> l->xs);
    return (bp * 256 + page * 8192) / 4 * 32 / l->bits + l->at[(y & ((1 << l->ys) - 1)) << l->xs | (x & ((1 << l->xs) - 1))];
}

/* A run of pixels on one row that stays inside one page: pixel x is at base + at[x]. */
typedef struct { const u16 *at; u32 base; int from, count; } Run;
static inline Run run_at(const Layout *l, u32 bp, u32 bw, int x, int y, int left)
{
    int in = x & ((1 << l->xs) - 1), n = (1 << l->xs) - in;
    u32 row = bw * 64 >> l->xs, page = (y >> l->ys) * (row ? row : 1) + (x >> l->xs);
    return (Run){&l->at[(y & ((1 << l->ys) - 1)) << l->xs], (bp * 256 + page * 8192) / 4 * 32 / l->bits, in, n < left ? n : left};
}

static const Layout *layout(unsigned psm)
{
    if (!layouts[psm & 63].at)
        platform_fail(__FILE__, __LINE__, "pixel format");
    return &layouts[psm & 63];
}

/* Registers */

static GsWord reg[128];
static bool changed = true;             /* a register used by drawing */
static bool card;                       /* the graphics card draws */
const float *gs_highlight;
unsigned gs_lamps;
bool gs_world, gs_hud_middle, gs_whole_stills, gs_far, gs_whole;
static bool whole;                      /* gs_whole for this picture */
static int gs_place;                    /* desktop_place.h */
static bool world;                      /* this picture has some of the 3D world */
static bool from_drawn;                 /* the state's texture is a picture it has drawn */
static int margin;                      /* and this many pixels more on both sides */

static unsigned bits(GsWord w, int at, int n) { return w >> at & ((1ull << n) - 1); }

typedef struct State State;
typedef struct Prim Prim;
typedef struct Batch {
    struct Batch *next;                 /* while not in use */
    Prim *prims;
    State *states;
    int prim_count, state_count;
    size_t area;
    u32 pending[PAGES];                 /* the pages it draws to: which bits of their pixels */
    u32 picture;
    int live;                           /* while put aside: how many of its pages may still be needed */
} Batch;
static int placed(void);
static Batch *filling, *drawing;
static void drawing_wait(void);

/* A picture to leave out (gs_late) is not drawn, but put aside. Nearly always the next one paints over all of it first,
 * and then it is dropped. Until that is certain, the next one is put aside too, so the order stays. If
 * anything needs these pages before, all of it is drawn after all. */
enum { HELD = 32 };
static Batch *held[HELD];
static int held_count;
static u8 held_in[PAGES];               /* by how many of them */
static u32 picture_now, cover_blocks[PAGES], cover_bits[PAGES];     /* what this picture has painted over */
bool gs_late;

/* With motion blur every picture has a part of the one before, so none could be left out. But where a late picture only does
 * again what the last one did, it can go for good: the blur then has the last picture that was drawn. `drew`
 * and `passes` are the pages this picture and the last drawn one draw to, and when they use what they have drawn as a texture. */
enum { PASSES = 32 };
static struct { u8 drew[PAGES]; GsWord pass[PASSES]; int passes; } this_one, last_one;
static bool gone;                       /* this picture is */

/* When each page was last written. */
static u32 clock_now = 1, written_at[PAGES];

typedef void PageUse(u32 page);
static void each_page(const Layout *l, u32 bp, u32 bw, int x0, int y0, int x1, int y1, PageUse *use)
{
    u32 row = bw * 64 >> l->xs;
    for (int y = y0 >> l->ys; y <= y1 >> l->ys; y++)
        for (int x = x0 >> l->xs; x <= x1 >> l->xs; x++) {
            u32 page = bp / 32 + y * (row ? row : 1) + x;
            use(page % PAGES);
            if (bp % 32)
                use((page + 1) % PAGES);
        }
}

/* The game sends the same textures again with nearly every picture. With a graphics card hardly anything reads them from
 * memory, as it goes by their checksums. So an upload that is known by its own checksum only leaves a note here of what
 * each page should have, until somebody wants to see it. */
typedef struct { GsWord sum; u8 bytes[8192]; } Page;
typedef struct Sent { struct Sent *next; GsWord hash; u32 used; int count; Page pages[]; } Sent;
static const Page *later[PAGES];
static Sent *sent[256];
static size_t sent_pages;
static void bring_page(u32 p)
{
    if (later[p])
        memcpy(memory + p * 8192, later[p]->bytes, 8192), later[p] = NULL;
}

static bool in_filling, in_drawing, in_held;
static u32 newest;
static void check_page(u32 p) { in_filling |= filling->pending[p] != 0, in_drawing |= drawing && drawing->pending[p], in_held |= held_in[p]; }
static void newest_page(u32 p) { if (written_at[p] > newest) newest = written_at[p]; }
static void write_page(u32 p) { written_at[p] = clock_now; }
static u32 draw_bits;
static bool not_before, own;
static void draw_page(u32 p) { written_at[p] = clock_now, filling->pending[p] |= draw_bits, this_one.drew[p] = 1; }
static void drew_page(u32 p) { not_before |= !last_one.drew[p]; }
static void own_page(u32 p) { own |= this_one.drew[p]; }

static void settle(const Layout *l, u32 bp, u32 bw, int x0, int y0, int x1, int y1)
{
    in_filling = in_drawing = in_held = false;
    each_page(l, bp, bw, x0, y0, x1, y1, check_page);
    if (in_filling || in_held)
        gs_finish();
    else if (in_drawing)
        drawing_wait();
}

/* Textures: decoded copies */

typedef struct Texture {
    struct Texture *next;
    GsWord tex0, texa, palette, content;    /* what it was decoded from */
    u32 stamp, used;                    /* when it was last known to match memory, and last asked for */
    int w, h;
    SDL_GPUTexture *on_card;
    HdPicture *hd;                      /* its artwork, and whether that was looked for */
    unsigned hd_known;                  /* the hd_choice it was looked for with */
    unsigned char low, high;            /* the least and greatest alpha, once on the card */
    GsWord whole;                       /* all of TEX0 when it was last asked for */
    u32 *pixels;                        /* from texels(). With a graphics card they are only kept for a font sheet */
} Texture;

static Texture *textures[256];
static size_t texture_bytes;            /* of the decoded ones and those on the card */
static int texture_count;
static u16 clut[512];
static u32 clut_from[2];                /* CBP0, CBP1 */

static GsWord sum_of(const void *data, size_t bytes)    /* a multiple of 32 */
{
    GsWord a[4] = {1, 2, 3, 4};
    for (const u8 *at = data, *end = at + bytes; at < end; at += 32)
        for (int k = 0; k < 4; k++) {
            GsWord w;
            memcpy(&w, at + k * 8, 8);
            a[k] = (a[k] ^ w) * 0x9E3779B97F4A7C15ull, a[k] ^= a[k] >> 32;
        }
    return (((a[0] * 31 + a[1]) * 31 + a[2]) * 31 + a[3]) * 0x9E3779B97F4A7C15ull;
}

/* The game sends its textures again every frame, as they don't all fit. A checksum
 * of each page tells when a texture is back as it was. */
static GsWord page_sum[PAGES], content;
static u32 summed_at[PAGES];
static void sum_page(u32 p)
{
    if (!summed_at[p] || summed_at[p] < written_at[p]) {
        page_sum[p] = later[p] ? later[p]->sum : sum_of(memory + p * 8192, 8192);
        summed_at[p] = clock_now;
    }
    content = (content ^ page_sum[p]) * 0x9E3779B97F4A7C15ull, content ^= content >> 29;
}

static u32 from16(u16 p, GsWord texa)
{
    u32 a = p >> 15 ? bits(texa, 32, 8) : (p & 0x7FFF) == 0 && bits(texa, 15, 1) ? 0 : bits(texa, 0, 8);
    return (p & 31) << 3 | (p >> 5 & 31) << 11 | (p >> 10 & 31) << 19 | a << 24;
}

static void clut_load(GsWord tex)
{
    u32 cbp = bits(tex, 37, 14), psm = bits(tex, 51, 4), load = bits(tex, 61, 3), csa = bits(tex, 56, 5);
    u32 tpsm = bits(tex, 20, 6);
    if (load == 0 || load > 5 || (load == 4 && clut_from[0] == cbp) || (load == 5 && clut_from[1] == cbp))
        return;
    if (load != 1)
        clut_from[load & 1] = cbp;
    if (tpsm != T8 && tpsm != T4 && tpsm != T8H && tpsm != T4HL && tpsm != T4HH)
        return;
    if (!layouts[psm].at)       /* the game's sparks use no texture and leave these settings unset */
        return;
    const Layout *l = layout(psm);
    int count = tpsm == T8 || tpsm == T8H ? 256 : 16, second = bits(tex, 55, 1);
    u32 bw = second ? bits(reg[0x1C], 0, 6) : 1, left = second ? bits(reg[0x1C], 6, 6) * 16 : 0, top = second ? bits(reg[0x1C], 12, 10) : 0;
    settle(l, cbp, bw, left, top, left + (second ? 255 : 15), top + (second ? 0 : 15));
    /* The game asks for the same one again with nearly every texture. */
    static GsWord known[2];
    static u32 known_at;
    const GsWord now[2] = {tex >> 37 << 9 | count, second ? reg[0x1C] : 0};
    newest = 0;
    each_page(l, cbp, bw, left, top, left + (second ? 255 : 15), top + (second ? 0 : 15), newest_page);
    if (known[0] == now[0] && known[1] == now[1] && known_at >= newest)
        return;
    known[0] = now[0], known[1] = now[1], known_at = clock_now;
    each_page(l, cbp, bw, left, top, left + (second ? 255 : 15), top + (second ? 0 : 15), bring_page);
    for (int i = 0; i < count; i++) {
        int x = left + i, y = top;
        if (!second) {
            int k = count == 256 ? (i & ~0x18) | (i & 8) << 1 | (i & 16) >> 1 : i;
            x = count == 256 ? k & 15 : k & 7, y = count == 256 ? k >> 4 : k >> 3;
        }
        u32 at = place(l, cbp, bw, x, y);
        if (l->bits == 32) {
            u32 v = ((u32 *)memory)[at & MASK / 4];
            clut[(csa * 16 + i) & 255] = v, clut[((csa * 16 + i) & 255) + 256] = v >> 16;
        } else {
            clut[(csa * 16 + i) & 511] = ((u16 *)memory)[at & MASK / 2];
        }
    }
}

static GsWord palette_sum(int entries, u32 cpsm, u32 csa)
{
    GsWord a[4] = {cpsm, 2, 3, 4}, w[4];
    for (int half = 0; half < (cpsm == CT32 || cpsm == CT24 ? 2 : 1); half++)
        for (int i = 0; i < entries; i += 16) {
            int k = half || cpsm == CT32 || cpsm == CT24 ? ((csa * 16 + i) & 255) + half * 256 : (csa * 16 + i) & 511;
            memcpy(w, clut + k, 32);
            for (int n = 0; n < 4; n++)
                a[n] = (a[n] ^ w[n]) * 0x9E3779B97F4A7C15ull, a[n] ^= a[n] >> 32;
        }
    return (((a[0] * 31 + a[1]) * 31 + a[2]) * 31 + a[3]) * 0x9E3779B97F4A7C15ull;
}

static int palette_entries(u32 psm) { return psm == T8 || psm == T8H ? 256 : psm == T4 || psm == T4HL || psm == T4HH ? 16 : 0; }

static const Texture *texture_find(GsWord tex0, GsWord texa)
{
    u32 psm = bits(tex0, 20, 6), bp = bits(tex0, 0, 14), bw = bits(tex0, 14, 6), cpsm = bits(tex0, 51, 4), csa = bits(tex0, 56, 5);
    int tw = bits(tex0, 26, 4), th = bits(tex0, 30, 4), w = 1 << (tw > 10 ? 10 : tw), h = 1 << (th > 10 ? 10 : th);
    const Layout *l = layout(psm);
    int entries = palette_entries(psm);
    GsWord hash = entries ? palette_sum(entries, cpsm, csa) : 0;

    const GsWord whole = tex0;
    tex0 &= (1ull << 34) - 1;
    newest = 0;
    each_page(l, bp, bw, 0, 0, w - 1, h - 1, newest_page);
    const GsWord page = 0x3FE0, form = tex0 & ~page;   /* the game moves its textures to other pages all the time */
    Texture **slot = &textures[(form ^ form >> 14 ^ hash ^ hash >> 20) & 255];
    for (Texture *t = *slot; t; t = t->next)
        if (t->tex0 == tex0 && t->texa == texa && t->palette == hash && t->stamp >= newest) {
            t->used = clock_now, t->whole = whole;
            return t;
        }
    settle(l, bp, bw, 0, 0, w - 1, h - 1);
    content = 0;
    each_page(l, bp, bw, 0, 0, w - 1, h - 1, sum_page);
    for (Texture *t = *slot; t; t = t->next)
        if ((t->tex0 & ~page) == form && t->texa == texa && t->palette == hash && t->content == content) {
            t->tex0 = tex0, t->stamp = t->used = clock_now, t->whole = whole;
            return t;
        }
    Texture *t = malloc(sizeof(*t));
    *t = (Texture){.next = *slot, .tex0 = tex0, .texa = texa, .palette = hash, .content = content, .stamp = clock_now, .used = clock_now, .whole = whole, .w = w, .h = h};
    *slot = t, texture_count++;
    return t;
}

static size_t texture_size(const Texture *t) { return (size_t)t->w * t->h * 4; }

/* Its decoded pixels. Only for the texture in use, which memory still has. */
static const u32 *texels(const Texture *known)
{
    Texture *t = (Texture *)known;
    if (t->pixels)
        return t->pixels;
    const GsWord tex0 = t->whole, texa = t->texa;
    const u32 psm = bits(tex0, 20, 6), bp = bits(tex0, 0, 14), bw = bits(tex0, 14, 6), cpsm = bits(tex0, 51, 4), csa = bits(tex0, 56, 5);
    const int w = t->w, h = t->h, entries = palette_entries(psm);
    const Layout *l = layout(psm);
    t->pixels = malloc(texture_size(t));
    if (!t->pixels)
        platform_fail(__FILE__, __LINE__, "out of memory");
    texture_bytes += texture_size(t);
    each_page(l, bp, bw, 0, 0, w - 1, h - 1, bring_page);
    u32 palette[256];
    for (int i = 0; i < entries; i++) {
        if (cpsm == CT32 || cpsm == CT24) {
            int k = (csa * 16 + i) & 255;
            palette[i] = clut[k] | (u32)clut[k + 256] << 16;
            if (cpsm == CT24)
                palette[i] = (palette[i] & 0xFFFFFF) | bits(texa, 0, 8) << 24;
        } else {
            palette[i] = from16(clut[(csa * 16 + i) & 511], texa);
        }
    }
    u32 *out = t->pixels, alpha = bits(texa, 0, 8) << 24;
    bool clear = bits(texa, 15, 1);     /* black is transparent */
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w;) {
            Run r = run_at(l, bp, bw, x, y, w - x);
            const u16 *at = r.at + r.from;
            const u32 *m32 = (u32 *)memory;
            if (psm == T8)
                for (int i = 0; i < r.count; i++)
                    out[i] = palette[memory[(r.base + at[i]) & MASK]];
            else if (psm == T4)
                for (int i = 0; i < r.count; i++) {
                    u32 k = r.base + at[i];
                    out[i] = palette[memory[k / 2 & MASK] >> (k & 1) * 4 & 15];
                }
            else if (l->bits == 16)
                for (int i = 0; i < r.count; i++)
                    out[i] = from16(((u16 *)memory)[(r.base + at[i]) & MASK / 2], texa);
            else if (entries)
                for (int i = 0; i < r.count; i++)
                    out[i] = palette[m32[(r.base + at[i]) & MASK / 4] >> l->shift & (entries - 1)];
            else if (psm == CT24 || psm == Z24) {
                int i = 0;              /* pixels next to each other in pairs, as memory has them */
                for (; !(x & 1) && i + 4 <= r.count; i += 4) {
                    __m128i v = _mm_unpacklo_epi64(_mm_loadl_epi64((const __m128i *)(m32 + ((r.base + at[i]) & MASK / 4))),
                                                   _mm_loadl_epi64((const __m128i *)(m32 + ((r.base + at[i + 2]) & MASK / 4))));
                    v = _mm_and_si128(v, _mm_set1_epi32(0xFFFFFF));
                    __m128i none = clear ? _mm_cmpeq_epi32(v, _mm_setzero_si128()) : _mm_setzero_si128();
                    _mm_storeu_si128((__m128i *)(out + i), _mm_or_si128(v, _mm_andnot_si128(none, _mm_set1_epi32(alpha))));
                }
                for (; i < r.count; i++) {
                    u32 v = m32[(r.base + at[i]) & MASK / 4] & 0xFFFFFF;
                    out[i] = v | (v == 0 && clear ? 0 : alpha);
                }
            } else
                for (int i = 0; i < r.count; i++)
                    out[i] = m32[(r.base + at[i]) & MASK / 4];
            out += r.count, x += r.count;
        }
    return t->pixels;
}

static void texels_free(Texture *t)
{
    if (t->pixels)
        free(t->pixels), t->pixels = NULL, texture_bytes -= texture_size(t);
}

/* The queue */

struct State {
    const Layout *frame_at, *z_at;
    u32 frame, z, frame_mask;           /* byte addresses */
    const Texture *texture;
    __m128i fog_color, a_or;
    u8 width64, frame_psm, z_test, alpha_test, alpha_ref, alpha_fail, a, b, c, d, fix, tfx, wrap_u, wrap_v;
    bool z_write, blend, fog, pabe, clamp, flat, uv, linear, date, datm, tcc, simple;
    int min_u, max_u, min_v, max_v;
    int left, top, right, bottom;       /* scissor, inclusive */
};

typedef struct {
    int x, y;                           /* in 1/16 pixels */
    float s, t, q, u, v, f, c[4], n[4];
    u32 z, lamps, source, other;        /* source, other, part: as in GpuVertex */
    float part;
} Vertex;

/* Colors, texture position and depth change evenly over a primitive. */
struct Prim {
    __m128 c0, cx, cy, t0, tx, ty;      /* t: s, t, q, fog */
    double z0, zx, zy;
    const State *state;
    float px, py;
    int kind, x0, y0, x1, y1;           /* pixels, inclusive */
    int vx[3], vy[3];                   /* triangle corners from top to bottom, or line ends */
};
enum { SPRITE, TRIANGLE, LINE };
enum { MAX_PRIMS = 16384, MAX_STATES = 2048 };

static const State *state;               /* the last one of the batch being filled */

static inline int wrap(int at, int mode, int min, int max, int size)
{
    switch (mode) {
    case 0: return at & (size - 1);
    case 1: return at < 0 ? 0 : at >= size ? size - 1 : at;
    case 2: at = at < min ? min : at > max ? max : at; return at & (size - 1);
    default: return ((at & min) | max) & (size - 1);
    }
}

static inline __m128i texel(const State *s, int u, int v)
{
    const Texture *t = s->texture;
    return _mm_unpacklo_epi8(_mm_cvtsi32_si128(t->pixels[wrap(v, s->wrap_v, s->min_v, s->max_v, t->h) * t->w +
                                                         wrap(u, s->wrap_u, s->min_u, s->max_u, t->w)]), _mm_setzero_si128());
}

static void span(const Prim *p, int y, int x0, int x1)
{
    const State *s = p->state;
    const __m128i zero = _mm_setzero_si128(), only_alpha = _mm_setr_epi16(0, 0, 0, -1, 0, 0, 0, 0);
    const Layout *fl = s->frame_at, *zl = s->z_at;
    u32 frow = s->frame + (y >> fl->ys) * s->width64 * 8192, zrow = s->z + (y >> zl->ys) * s->width64 * 8192;
    const u16 *fat = fl->at + ((y & ((1 << fl->ys) - 1)) << 6), *zat = zl->at + ((y & ((1 << zl->ys) - 1)) << 6);
    __m128 dx = _mm_set1_ps(x0 - p->px), dy = _mm_set1_ps(y - p->py);
    __m128 c = _mm_add_ps(p->c0, _mm_add_ps(_mm_mul_ps(p->cx, dx), _mm_mul_ps(p->cy, dy)));
    __m128 t = _mm_add_ps(p->t0, _mm_add_ps(_mm_mul_ps(p->tx, dx), _mm_mul_ps(p->ty, dy)));
    double z = p->z0 + p->zx * (x0 - p->px) + p->zy * (y - p->py);
    bool need_dest = s->blend || s->date || s->frame_mask || s->frame_psm != CT32;

    for (int x = x0; x <= x1; x++, c = _mm_add_ps(c, p->cx), t = _mm_add_ps(t, p->tx), z += p->zx) {
        u32 zv = z <= 0 ? 0 : z >= 4294967295.0 ? 0xFFFFFFFF : (u32)z;
        u32 zi = 0, mask = s->frame_mask, dest = 0;
        bool z_write = s->z_write;
        if (s->z_test != 1 || z_write) {
            zi = (zrow + (x >> 6) * 8192) & MASK;
            u32 old;
            if (zl->bits == 32) {
                zi = (zi / 4 + zat[x & 63]) & MASK / 4;
                old = ((u32 *)memory)[zi];
                if (zl->shift == 0 && s->z_at == &layouts[Z24])
                    old &= 0xFFFFFF;
            } else {
                zi = (zi / 2 + zat[x & 63]) & MASK / 2;
                old = ((u16 *)memory)[zi];
                zv = zv > 0xFFFF ? 0xFFFF : zv;
            }
            if (s->z_test == 0 || (s->z_test == 2 && zv < old) || (s->z_test == 3 && zv <= old))
                continue;
        }
        __m128i color = _mm_cvttps_epi32(c);
        color = _mm_packs_epi32(color, zero);
        if (s->texture) {
            __m128 at = t;
            if (!s->uv)
                at = _mm_div_ps(t, _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2)));
            __m128i where = _mm_cvtps_epi32(_mm_add_ps(at, _mm_set1_ps(0.02f)));    /* rounds down */
            int u = _mm_cvtsi128_si32(where), v = _mm_cvtsi128_si32(_mm_srli_si128(where, 4));
            __m128i tex;
            if (s->linear) {
                u -= 8, v -= 8;
                __m128i fu = _mm_set1_epi16(u & 15), fv = _mm_set1_epi16(v & 15);
                u >>= 4, v >>= 4;
                __m128i a = texel(s, u, v), b = texel(s, u + 1, v), d = texel(s, u, v + 1), e = texel(s, u + 1, v + 1);
                a = _mm_add_epi16(a, _mm_srai_epi16(_mm_mullo_epi16(_mm_sub_epi16(b, a), fu), 4));
                d = _mm_add_epi16(d, _mm_srai_epi16(_mm_mullo_epi16(_mm_sub_epi16(e, d), fu), 4));
                tex = _mm_add_epi16(a, _mm_srai_epi16(_mm_mullo_epi16(_mm_sub_epi16(d, a), fv), 4));
            } else {
                tex = texel(s, u >> 4, v >> 4);
            }
            __m128i alpha = _mm_shufflelo_epi16(color, 0xFF), out = tex, a = tex;
            if (s->tfx != 1)
                out = _mm_mulhi_epi16(_mm_slli_epi16(tex, 4), _mm_slli_epi16(color, 5));
            if (s->tfx == 0)
                a = out;
            else if (s->tfx >= 2) {
                out = _mm_add_epi16(out, alpha);
                if (s->tfx == 2)
                    a = _mm_add_epi16(tex, alpha);
            }
            if (!s->tcc)
                a = color;
            color = _mm_or_si128(_mm_andnot_si128(only_alpha, out), _mm_and_si128(only_alpha, a));
            color = _mm_unpacklo_epi8(_mm_packus_epi16(color, zero), zero);
        }
        int alpha = _mm_extract_epi16(color, 3);
        if (s->alpha_test != 1) {
            bool pass;
            switch (s->alpha_test) {
            case 0: pass = false; break;
            case 2: pass = alpha < s->alpha_ref; break;
            case 3: pass = alpha <= s->alpha_ref; break;
            case 4: pass = alpha == s->alpha_ref; break;
            case 5: pass = alpha >= s->alpha_ref; break;
            case 6: pass = alpha > s->alpha_ref; break;
            default: pass = alpha != s->alpha_ref; break;
            }
            if (!pass) {
                if (s->alpha_fail == 0) continue;
                if (s->alpha_fail == 1) z_write = false;
                if (s->alpha_fail == 2) mask = 0xFFFFFFFF;
                if (s->alpha_fail == 3) z_write = false, mask |= 0xFF000000;
            }
        }
        if (s->fog) {
            int f = _mm_cvttss_si32(_mm_shuffle_ps(t, t, 0xFF));
            f = f < 0 ? 0 : f > 255 ? 255 : f;
            __m128i fogged = _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(color, _mm_set1_epi16(f)),
                                                          _mm_mullo_epi16(s->fog_color, _mm_set1_epi16(256 - f))), 8);
            color = _mm_or_si128(_mm_andnot_si128(only_alpha, fogged), _mm_and_si128(only_alpha, color));
        }
        u32 fi = (frow + (x >> 6) * 8192) & MASK;
        if (fl->bits == 32) {
            fi = (fi / 4 + fat[x & 63]) & MASK / 4;
            if (need_dest || mask)
                dest = ((u32 *)memory)[fi];
        } else {
            fi = (fi / 2 + fat[x & 63]) & MASK / 2;
            u16 d = ((u16 *)memory)[fi];
            dest = (d & 31) << 3 | (d >> 5 & 31) << 11 | (d >> 10 & 31) << 19 | (d >> 15) << 31;
        }
        if (s->date && s->frame_psm != CT24 && (dest >> 31) != s->datm)
            continue;
        if (s->blend && (!s->pabe || alpha & 128)) {
            __m128i from[4] = {color, _mm_unpacklo_epi8(_mm_cvtsi32_si128(dest), zero), zero, zero};
            int k = s->c == 0 ? alpha : s->c == 1 ? (s->frame_psm == CT24 ? 128 : (int)(dest >> 24)) : s->fix;
            __m128i r = _mm_mulhi_epi16(_mm_slli_epi16(_mm_sub_epi16(from[s->a], from[s->b]), 4), _mm_set1_epi16(k << 5));
            r = _mm_add_epi16(r, from[s->d]);
            if (!s->clamp)
                r = _mm_and_si128(r, _mm_set1_epi16(255));
            color = _mm_or_si128(_mm_andnot_si128(only_alpha, r), _mm_and_si128(only_alpha, color));
        }
        u32 out = _mm_cvtsi128_si32(_mm_or_si128(_mm_packus_epi16(color, zero), s->a_or));
        out = (out & ~mask) | (dest & mask);
        if (fl->bits == 32)
            ((u32 *)memory)[fi] = out;
        else if (mask != 0xFFFFFFFF)
            ((u16 *)memory)[fi] = (out >> 3 & 31) | (out >> 11 & 31) << 5 | (out >> 19 & 31) << 10 | (out >> 31) << 15;
        if (z_write) {
            if (zl->bits == 16)
                ((u16 *)memory)[zi] = zv;
            else if (zl == &layouts[Z24])
                ((u32 *)memory)[zi] = (((u32 *)memory)[zi] & 0xFF000000) | (zv & 0xFFFFFF);
            else
                ((u32 *)memory)[zi] = zv;
        }
    }
}

/* 4 pixels at a time, for the states nearly every pixel has: 32-bit color and depth
 * buffers and no fog or destination alpha test. The arithmetic is that of span(). */

static inline __m128i choose(__m128i mask, __m128i yes, __m128i no) { return _mm_or_si128(_mm_and_si128(mask, yes), _mm_andnot_si128(mask, no)); }

static inline __m128i wrap4(__m128i at, int mode, int size)
{
    if (mode == 0)
        return _mm_and_si128(at, _mm_set1_epi32(size - 1));
    __m128i last = _mm_set1_epi32(size - 1);
    at = _mm_andnot_si128(_mm_srai_epi32(at, 31), at);
    return choose(_mm_cmpgt_epi32(at, last), last, at);
}

/* Pixels next to each other in pairs, as memory has them. */
static inline __m128i load4(const u32 *m, const u16 *at)
{
    return _mm_unpacklo_epi64(_mm_loadl_epi64((const __m128i *)(m + at[0])), _mm_loadl_epi64((const __m128i *)(m + at[2])));
}
static inline void store4(u32 *m, const u16 *at, __m128i v)
{
    _mm_storel_epi64((__m128i *)(m + at[0]), v);
    _mm_storel_epi64((__m128i *)(m + at[2]), _mm_unpackhi_epi64(v, v));
}

/* The smoothed texels of 2 pixels, from 4 rows of 2 neighbors */
static inline __m128i smooth(__m128i a0, __m128i a1, __m128i d0, __m128i d1, __m128i fu, __m128i fv)
{
    const __m128i zero = _mm_setzero_si128();
    a0 = _mm_unpacklo_epi8(a0, zero), a1 = _mm_unpacklo_epi8(a1, zero), d0 = _mm_unpacklo_epi8(d0, zero), d1 = _mm_unpacklo_epi8(d1, zero);
    __m128i a = _mm_unpacklo_epi64(a0, a1), b = _mm_unpackhi_epi64(a0, a1), d = _mm_unpacklo_epi64(d0, d1), e = _mm_unpackhi_epi64(d0, d1);
    a = _mm_add_epi16(a, _mm_srai_epi16(_mm_mullo_epi16(_mm_sub_epi16(b, a), fu), 4));
    d = _mm_add_epi16(d, _mm_srai_epi16(_mm_mullo_epi16(_mm_sub_epi16(e, d), fu), 4));
    return _mm_add_epi16(a, _mm_srai_epi16(_mm_mullo_epi16(_mm_sub_epi16(d, a), fv), 4));
}

static inline __m128i two_texels(const u32 *p, int a, int b)
{
    return _mm_unpacklo_epi32(_mm_cvtsi32_si128(p[a]), _mm_cvtsi32_si128(p[b]));
}

static inline __m128i blend2(const State *s, __m128i color, __m128i dest, __m128i alpha)
{
    __m128i from[4] = {color, dest, _mm_setzero_si128(), _mm_setzero_si128()};
    __m128i r = _mm_mulhi_epi16(_mm_slli_epi16(_mm_sub_epi16(from[s->a], from[s->b]), 4), _mm_slli_epi16(alpha, 5));
    return _mm_add_epi16(r, from[s->d]);
}

static bool simple(const State *s)
{
    return s->frame_at->bits == 32 && s->frame_at->shift == 0 && s->z_at->bits == 32 && s->z_at->shift == 0 && !s->fog && !s->date && !s->pabe && s->clamp &&
           (!s->texture || (s->tfx <= 1 && s->wrap_u <= 1 && s->wrap_v <= 1));
}

static void span4(const Prim *p, int y, int x0, int x1)
{
    const State *s = p->state;
    const __m128i zero = _mm_setzero_si128(), ones = _mm_set1_epi32(-1), only_alpha = _mm_setr_epi16(0, 0, 0, -1, 0, 0, 0, -1), full = _mm_set1_epi16(255);
    const __m128i sign = _mm_set1_epi32(0x80000000), z_bits = _mm_set1_epi32(s->z_at == &layouts[Z24] ? 0xFFFFFF : 0xFFFFFFFF);
    const __m128i count = _mm_setr_epi32(0, 1, 2, 3), ref = _mm_set1_epi32(s->alpha_ref);
    const Layout *fl = s->frame_at, *zl = s->z_at;
    u32 frow = s->frame + (y >> fl->ys) * s->width64 * 8192, zrow = s->z + (y >> zl->ys) * s->width64 * 8192;
    const u16 *fat = fl->at + ((y & ((1 << fl->ys) - 1)) << 6), *zat = zl->at + ((y & ((1 << zl->ys) - 1)) << 6);
    __m128 dx = _mm_set1_ps(x0 - p->px), dy = _mm_set1_ps(y - p->py);
    __m128 c = _mm_add_ps(p->c0, _mm_add_ps(_mm_mul_ps(p->cx, dx), _mm_mul_ps(p->cy, dy)));
    __m128 t = _mm_add_ps(p->t0, _mm_add_ps(_mm_mul_ps(p->tx, dx), _mm_mul_ps(p->ty, dy)));
    double z = p->z0 + p->zx * (x0 - p->px) + p->zy * (y - p->py);
    bool uses_z = s->z_test != 1 || s->z_write, even = s->flat || p->kind == SPRITE, level = p->zx == 0;
    const Texture *tex = s->texture;
    __m128i row_shift = _mm_cvtsi32_si128(tex ? __builtin_ctz(tex->w) : 0), color_lo, color_hi, zv = zero;

    color_lo = _mm_packs_epi32(_mm_cvttps_epi32(c), _mm_cvttps_epi32(c)), color_hi = color_lo;
    for (int x = x0 & ~3, first = x0 & 3; x <= x1; x += 4, first = 0) {
        __m128 ts[4] = {t, t, t, t};
        /* the lanes inside the span */
        __m128i cover = _mm_cmpgt_epi32(_mm_set1_epi32(x1 - x + 1), count);
        if (first)
            cover = _mm_andnot_si128(_mm_cmpgt_epi32(_mm_set1_epi32(first), count), cover);
        if (!even) {
            __m128i cs[4] = {zero, zero, zero, zero};
            for (int k = first; k < 4; k++)
                cs[k] = _mm_cvttps_epi32(c), c = _mm_add_ps(c, p->cx);
            color_lo = _mm_packs_epi32(cs[0], cs[1]), color_hi = _mm_packs_epi32(cs[2], cs[3]);
        }
        if (tex)
            for (int k = first; k < 4; k++)
                ts[k] = t, t = _mm_add_ps(t, p->tx);

        __m128i z_mask = cover, z_old = zero, killed;
        u32 *zm = NULL;
        const u16 *za = zat + (x & 63);
        if (uses_z) {
            if (!level || x <= x0) {
                u32 zs[4] = {0};
                for (int k = first; k < 4; k++) {
                    zs[k] = (u32)(long long)(z <= 0 ? 0 : z >= 4294967295.0 ? 4294967295.0 : z);
                    if (!level)
                        z += p->zx;
                }
                zv = level ? _mm_set1_epi32(zs[3]) : _mm_loadu_si128((const __m128i *)zs);
            }
            zm = (u32 *)memory + ((zrow + (x >> 6) * 8192) & MASK) / 4;
            z_old = load4(zm, za);
            if (s->z_test != 1) {
                __m128i old = _mm_xor_si128(_mm_and_si128(z_old, z_bits), sign), v = _mm_xor_si128(zv, sign);
                __m128i pass = s->z_test == 0 ? zero : s->z_test == 2 ? _mm_andnot_si128(_mm_cmpgt_epi32(old, v), ones) : _mm_cmpgt_epi32(v, old);
                cover = _mm_and_si128(cover, pass);
                if (!_mm_movemask_epi8(cover))
                    continue;
                z_mask = cover;
            }
        }
        __m128i lo = color_lo, hi = color_hi;
        if (tex) {
            _MM_TRANSPOSE4_PS(ts[0], ts[1], ts[2], ts[3]);
            if (!s->uv)
                ts[0] = _mm_div_ps(ts[0], ts[2]), ts[1] = _mm_div_ps(ts[1], ts[2]);
            const __m128 nudge = _mm_set1_ps(0.02f);
            __m128i u = _mm_cvtps_epi32(_mm_add_ps(ts[0], nudge)), v = _mm_cvtps_epi32(_mm_add_ps(ts[1], nudge));    /* rounds down */
            const u32 *texels = tex->pixels;
            __m128i tlo, thi;
            _Alignas(16) int at[4], below[4], right[4];
            if (s->linear) {
                const __m128i eight = _mm_set1_epi32(8), fifteen = _mm_set1_epi32(15), one = _mm_set1_epi32(1);
                u = _mm_sub_epi32(u, eight), v = _mm_sub_epi32(v, eight);
                __m128i fu = _mm_and_si128(u, fifteen), fv = _mm_and_si128(v, fifteen);
                fu = _mm_or_si128(fu, _mm_slli_epi32(fu, 16)), fv = _mm_or_si128(fv, _mm_slli_epi32(fv, 16));
                u = _mm_srai_epi32(u, 4), v = _mm_srai_epi32(v, 4);
                __m128i u0 = wrap4(u, s->wrap_u, tex->w), u1 = wrap4(_mm_add_epi32(u, one), s->wrap_u, tex->w);
                __m128i v0 = _mm_sll_epi32(wrap4(v, s->wrap_v, tex->h), row_shift), v1 = _mm_sll_epi32(wrap4(_mm_add_epi32(v, one), s->wrap_v, tex->h), row_shift);
                __m128i a0, a1, a2, a3, d0, d1, d2, d3;
                _mm_store_si128((__m128i *)at, _mm_add_epi32(u0, v0)), _mm_store_si128((__m128i *)below, _mm_add_epi32(u0, v1));
                __m128i step = _mm_sub_epi32(u1, u0);
                if (_mm_movemask_epi8(_mm_cmpeq_epi32(step, one)) == 0xFFFF) {
#define PAIR(i) _mm_loadl_epi64((const __m128i *)(texels + (i)))
                    a0 = PAIR(at[0]), a1 = PAIR(at[1]), a2 = PAIR(at[2]), a3 = PAIR(at[3]);
                    d0 = PAIR(below[0]), d1 = PAIR(below[1]), d2 = PAIR(below[2]), d3 = PAIR(below[3]);
#undef PAIR
                } else {
                    _mm_store_si128((__m128i *)right, step);
#define PAIR(i, k) two_texels(texels, (i)[k], (i)[k] + right[k])
                    a0 = PAIR(at, 0), a1 = PAIR(at, 1), a2 = PAIR(at, 2), a3 = PAIR(at, 3);
                    d0 = PAIR(below, 0), d1 = PAIR(below, 1), d2 = PAIR(below, 2), d3 = PAIR(below, 3);
#undef PAIR
                }
                tlo = smooth(a0, a1, d0, d1, _mm_unpacklo_epi32(fu, fu), _mm_unpacklo_epi32(fv, fv));
                thi = smooth(a2, a3, d2, d3, _mm_unpackhi_epi32(fu, fu), _mm_unpackhi_epi32(fv, fv));
            } else {
                u = wrap4(_mm_srai_epi32(u, 4), s->wrap_u, tex->w), v = _mm_sll_epi32(wrap4(_mm_srai_epi32(v, 4), s->wrap_v, tex->h), row_shift);
                _mm_store_si128((__m128i *)at, _mm_add_epi32(u, v));
                tlo = _mm_unpacklo_epi8(two_texels(texels, at[0], at[1]), zero), thi = _mm_unpacklo_epi8(two_texels(texels, at[2], at[3]), zero);
            }
            if (s->tfx == 0) {
                tlo = _mm_mulhi_epi16(_mm_slli_epi16(tlo, 4), _mm_slli_epi16(lo, 5));
                thi = _mm_mulhi_epi16(_mm_slli_epi16(thi, 4), _mm_slli_epi16(hi, 5));
            }
            if (!s->tcc)
                tlo = choose(only_alpha, lo, tlo), thi = choose(only_alpha, hi, thi);
            /* into 0 to 255 */
            lo = _mm_max_epi16(_mm_min_epi16(tlo, full), zero), hi = _mm_max_epi16(_mm_min_epi16(thi, full), zero);
        }
        __m128i mask = _mm_set1_epi32(s->frame_mask);
        killed = _mm_xor_si128(cover, ones);
        if (s->alpha_test != 1) {
            __m128i alpha = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(_mm_srai_epi32(lo, 16)), _mm_castsi128_ps(_mm_srai_epi32(hi, 16)), _MM_SHUFFLE(3, 1, 3, 1)));
            __m128i fail;
            switch (s->alpha_test) {
            case 0: fail = ones; break;
            case 2: fail = _mm_xor_si128(_mm_cmplt_epi32(alpha, ref), ones); break;
            case 3: fail = _mm_cmpgt_epi32(alpha, ref); break;
            case 4: fail = _mm_xor_si128(_mm_cmpeq_epi32(alpha, ref), ones); break;
            case 5: fail = _mm_cmplt_epi32(alpha, ref); break;
            case 6: fail = _mm_xor_si128(_mm_cmpgt_epi32(alpha, ref), ones); break;
            default: fail = _mm_cmpeq_epi32(alpha, ref); break;
            }
            if (s->alpha_fail != 2)
                z_mask = _mm_andnot_si128(fail, z_mask);
            if (s->alpha_fail == 0 || s->alpha_fail == 2)
                killed = _mm_or_si128(killed, fail);
            else if (s->alpha_fail == 3)
                mask = _mm_or_si128(mask, _mm_slli_epi32(fail, 24));
        }
        if (s->z_write)
            store4(zm, za, choose(_mm_and_si128(z_mask, z_bits), zv, z_old));
        mask = _mm_or_si128(mask, killed);
        if (_mm_movemask_epi8(_mm_cmpeq_epi32(mask, ones)) == 0xFFFF)
            continue;
        u32 *fm = (u32 *)memory + ((frow + (x >> 6) * 8192) & MASK) / 4;
        const u16 *fa = fat + (x & 63);
        __m128i dest = load4(fm, fa);
        if (s->blend) {
            __m128i dlo = _mm_unpacklo_epi8(dest, zero), dhi = _mm_unpackhi_epi8(dest, zero), klo, khi;
            if (s->c == 0 || (s->c == 1 && s->frame_psm != CT24)) {
                klo = s->c ? dlo : lo, khi = s->c ? dhi : hi;
                klo = _mm_shufflehi_epi16(_mm_shufflelo_epi16(klo, 0xFF), 0xFF), khi = _mm_shufflehi_epi16(_mm_shufflelo_epi16(khi, 0xFF), 0xFF);
            } else {
                klo = khi = _mm_set1_epi16(s->c == 1 ? 128 : s->fix);
            }
            lo = choose(only_alpha, lo, blend2(s, lo, dlo, klo)), hi = choose(only_alpha, hi, blend2(s, hi, dhi, khi));
        }
        __m128i out = _mm_or_si128(_mm_packus_epi16(lo, hi), _mm_shuffle_epi32(s->a_or, 0));
        store4(fm, fa, choose(mask, dest, out));
    }
}

static double edge(const Prim *p, int a, int b, int y)
{
    return p->vx[a] + (double)(y * 16 - p->vy[a]) * (p->vx[b] - p->vx[a]) / (p->vy[b] - p->vy[a]);
}

static void draw(const Prim *p, int top, int bottom)
{
    top = top < p->y0 ? p->y0 : top;
    bottom = bottom > p->y1 ? p->y1 : bottom;
    if (p->kind == LINE) {
        int dx = p->vx[1] - p->vx[0], dy = p->vy[1] - p->vy[0];
        if (abs(dx) >= abs(dy)) {
            for (int x = p->x0; x <= p->x1; x++) {
                int y = (int)floor((p->vy[0] + (dx ? (double)(x * 16 - p->vx[0]) * dy / dx : 0)) / 16 + 0.5);
                if (y >= top && y <= bottom)
                    span(p, y, x, x);
            }
        } else {
            for (int y = top; y <= bottom; y++) {
                int x = (int)floor((p->vx[0] + (double)(y * 16 - p->vy[0]) * dx / dy) / 16 + 0.5);
                if (x >= p->x0 && x <= p->x1)
                    span(p, y, x, x);
            }
        }
        return;
    }
    for (int y = top; y <= bottom; y++) {
        int x0 = p->x0, x1 = p->x1;
        if (p->kind == TRIANGLE) {
            double a = edge(p, 0, 2, y), b = y * 16 < p->vy[1] ? edge(p, 0, 1, y) : edge(p, 1, 2, y);
            int l = (int)ceil((a < b ? a : b) / 16), r = (int)ceil((a < b ? b : a) / 16) - 1;
            x0 = l > x0 ? l : x0, x1 = r < x1 ? r : x1;
        }
        if (x0 <= x1)
            (p->state->simple ? span4 : span)(p, y, x0, x1);
    }
}

/* Threads */

static SDL_Semaphore *work, *finished;
static SDL_AtomicInt next_band;
static int workers, helping;            /* helping: those not yet known to have finished */

static void draw_bands(void)
{
    unsigned old = _mm_getcsr();
    _mm_setcsr(0x1F80 | 0x2000 | 0x8040);       /* round down, no denormals */
    for (int band; (band = SDL_AddAtomicInt(&next_band, 1)) < 2048 / BAND;)
        for (const Prim *p = drawing->prims, *end = p + drawing->prim_count; p < end; p++)
            if (p->y1 >= band * BAND && p->y0 < (band + 1) * BAND)
                draw(p, band * BAND, (band + 1) * BAND - 1);
    _mm_setcsr(old);
}

static _Noreturn int SDLCALL worker(void *arg)
{
    (void)arg;
    for (;;) {
        SDL_WaitSemaphore(work);
        draw_bands();
        SDL_SignalSemaphore(finished);
    }
}

static Batch *spare_batches;
static Batch *batch_take(void)
{
    Batch *b = spare_batches;
    if (b) {
        spare_batches = b->next;
        return b;
    }
    b = SDL_calloc(1, sizeof(*b));
    if (!b || !(b->prims = SDL_aligned_alloc(16, MAX_PRIMS * sizeof(Prim))) || !(b->states = SDL_aligned_alloc(16, MAX_STATES * sizeof(State))))
        platform_fail(__FILE__, __LINE__, "out of memory");
    return b;
}

static void batch_give(Batch *b)
{
    memset(b->pending, 0, sizeof(b->pending));
    b->prim_count = b->state_count = 0, b->area = 0;
    b->next = spare_batches, spare_batches = b;
}

static bool drawing_done(void)
{
    while (helping && SDL_TryWaitSemaphore(finished))
        helping--;
    return !drawing || (!helping && SDL_GetAtomicInt(&next_band) >= 2048 / BAND);
}

static void drawing_wait(void)
{
    if (!drawing)
        return;
    draw_bands();
    for (; helping; helping--)
        SDL_WaitSemaphore(finished);
    batch_give(drawing);
    drawing = NULL;
}

/* Hands it to the workers. */
static void batch_start(Batch *b)
{
    drawing_wait();
    drawing = b;
    SDL_SetAtomicInt(&next_band, 0);
    helping = drawing->area > 20000 ? workers : workers > 0;
    for (int i = 0; i < helping; i++)
        SDL_SignalSemaphore(work);
}

static void held_draw(void)
{
    if (!held_count)
        return;
    for (int i = 0; i < held_count; i++)
        batch_start(held[i]);
    held_count = 0;
    memset(held_in, 0, sizeof(held_in));
}

static void hold(Batch *b)
{
    b->picture = picture_now, b->live = 0;
    for (int p = 0; p < PAGES; p++)
        if (b->pending[p])
            b->live++, held_in[p]++;
    held[held_count++] = b;
}

/* The end of the queue: to the workers, or aside */
static void queue_send(void)
{
    if (filling->prim_count) {
        if (held_count == HELD)
            held_draw();
        gs_late || held_count ? hold(filling) : batch_start(filling);
        filling = batch_take();
    }
    filling->state_count = 0, state = NULL;
    changed = true;
}

/* This picture has painted over a page, so what earlier ones have put aside for it is not needed. */
static void held_drop(u32 page, u32 painted)
{
    int kept = 0;
    bool earlier = false;
    for (int i = 0; i < held_count; i++) {
        Batch *b = held[i];
        if (b->picture != picture_now && b->pending[page] && !(b->pending[page] & ~painted))
            b->pending[page] = 0, b->live--, held_in[page]--;
        if (!b->live) {
            batch_give(b);
            continue;
        }
        earlier |= b->picture != picture_now;
        held[kept++] = b;
    }
    held_count = kept;
    if (!earlier && !gs_late)
        held_draw();                    /* this picture's own beginning */
}

/* A rectangle that hides all there was. Counted in blocks, 32 to a page, as the game clears the screen in strips. */
static void paint_over(const Layout *l, u32 page, u32 width64, u32 painted, const Prim *p)
{
    const int wide = l->bits == 32 ? 8 : 16, high = 8, columns = 64 / wide, rows = 32 / columns;
    for (int y = p->y0 >> l->ys; y <= p->y1 >> l->ys; y++)
        for (int x = p->x0 >> l->xs; x <= p->x1 >> l->xs; x++) {
            const u32 at = (page + y * width64 + x) % PAGES;
            u32 blocks = 0;
            for (int i = 0; i < 32; i++) {
                const int left = x * 64 + i % columns * wide, top = y * rows * high + i / columns * high;
                if (left >= p->x0 && left + wide - 1 <= p->x1 && top >= p->y0 && top + high - 1 <= p->y1)
                    blocks |= 1u << i;
            }
            if (cover_bits[at] != painted)
                cover_bits[at] = painted, cover_blocks[at] = 0;
            cover_blocks[at] |= blocks;
            if (cover_blocks[at] == ~0u && held_in[at])
                held_drop(at, painted);
        }
}

void gs_next_picture(void)
{
    if (gs_late)
        queue_send();
    picture_now++;
    memset(cover_blocks, 0, sizeof(cover_blocks));
    if (!gone)
        last_one = this_one;
    memset(&this_one, 0, sizeof(this_one)), gone = false;
}

/* Whether this picture is to be left out and only does what the last one did. If so, it is gone. */
static bool goes(GsWord pass)
{
    bool known = false;
    for (int i = 0; i < last_one.passes; i++)
        known |= last_one.pass[i] == pass;
    if (!gs_late || !known || gone)
        return gone && known;
    queue_send();
    for (int i = 0; i < held_count; i++)
        for (int p = 0; p < PAGES; p++)
            if (held[i]->picture == picture_now && held[i]->pending[p] && !last_one.drew[p])
                return false;
    for (int i = 0; i < held_count; i++)
        held[i]->picture == picture_now ? batch_give(held[i]) : batch_start(held[i]);
    held_count = 0;
    memset(held_in, 0, sizeof(held_in));
    return gone = true;
}

/* For a texture that this picture may have drawn itself */
static bool own_pass(GsWord tex0, GsWord frame, bool blend)
{
    const Layout *l = layout(bits(tex0, 20, 6));
    own = false;
    each_page(l, bits(tex0, 0, 14), bits(tex0, 14, 6), 0, 0, (1 << SDL_min(bits(tex0, 26, 4), 10)) - 1, (1 << SDL_min(bits(tex0, 30, 4), 10)) - 1, own_page);
    if (!own)
        return false;
    const GsWord pass = (tex0 & ((1ull << 34) - 1)) | (GsWord)bits(frame, 0, 9) << 34 | (GsWord)blend << 63;
    for (int i = 0; i < this_one.passes; i++)
        if (this_one.pass[i] == pass)
            return goes(pass);
    if (this_one.passes < PASSES)
        this_one.pass[this_one.passes++] = pass;
    return goes(pass);
}

static void textures_trim(void)
{
    for (u32 age = 100000; texture_bytes > 256 << 20 || texture_count > 8192; age = age > 1 ? age / 4 : 0)
        for (int i = 0; i < 256; i++)
            for (Texture **slot = &textures[i], *t; (t = *slot);)
                if (clock_now - t->used >= age) {
                    *slot = t->next, texture_count--;
                    texels_free(t);
                    if (t->on_card)
                        gpu_texture_free(t->on_card), texture_bytes -= texture_size(t);
                    free(t);
                } else {
                    slot = &t->next;
                }
}

void gs_finish(void)
{
    held_draw();
    if (filling->prim_count)
        batch_start(filling), filling = batch_take();
    queue_send();
    drawing_wait();
    if (!card)
        textures_trim();
}

/* Primitives */

static Vertex now, corner[3];           /* the vertex being set, and the last ones */
static int corners;

/* The game does not do this in any scene seen so far. */
static void unusual(const char *what)
{
    static const char *said[16];
    for (int i = 0; i < 16; i++) {
        if (said[i] == what)
            return;
        if (!said[i]) {
            said[i] = what;
            fprintf(stderr, "Graphics card: %s is not drawn exactly\n", what);
            return;
        }
    }
}

static GpuState font_state;
static bool font_sheet;
static GpuState art_state;              /* with artwork that ends before the texture does */
static const HdPicture *art_part;

static void original(const Texture *known, GpuState *g)
{
    Texture *t = (Texture *)known;
    if (!t->on_card) {
        const u32 *pixels = texels(t);
        t->on_card = gpu_texture(t->w, t->h, pixels), texture_bytes += texture_size(t);
        t->low = 255, t->high = 0;
        for (int i = 0; i < t->w * t->h; i++)
            t->low = SDL_min(t->low, pixels[i] >> 24), t->high = SDL_max(t->high, pixels[i] >> 24);
    }
    g->texture = t->on_card, g->low = t->low, g->high = t->high;
}

static void card_state(const State *s, int from, GsWord texa, GsWord frame, GsWord z)
{
    const Texture *t = s->texture;
    int blend = !s->blend ? BLEND_NONE : s->a == 0 && s->b == 1 ? BLEND_MIX : s->a == 0 ? BLEND_ADD : BLEND_SUBTRACT;
    GpuState g = {
        .target = bits(frame, 0, 9), .depth = bits(z, 0, 9), .z_test = s->z_test, .z_write = s->z_write,
        .color_write = (s->frame_mask & 0xFFFFFF) == 0, .left = s->left, .top = s->top, .right = s->right, .bottom = s->bottom,
        .texture_target = from, .alpha_fail = s->alpha_fail,
        .shader = {.width = t ? t->w : 1, .height = t ? t->h : 1, .wrap_u = s->wrap_u, .wrap_v = s->wrap_v,
                   .min_u = s->min_u, .max_u = s->max_u, .min_v = s->min_v, .max_v = s->max_v,
                   .alpha_test = s->alpha_test, .alpha_ref = s->alpha_ref, .blend = blend,
                   .textured = t != NULL, .function = s->tfx, .has_alpha = s->tcc, .linear = s->linear,
                   .fog = {_mm_extract_epi16(s->fog_color, 0), _mm_extract_epi16(s->fog_color, 1), _mm_extract_epi16(s->fog_color, 2), s->fog},
                   .fixed_alpha = s->c == 2 ? s->fix : -1, .picture_alpha = -1}};
    art_part = NULL;
    if (from >= 0)
        g.shader.picture_alpha = g.high = bits(texa, 0, 8), g.shader.black_clear = bits(texa, 15, 1), g.low = g.shader.black_clear ? 0 : g.high;
    else if (t) {
        if (t->hd_known != hd_choice)
            ((Texture *)t)->hd = hd_find(t->w, t->h, texels(t)), ((Texture *)t)->hd_known = hd_choice;
        g.texture = t->hd ? hd_artwork(t->hd) : NULL;
        if (g.texture) {
            g.shader.artwork = t->hd->scale, g.low = t->hd->low, g.high = t->hd->high;
            if ((int)t->hd->w < t->w || (int)t->hd->h < t->h)
                art_part = t->hd, art_state = g;
        } else {
            original(t, &g);
        }
    }
    if (s->blend && !(s->d == 1 && ((s->a == 0 && s->b >= 1) || (s->a >= 2 && s->b == 0)) && s->c != 1 && s->clamp && !s->pabe))
        unusual("a blend mode");
    if (s->date)
        unusual("a test of the picture's alpha");
    if (s->alpha_test != 1 && s->alpha_fail == 2)
        unusual("an alpha test");
    if (s->frame_psm > CT24 || s->width64 != 8)
        unusual("a picture format");
    if ((s->frame_mask & 0xFFFFFF) != 0 && (s->frame_mask & 0xFFFFFF) != 0xFFFFFF)
        unusual("a partly masked picture");
    if (from == g.target)
        unusual("a picture onto itself");
    font_sheet = t && from < 0 && !t->hd && t->w == 256 && t->h == 512 &&
                 bits(t->tex0, 20, 6) == T4 && hd_fonts_enabled();
    if (font_sheet)
        font_state = g;
    else if (t && from < 0)
        texels_free((Texture *)t);
    gpu_state(&g);
}

static void make_state(void)
{
    GsWord prim = bits(reg[0x1A], 0, 1) ? reg[0] : (reg[0x1B] & ~7ull) | (reg[0] & 7);
    int c = prim >> 9 & 1;
    GsWord frame = reg[0x4C + c], z = reg[0x4E + c], test = reg[0x47 + c], alpha = reg[0x42 + c], tex0 = reg[6 + c], tex1 = reg[0x14 + c];
    GsWord clamp = reg[8 + c], scissor = reg[0x40 + c];
    static GsWord last_frame, last_z;
    const Texture *texture = NULL;

    static Texture drawn;               /* only the size, for a texture the card has drawn itself */
    int from = -1;

    if (card)
        filling->state_count = 0;
    else if (frame != last_frame || (z ^ last_z) & 0xFFFFFFFF || filling->state_count == MAX_STATES)
        queue_send();
    last_frame = frame, last_z = z;
    if (bits(prim, 4, 1) && card && bits(tex0, 20, 6) <= CT24 && !bits(tex0, 0, 5) && gpu_is_target(bits(tex0, 5, 9))) {
        from = bits(tex0, 5, 9);
        drawn.w = 1 << bits(tex0, 26, 4), drawn.h = 1 << bits(tex0, 30, 4);
        texture = &drawn;
    } else if (bits(prim, 4, 1) && !card && own_pass(tex0, frame, bits(prim, 6, 1))) {
        drawn.w = drawn.h = 1;
        texture = &drawn;
    } else if (bits(prim, 4, 1)) {
        texture = texture_find(tex0, reg[0x3B]);
        if (!card)
            texels(texture);
    }
    State *s = &filling->states[filling->state_count++];
    memset(s, 0, sizeof(*s));
    s->texture = texture;
    s->frame_psm = bits(frame, 24, 6);
    s->frame_at = layout(s->frame_psm), s->z_at = layout(bits(z, 24, 4) | 0x30);
    s->frame = bits(frame, 0, 9) * 8192, s->z = bits(z, 0, 9) * 8192, s->width64 = bits(frame, 16, 6);
    s->frame_mask = frame >> 32;
    if (s->frame_psm == CT24)
        s->frame_mask |= 0xFF000000;
    s->z_test = bits(test, 16, 1) ? bits(test, 17, 2) : 1;
    s->z_write = !bits(z, 32, 1) && bits(test, 16, 1);
    s->alpha_test = bits(test, 0, 1) ? bits(test, 1, 3) : 1;
    s->alpha_ref = bits(test, 4, 8), s->alpha_fail = bits(test, 12, 2);
    s->date = bits(test, 14, 1), s->datm = bits(test, 15, 1);
    s->a = bits(alpha, 0, 2), s->b = bits(alpha, 2, 2), s->c = bits(alpha, 4, 2), s->d = bits(alpha, 6, 2), s->fix = bits(alpha, 32, 8);
    s->a_or = _mm_cvtsi32_si128((u32)bits(reg[0x4A + c], 0, 1) << 31);
    s->blend = bits(prim, 6, 1), s->fog = bits(prim, 5, 1), s->flat = !bits(prim, 3, 1), s->uv = bits(prim, 8, 1);
    s->pabe = bits(reg[0x49], 0, 1), s->clamp = bits(reg[0x46], 0, 1);
    s->tfx = bits(tex0, 35, 2), s->tcc = bits(tex0, 34, 1);
    s->linear = bits(tex1, 5, 1);
    s->wrap_u = bits(clamp, 0, 2), s->wrap_v = bits(clamp, 2, 2);
    s->min_u = bits(clamp, 4, 10), s->max_u = bits(clamp, 14, 10), s->min_v = bits(clamp, 24, 10), s->max_v = bits(clamp, 34, 10);
    u32 fog = reg[0x3D];
    s->fog_color = _mm_setr_epi16(fog & 255, fog >> 8 & 255, fog >> 16 & 255, 0, 0, 0, 0, 0);
    s->left = bits(scissor, 0, 11), s->right = bits(scissor, 16, 11), s->top = bits(scissor, 32, 11), s->bottom = bits(scissor, 48, 11);
    if (s->right >= s->width64 * 64)
        s->right = s->width64 * 64 - 1;
    if (card && s->left == 0 && s->right == 511)
        s->left -= margin, s->right += margin;
    else if (card && gs_place) {
        int by = placed() == PLACE_LEFT ? -margin : placed() == PLACE_RIGHT ? margin : 0;
        s->left += by, s->right += by;
    }
    s->simple = simple(s);
    state = s;
    changed = false;
    from_drawn = from >= 0;
    if (card)
        card_state(s, from, reg[0x3B], frame, z);
}

static __m128 place_of(const State *s, const Vertex *v)     /* texture position in 1/16 texels */
{
    if (!s->texture)
        return _mm_setr_ps(0, 0, 1, v->f);
    if (s->uv)
        return _mm_setr_ps(v->u, v->v, 1, v->f);
    return _mm_setr_ps(v->s * s->texture->w * 16, v->t * s->texture->h * 16, v->q, v->f);
}

static int up16(int v) { return (v + 15) >> 4; }            /* first pixel at or after */

static GpuVertex card_vertex(const Vertex *v, const Vertex *color, float x16, float y16)
{
    GpuVertex g = {.x = x16 / 16, .y = y16 / 16, .z = v->z, .color = {color->c[0], color->c[1], color->c[2], color->c[3]}, .lamps = v->lamps, .source = v->source, .other = v->other, .part = v->part,
                   .within = {-1e9f, -1e9f, 1e9f, 1e9f}};
    _mm_storeu_ps(g.at, place_of(state, v));
    if (v->lamps) {                     /* times q, it changes evenly across the picture */
        for (int i = 0; i < 3; i++)
            g.facing[i] = v->n[i] * v->q;
        g.facing[3] = v->n[3];
    }
    return g;
}

/* A line covers the pixels nearest to it: one in every column, or in every row if it is steep. */
static void card_line(const Vertex *a, const Vertex *b)
{
    bool wide = abs(b->x - a->x) >= abs(b->y - a->y);
    const Vertex *from = (wide ? a->x > b->x : a->y > b->y) ? b : a, *to = from == a ? b : a;
    double low = wide ? from->x : from->y, high = wide ? to->x : to->y, length = high - low;
    double side0 = wide ? from->y : from->x, side1 = wide ? to->y : to->x;
    GpuVertex ends[2] = {card_vertex(from, state->flat ? b : from, 0, 0), card_vertex(to, state->flat ? b : to, 0, 0)}, corners4[4];
    for (int i = 0; i < 4; i++) {
        double along = i < 2 ? low - 8 : high + 16, k = length ? (along - low) / length : 0;
        double side = side0 + (side1 - side0) * k + (i & 1 ? 8 : -8) + 0.1;   /* a half goes up */
        double z = from->z + ((double)to->z - from->z) * k;
        GpuVertex g = {.x = (wide ? along : side) / 16, .y = (wide ? side : along) / 16, .z = z < 0 ? 0 : z > 4294967295.0 ? 0xFFFFFFFF : (u32)z};
        for (int n = 0; n < 4; n++) {
            double c = ends[0].color[n] + (ends[1].color[n] - ends[0].color[n]) * k;
            g.color[n] = c < 0 ? 0 : c > 255 ? 255 : c;
            g.at[n] = ends[0].at[n] + (ends[1].at[n] - ends[0].at[n]) * k;
        }
        g.source = ends[i > 1].source;
        corners4[i] = g;
    }
    gpu_triangle(&corners4[0], &corners4[1], &corners4[2]);
    gpu_triangle(&corners4[2], &corners4[1], &corners4[3]);
}

/* Where the first and the last PS2 pixel of a rectangle read its texture. The pixels between and
 * around them at a higher resolution must not reach further, or they show what is next to it. */
static void read_within(int from, int to, float at0, float at1, float *low, float *high)
{
    float step = (at1 - at0) / (to - from);
    int left = from < to ? from : to, right = from < to ? to : from;
    *low = -1e9f, *high = 1e9f;
    if (up16(left) >= up16(right))
        return;
    float first = at0 + (up16(left) * 16 - from) * step, last = at0 + (up16(right) * 16 - 16 - from) * step;
    *low = first < last ? first : last, *high = first < last ? last : first;
}

/* Half of an upright rectangle, as in the menus */
static void half_within(const Vertex *const v[3], GpuVertex g[3])
{
    const int at[2][3] = {{v[0]->x, v[1]->x, v[2]->x}, {v[0]->y, v[1]->y, v[2]->y}};
    float low[2] = {-1e9f, -1e9f}, high[2] = {1e9f, 1e9f};
    if (g[0].at[2] != g[1].at[2] || g[0].at[2] != g[2].at[2])
        return;
    for (int i = 0; i < 2; i++) {
        /* Two corners share a side and with it their texture position, the third is across. */
        int one = at[i][0] == at[i][1] ? 0 : at[i][1] == at[i][2] ? 1 : at[i][2] == at[i][0] ? 2 : -1;
        if (one < 0)
            return;
        int other = (one + 1) % 3, across = (one + 2) % 3;
        if (at[i][one] == at[i][across] || g[one].at[i] != g[other].at[i])
            return;
        read_within(at[i][one], at[i][across], g[one].at[i] / g[one].at[2], g[across].at[i] / g[one].at[2], &low[i], &high[i]);
    }
    for (int i = 0; i < 3; i++)
        g[i].within[0] = low[0], g[i].within[1] = low[1], g[i].within[2] = high[0], g[i].within[3] = high[1];
}

/* PLACE_PIECE: up to its corners, or its edge would not go on in the picture under it. */
static void piece_within(GpuVertex *g, int corners)
{
    float limits[4];
    memcpy(limits, g[0].within, sizeof(limits));
    for (int i = 0; i < corners * 2; i++) {
        float at = g[i / 2].at[i & 1] / g[i / 2].at[2], *low = &limits[i & 1], *high = low + 2;
        *low = SDL_min(*low, at), *high = SDL_max(*high, at);
    }
    for (int i = 0; i < corners; i++)
        memcpy(g[i].within, limits, sizeof(limits));
}

static int placed(void)
{
    int place = gs_place & 15;
    if (place == PLACE_HUD_LEFT || place == PLACE_HUD_RIGHT)
        return gs_hud_middle ? PLACE_MIDDLE : place - PLACE_HUD_LEFT + PLACE_LEFT;
    return place;
}

/* The wider picture. What fills the PS2's whole width fills the new one: fades, covers and copies
 * of the scene. PLACE_BAR's ends are continued with the color they have there. */
enum { KEEP, FILL, CONTINUE };
static int widen(int kind, int place, const Vertex *const v[3], Vertex to[3])
{
    int count = kind == TRIANGLE ? 3 : 2, all = (1 << count) - 1, left = 0, right = 0, by = margin * 16;
    int low = v[0]->x, high = v[0]->x;
    for (int i = 0; i < count; i++) {
        to[i] = *v[i];
        left |= (v[i]->x <= 0) << i, right |= (v[i]->x >= 511 * 16) << i;
        low = SDL_min(low, v[i]->x), high = SDL_max(high, v[i]->x);
    }
    bool fill = left && right && (left | right) == all && (!state->texture || from_drawn);
    if (!margin || low == high || (!fill && (place < PLACE_BAR || place > PLACE_BAR_RIGHT)))
        return KEEP;
    if (!fill) {                        /* 64 more: the battle's bars slide in from that far */
        left = right = 0, by += 64 * 16;
        for (int i = 0; i < count; i++)
            left |= (v[i]->x == low && (place != PLACE_BAR_RIGHT || low <= 0)) << i,
            right |= (v[i]->x == high && (place != PLACE_BAR_LEFT || high >= 511 * 16)) << i;
    }
    for (int i = 0; i < count; i++) {
        if (!((left | right) >> i & 1))
            continue;
        int x = left >> i & 1 ? (fill ? SDL_min(low, -by) : low - by) : fill ? SDL_max(high, 512 * 16 + by) : high + by;
        int other = left >> i & 1 ? high : low;
        const Vertex *across = v[0];
        for (int k = 0; k < count; k++)
            across = v[k]->x == other ? v[k] : across;
        float k = (float)(x - v[i]->x) / (other - v[i]->x);
        to[i].x = x;
        if (state->texture)
            to[i].u += (across->u - v[i]->u) * k, to[i].s += (across->s - v[i]->s) * k;
    }
    return fill || !state->texture ? FILL : CONTINUE;
}

static void card_piece(const GpuVertex *a, const GpuVertex *b, const GpuVertex *c);
static void corners3(GpuVertex g[3], const Vertex *a, const Vertex *b, const Vertex *c)
{
    bool flat = state->flat;
    g[0] = card_vertex(a, flat ? c : a, a->x, a->y), g[1] = card_vertex(b, flat ? c : b, b->x, b->y), g[2] = card_vertex(c, c, c->x, c->y);
}

static void corners2(GpuVertex g[4], const Vertex *a, const Vertex *b)
{
    GpuVertex first = card_vertex(a, b, a->x, a->y);
    for (int i = 0; i < 4; i++) {       /* fog, Q, color and depth come from the second corner */
        g[i] = card_vertex(b, b, i & 1 ? b->x : a->x, i & 2 ? b->y : a->y);
        if (!(i & 1)) g[i].at[0] = first.at[0];
        if (!(i & 2)) g[i].at[1] = first.at[1];
    }
}

/* Whether a piece reads its texture beyond the artwork, which can be smaller. A moving picture may
 * reach less than a pixel further. The shader repeats the edge there. */
static bool beyond(const HdPicture *art, const GpuVertex *g, int corners)
{
    for (int axis = 0; axis < 2; axis++) {
        float low = g[0].within[axis], high = g[0].within[axis + 2];
        if (low < -1e8f)            /* no limits: go by the corners */
            for (int i = 0; i < corners; i++) {
                float at = g[i].at[axis] / g[i].at[2];
                low = i ? SDL_min(low, at) : at, high = i ? SDL_max(high, at) : at;
            }
        if (low < -16 || high > ((axis ? art->h : art->w) + 1) * 16)
            return true;
    }
    return false;
}

static void card_draw_at(int kind, int place, const Vertex *a, const Vertex *b, const Vertex *c)
{
    const Vertex *v[3] = {a, b, c};
    Vertex wide[3];
    GpuVertex g[4];
    float limits[4];
    int how = widen(kind, place, v, wide);
    if (how == FILL && !state->texture && !(state->frame_mask & 0xFFFFFF) && state->top <= 0 && state->bottom >= 447 &&
        SDL_min(a->y, b->y) <= 0 && SDL_max(a->y, b->y) >= 447 * 16) {
        int alpha = !state->blend ? 128 : state->a ? 0 : state->c == 2 ? state->fix : b->c[3];
        if (b->c[0] + b->c[1] + b->c[2] && alpha)       /* a flash, which may be all there is */
            world = true;
        else if (alpha >= 128 && !state->frame_mask && (!state->blend || state->b == 1))
            world = false;              /* What comes after a black cover is flat again. */
    }
    if (how == FILL)
        a = v[0] = &wide[0], b = v[1] = &wide[1], c = v[2] = &wide[2];
    if (kind == LINE) {
        card_line(a, b);
        return;
    }
    if (kind == TRIANGLE)
        corners3(g, a, b, c);
    else
        corners2(g, a, b);
    if (state->texture && kind == TRIANGLE)
        half_within(v, g);
    else if (state->texture)
        for (int i = 0; i < 2; i++) {
            float low, high;
            read_within(i ? a->y : a->x, i ? b->y : b->x, g[0].at[i] / g[3].at[2], g[3].at[i] / g[3].at[2], &low, &high);
            for (int k = 0; k < 4; k++)
                g[k].within[i] = low, g[k].within[i + 2] = high;
        }
    if (state->texture && gs_place & PLACE_PIECE)
        piece_within(g, kind == TRIANGLE ? 3 : 4);
    if (how == CONTINUE) {              /* the same limits, so the last color is repeated */
        memcpy(limits, g[0].within, sizeof(limits));
        if (kind == TRIANGLE)
            corners3(g, &wide[0], &wide[1], &wide[2]);
        else
            corners2(g, &wide[0], &wide[1]);
        for (int k = 0; k < (kind == TRIANGLE ? 3 : 4); k++)
            memcpy(g[k].within, limits, sizeof(limits));
    }
    if (font_sheet) {
        GpuState s = font_state;
        SDL_GPUTexture *page = kind == TRIANGLE ? hd_glyph(texels(state->texture), g) : NULL;
        if (page) {
            s.texture = page, s.low = 0, s.high = 255;
            s.shader.glyph = 1;
            s.shader.wrap_u = s.shader.wrap_v = 1;  /* The new page has its own layout. */
        }
        gpu_state(&s);
    }
    /* What reads the texture outside the artwork gets the original. */
    bool outside = art_part && beyond(art_part, g, kind == TRIANGLE ? 3 : 4);
    if (outside) {
        GpuState s = art_state;
        original(state->texture, &s);
        texels_free((Texture *)state->texture);
        s.shader.artwork = 0;
        gpu_state(&s);
    }
    card_piece(&g[0], &g[1], &g[2]);
    if (kind != TRIANGLE)
        card_piece(&g[2], &g[1], &g[3]);
    if (gs_world && state->z_write && !(state->frame_mask & 0xFFFFFF))
        gpu_world();
    if (outside)
        gpu_state(&art_state);
}

static GpuVertex between(const GpuVertex *a, const GpuVertex *b, float x)
{
    GpuVertex g = *a;
    float k = (x - a->x) / (b->x - a->x);
    g.x = x, g.y += (b->y - a->y) * k;
    for (int i = 0; i < 4; i++)
        g.at[i] += (b->at[i] - a->at[i]) * k, g.facing[i] += (b->facing[i] - a->facing[i]) * k, g.color[i] += (b->color[i] - a->color[i]) * k;
    return g;
}

/* The part of a triangle in low <= x <= high, with this much of its alpha at both ends */
static void card_slice(const GpuVertex *const t[3], float low, float high, float alpha_low, float alpha_high)
{
    GpuVertex list[2][8];
    int n = 3;
    for (int i = 0; i < 3; i++)
        list[0][i] = *t[i];
    for (int side = 0; side < 2; side++) {
        const GpuVertex *from = list[side];
        GpuVertex *to = list[!side];
        int count = 0;
        float at = side ? high : low;
        for (int i = 0; i < n; i++) {
            const GpuVertex *a = &from[i], *b = &from[(i + 1) % n];
            bool in = side ? a->x <= at : a->x >= at, next = side ? b->x <= at : b->x >= at;
            if (in)
                to[count++] = *a;
            if (in != next)
                to[count++] = between(a, b, at);
        }
        n = count;
    }
    for (int i = 0; i < n; i++)
        list[0][i].color[3] *= high > low ? alpha_low + (alpha_high - alpha_low) * (list[0][i].x - low) / (high - low) : 1;
    for (int i = 2; i < n; i++)
        gpu_triangle(&list[0][0], &list[0][i - 1], &list[0][i]);
}

/* PLACE_WIPE */
static void card_piece(const GpuVertex *a, const GpuVertex *b, const GpuVertex *c)
{
    const GpuVertex *const t[3] = {a, b, c};
    int front = (gs_place >> 8) - 2048;
    if (gs_place < 256)
        gpu_triangle(a, b, c);
    else if ((gs_place & 15) == PLACE_BAR_RIGHT)
        card_slice(t, front, 2048, 1, 1), card_slice(t, front - 64, front, 0, 1);
    else
        card_slice(t, -2048, front, 1, 1), card_slice(t, front, front + 64, 1, 0);
}

/* Where the game wants a flat picture (desktop_place.h). */
static void card_draw(int kind, const Vertex *a, const Vertex *b, const Vertex *c)
{
    Vertex v[3] = {*a, *b, c ? *c : *b};
    int place = placed(), count = kind == TRIANGLE ? 3 : 2, low = v[0].x, high = v[0].x, top = v[0].y, bottom = v[0].y;
    for (int i = 1; i < count; i++) {
        low = SDL_min(low, v[i].x), high = SDL_max(high, v[i].x);
        top = SDL_min(top, v[i].y), bottom = SDL_max(bottom, v[i].y);
    }
    /* The game parks flat pictures beside the screen, where one wider than 16:9 (86 pixels more
     * on each side) would show them. */
    if (!gs_world && place == PLACE_MIDDLE && (high < -86 * 16 || low > (512 + 86) * 16))
        return;
    if (place == PLACE_NARROW && margin)
        return;
    world |= gs_world || place;
    int first = 0, last = 0;
    if (place == PLACE_LEFT || place == PLACE_RIGHT)
        first = last = place == PLACE_LEFT ? -margin * 16 : margin * 16;
    if (place == PLACE_REPEAT && high > low) {
        first = -((high + margin * 16 - 1) / (high - low)) * (high - low);
        last = ((512 + margin) * 16 - low) / (high - low) * (high - low);
    }
    if (place == PLACE_STRETCH)
        for (int i = 0; i < count; i++)
            v[i].x = 256 * 16 + (v[i].x - 256 * 16) * (256 + margin) / 256;
    if (place == PLACE_LOWER && margin)
        for (int i = 0; i < count; i++)
            v[i].y += LOWER_LINES * 16;
    if (place >= PLACE_STILL && place <= PLACE_COVER && margin && bottom > top) {
        int black = place == PLACE_FILL && gs_whole_stills ? 2 * (gs_place & (PLACE_BLACK | PLACE_MORE_BLACK)) : 0;
        float wide = (512 + 2 * margin) / 512.0f, tall = 448 * 16.0f / (bottom - top - black * 16), times = SDL_min(wide, tall);
        if (place == PLACE_FILL && !gs_whole_stills)    /* in a very wide window it would lose more than a quarter */
            times = SDL_min(SDL_max(wide, tall), times * 1.34f);
        else if (place == PLACE_COVER)
            times = tall;
        int middle = (top + bottom) / 2, half = (bottom - top) * times / 2;
        middle = half >= 224 * 16 ? 224 * 16 : SDL_clamp(middle, half, 448 * 16 - half);
        for (int i = 0; i < count; i++)
            v[i].x = 256 * 16 + (v[i].x - 256 * 16) * (place == PLACE_COVER ? wide : times), v[i].y = v[i].y == top ? middle - half : middle + half;
    }
    for (int by = first; by <= last; by += SDL_max(high - low, 1)) {
        Vertex to[3] = {v[0], v[1], v[2]};
        for (int i = 0; i < 3; i++)
            to[i].x += by;
        card_draw_at(kind, place, &to[0], &to[1], &to[2]);
    }
}

/* The same for a triangle of the 3D world that needs none of that */
static void world_triangle(const Vertex *a, const Vertex *b, const Vertex *c)
{
    const Vertex *const v[3] = {a, b, c};
    GpuVertex g[3];
    world = true;
    corners3(g, a, b, c);
    if (state->texture)
        half_within(v, g);
    gpu_triangle(&g[0], &g[1], &g[2]);
    if (state->z_write && !(state->frame_mask & 0xFFFFFF))
        gpu_world();
}

void gs_use_card(bool on)
{
    if (on == card)
        return;
    gs_finish();
    for (u32 p = 0; p < PAGES; p++)
        bring_page(p);                  /* drawing without the card works in memory */
    card = on;
}

void gs_card_field(int field)
{
    gpu_field(0, field);
    changed = true;
}

void gs_card_frame(void)
{
    gpu_submit(world);
    hd_trim();
    margin = gpu_margin(), whole = gs_whole, gs_far = margin > 0 || whole, world = false;
    textures_trim();
    changed = true;
}

/* The world in a wider picture. On the PS2 the vertex unit drops a triangle when a corner is more
 * than 1000 pixels (1175 down) from the middle, nearer than 0.1 or behind the camera. A wall beside
 * the camera would miss a part then, so here it lets them all through (gs_far) and this sorts them
 * out. Q is 1 / distance. */
static const float NEAREST = 10;
static bool in_front(const Vertex *v) { return (int)v->z >= 0 && v->q > 0 && v->q <= NEAREST; }

static Vertex cut_near(const Vertex *a, const Vertex *b)    /* where the edge from a comes too near */
{
    Vertex v = *a;
    float wa = 1 / a->q, wb = 1 / b->q, w = 1 / NEAREST, k = (wa - w) / (wa - wb), q = NEAREST;
    const float middle_x = 256 * 16, middle_y = 224 * 16;
    float x = (a->x - middle_x) * wa, y = (a->y - middle_y) * wa;
    v.x = middle_x + (x + ((b->x - middle_x) * wb - x) * k) * q;
    v.y = middle_y + (y + ((b->y - middle_y) * wb - y) * k) * q;
    v.s = (a->s * wa + (b->s * wb - a->s * wa) * k) * q, v.t = (a->t * wa + (b->t * wb - a->t * wa) * k) * q;
    v.q = q, v.f = a->f + (b->f - a->f) * k;
    v.z = SDL_min(a->z * wa * q, 16777215.0);
    for (int i = 0; i < 4; i++)
        v.c[i] = a->c[i] + (b->c[i] - a->c[i]) * k, v.n[i] = a->n[i] + (b->n[i] - a->n[i]) * k;
    if (a->source)
        v.other = b->source, v.part = k;
    return v;
}

/* How far a shape reaches into the PS2's part of the picture from the nearer side, in pixels */
static float reaches_in(const Vertex *v, int count)
{
    float low = 1e9f, high = -1e9f;
    for (int i = 0; i < count; i++) {
        const Vertex *a = &v[i], *b = &v[(i + 1) % count];
        float ends[2] = {0, 1}, down = (float)b->y - a->y;
        for (int side = 0; side < 2; side++) {      /* the part of the edge from line 0 to 448 */
            float at = side ? 448 * 16 : 0;
            bool out = side ? a->y > at : a->y < at, next = side ? b->y > at : b->y < at;
            if (out && next)
                ends[0] = 2;
            else if (out != next)
                ends[!out] = out ? SDL_max(ends[0], (at - a->y) / down) : SDL_min(ends[1], (at - a->y) / down);
        }
        for (int k = 0; k < 2 && ends[0] <= ends[1]; k++) {
            float x = a->x + ((float)b->x - a->x) * ends[k];
            low = SDL_min(low, x), high = SDL_max(high, x);
        }
    }
    return high < low ? 0 : SDL_min(high, 512 * 16 - low) / 16;
}

/* False if the PS2 would have drawn it as it is */
static bool world_draw(int kind, const Vertex *const v[3], int left, int right)
{
    const State *s = state;
    bool far = false, solid = !s->blend || (s->a == 0 && s->b == 1 && s->c == 0 && s->d == 1);
    int count = kind == TRIANGLE ? 3 : 2, near = 0, n = 0;
    for (int i = 0; i < count; i++) {
        near += !in_front(v[i]);
        far |= abs(v[i]->x - 256 * 16) > 1000 * 16 || abs(v[i]->y - 224 * 16) > 1175 * 16;
        solid &= !s->blend || v[i]->c[3] >= 127;
    }
    if (!near && !far)
        return false;
    if (near == count || kind != TRIANGLE)
        return true;
    if (!solid && !whole)       /* effects the PS2 drops still have no place in its part of the picture */
        return near || (right > 0 && left < 512 * 16);
    if (near && (!s->texture || s->uv))
        return true;
    Vertex to[4];
    for (int i = 0; i < 3; i++) {
        const Vertex *a = v[i], *b = v[(i + 1) % 3];
        bool in = in_front(a), next = in_front(b);
        if (!a->q || abs(a->x) > 1 << 30 || abs(a->y) > 1 << 30)
            return true;
        if (in)
            to[n++] = *a;
        if (in != next)
            to[n++] = in ? cut_near(a, b) : cut_near(b, a);
    }
    if (!whole && reaches_in(to, n) > 40)
        return true;
    for (int i = 0; i < n && s->flat; i++)
        memcpy(to[i].c, v[2]->c, sizeof(to[i].c));
    for (int i = 2; i < n; i++)
        card_draw(TRIANGLE, &to[0], &to[i - 1], &to[i]);
    return true;
}

bool gs_skip;
static void queue_shape(int kind, const Vertex *a, const Vertex *b, const Vertex *c)
{
    if (filling->prim_count == MAX_PRIMS || (filling->area > 100000 && workers && !gs_late && !held_count && drawing_done()))
        queue_send();
    if (changed)
        make_state();
    const State *s = state;
    Prim *p = &filling->prims[filling->prim_count];
    const Vertex *v[3] = {a, b, c}, *last = kind == TRIANGLE ? c : b;
    int left = a->x, right = a->x, top = a->y, bottom = a->y;
    for (int i = 1; i < (kind == TRIANGLE ? 3 : 2); i++) {
        left = v[i]->x < left ? v[i]->x : left, right = v[i]->x > right ? v[i]->x : right;
        top = v[i]->y < top ? v[i]->y : top, bottom = v[i]->y > bottom ? v[i]->y : bottom;
    }
    int end = kind == LINE ? 1 : 0;     /* a line includes its ends */
    p->x0 = up16(left - 8 * end), p->x1 = up16(right) - 1 + end, p->y0 = up16(top - 8 * end), p->y1 = up16(bottom) - 1 + end;
    p->x0 = p->x0 < s->left ? s->left : p->x0, p->x1 = p->x1 > s->right ? s->right : p->x1;
    p->y0 = p->y0 < s->top ? s->top : p->y0, p->y1 = p->y1 > s->bottom ? s->bottom : p->y1;
    if (card && gs_place) {
        card_draw(kind, a, b, c);
        return;
    }
    if (card && gs_world && gs_far && world_draw(kind, v, left, right))
        return;
    /* A triangle between the PS2's pixels can still cover some at a higher resolution. One just outside may have
     * been inside the step before. */
    int more = motion_on && gs_world ? 48 * 16 : 0;
    if (card && kind == TRIANGLE ? right <= s->left * 16 - more || left >= s->right * 16 + 16 + more || bottom <= s->top * 16 - more || top >= s->bottom * 16 + 16 + more :
        p->x0 > p->x1 || p->y0 > p->y1)
        return;
    if (card) {
        bool across = margin && left <= 0 && right >= 511 * 16;     /* it may be a cover */
        if (gs_world && kind == TRIANGLE && !font_sheet && !art_part && !across)
            world_triangle(a, b, c);
        else
            card_draw(kind, a, b, c);
        return;
    }
    if (gone) {
        not_before = false;
        each_page(s->frame_at, s->frame / 256, s->width64, p->x0, p->y0, p->x1, p->y1, drew_page);
        if (s->z_write)
            each_page(s->z_at, s->z / 256, s->width64, p->x0, p->y0, p->x1, p->y1, drew_page);
        if (!not_before || (s->texture && !s->texture->pixels))
            return;
    }
    p->kind = kind, p->state = s;
    p->px = a->x / 16.0f, p->py = a->y / 16.0f;
    p->c0 = _mm_loadu_ps(s->flat || kind == SPRITE ? last->c : a->c);
    p->t0 = place_of(s, a);
    p->cx = p->cy = p->tx = p->ty = _mm_setzero_ps();
    p->z0 = a->z, p->zx = p->zy = 0;
    __m128 t1 = place_of(s, b), dc1 = _mm_sub_ps(_mm_loadu_ps(b->c), _mm_loadu_ps(a->c));
    float x1 = (b->x - a->x) / 16.0f, y1 = (b->y - a->y) / 16.0f;
    if (kind == SPRITE) {
        /* fog, Q and depth come from the second corner */
        __m128 d = _mm_sub_ps(t1, p->t0);
        p->t0 = _mm_shuffle_ps(p->t0, t1, _MM_SHUFFLE(3, 2, 1, 0));
        p->tx = _mm_and_ps(_mm_div_ps(d, _mm_set1_ps(x1)), _mm_castsi128_ps(_mm_setr_epi32(-1, 0, 0, 0)));
        p->ty = _mm_and_ps(_mm_div_ps(d, _mm_set1_ps(y1)), _mm_castsi128_ps(_mm_setr_epi32(0, -1, 0, 0)));
        p->z0 = b->z;
    } else if (kind == LINE) {
        bool wide = fabsf(x1) >= fabsf(y1);
        float length = wide ? x1 : y1;
        __m128 k = _mm_set1_ps(length ? 1 / length : 0), dc = _mm_mul_ps(dc1, k), dt = _mm_mul_ps(_mm_sub_ps(t1, p->t0), k);
        if (!s->flat)
            *(wide ? &p->cx : &p->cy) = dc;
        *(wide ? &p->tx : &p->ty) = dt;
        *(wide ? &p->zx : &p->zy) = length ? ((double)b->z - a->z) / length : 0;
        p->vx[0] = a->x, p->vy[0] = a->y, p->vx[1] = b->x, p->vy[1] = b->y;
    } else {
        float x2 = (c->x - a->x) / 16.0f, y2 = (c->y - a->y) / 16.0f, area = x1 * y2 - x2 * y1;
        if (area == 0)
            return;
        float k = 1 / area;
        __m128 fx1 = _mm_set1_ps(y2 * k), fx2 = _mm_set1_ps(-y1 * k), fy1 = _mm_set1_ps(-x2 * k), fy2 = _mm_set1_ps(x1 * k);
        __m128 dt1 = _mm_sub_ps(t1, p->t0), dt2 = _mm_sub_ps(place_of(s, c), p->t0), dc2 = _mm_sub_ps(_mm_loadu_ps(c->c), _mm_loadu_ps(a->c));
        if (!s->flat) {
            p->cx = _mm_add_ps(_mm_mul_ps(dc1, fx1), _mm_mul_ps(dc2, fx2));
            p->cy = _mm_add_ps(_mm_mul_ps(dc1, fy1), _mm_mul_ps(dc2, fy2));
        }
        p->tx = _mm_add_ps(_mm_mul_ps(dt1, fx1), _mm_mul_ps(dt2, fx2));
        p->ty = _mm_add_ps(_mm_mul_ps(dt1, fy1), _mm_mul_ps(dt2, fy2));
        double z1 = (double)b->z - a->z, z2 = (double)c->z - a->z, d = 1 / ((double)x1 * y2 - (double)x2 * y1);
        p->zx = (z1 * y2 - z2 * y1) * d, p->zy = (z2 * x1 - z1 * x2) * d;
        const Vertex *o[3] = {a, b, c}, *swap;
        if (o[0]->y > o[1]->y) swap = o[0], o[0] = o[1], o[1] = swap;
        if (o[1]->y > o[2]->y) swap = o[1], o[1] = o[2], o[2] = swap;
        if (o[0]->y > o[1]->y) swap = o[0], o[0] = o[1], o[1] = swap;
        for (int i = 0; i < 3; i++)
            p->vx[i] = o[i]->x, p->vy[i] = o[i]->y;
    }
    clock_now++;
    const u32 frame_bits = s->frame_at->bits == 32 ? ~s->frame_mask : ~0u, z_bits = s->z_at == &layouts[Z24] ? 0xFFFFFF : ~0u;
    draw_bits = frame_bits;
    each_page(s->frame_at, s->frame / 256, s->width64, p->x0, p->y0, p->x1, p->y1, draw_page);
    draw_bits = z_bits;
    if (s->z_write)
        each_page(s->z_at, s->z / 256, s->width64, p->x0, p->y0, p->x1, p->y1, draw_page);
    filling->area += (size_t)(p->x1 - p->x0 + 1) * (p->y1 - p->y0 + 1);
    filling->prim_count++;
    if (held_count && kind == SPRITE && !s->blend && s->z_test == 1 && s->alpha_test == 1 && !s->date) {
        if (s->frame_at->bits == 32 || !s->frame_mask)
            paint_over(s->frame_at, s->frame / 8192, s->width64, frame_bits, p);
        if (s->z_write)
            paint_over(s->z_at, s->z / 8192, s->width64, z_bits, p);
    }
}

static void queue(int kind, const Vertex *a, const Vertex *b, const Vertex *c)
{
    bool flat = motion_on && card && !gs_world;
    if (flat)
        motion_shape_begin(gpu_corners());
    queue_shape(kind, a, b, c);
    if (flat)
        motion_shape_end(gpu_corners());
}

float gs_exact_x, gs_exact_y, gs_exact_z;
void gs_vertex(float x16, float y16, unsigned z, int fog, int draw_it)
{
    int kind = reg[0] & 7, c = (bits(reg[0x1A], 0, 1) ? reg[0] : reg[0x1B]) >> 9 & 1;
    static const u8 needs[8] = {1, 2, 2, 3, 3, 3, 2, 0};
    now.x = (int)x16 - bits(reg[0x18 + c], 0, 16), now.y = (int)y16 - bits(reg[0x18 + c], 32, 16);
    now.z = z;
    if (fog >= 0)
        now.f = fog;
    now.lamps = 0;
    if (gs_highlight) {
        if (card) {
            memcpy(now.n, gs_highlight, sizeof(now.n)), memcpy(now.c, gs_highlight + 5, 3 * sizeof(float));
            now.f = gs_highlight[4] < 0 ? now.f : gs_highlight[4], now.lamps = gs_lamps;
        }
        gs_highlight += 8;
    }
    now.source = 0;
    if (motion_on && gs_world && card && !gs_skip) {
        const GsWord offset = reg[0x18 + c];
        const int tw = bits(reg[6 + c], 26, 4), th = bits(reg[6 + c], 30, 4);
        now.source = motion_corner(gs_exact_x - bits(offset, 0, 16), gs_exact_y - bits(offset, 32, 16), gs_exact_z, now.q,
                                   now.s * (16 << SDL_min(tw, 10)), now.t * (16 << SDL_min(th, 10)), now.f, now.c, now.n);
    }
    if (!needs[kind])
        return;
    if (corners == 3)                   /* strips and fans: make room */
        corner[kind == 5 ? 1 : 0] = kind == 5 ? corner[2] : corner[1], corner[1] = corner[2], corners = 2;
    corner[corners++] = now;
    if (corners < needs[kind])
        return;
    if (gs_world && gs_far && kind >= 3 && kind <= 5)
        /* The vertex program leaves out what it sees from the back. A corner behind the camera
         * turns the triangle around on the screen, and its answer with it. */
        for (int i = 0; i < 3; i++)
            draw_it ^= (int)corner[i].z < 0;
    if (draw_it && !gs_skip)
        switch (kind) {
        case 0: queue(LINE, &corner[0], &corner[0], NULL); break;
        case 1: case 2: queue(LINE, &corner[0], &corner[1], NULL); break;
        case 6: queue(SPRITE, &corner[0], &corner[1], NULL); break;
        default: queue(TRIANGLE, &corner[0], &corner[1], &corner[2]); break;
        }
    if (kind == 2)
        corner[0] = corner[1], corners = 1;
    else if (kind != 4 && kind != 5)
        corners = 0;
}

/* Transfers */

static int copy_x, copy_y;              /* where an upload has got to */
static u8 part[16];                     /* bytes of an unfinished pixel */
static unsigned parts;

static void put(const Layout *l, u32 psm, u32 at, u32 v)
{
    switch (l->bits) {
    case 32: {
        u32 *p = &((u32 *)memory)[at & MASK / 4];
        if (psm == CT32 || psm == Z32) *p = v;
        else if (psm == CT24 || psm == Z24) *p = (*p & 0xFF000000) | (v & 0xFFFFFF);
        else if (psm == T8H) *p = (*p & 0xFFFFFF) | v << 24;
        else if (psm == T4HL) *p = (*p & 0xF0FFFFFF) | (v & 15) << 24;
        else *p = (*p & 0x0FFFFFFF) | v << 28;
        break;
    }
    case 16: ((u16 *)memory)[at & MASK / 2] = v; break;
    case 8: memory[at & MASK] = v; break;
    default: { u8 *p = &memory[at / 2 & MASK]; *p = at & 1 ? (*p & 15) | v << 4 : (*p & 0xF0) | (v & 15); }
    }
}

static u32 get(const Layout *l, u32 psm, u32 at)
{
    if (l->bits == 32) {
        u32 v = ((u32 *)memory)[at & MASK / 4] >> l->shift;
        return psm == T4HL ? v & 15 : v;
    }
    return l->bits == 16 ? ((u16 *)memory)[at & MASK / 2] : l->bits == 8 ? memory[at & MASK] : memory[at / 2 & MASK] >> (at & 1) * 4 & 15;
}

static void transfer_start(void)
{
    GsWord b = reg[0x50], pos = reg[0x51], size = reg[0x52];
    int w = bits(size, 0, 12), h = bits(size, 32, 12), way = bits(reg[0x53], 0, 2);
    int sx = bits(pos, 0, 11), sy = bits(pos, 16, 11), dx = bits(pos, 32, 11), dy = bits(pos, 48, 11);
    u32 sbp = bits(b, 0, 14), sbw = bits(b, 16, 6), spsm = bits(b, 24, 6), dbp = bits(b, 32, 14), dbw = bits(b, 48, 6), dpsm = bits(b, 56, 6);
    copy_x = copy_y = 0, parts = 0, changed = true;
    if (way == 3 || !w || !h)
        return;
    if (way != 1) {
        const Layout *l = layout(dpsm);
        settle(l, dbp, dbw, dx, dy, dx + w - 1, dy + h - 1);
        clock_now++;
        each_page(l, dbp, dbw, dx, dy, dx + w - 1, dy + h - 1, write_page);
        /* a decoded copy made now must count as newer */
        clock_now++;
    }
    if (way != 2)
        return;
    const Layout *from = layout(spsm), *to = layout(dpsm);
    bool up = bits(pos, 59, 1), left = bits(pos, 60, 1);
    settle(from, sbp, sbw, sx, sy, sx + w - 1, sy + h - 1);
    each_page(from, sbp, sbw, sx, sy, sx + w - 1, sy + h - 1, bring_page);
    each_page(to, dbp, dbw, dx, dy, dx + w - 1, dy + h - 1, bring_page);
    for (int i = 0; i < h; i++)
        for (int k = 0; k < w; k++) {
            int y = up ? h - 1 - i : i, x = left ? w - 1 - k : k;
            put(to, dpsm, place(to, dbp, dbw, (dx + x) & 2047, (dy + y) & 2047),
                get(from, spsm, place(from, sbp, sbw, (sx + x) & 2047, (sy + y) & 2047)));
        }
}

/* Whole pixels of one row; returns how many were taken. */
static int put_row(const Layout *l, u32 psm, u32 bp, u32 bw, int x, int y, int n, const u8 *in)
{
    if (x + n > 2048)
        return 0;
    for (int left = n; left;) {
        Run r = run_at(l, bp, bw, x, y, left);
        const u16 *at = r.at + r.from;
        u32 *m32 = (u32 *)memory;
        if (psm == T8)
            for (int i = 0; i < r.count; i++)
                memory[(r.base + at[i]) & MASK] = in[i];
        else if (psm == T4)
            for (int i = 0; i < r.count; i++) {
                u32 k = r.base + at[i], v = in[i / 2] >> (i & 1) * 4 & 15;
                u8 *p = &memory[k / 2 & MASK];
                *p = k & 1 ? (*p & 15) | v << 4 : (*p & 0xF0) | v;
            }
        else if (l->bits == 16)
            for (int i = 0; i < r.count; i++)
                memcpy(&((u16 *)memory)[(r.base + at[i]) & MASK / 2], in + i * 2, 2);
        else if (psm == T8H)
            for (int i = 0; i < r.count; i++)
                ((u8 *)&m32[(r.base + at[i]) & MASK / 4])[3] = in[i];
        else
            for (int i = 0; i < r.count; i++)
                memcpy(&m32[(r.base + at[i]) & MASK / 4], in + i * 4, 4);
        in += r.count * l->bits / 8 >> (psm == T8H ? 2 : 0), x += r.count, left -= r.count;
    }
    return n;
}

/* One 256-byte block at a time, as at32, at8 and at4 have its pixels. */
static void put_block32(u8 *to, const u8 *in, size_t pitch)     /* 8 by 8 */
{
    for (int y = 0; y < 8; y += 2, in += 2 * pitch, to += 64)
        for (int x = 0; x < 2; x++) {
            __m128i a = _mm_loadu_si128((const __m128i *)(in + x * 16)), b = _mm_loadu_si128((const __m128i *)(in + pitch + x * 16));
            _mm_store_si128((__m128i *)(to + x * 32), _mm_unpacklo_epi64(a, b));
            _mm_store_si128((__m128i *)(to + x * 32 + 16), _mm_unpackhi_epi64(a, b));
        }
}

static void put_block8(u8 *to, const u8 *in, size_t pitch)      /* 16 by 16 */
{
    for (int y = 0; y < 16; y += 4, in += 4 * pitch, to += 64) {
        __m128i r[4], half[4];
        for (int i = 0; i < 4; i++) {
            r[i] = _mm_loadu_si128((const __m128i *)(in + i * pitch));
            if ((i >> 1 ^ y >> 2) & 1)
                r[i] = _mm_shuffle_epi32(r[i], _MM_SHUFFLE(2, 3, 0, 1));
            r[i] = _mm_unpacklo_epi8(r[i], _mm_srli_si128(r[i], 8));
        }
        half[0] = _mm_unpacklo_epi8(r[0], r[2]), half[1] = _mm_unpacklo_epi8(r[1], r[3]);
        half[2] = _mm_unpackhi_epi8(r[0], r[2]), half[3] = _mm_unpackhi_epi8(r[1], r[3]);
        for (int k = 0; k < 4; k += 2) {
            _mm_store_si128((__m128i *)(to + k * 16), _mm_unpacklo_epi64(half[k], half[k + 1]));
            _mm_store_si128((__m128i *)(to + k * 16 + 16), _mm_unpackhi_epi64(half[k], half[k + 1]));
        }
    }
}

static void put_block4(u8 *to, const u8 *in, size_t pitch)      /* 32 by 16 */
{
    const __m128i low = _mm_set1_epi8(15);
    for (int y = 0; y < 16; y += 4, in += 4 * pitch, to += 64) {
        __m128i r[4], half[4];
        for (int i = 0; i < 4; i++) {
            r[i] = _mm_loadu_si128((const __m128i *)(in + i * pitch));
            if ((i >> 1 ^ y >> 2) & 1)
                r[i] = _mm_shufflehi_epi16(_mm_shufflelo_epi16(r[i], _MM_SHUFFLE(2, 3, 0, 1)), _MM_SHUFFLE(2, 3, 0, 1));
        }
        for (int i = 0; i < 2; i++) {
            /* The even and the odd pixels of two rows, then every fourth byte together */
            __m128i even = _mm_or_si128(_mm_and_si128(r[i], low), _mm_slli_epi16(_mm_and_si128(r[i + 2], low), 4));
            __m128i odd = _mm_or_si128(_mm_and_si128(_mm_srli_epi16(r[i], 4), low), _mm_andnot_si128(low, r[i + 2]));
            for (int k = 0; k < 2; k++) {
                even = _mm_unpacklo_epi8(even, _mm_srli_si128(even, 8)), odd = _mm_unpacklo_epi8(odd, _mm_srli_si128(odd, 8));
            }
            half[i] = _mm_unpacklo_epi32(even, odd), half[i + 2] = _mm_unpackhi_epi32(even, odd);
        }
        for (int k = 0; k < 4; k += 2) {
            _mm_store_si128((__m128i *)(to + k * 16), _mm_unpacklo_epi64(half[k], half[k + 1]));
            _mm_store_si128((__m128i *)(to + k * 16 + 16), _mm_unpackhi_epi64(half[k], half[k + 1]));
        }
    }
}

/* A row of whole blocks of an upload. Returns how many bytes it took, or 0 if they are not all there. */
static size_t put_blocks(const Layout *l, u32 psm, u32 bp, u32 bw, int x, int y, int w, int rows, const u8 *in, size_t have)
{
    int wide = psm == T8 ? 16 : psm == T4 ? 32 : 8, high = psm == CT32 ? 8 : 16;
    size_t pitch = (size_t)w * l->bits / 8;
    if ((psm != T8 && psm != T4 && psm != CT32) || (x | w) & (wide - 1) || y & (high - 1) || rows < high || x + w > 2048 || have < pitch * high)
        return 0;
    for (int i = 0; i < w; i += wide) {
        u8 *to = &memory[(size_t)place(l, bp, bw, x + i, y) * l->bits / 8 & MASK];
        const u8 *from = in + (size_t)i * l->bits / 8;
        psm == T8 ? put_block8(to, from, pitch) : psm == T4 ? put_block4(to, from, pitch) : put_block32(to, from, pitch);
    }
    return pitch * high;
}

enum { SENT_PAGES = 2048 };             /* 16 MB. A picture needs about 4. */

static void sent_trim(void)
{
    for (u32 age = 1 << 14; sent_pages > SENT_PAGES; age /= 4)
        for (int i = 0; i < 256; i++)
            for (Sent **slot = &sent[i], *t; (t = *slot);) {
                if (clock_now - t->used < age) {
                    slot = &t->next;
                    continue;
                }
                for (u32 p = 0; p < PAGES; p++)
                    if (later[p] >= t->pages && later[p] < t->pages + t->count)
                        bring_page(p);
                *slot = t->next, sent_pages -= t->count;
                free(t);
            }
}

/* An upload of whole pages, all in one piece. True if it was known, and then there is nothing left to do. If it comes for the
 * second time, `keep` is where to note its pages once memory has them. */
static bool sent_before(const Layout *l, u32 bp, u32 bw, int x, int y, int w, int h, const void *data, size_t size, Sent **keep)
{
    static GsWord seen[4096];
    const GsWord hash = sum_of(data, size) ^ ((GsWord)w << 32 | (GsWord)h << 16 | (GsWord)l->bits) * 0x9E3779B97F4A7C15ull;
    const int wide = w >> l->xs, high = h >> l->ys;
    Sent *t = sent[hash >> 56];
    while (t && t->hash != hash)
        t = t->next;
    if (!t) {
        if (seen[hash >> 40 & 4095] == hash && (t = malloc(sizeof(*t) + sizeof(Page) * wide * high)))
            *t = (Sent){.hash = hash, .used = clock_now, .count = wide * high}, *keep = t;
        seen[hash >> 40 & 4095] = hash;
        return false;
    }
    t->used = clock_now;
    for (int i = 0; i < t->count; i++)
        later[(bp / 32 + ((y >> l->ys) + i / wide) * (bw * 64 >> l->xs) + (x >> l->xs) + i % wide) % PAGES] = &t->pages[i];
    return true;
}

static void sent_keep(Sent *t, const Layout *l, u32 bp, u32 bw, int x, int y, int w)
{
    const int wide = w >> l->xs;
    for (int i = 0; i < t->count; i++) {
        memcpy(t->pages[i].bytes, memory + (bp / 32 + ((y >> l->ys) + i / wide) * (bw * 64 >> l->xs) + (x >> l->xs) + i % wide) % PAGES * 8192, 8192);
        t->pages[i].sum = sum_of(t->pages[i].bytes, 8192);
    }
    t->next = sent[t->hash >> 56], sent[t->hash >> 56] = t;
    sent_pages += t->count;
    sent_trim();
}

void gs_image(const void *data, unsigned size)
{
    GsWord b = reg[0x50], pos = reg[0x51];
    int w = bits(reg[0x52], 0, 12), h = bits(reg[0x52], 32, 12), dx = bits(pos, 32, 11), dy = bits(pos, 48, 11);
    u32 bp = bits(b, 32, 14), bw = bits(b, 48, 6), psm = bits(b, 56, 6);
    const u8 *in = data, *end = in + size;
    if (bits(reg[0x53], 0, 2) != 0)
        return;
    const Layout *l = layout(psm);
    unsigned step = psm == CT24 || psm == Z24 ? 3 : l->bits == 32 && l->shift ? 1 : l->bits / 8;    /* 0: 4 bits */
    bool nibbles = l->bits == 4 || psm == T4HL || psm == T4HH;
    if (nibbles)
        step = 1;
    Sent *keep = NULL;
    if (card && !copy_x && !copy_y && !parts && (psm == CT32 || psm == T8 || psm == T4) && size == (size_t)w * h * l->bits / 8 && !(bp & 31) && size &&
        !((dx | w) & ((1 << l->xs) - 1)) && !((dy | h) & ((1 << l->ys) - 1)) && dx + w <= (int)bw * 64 && dy + h <= 2048 &&
        sent_before(l, bp, bw, dx, dy, w, h, in, size, &keep)) {
        copy_y = h, changed = true;
        return;
    }
    if (copy_y < h && w)
        each_page(l, bp, bw, dx, dy, dx + w - 1, dy + h - 1, bring_page);
    bool rows = psm == CT32 || psm == Z32 || l->bits == 16 || psm == T8 || psm == T8H || (psm == T4 && !(dx & 1) && !(w & 1));
    changed = true;
    while (copy_y < h) {
        u32 v = 0;
        size_t taken = parts || copy_x ? 0 : put_blocks(l, psm, bp, bw, dx, (dy + copy_y) & 2047, w, h - copy_y, in, end - in);
        if (taken) {
            in += taken, copy_y += psm == CT32 ? 8 : 16;
            continue;
        }
        if (rows && !parts) {
            int n = w - copy_x, have = (end - in) * (psm == T4 ? 2 : 1) / step;
            n = n < have ? n : have;
            if (n && put_row(l, psm, bp, bw, dx + copy_x, (dy + copy_y) & 2047, n, in)) {
                in += psm == T4 ? n / 2 : n * (int)step;
                if ((copy_x += n) == w)
                    copy_x = 0, copy_y++;
                continue;
            }
        }
        while (parts < step && in < end)
            part[parts++] = *in++;
        if (parts < step)
            return;
        memcpy(&v, part, step);
        parts = 0;
        for (int k = 0; k < (nibbles ? 2 : 1) && copy_y < h; k++) {
            put(l, psm, place(l, bp, bw, (dx + copy_x) & 2047, (dy + copy_y) & 2047), nibbles ? v >> k * 4 & 15 : v);
            if (++copy_x == w)
                copy_x = 0, copy_y++;
        }
    }
    if (keep)
        sent_keep(keep, l, bp, bw, dx, dy, w);
}

void gs_read32(unsigned page, unsigned width64, int w, int h, unsigned *out, int stride)
{
    each_page(&layouts[CT32], page * 32, width64, 0, 0, w - 1, h - 1, bring_page);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            out[y * stride + x] = ((u32 *)memory)[place(&layouts[CT32], page * 32, width64, x, y) & MASK / 4] | 0xFF000000;
}

void gs_register(int address, GsWord value)
{
    float f;
    u32 half;
    switch (address) {
    case 0x01:
        half = value >> 32;
        memcpy(&f, &half, 4);
        now.q = f;
        for (int i = 0; i < 4; i++)
            now.c[i] = bits(value, i * 8, 8);
        return;
    case 0x02:
        half = value, memcpy(&now.s, &half, 4);
        half = value >> 32, memcpy(&now.t, &half, 4);
        return;
    case 0x03: now.u = bits(value, 0, 14), now.v = bits(value, 16, 14); return;
    case 0x04: case 0x0C: gs_vertex(bits(value, 0, 16), bits(value, 16, 16), bits(value, 32, 24), bits(value, 56, 8), address == 4); return;
    case 0x05: case 0x0D: gs_vertex(bits(value, 0, 16), bits(value, 16, 16), value >> 32, -1, address == 5); return;
    case 0x0A: now.f = bits(value, 56, 8); return;
    case 0x00:
        corners = 0;
        if ((reg[0] ^ value) & 0x7F8)
            changed = true;
        reg[0] = value;
        return;
    case 0x16: case 0x17: {             /* TEX2: the palette part of TEX0 */
        const GsWord part2 = 0xFFFFFFE003F00000ull;
        address -= 0x10;
        value = (reg[address] & ~part2) | (value & part2);
    }   /* fall through */
    case 0x06: case 0x07:
        reg[address] = value;
        changed = true;
        clut_load(value);
        return;
    case MOTION_CAMERA: case MOTION_OBJECT:
        if (card && !gs_skip)
            address == MOTION_CAMERA ? motion_camera(value) : motion_object(value);
        return;
    case MOTION_MATRIX:
        if (card && !gs_skip) {
            float two[2];
            memcpy(two, &value, 8);
            motion_matrix(two);
        }
        return;
    case 0x7E: gs_place = value, changed = true; return; /* not one of the GS's: from hhprim.c */
    case 0x3F: changed = true; return;  /* TEXFLUSH */
    case 0x53:
        reg[address] = value;
        transfer_start();
        return;
    case 0x54: gs_image(&value, 8); return;
    case 0x18: case 0x19: case 0x1C: case 0x50: case 0x51: case 0x52: reg[address] = value; return;
    default:
        if (reg[address] != value)
            reg[address] = value, changed = true;
    }
}

void gs_init(void)
{
    memory = SDL_aligned_alloc(64, MEMORY);
    memset(memory, 0, MEMORY);
    filling = batch_take();
    make_layouts();
    reg[0x1A] = 1, reg[0x46] = 1;
    now.q = 1;
    workers = SDL_GetNumLogicalCPUCores() - 1;
    workers = workers > 7 ? 7 : workers < 0 ? 0 : workers;
    work = SDL_CreateSemaphore(0), finished = SDL_CreateSemaphore(0);
    for (int i = 0; i < workers; i++)
        SDL_DetachThread(SDL_CreateThread(worker, "draw", NULL));
}

/* While no drawing thread is at work. Decoded textures stay: they go by what memory has, all of which counts as new. */
void gs_keep(Keep *k)
{
    for (u32 p = 0; p < PAGES; p++)
        bring_page(p);
    keep(k, memory, MEMORY);
    KEEP(k, reg), KEEP(k, clut), KEEP(k, clut_from), KEEP(k, gs_place), KEEP(k, gs_lamps), KEEP(k, world), KEEP(k, margin), KEEP(k, gs_far), KEEP(k, whole);
    KEEP(k, now), KEEP(k, corner), KEEP(k, corners), KEEP(k, copy_x), KEEP(k, copy_y), KEEP(k, part), KEEP(k, parts);
    for (int i = 0; i < PAGES; i++)
        written_at[i] = clock_now + 1;
    clock_now += 2;
    now.source = corner[0].source = corner[1].source = corner[2].source = 0;    /* motion_forget */
    state = NULL, changed = true;
}
