/* DMA, VIF and GIF packets from the game, and the picture on display. */
#include "render.h"
#include "desktop_light.h"
#include "gpu.h"
#include "gs.h"
#include "keep.h"
#include "light.h"
#include "options.h"
#include "vu.h"
#include <SDL3/SDL.h>
#include <emmintrin.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum { WIDTH = 512, HEIGHT = 448 };

/* GIF packets */

typedef struct { unsigned left, regs_at, format, count; GsWord regs; float q; } Gif;

static unsigned gif_bits(GsWord w, int at, int n) { return w >> at & ((1u << n) - 1); }

/* The PS2 only takes 16 bits of a place. The vertex program writes 32. */
static float coordinate(unsigned v) { return gs_world && gs_far ? (int)v : (int)(v & 0xFFFF); }

static void gif_packed(Gif *g, int reg, const unsigned *d)
{
    GsWord w0 = d[0] | (GsWord)d[1] << 32, w1 = d[2] | (GsWord)d[3] << 32;
    switch (reg) {
    case 1: {
        unsigned q;
        memcpy(&q, &g->q, 4);
        gs_register(1, (d[0] & 255) | (d[1] & 255) << 8 | (d[2] & 255) << 16 | (d[3] & 255) << 24 | (GsWord)q << 32);
        break;
    }
    case 2: memcpy(&g->q, &d[2], 4); gs_register(2, w0); break;
    case 3: gs_register(3, (d[0] & 0x3FFF) | (d[1] & 0x3FFF) << 16); break;
    case 4: gs_exact_x = (int)d[0], gs_exact_y = (int)d[1], gs_exact_z = (int)d[2] / 16.0f; gs_vertex(coordinate(d[0]), coordinate(d[1]), gs_world && gs_far && (int)d[2] < 0 ? d[2] : d[2] >> 4 & 0xFFFFFF, d[3] >> 4 & 255, !(d[3] >> 15 & 1)); break;
    case 5: gs_exact_x = (int)d[0], gs_exact_y = (int)d[1], gs_exact_z = (int)d[2]; gs_vertex(coordinate(d[0]), coordinate(d[1]), d[2], -1, !(d[3] >> 15 & 1)); break;
    case 12: case 13: gs_exact_x = gs_exact_y = gs_exact_z = 0; gs_vertex(0, 0, 0, -1, 0); break;
    case 10: gs_register(10, (GsWord)(d[3] >> 4 & 255) << 56); break;
    case 14: gs_register(w1 & 0x7F, w0); break;
    case 15: break;
    default: gs_register(reg, w0); break;
    }
}

/* Read a stream of GIF tags to the end of the data, or with `stop` to the end of
 * a packet. Returns the place reached. */
static unsigned gif_stream(Gif *g, const unsigned char *data, unsigned qwc, bool stop, unsigned at)
{
    unsigned end = at + qwc;
    bool last = false;
    while (at < end) {
        if (!g->left) {
            GsWord t[2];
            if (last && stop)
                return at;
            memcpy(t, data + at++ * 16, 16);
            g->left = gif_bits(t[0], 0, 15), g->format = gif_bits(t[0], 58, 2), g->count = gif_bits(t[0], 60, 4);
            g->count = g->count ? g->count : 16, g->regs = t[1], g->regs_at = 0, g->q = 1.0f;
            last = gif_bits(t[0], 15, 1);
            if (g->left && gif_bits(t[0], 46, 1) && g->format == 0)
                gs_register(0, gif_bits(t[0], 47, 11));
            continue;
        }
        if (g->format == 0) {
            unsigned d[4];
            memcpy(d, data + at++ * 16, 16);
            gif_packed(g, g->regs >> g->regs_at * 4 & 15, d);
            if (++g->regs_at == g->count)
                g->regs_at = 0, g->left--;
        } else if (g->format == 1) {
            GsWord d[2];
            memcpy(d, data + at++ * 16, 16);
            for (int i = 0; i < 2 && g->left; i++) {
                int reg = g->regs >> g->regs_at * 4 & 15;
                if (reg < 14)
                    gs_register(reg, d[i]);
                if (++g->regs_at == g->count)
                    g->regs_at = 0, g->left--;
            }
        } else {
            unsigned n = end - at < g->left ? end - at : g->left;
            gs_image(data + at * 16, n * 16);
            at += n, g->left -= n;
        }
    }
    return at;
}

static Gif paths[3];

/* Textures sent on their own DMA channel (path 3). While drawing commands mask the
 * path they wait. Each time the mask is lifted for a moment one packet, a texture,
 * goes through. The game reuses the same video memory, so the order matters. */
static struct { unsigned char *data; unsigned at, end, room; bool masked; } waiting;

static void waiting_release(bool all)
{
    if (waiting.at < waiting.end)
        waiting.at = gif_stream(&paths[2], waiting.data, waiting.end - waiting.at, !all, waiting.at);
}

/* The game's transfers are copied into commands. The vertex thread takes them in
 * order and runs the vertex programs, which turns vertex data into GIF packets. The
 * drawing thread takes what comes out of that. */

typedef struct { enum { GIF_SEND, GIF_CHAIN, VIF_CHAIN, PACKETS, PRESENT, LIGHT, REST } kind; bool skip, late; unsigned char *data; size_t size, room; } Command;
enum { COMMANDS = 16 };
typedef struct { Command commands[COMMANDS]; unsigned added, taken; SDL_Semaphore *used, *free; } Queue;
static Queue from_game, from_vertices;

/* Memory of commands that are done. The last one in is the first out: it may still be in the processor's cache, and
 * only as many grow large as are in use at the same time. Small commands leave the large ones alone. */
typedef struct { unsigned char *data; size_t room; } Spare;
static struct { Spare list[2 * COMMANDS]; int count; } spare[2];    /* small and large ones */
static SDL_SpinLock spare_lock;

static void spare_take(Command *c, bool large)
{
    SDL_LockSpinlock(&spare_lock);
    if (large && !spare[1].count)
        large = false;
    if (spare[large].count) {
        const Spare *last = &spare[large].list[--spare[large].count];
        c->data = last->data, c->room = last->room;
    }
    SDL_UnlockSpinlock(&spare_lock);
}

static void spare_give(Command *c)
{
    const bool large = c->room > 0x40000;
    SDL_LockSpinlock(&spare_lock);
    const bool keep = c->data && spare[large].count < 2 * COMMANDS;
    if (keep)
        spare[large].list[spare[large].count++] = (Spare){c->data, c->room};
    SDL_UnlockSpinlock(&spare_lock);
    if (!keep)
        free(c->data);
    c->data = NULL, c->room = 0;
}

static bool late_now;                   /* the game is late, so leave out the picture it sends (gs_late) */

static Command *command_begin(Queue *q, int kind, bool skip)
{
    SDL_WaitSemaphore(q->free);
    Command *c = &q->commands[q->added % COMMANDS];
    spare_take(c, kind == GIF_CHAIN || kind == VIF_CHAIN);
    c->kind = kind, c->size = 0, c->skip = skip, c->late = late_now;
    return c;
}

static void command_end(Queue *q)
{
    q->added++;
    SDL_SignalSemaphore(q->used);
}

static Command *command_take(Queue *q)
{
    SDL_WaitSemaphore(q->used);
    return &q->commands[q->taken % COMMANDS];
}

static void command_done(Queue *q)
{
    spare_give(&q->commands[q->taken % COMMANDS]);
    q->taken++;
    SDL_SignalSemaphore(q->free);
}

static void join(Command *c, const void *data, size_t size)
{
    if (c->size + size + 16 > c->room) {        /* 16: see unpack_plain */
        c->room = (c->size + size) * 2 + 0x10000;
        c->data = realloc(c->data, c->room);
        if (!c->data)
            platform_fail(__FILE__, __LINE__, "out of memory");
    }
    memcpy(c->data + c->size, data, size);
    c->size += size;
}

/* What a VIF chain leads to, in order. Each piece has a header of 16 bytes. */
enum { PATH1, PATH2, MASK_PATH3, UNMASK_PATH3, CHAIN_END, LAMPS, HIGHLIGHTS };
typedef struct { unsigned kind, qwc, unused[2]; } Piece;
static Command *pieces;

static void piece_begin(int kind, unsigned qwc)
{
    if (pieces->size > 0x8000) {        /* the drawing thread can start on these */
        const bool skip = pieces->skip, late = pieces->late;
        command_end(&from_vertices);
        pieces = command_begin(&from_vertices, PACKETS, skip), pieces->late = late;
    }
    join(pieces, &(Piece){.kind = kind, .qwc = qwc}, sizeof(Piece));
}

static int highlight;                   /* what the running program is, from LIGHT_HIGHLIGHT on, or 0 */

/* The vertex programs work out a model's light only at its corners: the sum of its lamps, and for an armour a
 * highlight, which is how far it faces a direction between the first lamp and the camera, to the 16th or 32nd power.
 * The picture fades to white, or at night to dark grey, by that much. In between everything is mixed evenly, so the
 * polygons show. Enhanced lighting does the same sums in every pixel, so this finds the lamps, which way the corners
 * face, as the model has them, and their own colors. The program's input is still in its memory. */
static bool highlights(const Vu *vu, unsigned packet)
{
    const float (*data)[4] = (const void *)vu->data;
    const int (*whole)[4] = (const void *)vu->data;
    unsigned wrap = vu->words - 1, top = vu->top, count = whole[(top + 1) & wrap][0] & 0x7FFF, out = packet + 6;
    const float NORMAL = 258 / 32768.0f, bones = highlight & 1 ? 1 / 4096.0f : 1;       /* the program's */
    int power = highlight & 2 ? 32 : 16;
    const float *h = data[26];
    float size = SDL_sqrtf(h[0] * h[0] + h[1] * h[1] + h[2] * h[2]), strength = data[(top + 2) & wrap][2];
    GpuLamps lamps = {0};
    if (!count || count > 256 || !(highlight & 8 || size > 0))
        return false;
    /* With bones but no highlight the bones have the lamps in them already, so a corner comes as how far it faces each. */
    const bool mixed = (highlight & 9) == 9;
    for (int k = 0; k < 3; k++) {
        for (int c = 0; c < 3; c++) {
            for (int i = 0; i < 3 && !mixed; i++)   /* the model's own turn, then the lamps, which are its columns */
                lamps.to[k][c] += data[20 + c][i] * data[4 + i][k];
            if (mixed)
                lamps.to[k][c] = k == c;
            lamps.color[k][c] = data[16 + k][c];
        }
        lamps.ambient[k] = data[19][k], lamps.half[k] = highlight & 8 ? 0 : h[k] / size;
    }
    lamps.half[3] = highlight & 8 ? 0 : strength * SDL_powf(size, power) * (power == 32 ? -1 : 1);
    piece_begin(LAMPS, sizeof(lamps) / 16);
    join(pieces, &lamps, sizeof(lamps));
    join(pieces, &(Piece){.kind = HIGHLIGHTS, .qwc = count * 2}, sizeof(Piece));        /* in the same block */
    for (unsigned i = 0; i < count; i++) {
        const int *place = whole[(top + whole[28][0] + i) & wrap], *facing = whole[(top + whole[28][1] + i) & wrap];
        const int *part = whole[(top + whole[28][2] + i) & wrap], *color = whole[(top + whole[28][3] + i) & wrap];
        float n[3] = {facing[0], facing[1], facing[2]};
        if (highlight & 1) {
            float to[3] = {0};
            for (int b = 0; b < (part[3] ? 2 : 1); b++) {
                unsigned bone = top + whole[29][1] + (b ? facing[3] : place[3]) + 32;
                for (int k = 0; k < 3; k++)
                    for (int c = 0; c < 3; c++)
                        to[c] += data[(bone + k) & wrap][c] * n[k] * part[2 + b] * bones;
            }
            memcpy(n, to, sizeof(n));
        }
        float v[8] = {n[0], n[1], n[2], 0, highlight & 8 ? -1 : 255, color[0], color[1], color[2]};
        if ((highlight & 12) == 4) {            /* its depth before the division, as the program has it */
            int z = whole[(out + i * 3 + 2) & wrap][2];
            float depth = z / 16.0f / data[(out + i * 3) & wrap][2];
            if (z != SDL_MAX_SINT32 && z != SDL_MIN_SINT32)     /* or it is at the camera, where nothing fades */
                v[4] = 255 * SDL_clamp((depth - data[30][1]) * data[30][0], 0, 1);
        }
        float length = SDL_sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        for (int k = 0; k < 3 && length > 0; k++)
            v[k] /= length;
        v[3] = length * NORMAL;
        join(pieces, v, sizeof(v));
    }
    return true;
}

/* A vertex program sends a packet from its memory, which may wrap around. */
static void kick(Vu *vu, unsigned address)
{
    unsigned size = 0, words = vu->words;
    for (bool last = false; !last && size < words;) {
        GsWord t;
        memcpy(&t, vu->data[(address + size) % words], 8);
        unsigned n = gif_bits(t, 0, 15), format = gif_bits(t, 58, 2), count = gif_bits(t, 60, 4);
        count = count ? count : 16, last = gif_bits(t, 15, 1);
        size += 1 + (format == 0 ? n * count : format == 1 ? (n * count + 1) / 2 : n);
    }
    size = size < words ? size : words;
    unsigned first = size < words - address ? size : words - address;
    if (highlight && highlights(vu, address))       /* must stay in one block with the packet */
        join(pieces, &(Piece){.kind = PATH1, .qwc = size}, sizeof(Piece));
    else
        piece_begin(PATH1, size);
    join(pieces, vu->data[address], first * 16);
    join(pieces, vu->data[0], (size - first) * 16);
}

static bool drawing_card;               /* the drawing thread's */

static void run_pieces(const Command *c)
{
    for (size_t at = 0; at < c->size;) {
        Piece p;
        memcpy(&p, c->data + at, sizeof(p));
        at += sizeof(p);
        switch (p.kind) {
        case PATH1:
            memset(&paths[0], 0, sizeof(paths[0]));
            _mm_setcsr(0x7F80 | 0x8040);        /* rounds like the vertex programs */
            gs_world = true;
            gif_stream(&paths[0], c->data + at, p.qwc, true, 0);
            gs_world = false, gs_highlight = NULL;
            _mm_setcsr(0x1F80);
            break;
        case PATH2: gif_stream(&paths[1], c->data + at, p.qwc, false, 0); break;
        case MASK_PATH3: waiting.masked = true; break;
        case UNMASK_PATH3: waiting.masked = false, waiting_release(false); break;
        case LAMPS: gs_lamps = drawing_card ? gpu_lamps((const void *)(c->data + at)) : 0; break;
        case HIGHLIGHTS: gs_highlight = (const void *)(c->data + at); break;
        case CHAIN_END:
            if (!waiting.masked)
                waiting_release(true);
        }
        at += p.qwc * 16;
    }
}

/* VIF packets */

typedef struct {
    Vu vu;
    unsigned row[4], col[4], mask, mode, cl, wl, base, offset, tops, itops;
    bool second;                        /* the half in use for double buffering */
} Vif;
static Vif vifs[2];

/* Unpacking without masks or added rows, which is nearly all of it. It may read up to 16 bytes at `in`. */
static inline __attribute__((always_inline)) void unpack_plain(Vif *v, const unsigned char *in, unsigned address, unsigned count,
                                                               unsigned skip, int parts, int size, bool is_unsigned)
{
    unsigned wrap = v->vu.words - 1, wl = v->wl;
    for (unsigned i = 0, cycle = 0; i < count; i++, address++, in += parts * (4 >> size)) {
        const __m128i zero = _mm_setzero_si128();
        __m128i d;
        if (size == 0) {
            d = parts > 2 ? _mm_loadu_si128((const __m128i *)in) : _mm_loadl_epi64((const __m128i *)in);
        } else if (size == 1) {
            d = _mm_loadl_epi64((const __m128i *)in);
            d = is_unsigned ? _mm_unpacklo_epi16(d, zero) : _mm_srai_epi32(_mm_unpacklo_epi16(d, d), 16);
        } else {
            d = _mm_loadl_epi64((const __m128i *)in);
            d = _mm_unpacklo_epi8(d, is_unsigned ? zero : d);
            d = is_unsigned ? _mm_unpacklo_epi16(d, zero) : _mm_srai_epi32(_mm_unpacklo_epi16(d, d), 24);
        }
        if (parts == 1) d = _mm_shuffle_epi32(d, 0);
        else if (parts == 2) d = _mm_shuffle_epi32(d, _MM_SHUFFLE(1, 0, 1, 0));
        else if (parts == 3) d = _mm_and_si128(d, _mm_setr_epi32(-1, -1, -1, 0));
        _mm_storeu_si128((__m128i *)v->vu.data[address & wrap], d);
        if (skip && ++cycle == wl)
            cycle = 0, address += skip;
    }
}

static void vif_unpack(Vif *v, unsigned code, const unsigned char *in)
{
    if (!(code >> 28 & 1) && !v->mode && v->wl && v->cl >= v->wl && (code >> 24 & 15) != 15) {
        unsigned n = code >> 16 & 255, at = (code & 0x3FF) + (code >> 15 & 1 ? v->tops : 0), skip = v->cl - v->wl;
        bool is_unsigned = code >> 14 & 1;
        n = n ? n : 256;
        switch (code >> 24 & 15) {
#define UNPACK(FORMAT, PARTS, SIZE) \
        case FORMAT: \
            if (is_unsigned) unpack_plain(v, in, at, n, skip, PARTS, SIZE, true); \
            else unpack_plain(v, in, at, n, skip, PARTS, SIZE, false); \
            return;
        UNPACK(0, 1, 0) UNPACK(1, 1, 1) UNPACK(2, 1, 2) UNPACK(4, 2, 0) UNPACK(5, 2, 1) UNPACK(6, 2, 2)
        UNPACK(8, 3, 0) UNPACK(9, 3, 1) UNPACK(10, 3, 2) UNPACK(12, 4, 0) UNPACK(13, 4, 1) UNPACK(14, 4, 2)
#undef UNPACK
        }
    }
    unsigned format = code >> 24 & 15, count = code >> 16 & 255, address = code & 0x3FF;
    bool masked = code >> 28 & 1, is_unsigned = code >> 14 & 1;
    int parts = (format >> 2) + 1, size = format & 3;       /* 0: 32, 1: 16, 2: 8 bits */
    unsigned step = format == 15 ? 2 : parts * (4 >> size);
    unsigned cl = v->cl, wl = v->wl ? v->wl : 256, cycle = 0;
    if (code >> 15 & 1)
        address += v->tops;
    if (!count)
        count = 256;
    for (unsigned i = 0; i < count; i++) {
        unsigned d[4] = {0}, *out = (unsigned *)v->vu.data[address & (v->vu.words - 1)];
        bool fresh = cl >= wl || cycle < cl;
        if (fresh) {
            if (format == 15) {
                unsigned p = in[0] | in[1] << 8;
                d[0] = (p & 31) << 3, d[1] = (p >> 5 & 31) << 3, d[2] = (p >> 10 & 31) << 3, d[3] = p >> 15 << 7;
            } else {
                for (int k = 0; k < parts; k++) {
                    if (size == 0) memcpy(&d[k], in + k * 4, 4);
                    else if (size == 1) { short s; memcpy(&s, in + k * 2, 2); d[k] = is_unsigned ? (unsigned short)s : (unsigned)s; }
                    else d[k] = is_unsigned ? in[k] : (unsigned)(signed char)in[k];
                }
                if (parts == 1) d[1] = d[2] = d[3] = d[0];
                else if (parts == 2) d[2] = d[0], d[3] = d[1];
            }
            in += step;
        }
        for (int k = 0; k < 4; k++) {
            unsigned m = masked ? v->mask >> ((cycle < 3 ? cycle : 3) * 8 + k * 2) & 3 : 0;
            if (m == 0 && fresh) {
                if (v->mode && format != 15)
                    d[k] += v->row[k];
                if (v->mode == 2)
                    v->row[k] = d[k];
                out[k] = d[k];
            } else if (m == 1 || (m == 0 && !fresh)) out[k] = v->row[k];
            else if (m == 2) out[k] = v->col[cycle < 3 ? cycle : 3];
        }
        address++;
        if (++cycle == wl) {
            cycle = 0;
            if (cl > wl)
                address += cl - wl;
        }
    }
}

static unsigned unpack_size(const Vif *v, unsigned code)
{
    unsigned format = code >> 24 & 15, count = code >> 16 & 255, wl = v->wl ? v->wl : 256;
    unsigned step = format == 15 ? 2 : ((format >> 2) + 1) * (4 >> (format & 3));
    count = count ? count : 256;
    if (v->cl < wl)
        count = v->cl * (count / wl) + (count % wl > v->cl ? v->cl : count % wl);
    return (count * step + 3) & ~3u;
}

static void vif_run(Vif *v, int at)
{
    v->vu.top = v->tops, v->vu.itop = v->itops;
    v->second = !v->second;
    v->tops = v->base + (v->second ? v->offset : 0);
    v->vu.keep_all = gs_far;
    if (v == &vifs[1] && at >= 0) {     /* another program, or the same for another model */
        int word;
        memcpy(&word, &v->vu.data[30][3], 4);
        highlight = word >= LIGHT_HIGHLIGHT && word < LIGHT_HIGHLIGHT + 16 ? word : 0;
        memset(&v->vu.data[30][3], 0, 4);
    }
    if (v == &vifs[0] || !pieces->skip)
        vu_run(&v->vu, at < 0 ? v->vu.pc : (unsigned)at);
}

static void vif_stream(Vif *v, const unsigned char *p, const unsigned char *end)
{
    const unsigned char *start = p;
    while (p + 4 <= end) {
        unsigned code, n;
        memcpy(&code, p, 4);
        p += 4;
        switch (code >> 24 & 0x7F) {
        case 0x00: case 0x07: case 0x10: case 0x11: case 0x13: break;       /* NOP, MARK, FLUSH */
        case 0x06:                      /* mask path 3 */
            piece_begin(code >> 15 & 1 ? MASK_PATH3 : UNMASK_PATH3, 0);
            break;
        case 0x01: v->cl = code & 255, v->wl = code >> 8 & 255; break;
        case 0x02: v->offset = code & 0x3FF, v->second = false, v->tops = v->base; break;
        case 0x03: v->base = code & 0x3FF; break;
        case 0x04: v->itops = code & 0x3FF; break;
        case 0x05: v->mode = code & 3; break;
        case 0x14: case 0x15: vif_run(v, code & 0xFFFF); break;
        case 0x17: vif_run(v, -1); break;
        case 0x20: memcpy(&v->mask, p, 4), p += 4; break;
        case 0x30: memcpy(v->row, p, 16), p += 16; break;
        case 0x31: memcpy(v->col, p, 16), p += 16; break;
        case 0x4A:
            n = code >> 16 & 255, n = n ? n : 256;
            vu_load(&v->vu, code & 0xFFFF, p, n);
            p += n * 8;
            break;
        case 0x50: case 0x51:
            n = code & 0xFFFF, n = n ? n : 65536;
            p = start + ((p - start + 15) & ~15);
            if (n > (end - p) / 16)
                n = (end - p) / 16;
            piece_begin(PATH2, n);
            join(pieces, p, n * 16);
            p += n * 16;
            break;
        default:
            if ((code >> 24 & 0x60) != 0x60)
                platform_fail(__FILE__, __LINE__, "unknown VIF code");
            n = unpack_size(v, code);
            if (n > (size_t)(end - p))
                platform_fail(__FILE__, __LINE__, "VIF data");
            if (v == &vifs[0] || !pieces->skip)
                vif_unpack(v, code, p);
            p += n;
        }
    }
}

/* A DMA chain becomes one block, so packets can cross tags. */
static void join_chain(Command *c, const void *tag, bool with_tags)
{
    const unsigned char *p = tag, *back[2];
    int depth = 0;
    for (int tags = 0;; tags++) {
        unsigned t[4];
        if (tags > 1000000)
            platform_fail(__FILE__, __LINE__, "DMA chain without an end");
        memcpy(t, p, 16);
        const unsigned char *after = p + 16, *address = (const unsigned char *)(uintptr_t)(t[1] & 0x7FFFFFF0), *data = after;
        unsigned qwc = t[0] & 0xFFFF, id = t[0] >> 28 & 7;
        if (id == 0 || id == 3 || id == 4)
            data = address;
        if (with_tags) {
            unsigned pad[4] = {0, 0, t[2], t[3]};       /* two NOPs keep the 16-byte alignment */
            join(c, pad, 16);
        }
        join(c, data, qwc * 16);
        switch (id) {
        case 0: case 7: return;
        case 1: p = after + qwc * 16; break;
        case 2: p = address; break;
        case 3: case 4: p = after; break;
        case 5:
            if (depth == 2)
                platform_fail(__FILE__, __LINE__, "DMA call depth");
            back[depth++] = after + qwc * 16, p = address;
            break;
        case 6:
            if (!depth)
                return;
            p = back[--depth];
        }
    }
}

static int SDLCALL vertex_thread(void *arg)
{
    (void)arg;
    for (;;) {
        Command *c = command_take(&from_game);
        if (c->kind == VIF_CHAIN) {
            pieces = command_begin(&from_vertices, PACKETS, c->skip), pieces->late = c->late;
            vif_stream(&vifs[1], c->data, c->data + c->size);
            piece_begin(CHAIN_END, 0);
        } else {                        /* goes through as it is */
            Command *to = command_begin(&from_vertices, c->kind, c->skip), was = *to;
            *to = *c;
            c->data = was.data, c->room = was.room;
        }
        command_end(&from_vertices);
        command_done(&from_game);
    }
    return 0;
}

static void present(const unsigned char *fields, unsigned qwc);

static unsigned shown;                  /* pictures asked for */
static SDL_AtomicInt pictures;          /* pictures made */
static SDL_Semaphore *picture_done, *rested;

/* A camera is a header, its matrix and the room, a model a header, the lamps, the corners, perhaps
 * which way they face, and the triangles. */
typedef struct { int corners, triangles, kind, facing; } LightHeader;

static void light_read(const unsigned char *p, size_t size)
{
    const unsigned char *end = p + size;
    while (p < end) {
        LightHeader h;
        memcpy(&h, p, sizeof(h));
        p += sizeof(h);
        if (!h.corners) {
            LightRoom room;
            memcpy(&room, p + 64, sizeof(room));
            light_camera((const void *)p, &room);
            p += 64 + sizeof(room);
            continue;
        }
        const unsigned char *corner = p + 7 * 16, *facing = h.facing ? corner + h.corners * 16 : NULL;
        const unsigned char *triangle = corner + h.corners * (h.facing ? 32 : 16);
        light_model(h.kind, (const void *)corner, (const void *)facing, h.corners, (const void *)triangle, h.triangles, (const void *)p);
        p = triangle + ((h.triangles * 6 + 15) & ~15);
    }
}

static int SDLCALL drawing_thread(void *arg)
{
    (void)arg;
    for (;;) {
        Command *c = command_take(&from_vertices);
        gs_skip = c->skip, gs_late = c->late && !drawing_card;
        switch (c->kind) {
        case GIF_SEND: gif_stream(&paths[2], c->data, c->size / 16, false, 0); break;
        case GIF_CHAIN: {
            waiting_release(true);
            unsigned char *data = waiting.data;         /* swap, instead of copying */
            size_t room = waiting.room;
            waiting.data = c->data, waiting.room = c->room, c->data = data, c->room = room;
            waiting.at = 0, waiting.end = c->size / 16;
            if (!waiting.masked)
                waiting_release(true);
            break;
        }
        case PACKETS: run_pieces(c); break;
        case PRESENT:
            present(c->data, c->size / 32);
            SDL_AddAtomicInt(&pictures, 1);
            SDL_SignalSemaphore(picture_done);
            break;
        case LIGHT:
            if (drawing_card && !gs_skip)
                light_read(c->data, c->size);
            break;
        case REST: gs_finish(), SDL_SignalSemaphore(rested); break;
        case VIF_CHAIN: break;
        }
        command_done(&from_vertices);
    }
    return 0;
}

static bool skip_drawing;
void render_skip(bool skip) { skip_drawing = skip; }

CROSS void desktop_gif_send(const void *packet, int qwc)
{
    join(command_begin(&from_game, GIF_SEND, skip_drawing), packet, qwc * 16);
    command_end(&from_game);
}

CROSS void desktop_gif_chain(const void *tag)
{
    join_chain(command_begin(&from_game, GIF_CHAIN, skip_drawing), tag, false);
    command_end(&from_game);
}

/* Enhanced lighting (include/desktop_light.h). The game sends what it drew only after the picture
 * before that is shown, so this waits for the first transfer after it. */
int render_lighting;
static bool camera_known, light_due;
static LightRoom room;
static Command light;                   /* for the picture the game is drawing */

bool render_motion;
CROSS int desktop_motion(void) { return render_motion && render_on_card; }

CROSS int desktop_lighting(void) { return render_lighting && render_on_card && light_works; }

CROSS void desktop_light_room(int map, float minute, const float *level)
{
    room.map = map, room.minute = minute;
    memcpy(room.level, level, sizeof(room.level));
}

CROSS int desktop_light_windows(void) { return light_windows(&room); }

CROSS void desktop_light_camera(const float (*screen)[4])
{
    static float last[4][4];
    if (camera_known && !memcmp(last, screen, sizeof(last)))
        return;
    room.advanced = render_lighting == LIGHTING_ADVANCED;
    camera_known = true;
    memcpy(last, screen, sizeof(last));
    join(&light, &(LightHeader){0}, sizeof(LightHeader)), join(&light, last, sizeof(last)), join(&light, &room, sizeof(room));
}

CROSS void desktop_light_model(int kind, const float (*corner)[4], const float (*facing)[4], int corners, const unsigned short (*triangle)[3], int triangles, const float (*lamp)[4])
{
    static const char pad[16];
    if (corners < 1 || triangles < 1 || light.size > 0x400000)
        return;
    join(&light, &(LightHeader){.corners = corners, .triangles = triangles, .kind = kind, .facing = facing != NULL}, sizeof(LightHeader));
    join(&light, lamp, 7 * 16), join(&light, corner, corners * 16), join(&light, facing ? facing : corner, facing ? corners * 16 : 0);
    join(&light, triangle, triangles * 6);
    join(&light, pad, -(triangles * 6) & 15);
}

static void light_send(void)
{
    if (light.size) {
        join(command_begin(&from_game, LIGHT, skip_drawing), light.data, light.size);
        command_end(&from_game);
    }
    light.size = 0, camera_known = light_due = false;
}

CROSS void desktop_vif_chain(int unit, const void *tag)
{
    static Command vu0;
    if (unit == 0) {                    /* the game reads its results at once */
        vu0.size = 0;
        join_chain(&vu0, tag, true);
        vif_stream(&vifs[0], vu0.data, vu0.data + vu0.size);
        return;
    }
    if (light_due)
        light_send();
    join_chain(command_begin(&from_game, VIF_CHAIN, skip_drawing), tag, true);
    command_end(&from_game);
}

CROSS void desktop_vu0(int address, float *out, float (*in)[4], int count)
{
    Vu *vu = &vifs[0].vu;
    memcpy(vu->vf[15], in, count * 16);
    vu_run(vu, address / 8);
    memcpy(out, vu->vf[31], 16);
}

/* The picture. The PS2 copies the finished frame to the screen's 224 lines, one
 * field at a time. Here both fields are copied and their lines put together. */
static unsigned picture[WIDTH * HEIGHT];
static SDL_AtomicInt use_card;
bool render_on_card;
void render_use_card(bool on) { SDL_SetAtomicInt(&use_card, on); }

static bool left_out;
bool render_left_out(void) { return left_out; }

static SDL_AtomicInt drawn;
int render_count(void) { return SDL_GetAtomicInt(&drawn); }

static void present(const unsigned char *fields, unsigned qwc)
{
    if (gs_skip)
        return;
    left_out = gs_late;
    if (left_out) {                     /* only its settings: the next one paints over all of it */
        gs_skip = true;
        for (int i = 0; i < 2; i++)
            gif_stream(&paths[2], fields + i * qwc * 16, qwc, false, 0);
        gs_next_picture();
        return;
    }
    for (int i = 0; i < 2; i++) {
        gif_stream(&paths[2], fields + i * qwc * 16, qwc, false, 0);
        if (drawing_card) {
            gs_card_field(i);
            continue;
        }
        gs_finish();
        gs_read32(0, WIDTH / 64, WIDTH, HEIGHT / 2, picture + i * WIDTH, WIDTH * 2);
    }
    if (drawing_card)
        gs_card_frame();
    else
        gs_next_picture();
    SDL_AddAtomicInt(&drawn, 1);
    render_on_card = drawing_card;
    drawing_card = SDL_GetAtomicInt(&use_card);
    gs_use_card(drawing_card);
}

CROSS void desktop_present(const void *even, const void *odd, int qwc)
{
    Command *c = command_begin(&from_game, PRESENT, skip_drawing);
    join(c, even, qwc * 16), join(c, odd, qwc * 16);
    command_end(&from_game);
    shown++, light_due = true;
    static int row;                     /* at most three, so the picture still moves */
    late_now = gpu_leave_out && !render_on_card && row < 3;
    row = late_now ? row + 1 : 0;
}

const unsigned *render_picture(int *width, int *height)
{
    *width = WIDTH, *height = HEIGHT;
    while ((unsigned)SDL_GetAtomicInt(&pictures) != shown)
        SDL_WaitSemaphore(picture_done);
    return shown && !render_on_card ? picture : NULL;
}

bool render_draws_on_card(void) { return drawing_card; }

void render_rest(void)
{
    command_begin(&from_game, REST, skip_drawing);
    command_end(&from_game);
    SDL_WaitSemaphore(rested);
}

void render_keep(Keep *k)
{
    for (int i = 0; i < 2; i++) {
        Vif *v = &vifs[i];
        vu_keep(k, &v->vu);
        keep(k, (char *)v + sizeof(v->vu), sizeof(*v) - sizeof(v->vu));
    }
    KEEP(k, drawing_card), gs_use_card(drawing_card);
    KEEP(k, paths), KEEP(k, highlight), KEEP(k, light_due), KEEP(k, room);
    KEEP(k, waiting.at), KEEP(k, waiting.end), KEEP(k, waiting.masked);
    size_t have = waiting.room;
    keep_block(k, (void **)&waiting.data, (size_t)waiting.end * 16, &have);
    waiting.room = have;
    KEEP(k, light.size), KEEP(k, camera_known);
    keep_block(k, (void **)&light.data, light.size, &light.room);
    camera_known = false;               /* the camera is sent again */
    gs_keep(k);
}

static void no_kick(Vu *vu, unsigned address) { (void)vu; (void)address; }

void render_init(void)
{
    gs_init();
    vu_init(&vifs[0].vu, 256, 512, no_kick);
    vu_init(&vifs[1].vu, 1024, 2048, kick);
    from_game.used = SDL_CreateSemaphore(0), from_game.free = SDL_CreateSemaphore(COMMANDS);
    from_vertices.used = SDL_CreateSemaphore(0), from_vertices.free = SDL_CreateSemaphore(COMMANDS);
    picture_done = SDL_CreateSemaphore(0), rested = SDL_CreateSemaphore(0);
    if (!from_game.used || !from_game.free || !from_vertices.used || !from_vertices.free || !picture_done || !rested)
        platform_fail(__FILE__, __LINE__, SDL_GetError());
    SDL_Thread *vertices = SDL_CreateThread(vertex_thread, "vertices", NULL), *drawing = SDL_CreateThread(drawing_thread, "drawing", NULL);
    if (!vertices || !drawing)
        platform_fail(__FILE__, __LINE__, SDL_GetError());
    SDL_DetachThread(vertices), SDL_DetachThread(drawing);
}
