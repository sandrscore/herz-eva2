#define EVA2_NO_HHMODEL /* header block is the warning only */
#include "common.h"

#ifndef NULL
#define NULL 0
#endif

/* Materials: colour, texture with a UV rectangle (or one of the texture's UV sets), blend
 * mode and GS clamp. Create and release are at the end of hhtext.c. */
typedef unsigned long u_long;       /* EE: 64-bit */

#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u_long)(wms) | ((u_long)(wmt) << 2) | ((u_long)(minu) << 4) | \
    ((u_long)(maxu) << 14) | ((u_long)(minv) << 24) | ((u_long)(maxv) << 34))
#define SCE_GS_CLAMP_1 0x08

typedef struct HHTexImage {
    char pad0[0x10];
    u_long tex0;                    /* +0x10 GS TEX0 */
} HHTexImage;

typedef struct HHTex {
    HHTexImage *img;
    short (*uv)[4];                 /* +0x04 UV sets (u0, v0, u1, v1), or NULL */
} HHTex;

typedef struct HHMaterial {
    char pad0[0x130];
    union {
        unsigned int color;         /* +0x130 */
        unsigned char rgba[4];
    } c;
    HHTex *tex;                     /* +0x134 */
    int blend;                      /* +0x138 1: alpha (texture decal) */
    int uvset;                      /* +0x13C -1: whole texture */
    short uv[4];                    /* +0x140 u0, v0, u1, v1 */
    int clamp;                      /* +0x148 GS clamp mode, 0: leave */
    float f14C, f150;
    unsigned char minu, minv, maxu, maxv; /* +0x154 */
    char pad158[8];
} HHMaterial;                       /* 0x160 */

extern void *D_002C06C8;                                        /* material pool */
extern int D_001D8234;                                          /* GS clamp mode set */
extern void *func_00119868(int a, int size);                    /* create work pool */
extern void func_00119C70(void *pool, const char *name);
extern void func_00119CB8(void *pool);
extern void func_0013EEB0(void);                                /* GS register packet begin */
extern void func_0013EF70(int reg, u_long val);                 /* GS register add */
extern void func_0013EF00(void);                                /* GS register packet send */
extern int func_00130DE8(HHTex *tex, int i);                    /* texture width */
extern int func_00130E10(HHTex *tex, int i);                    /* texture height */
extern void func_00130728(HHTex *tex);                          /* texture release */
extern void func_001306C0(HHTex *tex);                          /* texture add reference */
extern HHTex *func_00130A98(int id, int b);                     /* texture by ID */
extern HHTex *func_00130BF8(const char *name, int b);           /* texture by name */
void func_00133F68(HHMaterial *m, int uvset);

void func_00133CD0(void)
{
    D_002C06C8 = func_00119868(0, sizeof(HHMaterial));
    func_00119C70(D_002C06C8, "Material");
}

void func_00133D08(void)
{
    func_00119CB8(D_002C06C8);
}

void func_00133D28(void) {
}

/* Before drawing: texture function from the blend mode, and the clamp. */
void func_00133D30(HHMaterial *m)
{
    if (m->blend == 1)
        m->tex->img->tex0 |= (u_long)3 << 35;
    else
        m->tex->img->tex0 &= ~((u_long)3 << 35);
    if (m->clamp != 0) {
        func_0013EEB0();
        func_0013EF70(SCE_GS_CLAMP_1, SCE_GS_SET_CLAMP(m->clamp, m->clamp, m->minu, m->maxu, m->minv, m->maxv));
        func_0013EF00();
        D_001D8234 = m->clamp;
    }
}

void func_00133E08(HHMaterial *m, int blend)
{
    m->blend = blend;
}

void func_00133E10(HHMaterial *m, short u0, short v0, short u1, short v1)
{
    m->uv[0] = u0;
    m->uv[1] = v0;
    m->uv[2] = u1;
    m->uv[3] = v1;
}

/* UV rectangle in texture-size units. */
void func_00133E28(HHMaterial *m, float u0, float v0, float u1, float v1)
{
    m->uv[0] = func_00130DE8(m->tex, 0) * u0;
    m->uv[1] = func_00130E10(m->tex, 0) * v0;
    m->uv[2] = func_00130DE8(m->tex, 0) * u1;
    m->uv[3] = func_00130E10(m->tex, 0) * v1;
}

void func_00133F08(HHMaterial *m, HHTex *tex)
{
    if (m->tex != NULL) {
        func_00130728(m->tex);
        m->uvset = -1;
    }
    m->tex = tex;
    func_001306C0(tex);
    func_00133F68(m, 0);
}

void func_00133F68(HHMaterial *m, int uvset)
{
    if (m->uvset != uvset) {
        m->uvset = uvset;
        if (m->tex->uv == NULL || uvset == -1) {
            m->uv[0] = 0;
            m->uv[1] = 0;
            m->uv[2] = func_00130DE8(m->tex, 0);
            m->uv[3] = func_00130E10(m->tex, 0);
        } else {
            __builtin_memcpy(m->uv, m->tex->uv[uvset], 8);
        }
    }
}

void func_00133FF8(HHMaterial *m, int v)
{
    m->blend = 0;
    m->c.rgba[2] = v;
    m->c.rgba[1] = v;
    m->c.rgba[0] = v;
}

void func_00134010(HHMaterial *m, unsigned char a)
{
    m->c.rgba[3] = a;
    m->blend = 1;
}

void func_00134020(HHMaterial *m, int v)
{
    m->blend = 0;
    m->c.rgba[3] = (0x100 - v) >> 1;
}

void func_00134038(HHMaterial *m, unsigned int color)
{
    m->c.color = color;
}

unsigned int func_00134040(HHMaterial *m)
{
    return m->c.color;
}

/* The original copies the rectangle as one unaligned 64-bit word (uld/usd macros). */
typedef struct HHUnaligned64 {
    u_long v __attribute__((packed));
} HHUnaligned64;

void func_00134048(HHMaterial *m, short *uv)
{
    ((HHUnaligned64 *)uv)->v = ((HHUnaligned64 *)m->uv)->v;
}

void func_00134060(HHMaterial *m, int id, int b)
{
    HHTex *tex = func_00130A98(id, b);

    func_00133F08(m, tex);
    func_00130728(tex);
}

void func_001340A8(HHMaterial *m, const char *name, int b)
{
    HHTex *tex = func_00130BF8(name, b);

    func_00133F08(m, tex);
    func_00130728(tex);
}

int func_001340F0(HHMaterial *m)
{
    return m->uv[2];
}

int func_001340F8(HHMaterial *m)
{
    return m->uv[3];
}

void func_00134100(HHMaterial *m, unsigned char a)
{
    m->c.rgba[3] = a;
}

/* Repeat within a region. */
void func_00134108(HHMaterial *m, int maxu, int maxv, int minu, int minv)
{
    m->minu = minu;
    m->clamp = 3;
    m->minv = minv;
    m->maxu = maxu;
    m->maxv = maxv;
    m->uv[0] = 0;
    m->uv[1] = 0;
}

void func_00134130(HHMaterial *m)
{
    m->clamp = 1;
}

void func_00134140(HHMaterial *m, float a, float b)
{
    m->f14C = a;
    m->f150 = b;
}

