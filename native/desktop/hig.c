/* Game side: the display and drawing setup of Sony's HiG library, as far as the
 * game uses it. The game reads the resulting packets back into its own drawing
 * environment (gsprim2.c), so their layout and values follow the original. */
#include "platform.h"

typedef unsigned long long u64;
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { u64 lo, hi; } Qword;

CROSS void desktop_gif_send(const void *packet, int qwc);

/* Context 1 registers and the screen clear. Offsets are used by the game. */
typedef struct {
    Qword clear[7];             /* 0x00 tag, TEST, PRIM, RGBAQ, XYZ2, XYZ2, TEST */
    Qword *tag, *data;          /* 0x70 packet with the registers below */
    u64 reg[13];                /* 0x78 in D_001F19C0 order */
    u16 fbp[2];                 /* 0xE0 */
    u16 used;                   /* 0xE4 bit n: reg[n] is sent */
    u8 clear_mode, context;     /* 0xE6 */
    u8 field, half, swap, active, interlace, pad[3];
    Qword packet[14];
} DrawEnv;
_Static_assert(__builtin_offsetof(DrawEnv, fbp) == 0xE0, "game layout");
enum { FRAME, ZBUF, TEX0, TEX1, TEX2, MIP1, MIP2, CLAMP, TEST, ALPHA, XYOFFSET, SCISSOR, FBA };

/* General registers. */
typedef struct {
    Qword *tag, *data;
    u64 *reg;
    int used;                   /* bit n: register D_001F19A8[n] */
    u64 value[20];
    _Alignas(16) Qword packet[21];
} GeneralEnv;

extern u8 D_001F19A8[20], D_001F19C0[13];
DrawEnv *D_001F19D0;
GeneralEnv *D_001F19D4;
static _Alignas(16) DrawEnv draw;
static _Alignas(16) GeneralEnv general;
static int display_state[4];

#define FIELD(v, at, bits, x) ((v) = ((v) & ~(((1ull << (bits)) - 1) << (at))) | (((u64)(x) & ((1ull << (bits)) - 1)) << (at)))

int func_0018AB88(void *mem, int size) { (void)mem; (void)size; return 0; }
int func_0018B0C8(int a, int b, int c) { (void)a; (void)b; (void)c; return 0; }
int func_0018DB48(int base, int size) { (void)base; (void)size; return 0; }
int func_0018E448(int mode) { (void)mode; return 0; }
int func_0018F0D0(int count) { (void)count; return 0; }
int func_0018E3A0(void) { return 0; }
int *func_0018DFB0(void) { return display_state; }
void *func_0018F160(void) { return D_001F19D0; }

static void start_packet(Qword *tag)
{
    tag->lo = 0x1000000000008000ull;            /* EOP, one register: A+D */
    tag->hi = 0xE;
}

/* Build the packet of the registers in use. */
int func_00190950(DrawEnv *d)
{
    int n = 0;
    for (int i = 0; i < 13; i++)
        if (d->used >> i & 1) {
            d->data[n].lo = d->reg[i];
            d->data[n++].hi = D_001F19C0[i];
        }
    FIELD(d->tag->lo, 0, 15, n);
    d->clear[6].lo = d->reg[TEST];
    return 0;
}

int func_0018F648(GeneralEnv *g)
{
    int n = 0;
    for (int i = 0; i < 20; i++)
        if (g->used >> i & 1) {
            g->data[n].lo = g->reg[n];
            g->data[n++].hi = D_001F19A8[i];
        }
    return 0;
}

/* Drawing area: scissor, and the offset that puts its centre at 2048, 2048. */
int func_00190F88(DrawEnv *d, int x, int y, int w, int h, int width)
{
    u16 *sprite0 = (u16 *)&d->clear[4], *sprite1 = (u16 *)&d->clear[5];
    int ofx = (0x800 - x - w / 2) * 16, ofy = (0x800 - y - h / 2) * 16;
    if (width == -2)
        width = (x + w + 63) / 64;
    else if (width == -1)
        width = d->reg[FRAME] >> 16 & 0x3F;
    FIELD(d->reg[XYOFFSET], 0, 16, ofx);
    FIELD(d->reg[XYOFFSET], 32, 16, ofy);
    d->reg[SCISSOR] = 0;
    FIELD(d->reg[SCISSOR], 0, 11, x);
    FIELD(d->reg[SCISSOR], 16, 11, x + w - 1);
    FIELD(d->reg[SCISSOR], 32, 11, y);
    FIELD(d->reg[SCISSOR], 48, 11, y + h - 1);
    FIELD(d->reg[FRAME], 16, 6, width);
    d->used |= 0xC01;
    sprite0[0] = ofx + x * 16, sprite0[1] = ofy + y * 16;
    sprite1[0] = ofx + (x + w) * 16, sprite1[1] = ofy + (y + h) * 16;
    return 0;
}

int func_0018E558(int w, int h)
{
    static const u64 initial[13] = {
        [TEX1] = 0x60, [CLAMP] = 5, [TEST] = 0x50000 | 0x802, [ALPHA] = 0x44 | 0x80ull << 32,
    };
    static const u8 address[7] = {0, 0x47, 0, 1, 5, 5, 0x47};
    DrawEnv *d = &draw;
    GeneralEnv *g = &general;

    *d = (DrawEnv){.used = 0x1F8B, .clear_mode = 4, .active = 1, .swap = 1, .interlace = 1};
    for (int i = 0; i < 13; i++)
        d->reg[i] = initial[i];
    for (int i = 1; i < 7; i++)
        d->clear[i].hi = address[i];
    d->clear[0] = (Qword){0x1000000000008006ull, 0xE};
    d->clear[1].lo = d->clear[6].lo = 0x30000;
    d->clear[2].lo = 6;
    d->clear[3].lo = 0x3F800000ull << 32;
    d->tag = d->packet, d->data = d->packet + 1;
    start_packet(d->tag);
    func_00190F88(d, 0, 0, w, h, -2);
    D_001F19D0 = d;
    func_00190950(d);

    /* Registers with a value other than 0 after the original's set-up. */
    *g = (GeneralEnv){.used = 0x1FF};
    g->tag = g->packet, g->data = g->packet + 1, g->reg = g->value;
    start_packet(g->tag);
    FIELD(g->tag->lo, 0, 15, 9);
    g->value[0] = g->value[8] = 1;
    g->value[6] = 0x7F | 0x8000 | 0x80ull << 32;
    D_001F19D4 = g;
    func_0018F648(g);
    return 0;
}

/* Every display period: send the drawing area and clear it. */
int func_0018E6E8(int half)
{
    DrawEnv *d = D_001F19D0;
    (void)half;
    desktop_gif_send(d->tag, (d->tag->lo & 0x7FFF) + 1);
    if (d->clear_mode)
        desktop_gif_send(d->clear, 7);
    display_state[0] = display_state[0] == 0;
    return 0;
}

int func_00190AD8(DrawEnv *d, int r, int g, int b, int a)
{
    d->clear[3].lo = (u8)r | (u8)g << 8 | (u8)b << 16 | (u64)(u8)a << 24 | 0x3F800000ull << 32;
    return 0;
}

int func_00190B00(DrawEnv *d, int z)
{
    ((int *)&d->clear[4])[1] = z;
    ((int *)&d->clear[5])[1] = z;
    return 0;
}

/* What the clear leaves: 0 nothing, 1 to 3 depth, colour or alpha, 4 clear all. */
int func_00190B10(DrawEnv *d, int mode)
{
    static const u16 fail[4] = {0, 0x1000, 0x2000, 0x3000};
    d->clear_mode = mode;
    if (mode >= 1 && mode <= 3)
        d->clear[1].lo = ((d->clear[1].lo | 1) & ~0x300Eull) | fail[mode];
    else if (mode == 4)
        d->clear[1].lo &= ~1ull;
    if (mode >= 1)
        d->used |= 0x100;
    return 0;
}

int func_00191770(DrawEnv *d, int fbp0, int fbp1, int width, int psm, int mask)
{
    FIELD(d->reg[FRAME], 0, 9, fbp0);
    FIELD(d->reg[FRAME], 16, 6, width);
    FIELD(d->reg[FRAME], 24, 6, psm);
    FIELD(d->reg[FRAME], 32, 32, mask & 1);
    d->fbp[0] = fbp0, d->fbp[1] = fbp1;
    d->used |= 1;
    return 0;
}

int func_001917E0(DrawEnv *d, int zbp, int psm, int mask)
{
    FIELD(d->reg[ZBUF], 0, 9, zbp);
    FIELD(d->reg[ZBUF], 24, 4, psm);
    FIELD(d->reg[ZBUF], 32, 1, mask);
    d->used |= 2;
    return 0;
}

int func_001919F0(DrawEnv *d, int lcm, int mxl, int mmag, int mmin, int mtba, int l, int k)
{
    d->reg[TEX1] = 0;
    FIELD(d->reg[TEX1], 0, 1, lcm);
    FIELD(d->reg[TEX1], 2, 3, mxl);
    FIELD(d->reg[TEX1], 5, 1, mmag);
    FIELD(d->reg[TEX1], 6, 3, mmin);
    FIELD(d->reg[TEX1], 9, 1, mtba);
    FIELD(d->reg[TEX1], 19, 2, l);
    FIELD(d->reg[TEX1], 32, 12, k);
    d->used |= 8;
    return 0;
}

int func_00191C68(DrawEnv *d, int wms, int wmt, int minu, int maxu, int minv, int maxv)
{
    d->reg[CLAMP] = 0;
    FIELD(d->reg[CLAMP], 0, 2, wms);
    FIELD(d->reg[CLAMP], 2, 2, wmt);
    FIELD(d->reg[CLAMP], 4, 10, minu);
    FIELD(d->reg[CLAMP], 14, 10, maxu);
    FIELD(d->reg[CLAMP], 24, 10, minv);
    FIELD(d->reg[CLAMP], 34, 10, maxv);
    d->used |= 0x80;
    return 0;
}

int func_00191D20(DrawEnv *d, int ate, int atst, int aref, int afail, int date, int datm, int zte, int ztst)
{
    d->reg[TEST] = 0;
    FIELD(d->reg[TEST], 0, 1, ate);
    FIELD(d->reg[TEST], 1, 3, atst);
    FIELD(d->reg[TEST], 4, 8, aref);
    FIELD(d->reg[TEST], 12, 2, afail);
    FIELD(d->reg[TEST], 14, 1, date);
    FIELD(d->reg[TEST], 15, 1, datm);
    FIELD(d->reg[TEST], 16, 1, zte);
    FIELD(d->reg[TEST], 17, 2, ztst);
    d->used |= 0x100;
    return 0;
}

int func_00191DE8(DrawEnv *d, int a, int b, int c, int dd, int fix)
{
    d->reg[ALPHA] = (a & 3) | (b & 3) << 2 | (c & 3) << 4 | (dd & 3) << 6 | (u64)(u8)fix << 32;
    d->used |= 0x200;
    return 0;
}

/* The general registers: FOGCOL, TEXA, PRMODE, PRMODECONT, DIMX, DTHE. */
static u64 *general_reg(GeneralEnv *g, int bit)
{
    int n = 0;
    if (!(g->used >> bit & 1))
        platform_fail(__FILE__, __LINE__, "register in use");
    for (int i = 0; i < bit; i++)
        n += g->used >> i & 1;
    return &g->reg[n];
}

int func_001922E8(GeneralEnv *g, int r, int gr, int b)
{
    *general_reg(g, 4) = (u8)r | (u8)gr << 8 | (u8)b << 16;
    return 0;
}

int func_001923C8(GeneralEnv *g, int ta0, int aem, int ta1)
{
    *general_reg(g, 6) = (u8)ta0 | (aem & 1) << 15 | (u64)(u8)ta1 << 32;
    return 0;
}

int func_00192448(GeneralEnv *g, int iip, int tme, int fge, int abe, int aa1, int fst, int ctxt, int fix)
{
    *general_reg(g, 7) = (iip & 1) << 3 | (tme & 1) << 4 | (fge & 1) << 5 | (abe & 1) << 6 |
        (aa1 & 1) << 7 | (fst & 1) << 8 | (ctxt & 1) << 9 | (fix & 1) << 10;
    return 0;
}

int func_00192590(GeneralEnv *g, int ac)
{
    FIELD(*general_reg(g, 8), 0, 1, ac);
    return 0;
}

int func_00191F38(GeneralEnv *g, const int *dm)
{
    u64 v = 0;
    for (int i = 0; i < 16; i++)
        v |= (u64)(dm[i] & 7) << i * 4;
    *general_reg(g, 1) = v;
    return 0;
}

int func_00192210(GeneralEnv *g, int on)
{
    FIELD(*general_reg(g, 2), 0, 1, on);
    return 0;
}

/* Texture memory in 64-byte units: whole pages, or whole blocks. */
static int texture_size(int w, int h, int psm, int page)
{
    int pw, ph, per;
    switch (psm) {
    case 0x00: case 0x01: case 0x1B: case 0x24: case 0x2C: case 0x30: case 0x31:
        pw = 64, ph = 32, per = 1;
        break;
    case 0x02: case 0x0A: case 0x32: case 0x3A:
        pw = 64, ph = 64, per = 2;
        break;
    case 0x13:
        pw = 128, ph = 64, per = 4;
        break;
    case 0x14:
        pw = 128, ph = 128, per = 8;
        break;
    default:
        return 0;
    }
    if (!page)
        pw /= 8, ph /= per == 1 || per == 4 ? 4 : 8;
    return (unsigned)((w + pw - 1) / pw * pw) * ((h + ph - 1) / ph * ph) / per;
}

int func_0018EB40(int w, int h, int psm) { return texture_size(w, h, psm, 1); }
int func_0018EA88(int w, int h, int psm) { return texture_size(w, h, psm, 0); }
