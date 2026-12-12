#include "common.h"
#include "game_assert.h"

/* 3D primitive object ("P3"): a vertex list drawn as one VU1 packet, double buffered by frame. */
#define HHP3_OBJTYPE 0x3350
#ifndef NULL
#define NULL 0
#endif

typedef struct HHP3Pos { float x, y, z; } HHP3Pos;
typedef struct HHP3Col { float r, g, b, a; } HHP3Col;
typedef struct HHP3UV { float u, v; } HHP3UV;
typedef struct HHP3Vertex {     /* caller's vertex (0x24) */
    HHP3Pos pos;
    HHP3Col col;
    HHP3UV uv;
} HHP3Vertex;

typedef struct HHMaterial {
    char pad0[0x134];
    struct HHTex *tex;          /* +0x134 */
    int blend;                  /* +0x138 2: additive */
} HHMaterial;

typedef struct HHTexImage {
    char pad0[0x10];
    unsigned int reg[4][4];     /* +0x10 GS A+D data: TEX0, TEX1, CLAMP, MIPTBP (low and high words) */
} HHTexImage;

typedef struct HHTex {
    HHTexImage *img;
} HHTex;

typedef struct HHPrim3d {
    HHMaterial *mat;            /* +0x00 */
    int i04;
    int count;                  /* +0x08 vertices */
    unsigned short dirty[2];    /* +0x0C vertices changed in this frame's buffer */
    sceVu0FVECTOR *vtx[2];      /* +0x10 per frame: count positions, colours, then UVs */
    unsigned int *pktbuf[2];    /* +0x18 per frame packet; pktbuf[0] owns the allocation */
} HHPrim3d;

typedef struct HHSceneLights {
    HHObject *camera;
} HHSceneLights;

typedef unsigned long u_long;   /* EE: 64-bit */
typedef struct {
    u_long NLOOP:15; u_long EOP:1; u_long pad16:16; u_long id:14; u_long PRE:1;
    u_long PRIM:11; u_long FLG:2; u_long NREG:4; u_long REGS0:4; u_long REGS1:4;
    u_long REGS2:4; u_long REGS3:4; u_long REGS4:4; u_long REGS5:4; u_long REGS6:4;
    u_long REGS7:4; u_long REGS8:4; u_long REGS9:4; u_long REGS10:4; u_long REGS11:4;
    u_long REGS12:4; u_long REGS13:4; u_long REGS14:4; u_long REGS15:4;
} sceGifTag;

#define SCE_GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix) \
    ((u_long)(prim) | ((u_long)(iip) << 3) | ((u_long)(tme) << 4) | \
    ((u_long)(fge) << 5) | ((u_long)(abe) << 6) | ((u_long)(aa1) << 7) | \
    ((u_long)(fst) << 8) | ((u_long)(ctxt) << 9) | ((u_long)(fix) << 10))

extern sceGifTag D_001D83F0;                                    /* vertex GIF tag (PACKED, ST RGBAQ XYZF2) */
extern unsigned int D_001D83E0[4];                              /* A+D GIF tag, 4 registers (the texture) */
extern char D_001D22F0[];                                       /* VU1 microprogram DMA chain */
extern int D_00215828;                                          /* frame parity (0/1) */
extern void *D_002C77B4;                                        /* work pool */
extern char D_00333870[];
extern HHObject *hhObjectCreate(void);
extern void *hhMemPoolAlloc(void *pool);
extern void func_00122820(HHObject *obj, void *draw);           /* draw callback set */
extern void *func_00119868(int a, int size);                    /* create work pool */
extern void func_00119C70(void *pool, const char *name);
extern void func_00119CB8(void *pool);
extern void *func_0014A420(int size);                           /* packet buffer allocation */
extern void func_0014A530(void *buf);                           /* packet buffer free */
extern void *func_001BCF94(void *d, const void *s, int n);      /* memcpy */
extern void func_00133C78(HHMaterial *mat);                     /* material release */
extern HHMaterial *func_00133C10(void);                         /* material create */
extern void func_00133F08(void *mat, void *tex);                /* material texture set */
extern void *func_00130BF8(const char *name, int b);            /* texture by name */
extern void *func_00130A98(int id, int b);                      /* texture by ID */
extern int func_00130728(void *tex);                            /* texture release */
extern void func_0010A500(HHTexImage *img);                     /* texture upload */
extern int func_001099D8(void);
extern void func_00109130(void);
extern void func_0013F9C8(void *gs, int a, int b, int c, int d, int e);
extern void func_0013FC20(void *gs, int a, int b, int on);
extern void func_0013FAD8(void *gs, int a, int b, int c, int d, int e, int f, int g, int h);
extern void func_00109490(unsigned int *chain);                /* DMA kick */
extern float (*func_00121C00(void *obj))[4];                   /* object world matrix */
extern float (*func_00111B20(HHObject *camera))[4];            /* camera world-to-screen matrix */
extern float (*func_00111B38(HHObject *camera))[4];            /* camera world->clip matrix */
extern HHSceneLights *func_00139138(void);
extern void func_0012E410(const char *name);                   /* profile begin */
extern void func_0012E5E0(const char *name);                   /* profile end */
extern void sceVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);  /* sceVu0CopyMatrix */
static inline void hhVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1) { sceVu0CopyMatrix(m0, m1); }
void hh_particle_mesh_packet_create(HHObject *self, int kind);
void HahiG3DPrimDraw(HHObject *self);
void func_0013D580(HHObject *self, void *tex);

/* Build the VIF/DMA packet for both frame buffers: matrices, texture and blend registers, then the
 * vertices in blocks of 68 sent by reference (positions, colours, UVs). */
/* Named by its assert. */
void hh_particle_mesh_packet_create(HHObject *self, int kind)
{
    HHPrim3d *pd = self->work;
    unsigned int *dp;
    int i1, j, k, num;
    int blk;

    D_001D83F0.PRIM = SCE_GS_SET_PRIM(kind, 1, pd->mat->tex != NULL, 0, 1, 0, 0, 0, 0);
    for (i1 = 0; i1 < 2; i1++) {
        dp = pd->pktbuf[i1];
        *dp++ = 0x10000012;
        *dp++ = 0;
        *dp++ = 0x03000018;
        *dp++ = 0x6C120000;
        dp += 48;               /* world, world-to-screen and clip matrices (filled by the draw) */
        *dp++ = 0;
        *dp++ = 0;
        *dp++ = 0;
        *dp++ = 0x18;
        ((float *)dp)[0] = 1.0f;
        ((float *)dp)[1] = 1.0f;
        dp += 2;
        *dp++ = 1;
        *dp++ = 0x112;
        __builtin_memcpy(dp, D_001D83E0, 16);
        dp += 4;
        *dp++ = 2;
        *dp++ = 0x46;
        *dp++ = 0x8A;
        *dp++ = 0;
        dp += 8;                /* texture registers (filled by the draw) */
        *dp++ = 0x50000000;
        *dp++ = (unsigned int)D_001D22F0;
        *dp++ = 0;
        *dp++ = 0;
        *dp++ = 0x10000000;
        *dp++ = 0;
        *dp++ = 0x14000000;
        *dp++ = 0x020001F4;
        k = 0;
        for (j = 0; j < (pd->count + 0x43) / 0x44; j++) {
            blk = 0x44;
            num = pd->count - j * 0x44;
            *dp++ = 0x10000001;
            *dp++ = 0;
            *dp++ = 0;
            *dp++ = 0x6C018000;
            if (num > 0x44)
                num = blk;
            D_001D83F0.NLOOP = num;
            __builtin_memcpy(dp, &D_001D83F0, 16);
            dp += 4;
            *dp++ = 0x30000000 | num;
            *dp++ = (unsigned int)pd->vtx[i1][k];
            *dp++ = 0;
            *dp++ = (num << 16) | 0x6C008002;
            *dp++ = 0x30000000 | num;
            *dp++ = (unsigned int)pd->vtx[i1][k + pd->count];
            *dp++ = 0;
            *dp++ = (num << 16) | 0x6C008046;
            *dp++ = 0x30000000 | num;
            *dp++ = (unsigned int)pd->vtx[i1][pd->count * 2 + k];
            *dp++ = 0;
            *dp++ = (num << 16) | 0x6C00808A;
            k += num;
            if (j == (pd->count + 0x43) / blk - 1)
                *dp++ = 0x60000000;
            else
                *dp++ = 0x10000000;
            *dp++ = 0;
            *dp++ = 0;
            *dp++ = 0x17000000;
        }
#line 317
        HH_ASSERTMSG(i1==1 || dp==pd->pktbuf[1], ("確保されたパケットバッファのサイズが違います"));
    }
}

/* Load the vertices into both frame buffers and build the packet for primitive kind. */
void func_0013CD68(HHObject *self, int kind, HHP3Vertex *src, int n)
{
    HHPrim3d *pd = self->work;
    int pksize;
    int i;

    if (pd->pktbuf[0] != NULL)
        func_0014A530(pd->pktbuf[0]);
    pd->count = n;
    pksize = (n + 0x43) / 0x44 * 0x60 + 0x150;
    pd->pktbuf[0] = func_0014A420((n * 0x30 + pksize) * 2);
    pd->pktbuf[1] = (unsigned int *)((char *)pd->pktbuf[0] + pksize);
    pd->vtx[0] = (sceVu0FVECTOR *)((char *)pd->pktbuf[1] + pksize);
    pd->vtx[1] = (sceVu0FVECTOR *)((char *)pd->vtx[0] + n * 0x30);
    for (i = 0; i < n; i++) {
        __builtin_memcpy(pd->vtx[0][i], &src[i].pos, sizeof(HHP3Pos));
        __builtin_memcpy(pd->vtx[0][n + i], &src[i].col, sizeof(HHP3Col));
        __builtin_memcpy(pd->vtx[0][n * 2 + i], &src[i].uv, sizeof(HHP3UV));
    }
    func_001BCF94(pd->vtx[1], pd->vtx[0], n * 0x30);
    hh_particle_mesh_packet_create(self, kind);
}



void HahiG3DPrimDraw(HHObject *self)
{
    HHPrim3d *pd = self->work;
    unsigned int *p;
    HHTex *tex;

#line 395
    ASSERT(pd != NULL);
    ASSERT(self->objtype == HHP3_OBJTYPE);
    func_0012E410("HahiG3DPrimDraw");
    if (pd->dirty[1 - D_00215828] && !pd->dirty[D_00215828]) {
        func_001BCF94(pd->vtx[D_00215828], pd->vtx[1 - D_00215828], pd->count * 0x30);
        pd->dirty[1 - D_00215828] = 0;
    }
    p = pd->pktbuf[D_00215828];
    p += 4;
    hhVu0CopyMatrix((void *)p, func_00121C00(self));
    p += 16;
    hhVu0CopyMatrix((void *)p, func_00111B20(func_00139138()->camera));
    p += 16;
    hhVu0CopyMatrix((void *)p, func_00111B38(func_00139138()->camera));
    p += 32;
    tex = pd->mat->tex;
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
    func_001099D8();
    if (pd->mat->blend == 2) {
        func_0013F9C8(D_00333870, 0, 2, 0, 1, 0);
        func_0013FC20(D_00333870, 0xA8, 0x30, 1);
        func_0013FAD8(D_00333870, 1, 6, 0, 0, 0, 0, 1, 2);
    } else {
        func_0013F9C8(D_00333870, 0, 1, 0, 1, 0);
    }
    func_00109130();
    func_001099D8();
    func_00109490(pd->pktbuf[D_00215828]);
    func_001099D8();
    if (pd->mat->blend == 2) {
        func_0013F9C8(D_00333870, 0, 1, 0, 1, 0);
        func_0013FC20(D_00333870, 0xA8, 0x30, 0);
        func_00109130();
    }
    func_001099D8();
    func_0012E5E0("HahiG3DPrimDraw");
}

void func_0013D218(HHObject *self, HHPrim3d *pd)
{
    func_00133C78(pd->mat);
    if (pd->pktbuf[0] != NULL)
        func_0014A530(pd->pktbuf[0]);
}

void func_0013D260(void)
{
    D_002C77B4 = func_00119868(0, sizeof(HHPrim3d));
    func_00119C70(D_002C77B4, "Prim3d");
}

void func_0013D298(void)
{
    func_00119CB8(D_002C77B4);
}

HHObject *func_0013D2B8(void)
{
    HHObject *self = hhObjectCreate();
    HHPrim3d *pd;

    hhObjectDrawPrioSet(self, 0x80);
    func_00122820(self, HahiG3DPrimDraw);
    self->free_func = func_0013D218;
    pd = hhMemPoolAlloc(D_002C77B4);
    pd->pktbuf[0] = NULL;
    pd->mat = func_00133C10();
    pd->dirty[0] = 0;
    pd->dirty[1] = 0;
    self->work = pd;
    self->objtype = HHP3_OBJTYPE;
    return self;
}

void func_0013D348(HHObject *self, HHP3Vertex *src, int n)
{
    func_0013CD68(self, 0, src, n);
}

void func_0013D370(HHObject *self, HHP3Vertex *src, int n)
{
    func_0013CD68(self, 1, src, n);
}

void func_0013D398(HHObject *self, HHP3Vertex *src, int n)
{
    func_0013CD68(self, 2, src, n);
}

void func_0013D3C0(HHObject *self, HHP3Vertex *src, int n)
{
    func_0013CD68(self, 4, src, n);
}

void func_0013D3E8(HHObject *self, HHP3Vertex *src, int n)
{
    func_0013CD68(self, 3, src, n);
}

void func_0013D410(HHObject *self, HHP3Vertex *src, int n)
{
    func_0013CD68(self, 5, src, n);
}

/* Carry last frame's vertex changes into this frame's buffer. */
void func_0013D438(HHObject *self)
{
    HHPrim3d *pd = self->work;

    if (pd->dirty[1 - D_00215828]) {
        func_001BCF94(pd->vtx[D_00215828], pd->vtx[1 - D_00215828], pd->count * 0x30);
        pd->dirty[1 - D_00215828] = 0;
    }
}

void func_0013D4D0(HHObject *self)
{
    HHPrim3d *pd = self->work;

    pd->dirty[D_00215828] = 1;
}

void func_0013D4F0(HHObject *self, const char *name)
{
    void *tex = func_00130BF8(name, 0);

    func_0013D580(self, tex);
    func_00130728(tex);
}

void func_0013D538(HHObject *self, int id)
{
    void *tex = func_00130A98(id, 0);

    func_0013D580(self, tex);
    func_00130728(tex);
}

void func_0013D580(HHObject *self, void *tex)
{
    HHPrim3d *pd = self->work;

    func_00133F08(pd->mat, tex);
}
