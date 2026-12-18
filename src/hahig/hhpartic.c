#include "common.h"

#include "hh_assert.h"
#include "hahig/hhobject.h"

#ifndef NULL
#define NULL 0
#endif

/* Particles: n emitters, each with a trail of len+1 points, drawn as textured quads (mode 0)
 * or lines (mode 1). Also the engine's random numbers (a subtractive generator) and the
 * task context switch (hand-written, setjmp/longjmp style). */
#define HHPA_OBJTYPE 0x4150

/* An assert whose expression text differs from the code (the original's field names). */
/* The quad builder emits the file name shared with the assembly routines. */
extern const char D_00202CF0[];                                 /* "../hahig/hhpartic.c" */
#define HH_ASSERTMSG_S(e, str, msg) \
    ((e) ? 0 : (D_00215848 = str, D_00215844 = __FUNCTION__, D_0021583C = D_00202CF0, \
                D_00215840 = __LINE__, func_00134B58 msg))

typedef struct HHPaVec {
    float v[4];
} HHPaVec;

/* A particle: its velocity, then a trail of points (the head first) with their vertex records
 * in each frame buffer's packet. */
typedef struct HHParticleEmitter {
    float vel[4];                   /* +0x00 */
    HHPaVec pos[8];                 /* +0x10 */
    float *points[2][8];            /* +0x90 vertex records by buffer and trail point */
    int trail[8];                   /* +0xD0 point is valid */
    int iF0;                        /* +0xF0 frames left (0: free) */
    int iF4;                        /* +0xF4 life */
    int padF8[2];
} HHParticleEmitter;                /* 0x100 */

typedef struct HHParticle {
    int num;                        /* +0x00 emitters */
    int i04;
    int i08;
    int i0C;
    float f10, f14, f18, f1C, f20;
    int active;                     /* +0x24 */
    float f28;
    float f2C;                      /* +0x2C emission accumulator */
    float f30;
    int len;                        /* +0x34 trail length */
    int i38;
    int i3C;
    int i40;
    float f44, f48;
    int i4C;
    int i50;
    void *mat;                      /* +0x54 material */
    char *pktbuf[2];                /* +0x58 */
    int i60;
    int mode;                       /* +0x64 0: quads, 1: lines */
    int pad68[2];
    HHParticleEmitter emit[1];      /* +0x70 */
} HHParticle;

typedef struct HHTexImage {
    char pad0[0x10];
    unsigned int reg[4][4];         /* +0x10 GS A+D data: TEX0, TEX1, CLAMP, MIPTBP */
} HHTexImage;

typedef struct HHTex {
    HHTexImage *img;
} HHTex;

typedef struct HHMaterial {
    char pad0[0x134];
    HHTex *tex;                     /* +0x134 */
    int blend;                      /* +0x138 2: additive */
} HHMaterial;

typedef struct HHSceneLights {
    HHObject *camera;
} HHSceneLights;

extern void *func_0014A420(int size);                           /* malloc */
extern void func_0014A530(void *p);                             /* free */
extern HHObject *hhObjectCreate(void);
extern void hhObjectDrawPrioSet(HHObject *self, int prio);
extern void func_00122820(HHObject *obj, void *draw);           /* draw callback set */
extern void func_00122880(HHObject *self, void *update);        /* update callback set */
extern void func_00120FF8(int type, void *msg, void *lookup);   /* register object class */
extern void *func_00133C10(void);                               /* material create */
extern void func_00133C78(void *mat);                           /* material release */
extern void func_00133E08(void *mat, int mode);
extern void func_00134038(void *mat, unsigned int color);
extern float (*func_00121C00(void *obj))[4];                    /* object world matrix */
extern float (*func_00111B20(HHObject *camera))[4];             /* camera world-to-screen matrix */
extern HHSceneLights *func_00139138(void);
extern void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2); /* sceVu0MulMatrix */
extern void sceVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1); /* sceVu0ApplyMatrix */
static inline void hhVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2) { sceVu0MulMatrix(m0, m1, m2); }
static inline void hhVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1) { sceVu0ApplyMatrix(v0, m, v1); }
extern int D_002C7788;                                          /* mesh table count */
extern void func_001051D0(const char *file, int line, const char *expr);
/* The draw asserts reuse the strings of the line draw (assembly) before them. */
extern const char D_00202D68[];                                 /* "pd != NULL" */
extern const char D_00202D78[];                                 /* "self->objtype == HHPA_OBJTYPE" */
extern const char D_00202D98[];                                 /* "HahiGParticleDraw" */
#define HHPA_ASSERT(e, str) ((e) ? (void)0 : func_001051D0(D_00202CF0, __LINE__, str))
extern int D_00215828;                                          /* frame parity (0/1) */
extern char D_00333870[];
extern void func_0010A500(HHTexImage *img);                     /* texture upload */
extern int func_001099D8(void);
extern void func_00109130(void);
extern void func_0013F9C8(void *gs, int a, int b, int c, int d, int e);
extern void func_0013FC20(void *gs, int a, int b, int on);
extern void func_0013FAD8(void *gs, int a, int b, int c, int d, int e, int f, int g, int h);
extern void func_00109490(unsigned int *chain);                 /* DMA kick */
extern float (*func_00111B38(HHObject *camera))[4];             /* camera world->clip matrix */
extern float func_00112FF8(HHObject *camera);
extern void func_0012E410(const char *name);                    /* profile begin */
extern void func_0012E5E0(const char *name);                    /* profile end */
extern void sceVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);  /* sceVu0CopyMatrix */
extern void sceVu0UnitMatrix(sceVu0FMATRIX m);                     /* sceVu0UnitMatrix */
static inline void hhVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1) { sceVu0CopyMatrix(m0, m1); }
static inline void hhVu0UnitMatrix(sceVu0FMATRIX m) { sceVu0UnitMatrix(m); }

void func_00139280(HHObject *self);                             /* quad packet create */
void hh_particle_line_packet_create(HHObject *self);
void func_00139AD8(HHObject *self, int type, short **cursor);
void func_00139C88(HHObject *self, void *work);                 /* update */
void func_0013A600(HHObject *self, void *work);                 /* update (lines) */
HHObject *func_0013ADF0(HHObject *self, int msg, short *param);
void func_0013B1D8(HHObject *self, void *work);                 /* draw (lines) */
void func_0013B450(HHObject *self, void *work);                 /* draw */
void hh_particle_init(HHObject *self, int num, int len, int mode);
void *func_0013BB10(HHObject *self);

typedef unsigned long u_long;   /* EE: 64-bit */
typedef struct {
    u_long NLOOP:15; u_long EOP:1; u_long pad16:16; u_long id:14; u_long PRE:1;
    u_long PRIM:11; u_long FLG:2; u_long NREG:4; u_long REGS0:4; u_long REGS1:4;
    u_long REGS2:4; u_long REGS3:4; u_long REGS4:4; u_long REGS5:4; u_long REGS6:4;
    u_long REGS7:4; u_long REGS8:4; u_long REGS9:4; u_long REGS10:4; u_long REGS11:4;
    u_long REGS12:4; u_long REGS13:4; u_long REGS14:4; u_long REGS15:4;
} sceGifTag;

extern unsigned int D_001D83A0[4];                              /* A+D GIF tag (quads) */
extern sceGifTag D_001D83B0;                                    /* quad vertex GIF tag */
extern char D_001C9420[];                                       /* VU1 microprogram DMA chain */

/* An assert in a function whose __FUNCTION__ differs from its C name (the original copied the
 * mesh packet builder). */
#define HH_ASSERTMSG_F(e, fn, msg) \
    ((e) ? 0 : (D_00215848 = #e, D_00215844 = fn, D_0021583C = __FILE__, \
                D_00215840 = __LINE__, func_00134B58 msg))

/* EE packet words hold either command bits or a 32-bit chain address. */
typedef union HHPacketWord {
    unsigned int bits;
    const void *address;
} HHPacketWord;

static inline unsigned int *hh_particle_put_word(unsigned int *dp, HHPacketWord value)
{
    unsigned int word;

    __builtin_memcpy(&word, &value, sizeof(word));
    *dp = word;
    return dp + 1;
}

static inline unsigned int *hh_particle_put_command(unsigned int *dp, unsigned int command)
{
    HHPacketWord value;

    value.bits = command;
    return hh_particle_put_word(dp, value);
}

static inline void hh_particle_set_point(HHParticle *pd, int k, int buffer, int trailSize, float *point)
{
    pd->emit[k / trailSize].points[buffer][k % trailSize] = point;
}

/* Build the quad packet for both frame buffers: matrices, texture registers, then trail
 * points in blocks of 52, four quadwords each. Save each vertex record on its emitter. */
void func_00139280(HHObject *self)
{
    HHParticle *pd = self->work;
    unsigned int *dp;
    float *fp;
    HHPacketWord chain;
    int i1, j, k, num;
    int blk;
    float c = 255.0f;

    for (i1 = 0; i1 < 2; i1++) {
        chain.address = D_001C9420;
        dp = (unsigned int *)pd->pktbuf[i1];
        dp = hh_particle_put_command(dp, 0x10000013);
        dp = hh_particle_put_command(dp, 0);
        dp = hh_particle_put_command(dp, 0x03000018);
        dp = hh_particle_put_command(dp, 0x6C130000);
        dp += 48;               /* world, world-to-screen and clip matrices (filled by the draw) */
        dp = hh_particle_put_command(dp, 0);
        dp = hh_particle_put_command(dp, 0);
        dp = hh_particle_put_command(dp, 0);
        dp = hh_particle_put_command(dp, 0x18);
        ((float *)dp)[0] = 1.0f;
        ((float *)dp)[1] = 1.0f;
        dp += 2;
        dp = hh_particle_put_command(dp, 1);
        dp = hh_particle_put_command(dp, 0xD2);
        __builtin_memcpy(dp, D_001D83A0, 16);
        dp += 4;
        ((float *)dp)[0] = c;
        ((float *)dp)[1] = c;
        ((float *)dp)[2] = c;
        ((float *)dp)[3] = 128.0f;
        dp += 16;               /* colour, then texture registers (filled by the draw) */
        dp = hh_particle_put_command(dp, 0x50000000);
        dp = hh_particle_put_word(dp, chain);
        dp = hh_particle_put_command(dp, 0);
        dp = hh_particle_put_command(dp, 0);
        dp = hh_particle_put_command(dp, 0x10000000);
        dp = hh_particle_put_command(dp, 0);
        dp = hh_particle_put_command(dp, 0x020001F4);
        dp = hh_particle_put_command(dp, 0x14000000);
        k = 0;
        for (j = 0; j < (pd->num * (pd->len + 1) + 0x33) / 0x34; j++) {
            blk = 0x34;
            num = pd->len * pd->num + pd->num - j * 0x34;
            if (num > 0x34)
                num = blk;
            dp = hh_particle_put_command(dp, 0x10000000 | (num * 4 + 1));
            *dp++ = 0;
            *dp++ = 0;
            dp = hh_particle_put_command(dp, ((num * 4 + 1) << 16) | 0x6C008000);
            D_001D83B0.NLOOP = num;
            __builtin_memcpy(dp, &D_001D83B0, 16);
            dp += 4;
            if (num > 0) {
                do {
                    fp = (float *)dp;
                    hh_particle_set_point(pd, k, i1, pd->len + 1, fp);
                    k++;
                    fp[0] = 0;
                    fp[1] = 0;
                    fp[2] = 0;
                    fp[3] = 0;
                    fp[4] = 0.049999998f;
                    fp[5] = 0.049999998f;
                    fp[6] = 0;
                    fp[7] = 0;
                    dp += 8;
                    *dp++ = 0;
                    *dp++ = 0;
                    dp = hh_particle_put_command(dp, 1);
                    *dp++ = 0;
                    dp = hh_particle_put_command(dp, 0x400);
                    dp = hh_particle_put_command(dp, 0x400);
                    dp = hh_particle_put_command(dp, 1);
                    *dp++ = 0;
                } while (--num);
            }
            if (j == (pd->num * (pd->len + 1) + 0x33) / blk - 1)
                *dp++ = 0x60000000;
            else
                *dp++ = 0x10000000;
            *dp++ = 0;
            *dp++ = 0;
            *dp++ = 0x17000000;
        }
#line 300
        HH_ASSERTMSG_F(i1==1 || dp==pd->pktbuf[1], "hh_particle_mesh_packet_create",
                       ("確保されたパケットバッファのサイズが違います"));
    }
}

extern unsigned int D_001D83C0[4];                              /* A+D GIF tag (lines) */
extern sceGifTag D_001D83D0;                                    /* line vertex GIF tag */
extern char D_001D1030[];                                       /* VU1 microprogram DMA chain (lines) */

/* The line version: blocks hold whole trails (at most 122 points), two quadwords a point. */
void hh_particle_line_packet_create(HHObject *self)
{
    HHParticle *pd = self->work;
    unsigned int *dp;
    float *fp;
    HHPacketWord chain;
    int i1, j, k, num;
    int blk;
    float c = 255.0f;

    blk = 0x7A / (pd->len + 1) * (pd->len + 1);
    for (i1 = 0; i1 < 2; i1++) {
        dp = (unsigned int *)pd->pktbuf[i1];
        dp = hh_particle_put_command(dp, 0x10000013);
        *dp++ = 0;
        dp = hh_particle_put_command(dp, 0x03000018);
        dp = hh_particle_put_command(dp, 0x6C130000);
        dp += 48;               /* world, world-to-screen and clip matrices (filled by the draw) */
        *dp++ = 0;
        *dp++ = 0;
        *dp++ = 0;
        dp = hh_particle_put_command(dp, 0x18);
        ((float *)dp)[0] = 1.0f;
        ((float *)dp)[1] = 1.0f;
        dp += 2;
        dp = hh_particle_put_command(dp, 1);
        dp = hh_particle_put_command(dp, 0xF6);
        __builtin_memcpy(dp, D_001D83C0, 16);
        dp += 4;
        ((float *)dp)[0] = c;
        ((float *)dp)[1] = c;
        ((float *)dp)[2] = c;
        ((float *)dp)[3] = 128.0f;
        dp += 14;
        *dp += pd->len + 1;
        dp += 2;
        dp = hh_particle_put_command(dp, 0x50000000);
        chain.address = D_001D1030;
        dp = hh_particle_put_word(dp, chain);
        *dp++ = 0;
        *dp++ = 0;
        dp = hh_particle_put_command(dp, 0x10000000);
        *dp++ = 0;
        dp = hh_particle_put_command(dp, 0x020001F4);
        dp = hh_particle_put_command(dp, 0x14000000);
        k = 0;
        for (j = 0; j < (pd->num * (pd->len + 1) + blk - 1) / blk; j++) {
            num = pd->len * pd->num + pd->num - j * blk;
            if (num > blk)
                num = blk;
            dp = hh_particle_put_command(dp, 0x10000000 | (num * 2 + 1));
            *dp++ = 0;
            *dp++ = 0;
            dp = hh_particle_put_command(dp, ((num * 2 + 1) << 16) | 0x6C008000);
            D_001D83D0.NLOOP = num;
            __builtin_memcpy(dp, &D_001D83D0, 16);
            dp += 4;
            if (num > 0) {
                int trailSize = pd->len + 1;

                do {
                    fp = (float *)dp;
                    hh_particle_set_point(pd, k, i1, trailSize, fp);
                    k++;
                    fp[0] = 0;
                    fp[1] = 0;
                    fp[2] = 0;
                    fp[3] = 0;
                    fp[4] = 255.0f;
                    fp[5] = 255.0f;
                    fp[6] = 255.0f;
                    fp[7] = 128.0f;
                    dp += 8;
                } while (--num);
            }
            if (j == (pd->num * (pd->len + 1) + 0x79) / 0x7A - 1)
                *dp++ = 0x60000000;
            else
                *dp++ = 0x10000000;
            *dp++ = 0;
            *dp++ = 0;
            *dp++ = 0x17000000;
        }
#line 475
        HH_ASSERTMSG(i1==1 || dp==pd->pktbuf[1], ("確保されたパケットバッファのサイズが違います"));
    }
}

extern int func_00127708(HHObject *self);                       /* motion flags */
void func_0013BA60(HHObject *self);
void func_0013BA70(HHObject *self, int n);

/* Emission track (0x3A): keys {frame, count}; 0x7FFF stops the emitter. */
void func_00139AD8(HHObject *self, int type, short **cursor)
{
    HHParticle *pd = self->work;
    short *key = *cursor;
    HHMotionData *m = self->motion;
    int moved = 0;
    int frame = m->frame.part.whole;
    short *p, *q;
    int next, f;
    long two = 2;               /* the stride, kept in a register */
    short nx;

    q = key;
    if (frame < key[0]) {
        do {
            p = q - (int)two;
            q = p;
            moved = 1;
        } while (m->frame.part.whole < p[0]);
        key = p;
        *cursor = key;
    }
    {
        short *s = key, *t;     /* the forward loop's own key copy, made before the tests */

        next = key[2];
        f = ((short *)&m->frame)[1];
        if (f >= next) {
            if (next != m->clip->end) {
                moved = 1;
                do {
                    t = s + (int)two;
                    nx = t[(int)two];
                    next = nx;
                    s = t;
                    do {        /* the empty loop orders the cursor store after the key copy */
                        *cursor = t;
                    } while (0);
                } while (((short *)&m->frame)[1] >= next && next != m->clip->end);
                key = t;
            }
        }
    }
    if (key[1] == 0x7FFF || !(func_00127708(self) & 1)) {
        func_0013BA60(self);
        return;
    }
    if (!moved && pd->active)
        return;
    if (func_00127708(self) & 1) {
        func_0013BA70(self, (*cursor)[1]);
        return;
    }
    if (((HHParticle *)self->work)->i38 != 0)
        return;
    func_0013BA70(self, (*cursor)[1]);
}

/* Angle (pi/32768 units, wrapped to 16 bits) in radians; an inline keeps each 0x8000 an immediate. */
static inline float hh_pa_angle(int a)
{
    return (float)(((a + 0x8000) & 0xFFFF) - 0x8000) * 3.1415927f / 32768.0f;
}

typedef struct HHPaCell { short x, y, w, h; } HHPaCell;
typedef struct HHPaTex { char pad0[0x28]; int ncells; } HHPaTex;

extern HHObject *func_001234C8(HHObject *self);                 /* parent */
extern void func_001239F8(HHObject *self, sceVu0FMATRIX m);     /* world matrix */
extern void func_00130FC0(void *tex, HHPaCell *r, int i);       /* texture cell */
extern void sceVu0CopyVector(float *v0, float *v1);                /* sceVu0CopyVector */
extern void sceVu0AddVector(float *v0, float *v1, float *v2);     /* sceVu0AddVector */
extern float func_001B51E8(float x);                            /* sinf */
extern float func_001B5010(float x);                            /* cosf */
extern sceVu0FMATRIX D_002C5E10;
static inline void hhVu0CopyVector(float *v0, float *v1) { sceVu0CopyVector(v0, v1); }
static inline void hhVu0AddVector(float *v0, float *v1, float *v2) { sceVu0AddVector(v0, v1, v2); }

#define HHPA_UV(p, c)                                                                             \
    (((int *)(p))[8] = (c).x * 16 + 16, ((int *)(p))[9] = (c).y * 16 + 16,                       \
     ((int *)(p))[12] = ((c).x + (c).w) * 16, ((int *)(p))[13] = ((c).y + (c).h) * 16)

/* Update (quads): age every live particle (shift its trail, move the head, fade), then emit
 * f28 new ones a frame in the object's world matrix, with random life, direction and speed. */
void func_00139C88(HHObject *self, void *work)
{
    HHParticle *pd = self->work;
    HHParticleEmitter *e, *p;
    int parity = D_00215828;
    HHPaTex *tex = ((HHMaterial *)func_0013BB10(self))->tex;
    float scale = self->scale[0];
    HHPaCell cell;
    float fade, speed, v;
    int i, n, k;
    unsigned short a, b;

    if (func_001234C8(self) != NULL)
        scale *= func_001234C8(self)->scale[0];
    for (i = 0; i <= pd->i04; i++) {
        if (pd->emit[i].iF0 == 0)
            continue;
        e = &pd->emit[i];
        fade = (float)e->iF0 / (float)e->iF4;
        func_00130FC0(tex, &cell, (1.0f - fade) * tex->ncells);
        if (pd->i4C == 0)
            fade = 1.0f;
        for (n = pd->len; n > 0; n--) {
            e->pos[n] = e->pos[n - 1];
            e->trail[n] = e->trail[n - 1];
            hhVu0CopyVector(e->points[parity][n], e->pos[n].v);
            e->points[parity][n][3] = fade * (pd->len - n + 1) / (pd->len + 1) * e->trail[n];
            HHPA_UV(e->points[parity][n], cell);
        }
        p = &pd->emit[i];
        hhVu0AddVector(pd->emit[i].pos[0].v, pd->emit[i].pos[0].v, p->vel);
        p->vel[1] -= pd->f30 * scale;
        hhVu0CopyVector(e->points[parity][0], e->pos[0].v);
        HHPA_UV(e->points[parity][0], cell);
        e->points[parity][0][3] = fade * e->trail[0];
        if (--p->iF0 == 0) {
            for (n = 0; n < pd->len + 1; n++) {
                e->trail[n] = 0;
                e->points[0][n][3] = 0;
                e->points[1][n][3] = 0;
            }
            if (i < pd->i08)
                pd->i08 = i;
            pd->i38--;
        }
    }
    if (pd->i40 > 0) {
        func_00130FC0(tex, &cell, 0);
        func_001239F8(self, D_002C5E10);
        pd->f2C += pd->f28;
        while (pd->f2C >= 1.0f) {
            pd->f2C -= 1.0f;
            for (n = pd->i08; n < pd->num; n++) {
                if (pd->emit[n].iF0 != 0)
                    continue;
                e = &pd->emit[n];
                hhVu0CopyVector(e->pos[0].v, D_002C5E10[3]);
                e->trail[0] = 1;
                {
                    int r = func_0013BFA8(2000);

                    e->iF0 = e->iF4 = pd->i0C * (1.0 - pd->f10 + r * pd->f10 / 1000.0f);
                }
                a = func_0013BFA8(pd->i50) - pd->i50 / 2;
                b = func_0013BFA8(pd->i50) - pd->i50 / 2;
                {
                    int r = func_0013BFA8(2000);

                    speed = scale * pd->f14 * (1.0 - pd->f18 + r * pd->f18 / 1000.0f);
                }
                e->vel[0] = func_001B51E8(hh_pa_angle(a));
                e->vel[1] = func_001B5010(hh_pa_angle(a)) * func_001B51E8(hh_pa_angle(b));
                e->vel[2] = func_001B5010(hh_pa_angle(a)) * func_001B5010(hh_pa_angle(b));
                e->vel[3] = 0;
                hhVu0ApplyMatrix(e->vel, D_002C5E10, e->vel);
                e->vel[1] -= pd->f30 * func_0013BFA8(1000) / 1000.0f;
                {
                    int r = func_0013BFA8(2000);

                    v = pd->f44 * (1.0 - pd->f48 + r * pd->f48 / 1000.0f);
                }
                {
                    float t = func_0013BFA8(1000) / 1000.0;

                    e->pos[0].v[0] += e->vel[0] * v + e->vel[0] * t * speed;
                    e->pos[0].v[1] += e->vel[1] * v + e->vel[0] * t * speed;
                    e->pos[0].v[2] += e->vel[2] * v + e->vel[0] * t * speed;
                }
                e->vel[0] *= speed;
                e->vel[1] *= speed;
                e->vel[2] *= speed;
                hhVu0CopyVector(e->points[parity][0], e->pos[0].v);
                {
                    int r = func_0013BFA8(2000);

                    e->points[0][0][4] = scale * pd->f1C * (1.0 - pd->f20 + r * pd->f20 / 1000.0f);
                }
                HHPA_UV(e->points[0][0], cell);
                for (k = 0; k < pd->len + 1; k++) {
                    e->points[0][k][4] = e->points[0][0][4];
                    e->points[0][k][5] = e->points[0][0][4];
                    e->points[1][k][4] = e->points[0][0][4];
                    e->points[1][k][5] = e->points[0][0][4];
                    e->points[0][k][8] = e->points[0][0][8];
                    e->points[0][k][9] = e->points[0][0][9];
                    e->points[0][k][12] = e->points[0][0][12];
                    e->points[0][k][13] = e->points[0][0][13];
                    e->points[1][k][8] = e->points[0][0][8];
                    e->points[1][k][9] = e->points[0][0][9];
                    e->points[1][k][12] = e->points[0][0][12];
                    e->points[1][k][13] = e->points[0][0][13];
                }
                pd->i08 = n;
                if (pd->i04 < n)
                    pd->i04 = n;
                pd->i38++;
                break;
            }
        }
    }
    if (pd->i3C > 0)
        pd->i40--;
}

extern sceVu0FMATRIX D_002C5E50;

/* Put a new particle's whole trail at its head. */
#define HHPA_TRAIL_TO_HEAD(e, len)                                                                \
    do {                                                                                          \
        int n;                                                                                    \
                                                                                                  \
        for (n = (len); n > 0; n--) {                                                             \
            hhVu0CopyVector((e)->points[0][n], (e)->pos[0].v);                                    \
            hhVu0CopyVector((e)->points[1][n], (e)->pos[0].v);                                    \
            hhVu0CopyVector((e)->pos[n].v, (e)->pos[0].v);                                        \
        }                                                                                         \
    } while (0)

/* Update (lines): as the quad update, without scale or texture coordinates; the colour alpha
 * is word 7 of a vertex, and a new particle's whole trail starts at its head. */
void func_0013A600(HHObject *self, void *work)
{
    int parity = D_00215828;
    HHParticle *pd = self->work;
    HHPaTex *tex = ((HHMaterial *)func_0013BB10(self))->tex;
    HHPaCell cell;
    float fade, speed, v;
    HHParticleEmitter *e, *p;
    int i, n;
    unsigned short a, b;

    for (i = 0; i <= pd->i04; i++) {
        if (pd->emit[i].iF0 == 0)
            continue;
        e = &pd->emit[i];
        fade = (float)e->iF0 / (float)e->iF4;
        func_00130FC0(tex, &cell, (1.0f - fade) * tex->ncells);
        if (pd->i4C == 0)
            fade = 1.0f;
        for (n = pd->len; n > 0; n--) {
            e->pos[n] = e->pos[n - 1];
            e->trail[n] = e->trail[n - 1];
            hhVu0CopyVector(e->points[parity][n], e->pos[n].v);
            e->points[parity][n][7] = fade * (pd->len - n + 1) / (pd->len + 1) * e->trail[n] * 128.0f;
        }
        p = &pd->emit[i];
        hhVu0AddVector(pd->emit[i].pos[0].v, pd->emit[i].pos[0].v, p->vel);
        p->vel[1] -= pd->f30;
        hhVu0CopyVector(e->points[parity][0], e->pos[0].v);
        e->points[parity][0][7] = fade * e->trail[0] * 128.0f;
        if (--p->iF0 == 0) {
            for (n = 0; n < pd->len + 1; n++) {
                e->trail[n] = 0;
                e->points[0][n][3] = 0;
                e->points[1][n][3] = 0;
            }
            if (i < pd->i08)
                pd->i08 = i;
            pd->i38--;
        }
    }
    if (pd->i40 > 0) {
        func_00130FC0(tex, &cell, 0);
        func_001239F8(self, D_002C5E50);
        pd->f2C += pd->f28;
        while (pd->f2C >= 1.0f) {
            pd->f2C -= 1.0f;
            for (n = pd->i08; n < pd->num; n++) {
                if (pd->emit[n].iF0 != 0)
                    continue;
                e = &pd->emit[n];
                hhVu0CopyVector(e->pos[0].v, D_002C5E50[3]);
                e->trail[0] = 1;
                {
                    int r = func_0013BFA8(2000);

                    e->iF0 = e->iF4 = pd->i0C * (1.0 - pd->f10 + r * pd->f10 / 1000.0f);
                }
                a = func_0013BFA8(pd->i50) - pd->i50 / 2;
                b = func_0013BFA8(pd->i50) - pd->i50 / 2;
                {
                    int r = func_0013BFA8(2000);

                    speed = pd->f14 * (1.0 - pd->f18 + r * pd->f18 / 1000.0f);
                }
                e->vel[0] = func_001B51E8(hh_pa_angle(a));
                e->vel[1] = func_001B5010(hh_pa_angle(a)) * func_001B51E8(hh_pa_angle(b));
                e->vel[2] = func_001B5010(hh_pa_angle(a)) * func_001B5010(hh_pa_angle(b));
                e->vel[3] = 0;
                hhVu0ApplyMatrix(e->vel, D_002C5E50, e->vel);
                e->vel[1] -= pd->f30 * func_0013BFA8(1000) / 1000.0f;
                {
                    int r = func_0013BFA8(2000);

                    v = pd->f44 * (1.0 - pd->f48 + r * pd->f48 / 1000.0f);
                }
                {
                    float t = func_0013BFA8(1000) / 1000.0;

                    e->pos[0].v[0] += e->vel[0] * v + e->vel[0] * t * speed;
                    e->pos[0].v[1] += e->vel[1] * v + e->vel[0] * t * speed;
                    e->pos[0].v[2] += e->vel[2] * v + e->vel[0] * t * speed;
                }
                e->vel[0] *= speed;
                e->vel[1] *= speed;
                e->vel[2] *= speed;
                hhVu0CopyVector(e->points[parity][0], e->pos[0].v);
                e->pos[0].v[3] = 0;
                HHPA_TRAIL_TO_HEAD(e, pd->len);
                e->trail[0] = 1;
                e->pos[0].v[3] = 1.0f;
                pd->i08 = n;
                if (pd->i04 < n)
                    pd->i04 = n;
                pd->i38++;
                break;
            }
        }
    }
    if (pd->i3C > 0)
        pd->i40--;
}

extern int D_002C5E90;                                          /* material colour for the next init */
extern int D_002C5E94;                                          /* draw mode for the next init */
extern void func_00134060(void *mat, int a, int b);
HHObject *func_0013B9C8(int num, int len, int mode);
void func_0013BAF0(HHObject *self, float f);
void func_0013BB00(HHObject *self, float f);
void func_0013BB20(HHObject *self, float f);
void func_0013BB30(HHObject *self, int v);
void func_0013BB40(HHObject *self, float f);
void func_0013BB50(HHObject *self, float f);
void func_0013BB60(HHObject *self, float f);
void func_0013BB70(HHObject *self, float f);
void func_0013BB80(HHObject *self, int v);
void func_0013BB90(HHObject *self, int v);
void func_0013BBA0(HHObject *self, float f);
void func_0013BBB0(HHObject *self, float f);
void func_0013BBC0(HHObject *self, int v);
void func_0013BCD0(HHObject *self, unsigned int color);

/* Object messages: particle parameters from the motion and script commands. */
HHObject *func_0013ADF0(HHObject *self, int msg, short *param)
{
    HHObject *o = NULL;
    float f;

    switch (msg) {
    case 0x10001:
        o = func_0013B9C8(0, 0, 0);
        D_002C5E94 = 0;
        D_002C5E90 = 0;
        break;
    case 0x20:
        if (self->work == NULL) {
            D_002C5E90 = (unsigned short)param[0] | ((unsigned short)param[1] << 16);
        } else {
            func_00134060(func_0013BB10(self), (unsigned short)param[0] | ((unsigned short)param[1] << 16), 0);
            func_0013BB10(self);
        }
        break;
    case 0x37:
        hh_particle_init(self, param[0], param[1], D_002C5E94);
        if (D_002C5E90 != 0) {
            func_00134060(func_0013BB10(self), D_002C5E90, 0);
            func_0013BB10(self);
        }
        break;
    case 0x38:
        __builtin_memcpy(&f, param, 4);
        func_0013BB60(self, f);
        func_0013BB70(self, param[2] / 4096.0f);
        break;
    case 0x3B:
        __builtin_memcpy(&f, param, 4);
        func_0013BB00(self, f);
        func_0013BAF0(self, param[2] / 4096.0f);
        break;
    case 0x3C:
        func_0013BB30(self, param[0]);
        func_0013BB20(self, param[1] / 4096.0f);
        break;
    case 0x3D:
        func_0013BB40(self, param[0] / 256.0f);
        break;
    case 0x3E:
        __builtin_memcpy(&f, param, 4);
        func_0013BB50(self, f);
        break;
    case 0x41:
        func_0013BB90(self, param[0]);
        break;
    case 0x48:
        if (param[0] == 0)
            func_0013BB80(self, 0x10000);
        else
            func_0013BB80(self, (unsigned short)param[0]);
        break;
    case 0x49:
        func_0013BBC0(self, param[0]);
        break;
    case 0x42:
        func_0013BBA0(self, param[0] / 100.0f);
        func_0013BBB0(self, param[1] / 4096.0f);
        break;
    case 0x4B:
        D_002C5E94 = param[0];
        break;
    case 0x23:
        if (D_002C5E94 == 1)
            func_0013BCD0(self, (unsigned short)param[0] | ((unsigned short)param[1] << 16));
        break;
    }
    return o;
}

void *func_0013B1B8(int msg)
{
    if (msg == 0x3A)
        return func_00139AD8;
    return NULL;
}

void func_0013B1D8(HHObject *self, void *work)
{
    HHParticle *pd = self->work;
    unsigned int *p;

#line 1057
    HHPA_ASSERT(pd != NULL, D_00202D68);
    HHPA_ASSERT(self->objtype == HHPA_OBJTYPE, D_00202D78);
    func_0012E410(D_00202D98);
    p = (unsigned int *)pd->pktbuf[D_00215828];
    p += 4;
    hhVu0UnitMatrix((void *)p);
    p += 16;
    hhVu0CopyMatrix((void *)p, func_00111B20(func_00139138()->camera));
    p += 16;
    hhVu0CopyMatrix((void *)p, func_00111B38(func_00139138()->camera));
    p += 28;
    ((float *)p)[0] = 255.0f;
    ((float *)p)[1] = 0;
    ((float *)p)[2] = 0;
    ((float *)p)[3] = 128.0f;
    p += 12;
    {
        float *f = (float *)p;

        *f++ = func_00112FF8(func_00139138()->camera);
        *f++ = func_00112FF8(func_00139138()->camera);
        p = (unsigned int *)f;
    }
    *p++ = pd->len + 1;
    *p = 0;
    func_001099D8();
    if (((HHMaterial *)pd->mat)->blend == 2)
        func_0013F9C8(D_00333870, 0, 2, 0, 1, 0);
    else
        func_0013F9C8(D_00333870, 0, 1, 0, 1, 0);
    func_0013FC20(D_00333870, 0xA8, 0x30, 1);
    func_0013FAD8(D_00333870, 1, 6, 0, 0, 0, 0, 1, 2);
    func_00109130();
    func_001099D8();
    func_00109490((unsigned int *)pd->pktbuf[D_00215828]);
    func_001099D8();
    if (((HHMaterial *)pd->mat)->blend == 2)
        func_0013F9C8(D_00333870, 0, 1, 0, 1, 0);
    func_0013FC20(D_00333870, 0xA8, 0x30, 0);
    func_00109130();
    func_001099D8();
    func_0012E5E0(D_00202D98);
}

void func_0013B450(HHObject *self, void *work)
{
    HHParticle *pd = self->work;
    unsigned int *p;
    HHTex *tex;

#line 1261
    HHPA_ASSERT(pd != NULL, D_00202D68);
    HHPA_ASSERT(self->objtype == HHPA_OBJTYPE, D_00202D78);
    func_0012E410(D_00202D98);
    p = (unsigned int *)pd->pktbuf[D_00215828];
    p += 4;
    hhVu0UnitMatrix((void *)p);
    p += 16;
    hhVu0CopyMatrix((void *)p, func_00111B20(func_00139138()->camera));
    p += 16;
    hhVu0CopyMatrix((void *)p, func_00111B38(func_00139138()->camera));
    p += 32;
    tex = ((HHMaterial *)pd->mat)->tex;
    if (tex != NULL) {
        func_0010A500(tex->img);
        *p++ = tex->img->reg[0][0];
        *p++ = tex->img->reg[0][1];
        *p++ = tex->img->reg[1][0];
        *p++ = tex->img->reg[1][1];
        *p++ = tex->img->reg[2][0];
        *p++ = tex->img->reg[2][1];
        *p++ = tex->img->reg[3][0];
        *p++ = tex->img->reg[3][1];
    }
    {
        float *f = (float *)p;

        *f++ = func_00112FF8(func_00139138()->camera);
        *f = func_00112FF8(func_00139138()->camera);
    }
    func_001099D8();
    if (((HHMaterial *)pd->mat)->blend == 2)
        func_0013F9C8(D_00333870, 0, 2, 0, 1, 0);
    else
        func_0013F9C8(D_00333870, 0, 1, 0, 1, 0);
    func_0013FC20(D_00333870, 0xA8, 0x30, 1);
    func_0013FAD8(D_00333870, 1, 6, 0, 0, 0, 0, 1, 2);
    func_00109130();
    func_001099D8();
    func_00109490((unsigned int *)pd->pktbuf[D_00215828]);
    func_001099D8();
    if (((HHMaterial *)pd->mat)->blend == 2)
        func_0013F9C8(D_00333870, 0, 1, 0, 1, 0);
    func_0013FC20(D_00333870, 0xA8, 0x30, 0);
    func_00109130();
    func_001099D8();
    func_0012E5E0(D_00202D98);
}

void func_0013B710(HHObject *self)
{
    func_00133C78(((HHParticle *)self->work)->mat);
    func_0014A530(self->work);
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhpartic", D_00202D68);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhpartic", D_00202D78);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhpartic", D_00202D98);

void hh_particle_init(HHObject *self, int num, int len, int mode)
{
    HHParticle *pd;
    int pts = len + 1;
    int n = num * pts;
    int pksize;
    int bufsize;
    int i, j;

    self->objtype = HHPA_OBJTYPE;
    if (mode == 0) {
        pksize = n * 64;
        pksize += (n + 0x33) / 0x34 * 48;
    } else {
        int per = 0x7A / pts * pts;

        pksize = n * 32;
        pksize += (n + per - 1) / per * 48;
    }
    bufsize = pksize + 0x160;
    self->work = func_0014A420((num * 128 + bufsize) * 2 + 0x70);
#line 1400
    HH_ASSERTMSG_S(self->work != NULL, "self->data != NULL", ("メモリが確保できません。"));
    hhObjectDrawPrioSet(self, 0x7D);
    self->free_func = (void *)func_0013B710;
    pd = self->work;
    pd->pktbuf[0] = (char *)pd + num * 256 + 0x70;
    pd->pktbuf[1] = pd->pktbuf[0] + bufsize;
    for (i = 0; i < num; i++) {
        pd->emit[i].iF0 = 0;
        {
            int k = pts;        /* the copy is hoisted: the original tests it, not pts */

            for (j = 0; j < k; j++)
                pd->emit[i].trail[j] = 0;
        }
    }
    pd->num = num;
    pd->len = len;
    pd->i08 = 0;
    pd->f10 = 0;
    pd->f18 = 0;
    pd->f30 = 0;
    pd->mat = func_00133C10();
    pd->active = 0;
    pd->i50 = 0x10000;
    pd->i4C = 1;
    pd->i04 = 0;
    pd->i38 = 0;
    pd->i3C = 0;
    pd->i40 = 0;
    pd->f44 = 0;
    pd->f2C = 0;
    pd->f48 = 0;
    pd->mode = mode;
    pd->i60 = 0;
    if (mode == 0) {
        func_00139280(self);
        func_00122820(self, func_0013B450);
        func_00122880(self, func_00139C88);
    } else {
        hh_particle_line_packet_create(self);
        func_00122820(self, func_0013B1D8);
        func_00122880(self, func_0013A600);
    }
    func_00133E08(pd->mat, 2);
}

HHObject *func_0013B9C8(int num, int len, int mode)
{
    HHObject *self = hhObjectCreate();

    if (num != 0)
        hh_particle_init(self, num, len, mode);
    return self;
}

void func_0013BA30(void)
{
    func_00120FF8(HHPA_OBJTYPE, func_0013ADF0, func_0013B1B8);
}

void func_0013BA58(void) {
}

void func_0013BA60(HHObject *self)
{
    ((HHParticle *)self->work)->active = 0;
}

/* Start, running the update n times first. */
void func_0013BA70(HHObject *self, int n)
{
    HHParticle *pd = self->work;
    int i;

    if (pd->active == 0) {
        pd->active = 1;
        pd->i40 = n + 1;
        for (i = 0; i < n; i++)
            func_00139C88(self, NULL);
        pd->i40 = pd->i3C;
    }
}

void func_0013BAF0(HHObject *self, float f)
{
    ((HHParticle *)self->work)->f18 = f;
}

void func_0013BB00(HHObject *self, float f)
{
    ((HHParticle *)self->work)->f14 = f;
}

void *func_0013BB10(HHObject *self)
{
    return ((HHParticle *)self->work)->mat;
}

void func_0013BB20(HHObject *self, float f)
{
    ((HHParticle *)self->work)->f10 = f;
}

void func_0013BB30(HHObject *self, int v)
{
    ((HHParticle *)self->work)->i0C = v;
}

void func_0013BB40(HHObject *self, float f)
{
    ((HHParticle *)self->work)->f28 = f;
}

void func_0013BB50(HHObject *self, float f)
{
    ((HHParticle *)self->work)->f30 = f;
}

void func_0013BB60(HHObject *self, float f)
{
    ((HHParticle *)self->work)->f1C = f;
}

void func_0013BB70(HHObject *self, float f)
{
    ((HHParticle *)self->work)->f20 = f;
}

void func_0013BB80(HHObject *self, int v)
{
    ((HHParticle *)self->work)->i50 = v;
}

void func_0013BB90(HHObject *self, int v)
{
    HHParticle *pd = self->work;

    pd->i3C = v;
    pd->i40 = v;
}

void func_0013BBA0(HHObject *self, float f)
{
    ((HHParticle *)self->work)->f44 = f;
}

void func_0013BBB0(HHObject *self, float f)
{
    ((HHParticle *)self->work)->f48 = f;
}

void func_0013BBC0(HHObject *self, int v)
{
    ((HHParticle *)self->work)->i4C = v;
}

void func_0013BBD0(HHObject *self, int mode)
{
    HHParticle *pd = self->work;

    if (pd->mode != mode) {
        pd->mode = mode;
        if (mode == 1) {
            func_00122820(self, func_0013B1D8);
            func_00122880(self, func_0013A600);
        }
    }
}

int func_0013BC30(HHObject *self)
{
    return ((HHParticle *)self->work)->mode;
}

/* 1/w of the object's origin on screen. */
float func_0013BC40(HHObject *self)
{
    sceVu0FMATRIX m;
    sceVu0FVECTOR v;
    sceVu0FVECTOR one;
    float (*ws)[4] = func_00111B20(func_00139138()->camera);
    float (*w)[4] = func_00121C00(self);

    hhVu0MulMatrix(m, ws, w);
    one[0] = 1.0f;
    one[1] = 1.0f;
    one[2] = 1.0f;
    one[3] = 1.0f;
    hhVu0ApplyMatrix(v, m, one);
    return 1.0f / v[3];
}

/* Set the colour of every trail point (RGB bytes as floats), then the material colour. */
void func_0013BCD0(HHObject *self, unsigned int color)
{
    HHParticle *pd = self->work;
    float r = color & 0xFF;
    float g = (color >> 8) & 0xFF;
    float b = (color >> 16) & 0xFF;
    HHParticleEmitter *e;
    int i, j;

    for (i = 0; i < pd->num; i++) {
        e = &pd->emit[i];
        for (j = pd->len; j >= 0; j--) {
            float *p0 = e->points[0][j];
            float *p1 = e->points[1][j];

            p0[4] = r;
            p0[5] = g;
            p0[6] = b;
            p1[4] = r;
            p1[5] = g;
            p1[6] = b;
        }
    }
    func_00134038(func_0013BB10(self), color);
}

/* Random numbers: Knuth's subtractive generator (55 lags, modulus 0x70000000). */
#define HHRAND_MBIG 0x70000000

extern int D_002C5E98;                                          /* next index */
extern int D_002C5EA0[56];                                      /* state */
extern int D_002C5F80;                                          /* numbers drawn */

void func_0013BE08(void)
{
    int i;

    for (i = 1; i <= 24; i++) {
        int x = D_002C5EA0[i] - D_002C5EA0[i + 31];

        x += (x < 0) * HHRAND_MBIG;
        D_002C5EA0[i] = x;
    }
    for (i = 25; i <= 55; i++) {
        int x = D_002C5EA0[i] - D_002C5EA0[i - 24];

        x += (x < 0) * HHRAND_MBIG;
        D_002C5EA0[i] = x;
    }
}

void func_0013BE90(int seed)
{
    int i, ii;
    int j = seed;
    int k = 1;

    D_002C5F80 = 0;
    D_002C5EA0[55] = seed;
    for (i = 1; i <= 54; i++) {
        ii = (21 * i) % 55;
        D_002C5EA0[ii] = k;
        k = j - k;
        if (k < 0)
            k += HHRAND_MBIG;
        j = D_002C5EA0[ii];
    }
    func_0013BE08();
    func_0013BE08();
    func_0013BE08();
    D_002C5E98 = 55;
}

static inline int hh_rand(void)
{
    D_002C5F80++;
    if (++D_002C5E98 >= 56) {
        func_0013BE08();
        D_002C5E98 = 1;
    }
    return D_002C5EA0[D_002C5E98];
}

int func_0013BF38(void)
{
    return hh_rand();
}

/* 0 <= r < n */
int func_0013BFA8(int n)
{
    return (n * (unsigned short)hh_rand()) >> 16;
}

/* a <= r <= b (either order) */
int func_0013C030(int a, int b)
{
    if (b < a) {
        int t = a;

        a = b;
        b = t;
    }
    return func_0013BFA8(b - a + 1) + a;
}

/* 0 <= r < scale, from the mantissa bits */
float func_0013C078(float scale)
{
    float f;

    *(int *)&f = (func_0013BF38() & 0x7FFFFF) | 0x3F800000;
    return (f - 1.0f) * scale;
}

int func_0013C0C8(void)
{
    return D_002C5F80;
}

/* The task context switch, hand-written (setjmp/longjmp style): save the callee-saved
 * registers, sp, ra and every FPU register (0x130 bytes at the task) and return 0; restore
 * them and return v (1 if v is 0) where the save returned. */
__asm__(
    "# EVA2-ASM-BEGIN\n"
    ".section .text\n"
    "    .set noat\n"
    "    .set noreorder\n"
    "    .globl func_0013C0D4\n"
    "func_0013C0D4:\n"
    "    sq $16, 0x0($4)\n"
    "    sq $17, 0x10($4)\n"
    "    sq $18, 0x20($4)\n"
    "    sq $19, 0x30($4)\n"
    "    sq $20, 0x40($4)\n"
    "    sq $21, 0x50($4)\n"
    "    sq $22, 0x60($4)\n"
    "    sq $23, 0x70($4)\n"
    "    sq $30, 0x80($4)\n"
    "    sq $29, 0x90($4)\n"
    "    sq $31, 0xA0($4)\n"
    "    swc1 $f0, 0xB0($4)\n"
    "    swc1 $f1, 0xB4($4)\n"
    "    swc1 $f2, 0xB8($4)\n"
    "    swc1 $f3, 0xBC($4)\n"
    "    swc1 $f4, 0xC0($4)\n"
    "    swc1 $f5, 0xC4($4)\n"
    "    swc1 $f6, 0xC8($4)\n"
    "    swc1 $f7, 0xCC($4)\n"
    "    swc1 $f8, 0xD0($4)\n"
    "    swc1 $f9, 0xD4($4)\n"
    "    swc1 $f10, 0xD8($4)\n"
    "    swc1 $f11, 0xDC($4)\n"
    "    swc1 $f12, 0xE0($4)\n"
    "    swc1 $f13, 0xE4($4)\n"
    "    swc1 $f14, 0xE8($4)\n"
    "    swc1 $f15, 0xEC($4)\n"
    "    swc1 $f16, 0xF0($4)\n"
    "    swc1 $f17, 0xF4($4)\n"
    "    swc1 $f18, 0xF8($4)\n"
    "    swc1 $f19, 0xFC($4)\n"
    "    swc1 $f20, 0x100($4)\n"
    "    swc1 $f21, 0x104($4)\n"
    "    swc1 $f22, 0x108($4)\n"
    "    swc1 $f23, 0x10C($4)\n"
    "    swc1 $f24, 0x110($4)\n"
    "    swc1 $f25, 0x114($4)\n"
    "    swc1 $f26, 0x118($4)\n"
    "    swc1 $f27, 0x11C($4)\n"
    "    swc1 $f28, 0x120($4)\n"
    "    swc1 $f29, 0x124($4)\n"
    "    swc1 $f30, 0x128($4)\n"
    "    swc1 $f31, 0x12C($4)\n"
    "    daddu $2, $0, $0\n"
    "    jr $31\n"
    "    nop\n"
    "    .globl func_0013C18C\n"
    "func_0013C18C:\n"
    "    lq $16, 0x0($4)\n"
    "    lq $17, 0x10($4)\n"
    "    lq $18, 0x20($4)\n"
    "    lq $19, 0x30($4)\n"
    "    lq $20, 0x40($4)\n"
    "    lq $21, 0x50($4)\n"
    "    lq $22, 0x60($4)\n"
    "    lq $23, 0x70($4)\n"
    "    lq $30, 0x80($4)\n"
    "    lq $29, 0x90($4)\n"
    "    lq $31, 0xA0($4)\n"
    "    lwc1 $f0, 0xB0($4)\n"
    "    lwc1 $f1, 0xB4($4)\n"
    "    lwc1 $f2, 0xB8($4)\n"
    "    lwc1 $f3, 0xBC($4)\n"
    "    lwc1 $f4, 0xC0($4)\n"
    "    lwc1 $f5, 0xC4($4)\n"
    "    lwc1 $f6, 0xC8($4)\n"
    "    lwc1 $f7, 0xCC($4)\n"
    "    lwc1 $f8, 0xD0($4)\n"
    "    lwc1 $f9, 0xD4($4)\n"
    "    lwc1 $f10, 0xD8($4)\n"
    "    lwc1 $f11, 0xDC($4)\n"
    "    lwc1 $f12, 0xE0($4)\n"
    "    lwc1 $f13, 0xE4($4)\n"
    "    lwc1 $f14, 0xE8($4)\n"
    "    lwc1 $f15, 0xEC($4)\n"
    "    lwc1 $f16, 0xF0($4)\n"
    "    lwc1 $f17, 0xF4($4)\n"
    "    lwc1 $f18, 0xF8($4)\n"
    "    lwc1 $f19, 0xFC($4)\n"
    "    lwc1 $f20, 0x100($4)\n"
    "    lwc1 $f21, 0x104($4)\n"
    "    lwc1 $f22, 0x108($4)\n"
    "    lwc1 $f23, 0x10C($4)\n"
    "    lwc1 $f24, 0x110($4)\n"
    "    lwc1 $f25, 0x114($4)\n"
    "    lwc1 $f26, 0x118($4)\n"
    "    lwc1 $f27, 0x11C($4)\n"
    "    lwc1 $f28, 0x120($4)\n"
    "    lwc1 $f29, 0x124($4)\n"
    "    lwc1 $f30, 0x128($4)\n"
    "    lwc1 $f31, 0x12C($4)\n"
    "    bnez $5, 1f\n"
    "    nop\n"
    "    addiu $5, $0, 0x1\n"
    "1:\n"
    "    daddu $2, $5, $0\n"
    "    jr $31\n"
    "    nop\n"
    "    .set reorder\n"
    "    .set at\n"
    "# EVA2-ASM-END\n"
);

void func_0013C250(void)
{
    D_002C7788 = 0;
}
