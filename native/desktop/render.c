/* DMA, VIF and GIF packets from the game, and the picture on display. */
#include "render.h"
#include "gs.h"
#include "vu.h"
#include <emmintrin.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum { WIDTH = 512, HEIGHT = 448 };

/* GIF packets */

typedef struct { unsigned left, regs_at, format, count; GsWord regs; float q; } Gif;

static unsigned gif_bits(GsWord w, int at, int n) { return w >> at & ((1u << n) - 1); }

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
    case 4: gs_vertex(d[0] & 0xFFFF, d[1] & 0xFFFF, d[2] >> 4 & 0xFFFFFF, d[3] >> 4 & 255, !(d[3] >> 15 & 1)); break;
    case 5: gs_vertex(d[0] & 0xFFFF, d[1] & 0xFFFF, d[2], -1, !(d[3] >> 15 & 1)); break;
    case 12: case 13: gs_vertex(0, 0, 0, -1, 0); break;
    case 10: gs_register(10, (GsWord)(d[3] >> 4 & 255) << 56); break;
    case 14: gs_register(w1 & 0x7F, w0); break;
    case 15: break;
    default: gs_register(reg, w0); break;
    }
}

/* Read a stream of GIF tags to the end of the data, or with `stop` to the end of
 * a packet. Returns the place reached. */
static unsigned gif_stream(Gif *g, const unsigned char *data, unsigned qwc, bool stop, unsigned wrap, unsigned at)
{
    const unsigned char *base = data;
#define NEXT() (wrap ? base + (at++ % wrap) * 16 : base + at++ * 16)
    unsigned end = at + qwc;
    bool last = false;
    while (at < end) {
        if (!g->left) {
            GsWord t[2];
            if (last && stop)
                return at;
            memcpy(t, NEXT(), 16);
            g->left = gif_bits(t[0], 0, 15), g->format = gif_bits(t[0], 58, 2), g->count = gif_bits(t[0], 60, 4);
            g->count = g->count ? g->count : 16, g->regs = t[1], g->regs_at = 0, g->q = 1.0f;
            last = gif_bits(t[0], 15, 1);
            if (g->left && gif_bits(t[0], 46, 1) && g->format == 0)
                gs_register(0, gif_bits(t[0], 47, 11));
            continue;
        }
        if (g->format == 0) {
            unsigned d[4];
            memcpy(d, NEXT(), 16);
            gif_packed(g, g->regs >> g->regs_at * 4 & 15, d);
            if (++g->regs_at == g->count)
                g->regs_at = 0, g->left--;
        } else if (g->format == 1) {
            GsWord d[2];
            memcpy(d, NEXT(), 16);
            for (int i = 0; i < 2 && g->left; i++) {
                int reg = g->regs >> g->regs_at * 4 & 15;
                if (reg < 14)
                    gs_register(reg, d[i]);
                if (++g->regs_at == g->count)
                    g->regs_at = 0, g->left--;
            }
        } else {
            unsigned n = end - at < g->left ? end - at : g->left;
            if (wrap)
                n = 1;
            gs_image(wrap ? base + (at % wrap) * 16 : base + at * 16, n * 16);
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
        waiting.at = gif_stream(&paths[2], waiting.data, waiting.end - waiting.at, !all, 0, waiting.at);
}

static void kick(Vu *vu, unsigned address)
{
    memset(&paths[0], 0, sizeof(paths[0]));
    gif_stream(&paths[0], (const unsigned char *)vu->data, vu->words, true, vu->words, address);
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
    if (!gs_skip || v == &vifs[0])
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
            waiting.masked = code >> 15 & 1;
            if (!waiting.masked)
                waiting_release(false);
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
            gif_stream(&paths[1], p, n, false, 0, 0);
            p += n * 16;
            break;
        default:
            if ((code >> 24 & 0x60) != 0x60)
                platform_fail(__FILE__, __LINE__, "unknown VIF code");
            n = unpack_size(v, code);
            if (n > (size_t)(end - p))
                platform_fail(__FILE__, __LINE__, "VIF data");
            if (!gs_skip || v == &vifs[0])
                vif_unpack(v, code, p);
            p += n;
        }
    }
}

/* DMA chains, joined into one block so packets can cross tags. */

static unsigned char *joined;
static size_t joined_size, joined_room;

static void join(const void *data, size_t size)
{
    if (joined_size + size + 16 > joined_room) {        /* 16: see unpack_plain */
        joined_room = (joined_size + size) * 2 + 0x10000;
        joined = realloc(joined, joined_room);
    }
    memcpy(joined + joined_size, data, size);
    joined_size += size;
}

static void join_chain(const void *tag, bool with_tags)
{
    const unsigned char *p = tag, *back[2];
    int depth = 0;
    joined_size = 0;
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
            join(pad, 16);
        }
        join(data, qwc * 16);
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

CROSS void desktop_gif_send(const void *packet, int qwc) { gif_stream(&paths[2], packet, qwc, false, 0, 0); }

CROSS void desktop_gif_chain(const void *tag)
{
    join_chain(tag, false);
    waiting_release(true);
    if (waiting.room < joined_size)
        waiting.data = realloc(waiting.data, waiting.room = joined_size);
    memcpy(waiting.data, joined, joined_size);
    waiting.at = 0, waiting.end = joined_size / 16;
    if (!waiting.masked)
        waiting_release(true);
}

CROSS void desktop_vif_chain(int unit, const void *tag)
{
    join_chain(tag, true);
    vif_stream(&vifs[unit], joined, joined + joined_size);
    if (!waiting.masked)
        waiting_release(true);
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
static bool have_picture;

CROSS void desktop_present(const void *even, const void *odd, int qwc)
{
    const void *fields[2] = {even, odd};
    for (int i = 0; i < 2; i++) {
        desktop_gif_send(fields[i], qwc);
        gs_finish();
        gs_read32(0, WIDTH / 64, WIDTH, HEIGHT / 2, picture + i * WIDTH, WIDTH * 2);
    }
    have_picture = true;
}

const unsigned *render_picture(int *width, int *height)
{
    *width = WIDTH, *height = HEIGHT;
    return have_picture ? picture : NULL;
}

static void no_kick(Vu *vu, unsigned address) { (void)vu; (void)address; }

void render_init(void)
{
    gs_init();
    vu_init(&vifs[0].vu, 256, 512, no_kick);
    vu_init(&vifs[1].vu, 1024, 2048, kick);
}
