#define EVA2_NO_HHMODEL /* header block is the warning only */
#include "common.h"
#include "desktop_place.h"
#include "desktop_light.h"
#include "desktop_pointer.h"

extern int D_001D7FD4;
int func_0011A0C0(void)
{
    return D_001D7FD4;
}

void func_0011A0D0(int v)
{
    D_001D7FD4 = v;
}

/* Model draw state used by the VU1 program selector (fields from use). */
typedef struct HHMaterial { char pad0[308]; int tex; char pad312[332 - 312]; float u, v; } HHMaterial;
typedef struct HHMesh {
    char pad0[4];
    unsigned char materialcount; /* +4 (name from an assert string) */
    unsigned char texturecount;  /* +5 */
    unsigned char n6;            /* +6 entries before the texture list at +40 */
    unsigned char local;         /* +7 */
    unsigned short nver;         /* +8 vertex count */
    unsigned short flags;        /* +10: 0x2, 0x4, 0x80 select program variants */
    signed char kind;            /* +12: < 5 selects another variant */
    char pad13[16 - 13];
    float ofs[3];                /* +16 vertex offset (copied as a vector with scale) */
    float scale;                 /* +28 vertex scale */
    int blk[2];                  /* +32 n6 block offsets, then the data offset and one more word */
    int tbl[1];                  /* +40 = &blk[2]: tbl[n6..] is the texture list, then material records */
} HHMesh;
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));
/* The union member keeps the parameter store after the light pointer store. */
typedef union HHModelLightMode { int value; } HHModelLightMode;
typedef struct HHModelWork {
    char pad0[192];
    sceVu0FMATRIX local;         /* +192 mesh-local matrix (meshes with `local` set) */
    HHMesh *mesh;                /* +256 */
    void *ver, *nor, *uv, *col;  /* +260..+272 vertex/normal/UV/colour data */
    int pad276;
    void *light[4];              /* +280 per-slot light objects (defaults from the scene) */
    float lightw[4];             /* +296 per-slot weights */
    void *buf312;                /* +312 allocated */
    sceVu0FMATRIX *bonemtx;      /* +316 one matrix per bone (after the material list) */
    void **bones;                /* +320 allocated object list; bones[0] carries local meshes */
    unsigned int *pktbuf[4];     /* +324 VU1 packets: [0],[1] double buffer, [2],[3] copies */
    unsigned short *blkofs;      /* +340 per-block packet end (words) */
    unsigned short *texofs;      /* +344 per-block texture-tag offset in chainA */
    char pad348[356 - 348];
    float morphw[4];             /* +356 base vertex scale and three morph target weights */
    void *ext;                   /* +372 mesh data after the material records */
    HHModelLightMode lightx[4];  /* +376 per-slot parameter */
    int i392;                    /* +392 alpha double disable */
    int i396;                    /* +396 bit 0: fixed draw priority */
    int i400;                    /* +400 */
    float f404;                  /* +404 */
    int i408;                    /* +408 */
    int i412;                    /* +412 */
    int i416;                    /* +416 */
    HHMaterial **mat;            /* +420 material per mesh material slot */
    float f424;                  /* +424 */
    short zflags;                /* +428 bit 0 z-write, bits 0-1 z-test */
    short uvflags;               /* +430 bit 0: UV offset in use */
    unsigned int *chainA[2];     /* +432 DMA call chains into pktbuf[0..1] (with texture tags) */
    unsigned int *chainB[2];     /* +440 DMA call chains into pktbuf[2..3] */
} HHModelWork;
typedef struct HHScene { void *camera; void *light[4]; } HHScene;
extern HHScene *func_00139138(void);                          /* current scene */
/* Material record in the mesh file. */
typedef struct HHMeshMat { int id; unsigned char tex, b5, b6, flags; } HHMeshMat;
typedef struct HHVec8 { float f[4]; } __attribute__((aligned(8))) HHVec8;
typedef struct HHModel {
    char pad0[64];
    float local[4][4];           /* +64 */
    char pad128[160 - 128];
    HHVec8 scale;                /* +160 */
    char pad176[196 - 176];
    struct HHModel *next;        /* +196 ring of grouped objects */
    char pad1[204 - 200];
    struct HHModel *owner;       /* +204 the model a node belongs to */
    char pad1a[212 - 208];
    void (*free_func)();         /* +212 */
    char pad1b[228 - 216];
    HHModelWork *work;           /* +228 */
    char pad2[240 - 232];
    struct HHMoMotion *motion;   /* +240 */
    unsigned short objtype;      /* +244 'MO' */
    unsigned char drawprio;      /* +246 */
    char pad3[260 - 247];
    int flags;                   /* +260 0x800: grouped (setters apply to the whole ring) */
} HHModel;
#define HHMO_OBJTYPE 0x4F4D /* 'MO' */

extern void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2); /* sceVu0MulMatrix */
extern void sceVu0ApplyMatrix(sceVu0FVECTOR v0, sceVu0FMATRIX m, sceVu0FVECTOR v1); /* sceVu0ApplyMatrix */
extern void sceVu0CopyVector(float *v0, float *v1);                              /* sceVu0CopyVector */
extern void sceVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);                /* sceVu0CopyMatrix */
static inline void hhVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2) { sceVu0MulMatrix(m0, m1, m2); }
static inline void hhVu0ApplyMatrix(sceVu0FVECTOR v0, sceVu0FMATRIX m, sceVu0FVECTOR v1) { sceVu0ApplyMatrix(v0, m, v1); }
static inline void hhVu0CopyVector(float *v0, float *v1) { sceVu0CopyVector(v0, v1); }
static inline void hhVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1) { sceVu0CopyMatrix(m0, m1); }
#define HHMO_GROUPED(o) (((o)->flags >> 11) & 1)
extern void hhObjectDrawPrioSet(void *obj, int prio);

/* Shared object type assertion strings. */
#include "hh_assert.h"
extern const char D_001FFFD8[], D_00200030[];
#define HH_ASSERT_S(cond, expr, msg)                                                              \
    ((cond) ? 0                                                                                  \
     : (D_00215848 = (expr), D_00215844 = __FUNCTION__, D_0021583C = __FILE__,                    \
        D_00215840 = __LINE__, func_00134B58(msg)))
#define HHMO_ASSERT_TYPE(self) HH_ASSERT_S((self)->objtype == HHMO_OBJTYPE, D_001FFFD8, D_00200030)
#define HHMO_ASSERT_SELF(self) HH_ASSERT_S((self) != NULL, "self != NULL", "ヌルオブジェクトが渡されました")
#define NULL ((void *)0)

/* VU1 microprogram DMA chains in .vutext. D_001C5BC0 is the default static-model program,
 * the hottest VU1 code in heavy scenes. */
extern char D_001C5BC0[], D_001C61F0[], D_001C68D0[], D_001C6FB0[], D_001C76A0[], D_001C7DB0[],
            D_001CA790[], D_001CAEB0[], D_001CB6E0[], D_001CBE00[], D_001CC640[], D_001CCE10[],
            D_001CD710[], D_001CDEF0[], D_001CE6E0[], D_001CEDC0[], D_001CF4E0[], D_001CFBE0[],
            D_001D0240[], D_001D0940[], D_001D1520[], D_001D1BD0[];

/* Choose the VU1 microprogram for a model mesh from its material/draw flags. */
char *func_0011A0E0(HHModel *self)
{
    HHModelWork *w = self->work;
    HHMesh *m = w->mesh;
    int *t = m->tbl + m->n6;
    unsigned char *ext = (unsigned char *)(t + m->texturecount);
    HHMaterial *l;

    if (m->local == 0) {
        if (w->f424 != 0.0f || w->i400 > 0)
            return D_001CFBE0;
        if (m->flags & 2)
            return D_001CF4E0;
        if (w->i412 != 0) {
            l = *w->mat;
            if (l->u != 0.0f || l->v != 0.0f)
                return D_001D1520;
            if (!(m->flags & 4))
                return D_001CE6E0;
            return m->kind < 5 ? D_001CC640 : D_001CD710;
        }
        if (!(m->flags & 4)) {
            if ((ext[7] & 2) || (!w->light[0] && !w->light[1] && !w->light[2])) {
                l = *w->mat;
                if (l->u != 0.0f || l->v != 0.0f)
                    return (m->flags & 0x80) ? D_001D1BD0 : D_001C6FB0;
                return (m->flags & 0x80) ? D_001C76A0 : D_001C5BC0;
            }
            l = *w->mat;
            if (l->u != 0.0f || l->v != 0.0f)
                return (m->flags & 0x80) ? D_001D1BD0 : D_001D0940;
            return (m->flags & 0x80) ? D_001C7DB0 : D_001C68D0;
        }
        return m->kind < 5 ? D_001CA790 : D_001CB6E0;
    }
    if (w->f424 != 0.0f || w->i400 > 0)
        return D_001D0240;
    if (w->i412 != 0) {
        if (!(m->flags & 4))
            return D_001CEDC0;
        return m->kind < 5 ? D_001CCE10 : D_001CDEF0;
    }
    if (!(m->flags & 4))
        return D_001C61F0;
    return m->kind < 5 ? D_001CAEB0 : D_001CBE00;
}

extern float (*func_00111B20(void *camera))[4];               /* camera world->screen matrix */
extern float (*func_00121C00(void *obj))[4];                   /* object world matrix */

/* Screen-space depth of the mesh origin (z / w). */
float func_0011A390(HHModel *self)
{
    HHModelWork *w = self->work;
    HHMesh *m = w->mesh;
    sceVu0FMATRIX mt, ml;
    sceVu0FVECTOR v, p;
    float (*ws)[4];

    if (!m)
        return 0.0f;
    ws = func_00111B20(func_00139138()->camera);
    if (self->objtype != HHMO_OBJTYPE || !m->local)
        hhVu0MulMatrix(mt, ws, func_00121C00(self));
    else {
        hhVu0MulMatrix(ml, func_00121C00(*w->bones), w->local);
        hhVu0MulMatrix(mt, ws, ml);
    }
    hhVu0CopyVector(p, m->ofs);
    p[3] = 1.0f;
    hhVu0ApplyMatrix(v, mt, p);
    return v[2] / (1.0f / v[3]);
}

/* Motion data as the track handlers see it (hhobject.h's HHMotionData). */
typedef struct HHMoMotionClip { char pad0[0x14]; unsigned short end; } HHMoMotionClip;
typedef struct HHMoMotion {
    char pad0[0x88];
    union {
        int fixed;                       /* +0x88 frame in 16.16 */
        struct { unsigned short fraction; short whole; } part;
    } frame;
    int *refcount;
    HHMoMotionClip *clip;                /* +0x90 */
} HHMoMotion;

/* The key-seek of hhobject.c's track handlers (see there). */
typedef union HHKeyCursor { short *s; void *v; } HHKeyCursor;

static inline short *hh_model_motion_seek(HHMoMotion *motion, short **cur, int stride)
{
    HHKeyCursor *cursor = (HHKeyCursor *)cur;
    short *key = cursor->s;
    int frame = motion->frame.part.whole;
    short *p, *q;
    int next, f;
    short nx;

    q = key;
    if (frame < key[0]) {
        do {
            p = q - stride;
            q = p;
        } while (motion->frame.part.whole < p[0]);
        cursor->s = p;
        key = p;
    }
    {
        short *s = key, *t;     /* the forward loop's own key copy, made before the tests */

        next = key[stride];
        f = ((short *)&motion->frame)[1];
        if (f >= next) {
            if (next != motion->clip->end) {
                do {
                    nx = s[stride * 2];
                    do {        /* the empty loop orders the key copy before the store */
                        next = nx;
                        t = s + stride;
                    } while (0);
                    s = t;
                    *cur = t;
                } while (((short *)&motion->frame)[1] >= next && next != motion->clip->end);
                key = t;
            }
        }
    }
    return key;
}

/* Interpolation position between a key and the next (the key's own frame when they coincide). */
#define HHMO_KEY_T(t, motion, key, stride)                                                       \
    if ((key)[0] == (key)[stride])                                                                \
        t = (key)[0];                                                                             \
    else                                                                                          \
        t = ((motion)->frame.fixed * (1.0f / 65536.0f) - (key)[0]) / ((key)[stride] - (key)[0])

void func_0011F2A0(HHModel *self, int v);
void func_0011F308(HHModel *self, float f);
void func_0011F318(HHModel *self, int v);
void hhModelUVOffsetSet(HHModel *self, int i, float u, float v);
void hhModelMaterialTextureChange(HHModel *self, int i, int t);

/* Motion track 0x4A: morph scale and target weights (1/4096), interpolated. */
void func_0011A4A8(HHModel *self, int track, short **cursor)
{
    HHModelWork *w = self->work;
    HHMoMotion *motion = self->motion;
    short *key = hh_model_motion_seek(motion, cursor, 5);
    float t;

    HHMO_KEY_T(t, motion, key, 5);
    w->morphw[0] = (t * (key[6] - key[1]) + key[1]) * (1.0f / 4096.0f);
    w->morphw[1] = (t * (key[7] - key[2]) + key[2]) * (1.0f / 4096.0f);
    w->morphw[2] = (t * (key[8] - key[3]) + key[3]) * (1.0f / 4096.0f);
    w->morphw[3] = (t * (key[9] - key[4]) + key[4]) * (1.0f / 4096.0f);
}

/* Motion track 0x3F: the 0x3F message's three parameters, the last two interpolated. */
void func_0011A660(HHModel *self, int track, short **cursor)
{
    HHMoMotion *motion = self->motion;
    short *key = hh_model_motion_seek(motion, cursor, 4);
    float t;

    HHMO_KEY_T(t, motion, key, 4);
    func_0011F2A0(self, key[1]);
    func_0011F308(self, (t * ((*cursor)[6] - (*cursor)[2]) + (*cursor)[2]) / 100.0f);
    func_0011F318(self, t * ((*cursor)[7] - (*cursor)[3]) + (*cursor)[3]);
}

/* Motion track 0x47: a material slot's UV offset (1/1024), interpolated. */
void func_0011A800(HHModel *self, int track, short **cursor)
{
    HHMoMotion *motion = self->motion;
    short *key = hh_model_motion_seek(motion, cursor, 4);
    float t;

    HHMO_KEY_T(t, motion, key, 4);
    hhModelUVOffsetSet(self, key[1], (t * (key[6] - key[2]) + key[2]) * (1.0f / 1024.0f),
                       (t * (key[7] - key[3]) + key[3]) * (1.0f / 1024.0f));
}

/* Motion track 0x30: material texture changes; every key at the current frame applies. */
void func_0011A968(HHModel *self, int track, short **cursor)
{
    enum { TEXTURE_KEY_SHORTS = 2 };
    HHMoMotion *motion = self->motion;
    int stride = TEXTURE_KEY_SHORTS;
    short *key = hh_model_motion_seek(motion, cursor, TEXTURE_KEY_SHORTS);
    int i = 0;

    do {
        unsigned char *pair = (unsigned char *)&key[i * stride] + sizeof(short);

        hhModelMaterialTextureChange(self->owner, pair[0], pair[1]);
        key = *cursor;
        i--;
    } while (key[0] == key[i * stride]);
}

void func_0011E130(HHModel *self, int i, void *light);
void func_0011F1A0(HHModel *self, int v);
void func_0011F2A0(HHModel *self, int v);
void func_0011F308(HHModel *self, float f);
void func_0011F318(HHModel *self, int v);
void func_0011DFC0(HHModel *self, int id);
HHModel *func_0011DDA0();
extern void *func_001214A8(void *self, int handle);           /* object lookup by handle */

/* Object message handler. */
int func_0011AA90(HHModel *self, int msg, unsigned short *arg)
{
    int ret = 0;
    void *light;

    switch (msg) {
    case 0x10001:
        ret = (int)func_0011DDA0();
        break;
    case 0x28:
        func_0011DFC0(self, arg[0] | (arg[1] << 16));
        break;
    case 0x39:
        if (arg[1] || arg[2]) {
            light = func_001214A8(self, arg[1] | (arg[2] << 16));
            if (light)
                func_0011E130(self, arg[0], light);
        } else
            func_0011E130(self, arg[0], 0);
        break;
    case 0x3F:
        func_0011F2A0(self, (short)arg[0]);
        func_0011F308(self, (short)arg[1] / 100.0f);
        func_0011F318(self, (short)arg[2]);
        break;
    case 0x40:
        func_0011F1A0(self, (short)arg[0]);
        break;
    }
    return ret;
}

void func_0011A968(); void func_0011A660(); void func_0011A800(); void func_0011A4A8();

/* Callback lookup for model messages. */
void *func_0011ABF8(int msg)
{
    if (msg == 0x30)
        return func_0011A968;
    if (msg == 0x3F)
        return func_0011A660;
    if (msg == 0x47)
        return func_0011A800;
    if (msg == 0x4A)
        return func_0011A4A8;
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_001FFFD8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200000);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200030);

/* GS GIF tag (Sony libgraph layout). */
typedef struct sceGifTag {
    unsigned long NLOOP:15;
    unsigned long EOP:1;
    unsigned long pad16:16;
    unsigned long id:14;
    unsigned long PRE:1;
    unsigned long PRIM:11;
    unsigned long FLG:2;
    unsigned long NREG:4;
    unsigned long REGS0:4, REGS1:4, REGS2:4, REGS3:4, REGS4:4, REGS5:4, REGS6:4, REGS7:4;
    unsigned long REGS8:4, REGS9:4, REGS10:4, REGS11:4, REGS12:4, REGS13:4, REGS14:4, REGS15:4;
} sceGifTag;
typedef unsigned int uint32;
typedef struct HHQword { unsigned int w[4]; } HHQword;
extern unsigned int D_002A92D8[];                              /* packet assembly buffer */
#define PACKET_BUFFER ((uint32)D_002A92D8)
#define PACKET_BUFFER_SIZE 0x16000
extern sceGifTag D_001D8050;                                   /* vertex GIF tag in use */
extern sceGifTag D_001D8060;                                   /* untextured */
extern sceGifTag D_001D8070;                                   /* textured */
#define HH_FBITS(x) ({ float _f = (x); *(uint32 *)&_f; })

typedef struct HHMeshBlock {
    unsigned char mat, pad;
    unsigned short start;
    /* The first two batches read the low halfword directly after the size store. */
    union {
        struct { unsigned int count:16, reserved:16; } fields;
        unsigned short words[2];
    } range;
    unsigned char bone[8];
} HHMeshBlock;

/* Upload the two sets of bone matrices to VU memory starting at ofs[5]. */
#define HH_MODEL_BONES(dp) {                                                              \
    int j;                                                                                \
    int address, next_address;                                                            \
    for (j = 0; j < 8; j++) {                                                             \
        if (hdr->bone[j] == 255)                                                          \
            continue;                                                                     \
        *dp++ = 0x30000004;                                                               \
        *dp++ = (uint32)md->bonemtx[pass * mh->local + hdr->bone[j]];                     \
        *dp++ = 0;                                                                        \
        address = (ofs[5] + j * 4) | 0x8000;                                              \
        *dp++ = address | 0x6C040000;                                                     \
        *dp++ = 0x30000004;                                                               \
        *dp++ = (uint32)md->bonemtx[(pass + 2) * mh->local + hdr->bone[j]];               \
        *dp++ = 0;                                                                        \
        next_address = (ofs[5] + j * 4 + 32) | 0x8000;                                    \
        *dp++ = next_address | 0x6C040000;                                                \
    }                                                                                     \
}

/* Material parameters at VU top + 6. */
#define HH_MODEL_MATERIAL(dp) {                                                           \
    *dp++ = 0x10000001;                                                                   \
    *dp++ = 0;                                                                            \
    *dp++ = 0;                                                                            \
    *dp++ = 0x6C018006;                                                                   \
    dp[0] = HH_FBITS(mats[hdr->mat].b6);                                                  \
    dp[3] = HH_FBITS(1.0f - mats[hdr->mat].b5 * (1.0f / 128.0f));                         \
    dp += 4;                                                                              \
}

/* VIF/DMA for one mesh block: per batch of ofs[6] vertices (strips overlap by 2), the GIF tag and
 * per-block parameters (VU mem[top+0..6]), bone matrices for skinned meshes, then one UNPACK per
 * vertex stream by DMA reference into the mesh data, and MSCNT. */
unsigned int *hh_model_mesh_block_packet_create(HHModel *self, unsigned int *dp, int blk, int pass,
                                                unsigned short *size, int textured, int *ofs)
{
    HHModelWork *md = self->work;
    HHMesh *mh = md->mesh;
    HHMeshBlock *hdr = (HHMeshBlock *)((char *)mh + mh->blk[blk]);
    HHMeshMat *mats;
    int *tex;
    int b, n;

    if (mh->flags & 2) {
        D_001D8060.PRIM = 0xCC;
        D_001D8060.NREG = 4;
        D_001D8060.REGS0 = 14;
        D_001D8060.REGS1 = 2;
        D_001D8060.REGS2 = 1;
        D_001D8060.REGS3 = 4;
        D_001D8070.PRIM = 0xDC;
        D_001D8070.NREG = 4;
        D_001D8070.REGS0 = 14;
        D_001D8070.REGS1 = 2;
        D_001D8070.REGS2 = 1;
        D_001D8070.REGS3 = 4;
    } else {
        D_001D8060.NREG = 3;
        D_001D8060.REGS0 = 2;
        D_001D8060.REGS1 = 1;
        D_001D8060.REGS2 = 4;
        D_001D8070.NREG = 3;
        D_001D8070.REGS0 = 2;
        D_001D8070.REGS1 = 1;
        D_001D8070.REGS2 = 4;
        if ((!(mh->flags & 4) && md->i412 == 0) || (mh->flags & 8)) {
            D_001D8060.PRIM = 0x4C;
            D_001D8070.PRIM = 0x5C;
        } else {
            D_001D8060.PRIM = 0x6C;
            D_001D8070.PRIM = 0x7C;
        }
    }
    tex = mh->tbl + mh->n6;
    mats = (HHMeshMat *)(tex + mh->texturecount);
    if (textured)
        D_001D8050 = D_001D8070;
    else
        D_001D8050 = D_001D8060;

    for (b = 0; b < (hdr->range.fields.count + ofs[6] - 3) / ofs[6]; b++) {
        if (b < 2) {
            if (b == 0) {
                if (mh->local)
                    HH_MODEL_BONES(dp);
                HH_MODEL_MATERIAL(dp);
            }
            *dp++ = 0x10000005;
            *dp++ = 0;
            *dp++ = 0;
            *dp++ = 0x6C058000;
            if (b == 0)
                *size = dp - D_002A92D8;
            dp += 4;
            if ((b + 1) * ofs[6] + 1 < hdr->range.words[0])
                n = ofs[6] + 2;
            else
                n = hdr->range.words[0] - b * ofs[6];
            D_001D8050.NLOOP = n;
            *(HHQword *)dp = *(HHQword *)&D_001D8050;
            dp += 4;
            *dp++ = 0;
            *dp++ = 0;
            *(float *)dp++ = mats[hdr->mat].b6 * (1.0f / 128.0f);
            *dp = 0;
            dp += 5;
            if (textured)
                *dp++ = 92;
            else
                *dp++ = 76;
            *dp++ = 0;
            *dp++ = 27;
            *dp++ = 0;
            if (b == 1) {
                if (mh->local)
                    HH_MODEL_BONES(dp);
                HH_MODEL_MATERIAL(dp);
            }
        } else {
            *dp++ = 0x10000001;
            *dp++ = 0;
            *dp++ = 0;
            *dp++ = 0x6C018001;
            if ((b + 1) * ofs[6] + 1 < hdr->range.fields.count)
                n = ofs[6] + 2;
            else
                n = hdr->range.fields.count - b * ofs[6];
            D_001D8050.NLOOP = n;
            *(HHQword *)dp = *(HHQword *)&D_001D8050;
            dp += 4;
        }

        if (ofs[3]) {
            if (!(mh->flags & 0x10)) {
                unsigned int address;

                *dp++ = ((n + (hdr->start & 7) + 7) / 8) | 0x30000000;
                *dp++ = (uint32)md->col + ((hdr->start + b * ofs[6]) / 8) * 16;
                *dp++ = 0;
                address = (ofs[3] - (hdr->start & 7)) | 0x8000;
                *dp++ = address | (((n + (hdr->start & 7) + 7) / 8) << 19) | 0x6F000000;
            } else {
                unsigned int address;

                *dp++ = ((n + (hdr->start & 3) + 3) / 4) | 0x30000000;
                *dp++ = (uint32)md->col + ((hdr->start + b * ofs[6]) / 4) * 16;
                *dp++ = 0;
                address = (ofs[3] - (hdr->start & 3)) | 0x8000;
                *dp++ = address | (((n + (hdr->start & 3) + 3) / 4) << 18) | 0x6E004000;
            }
        }
        if (ofs[2]) {
            unsigned int address;

            *dp++ = ((n + (hdr->start & 1) + 1) / 2) | 0x30000000;
            *dp++ = (uint32)md->uv + ((b * ofs[6] + hdr->start) / 2) * 16;
            *dp++ = 0;
            address = (ofs[2] - (hdr->start & 1)) | 0x8000;
            *dp++ = address | (((n + (hdr->start & 1) + 1) / 2) << 17) | 0x6D000000;
        }
        if (ofs[1]) {
            unsigned int address;

            *dp++ = ((n + (hdr->start & 3) + 3) / 4) | 0x30000000;
            *dp++ = (uint32)md->nor + ((b * ofs[6] + hdr->start) / 4) * 16;
            *dp++ = 0;
            address = (ofs[1] - (hdr->start & 3)) | 0x8000;
            *dp++ = address | (((n + (hdr->start & 3) + 3) / 4) << 18) | 0x6E000000;
        }
        {
            unsigned int address;

            *dp++ = ((n + (hdr->start & 1) + 1) / 2) | 0x30000000;
            *dp++ = (uint32)md->ver + ((b * ofs[6] + hdr->start) / 2) * 16;
            *dp++ = 0;
            address = (ofs[0] - (hdr->start & 1)) | 0x8000;
            *dp++ = address | (((n + (hdr->start & 1) + 1) / 2) << 17) | 0x6D000000;
        }
        *dp++ = 0x10000000;
        *dp++ = 0;
        *dp++ = 0;
        *dp++ = 0x17000000;
    }
    if ((hdr->range.fields.count + ofs[6] - 3) / ofs[6] == 1) {
        *dp++ = 0x10000004;
        *dp++ = 0;
        *dp++ = 0;
        *dp = 0x6C048000;
        dp += 17;
        if (mh->local)
            HH_MODEL_BONES(dp);
        *dp++ = 0x10000000;
        *dp++ = 0;
        *dp++ = 0;
        *dp++ = 0;
    }
#line 1114
    HH_ASSERTMSG((uint32)dp-PACKET_BUFFER <= PACKET_BUFFER_SIZE, ("パケットバッファを使い切りました。確保%dバイト、使用%dバイト", PACKET_BUFFER_SIZE, (uint32)dp-PACKET_BUFFER));
    return dp;
}
#undef HH_MODEL_BONES
#undef HH_MODEL_MATERIAL

extern HHQword D_001D8080;                                     /* GIF tag template (VU mem[24]) */
extern int D_001D7FE8;                                         /* build mesh blocks in reverse order */
extern void *func_0014A420(int size);                          /* packet buffer alloc */
extern void func_0014A530(void *pkt);                          /* packet buffer free */
extern void *func_001BCF94(void *d, const void *s, int n);     /* memcpy */
unsigned int *hh_model_mesh_block_packet_create(HHModel *self, unsigned int *p, int blk, int pass,
                                                unsigned short *size, int textured, int *ofs);

/* Build the model's VU1 packets: a data header (VU mem[0..31]) and one packet per mesh block, twice
 * (double buffer), plus the DMA call chains that the draw function kicks. */
unsigned int *hh_model_mesh_packet_create(HHModel *self)
{
    HHModelWork *md = self->work;
    HHMesh *mh = md->mesh;
    unsigned short size[64];
    unsigned short end[64];
    unsigned short texofs[64];
    int ofs[7];
    unsigned int *p, *a, *b;
    unsigned char *hdr;
    int pass, i, blk, bytes, prev;

    if (mh->flags & 2) {
        ofs[6] = 24; ofs[0] = 8; ofs[1] = 42; ofs[2] = 76; ofs[3] = 110; ofs[5] = 144; ofs[4] = 208;
    } else {
        ofs[6] = 40; ofs[0] = 8; ofs[1] = 58; ofs[2] = 108; ofs[3] = 158; ofs[5] = 208; ofs[4] = 272;
    }
    for (pass = 0; pass < 2; pass++) {
        p = D_002A92D8;
        *p++ = 0x10000020;
        *p++ = 0;
        *p++ = 0x03000022;
        *p++ = 0x6C200000;
        p += 96;
        *(HHQword *)p = D_001D8080;
        p += 12;
        *(HHQword *)p = *(HHQword *)mh->ofs;
        p += 4;
        *p++ = ofs[0];
        *p++ = ofs[1];
        *p++ = ofs[2];
        *p++ = ofs[3];
        *p++ = ofs[4];
        *p++ = ofs[5];
        *p++ = 0;
        *p++ = 0;
        p += 4;
        *p++ = 76;
        *p++ = 0;
        *p++ = 27;
        *p++ = 0;
        *p++ = 0x10000000;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0x10000000;
        *p++ = 0;
        *p++ = 0x020001EF;
        *p++ = 0x14000000;
        for (i = 0; i < mh->n6; i++) {
            blk = D_001D7FE8 ? mh->n6 - i - 1 : i;
            hdr = (unsigned char *)md->mesh + mh->blk[blk];
            if (md->mat[*hdr]->tex == 0)
                p = hh_model_mesh_block_packet_create(self, p, blk, pass, &size[blk], 0, ofs);
            else
                p = hh_model_mesh_block_packet_create(self, p, blk, pass, &size[blk], 1, ofs);
            p[-4] = 0x60000000;
            end[i] = ((unsigned int)p - (unsigned int)D_002A92D8) >> 2;
        }
        bytes = (char *)p - (char *)D_002A92D8;
        if (pass == 0) {
            if (md->pktbuf[0])
                func_0014A530(md->pktbuf[0]);
            {
                int sz = (mh->n6 * 24 + bytes) * 4;
                sz += mh->n6 * 2;
                sz += mh->n6 * 2;
                md->pktbuf[0] = func_0014A420(sz + 64);
            }
#line 1364
            HH_ASSERT_S(md->pktbuf[0] != NULL, "md->pktbuf[0] != NULL", "メモリが確保できません。");
            md->pktbuf[1] = md->pktbuf[0] + (bytes >> 2);
            md->pktbuf[2] = md->pktbuf[1] + (bytes >> 2);
            md->pktbuf[3] = md->pktbuf[2] + (bytes >> 2);
            md->chainA[0] = md->pktbuf[3] + (bytes >> 2);
            md->chainA[1] = md->chainA[0] + mh->n6 * 8 + 4;
            md->chainB[0] = md->chainA[1] + mh->n6 * 8 + 4;
            md->chainB[1] = md->chainB[0] + mh->n6 * 4 + 4;
            md->blkofs = (unsigned short *)(md->chainB[1] + mh->n6 * 4 + 4);
            md->texofs = md->blkofs + mh->n6;
        }
        func_001BCF94(md->pktbuf[pass], D_002A92D8, bytes);
    }
    func_001BCF94(md->blkofs, size, mh->n6 * 2);
    for (pass = 0; pass < 2; pass++) {
        a = md->chainA[pass];
        b = md->chainB[pass];
        prev = 0;
        for (i = 0; i < mh->n6; i++) {
            blk = D_001D7FE8 ? mh->n6 - i - 1 : i;
            hdr = (unsigned char *)md->mesh + mh->blk[blk];
            if (md->mat[*hdr]->tex) {
                *a = 0x10000000;
                texofs[i] = ((unsigned int)a - (unsigned int)md->chainA[pass]) >> 2;
                a++;
                *a++ = 0;
                *a++ = 0;
                *a++ = 0;
            }
            *a++ = 0x50000000;
            *b++ = 0x50000000;
            *a++ = (unsigned int)(md->pktbuf[pass] + prev);
            *b++ = (unsigned int)(md->pktbuf[2 + pass] + prev);
            *a++ = 0;
            *b++ = 0;
            *a++ = 0;
            *b++ = 0;
            prev = end[i];
        }
        *a++ = 0x60000000;
        *b++ = 0x60000000;
        *a++ = 0;
        *b++ = 0;
        *a++ = 0;
        *b++ = 0;
        *a++ = 0;
        *b++ = 0;
    }
    func_001BCF94(md->texofs, texofs, mh->n6 * 2);
    func_001BCF94(md->pktbuf[2], md->pktbuf[0], (char *)md->pktbuf[2] - (char *)md->pktbuf[0]);
    return p;
}

extern HHMesh *func_0013C438(int fh, void *cb);               /* mesh load (cb loads the textures) */
extern void func_0013C480(HHMesh *mesh, void *cb);             /* mesh close */
extern HHMaterial *func_00133C10(void);                        /* material create */
extern void func_00134038(HHMaterial *mat, int id);
extern void func_00134C90(HHModel *self);                      /* bone setup */
extern void *func_001191C0(int a, int size);                   /* alloc */
extern void hhMemCommentSet(void *p, const char *comment);
extern const char D_00200160[];                               /* "ModelMaterial" */
extern void func_00133F08(HHMaterial *mat, int tex);           /* material texture set */
void func_0011F0A8(HHMesh *m);
void func_0011F128(HHMesh *m);
unsigned int *hh_model_mesh_packet_create(HHModel *self);

/* Load a mesh into the model: data pointers, materials, packets. */
void func_0011C098(HHModel *self, int fh)
{
    HHModelWork *w = self->work;
    HHMesh *m;
    int *tex;
    HHMeshMat *mm, *first;
    unsigned short nv;
    int i;
    HHMaterial **materials;

    if (w->mesh)
        func_0013C480(w->mesh, func_0011F128);
    m = func_0013C438(fh, func_0011F0A8);
    w->mesh = m;
    tex = m->tbl + m->n6;
    first = (HHMeshMat *)(tex + m->texturecount);
    w->ext = first + m->materialcount;
    if (m->flags & 1) {
        w->i396 = 1;
        if (m->flags & 2)
            hhObjectDrawPrioSet(self, 0x7F);
        else
            hhObjectDrawPrioSet(self, 0x7E);
    }
    nv = m->nver;
    {
        int off = m->blk[m->n6];
        w->ver = (char *)w->mesh + off;
        off += ((nv + 1) >> 1) * 16;
        w->nor = (char *)w->mesh + off;
        off += ((nv + 3) >> 2) * 16;
        w->uv = (char *)w->mesh + off;
        off += ((nv + 1) >> 1) * 16;
        w->col = (char *)w->mesh + off;
    }
    if (m->local) {
        materials = func_001191C0(0, (m->local * 16 + ((m->materialcount + 3) >> 2)) * 16);
        w->mat = materials;
        w->bonemtx = (sceVu0FMATRIX *)((char *)materials + ((m->materialcount + 3) >> 2) * 16);
        hhMemCommentSet(materials, D_00200160);
        func_00134C90(self);
    } else {
        materials = func_001191C0(0, m->materialcount * 4);
        w->mat = materials;
        hhMemCommentSet(materials, D_00200160);
        w->bonemtx = 0;
    }
    mm = first;
    for (i = 0; i < m->materialcount; i++) {
        HHMaterial *mat = func_00133C10();
        w->mat[i] = mat;
        func_00134038(mat, mm->id);
        if (mm->tex != 0xFF)
            func_00133F08(w->mat[i], tex[mm->tex]);
        mm++;
    }
    do {
        hh_model_mesh_packet_create(self);
    } while (0);
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200160);

/* Checks reported through 0x1051d0 (file string still emitted by asm). */
extern void func_001051D0(const char *file, int line, const char *expr);
#define HH_CHECK(e) ((e) ? (void)0 : func_001051D0(__FILE__, __LINE__, #e))
extern void func_00133C78(HHMaterial *mat);                   /* material release */
extern void hhMemFreePtr(void *pp);                            /* free *pp, clear it */

#ifdef EVA2_DESKTOP
static void continued_free(HHModel *self);
#endif

/* Free callback: release materials and mesh, free the work allocations. */
void func_0011C2F8(HHModel *self, HHModelWork *work)
{
    HHModelWork *w;
    HHMesh *m;
    int i;

#line 1584
    HH_CHECK(self != NULL);
    HH_CHECK(self->objtype == HHMO_OBJTYPE);
    w = work;
#ifdef EVA2_DESKTOP
    continued_free(self);
#endif
    m = w->mesh;
    if (m) {
        for (i = 0; i < m->materialcount; i++)
            func_00133C78(w->mat[i]);
        func_0013C480(w->mesh, func_0011F128);
        w->mesh = 0;
    }
    if (w->pktbuf[0])
        func_0014A530(w->pktbuf[0]);
    if (w->mat)
        hhMemFreePtr(&w->mat);
    if (w->buf312)
        hhMemFreePtr(&w->buf312);
    if (w->bones)
        hhMemFreePtr(&w->bones);
    hhMemFreePtr(&w);
    self->work = 0;
}


extern void func_0012E410(const char *name);                   /* profile begin */
extern void func_0012E5E0(const char *name);                   /* profile end */

/* m = inverse of src (Gauss-Jordan in place, no pivoting). */
void func_0011C440(sceVu0FMATRIX m, sceVu0FMATRIX src)
{
    int i, j, k;
    float p, d;

    func_0012E410("MatrixInv");
    hhVu0CopyMatrix(m, src);
    for (i = 0; i < 4; i++) {
        p = m[i][i];
        for (k = 0; k < 4; k++)
            m[i][k] /= p;
        m[i][i] = 1.0f / p;
        for (j = 0; j < 4; j++) {
            if (j == i)
                continue;
            d = m[j][i];
            for (k = 0; k < 4; k++) {
                if (k != i)
                    m[j][k] -= m[i][k] * d;
                else
                    m[j][k] = -d / p;
            }
        }
    }
    func_0012E5E0("MatrixInv");
}

/* m = inverse of src: func_0011C440's elimination unrolled, without the profile marks. */
void func_0011C590(sceVu0FMATRIX m, sceVu0FMATRIX src)
{
    float p, d;

    hhVu0CopyMatrix(m, src);
    p = m[0][0];
    m[0][1] /= p; m[0][2] /= p; m[0][3] /= p;
    m[0][0] = 1.0f / p;
    d = m[1][0];
    m[1][0] = -d / p; m[1][1] -= m[0][1] * d; m[1][2] -= m[0][2] * d; m[1][3] -= m[0][3] * d;
    d = m[2][0];
    m[2][0] = -d / p; m[2][1] -= m[0][1] * d; m[2][2] -= m[0][2] * d; m[2][3] -= m[0][3] * d;
    d = m[3][0];
    m[3][0] = -d / p; m[3][1] -= m[0][1] * d; m[3][2] -= m[0][2] * d; m[3][3] -= m[0][3] * d;
    p = m[1][1];
    m[1][0] /= p; m[1][2] /= p; m[1][3] /= p;
    m[1][1] = 1.0f / p;
    d = m[0][1];
    m[0][0] -= m[1][0] * d; m[0][1] = -d / p; m[0][2] -= m[1][2] * d; m[0][3] -= m[1][3] * d;
    d = m[2][1];
    m[2][0] -= m[1][0] * d; m[2][1] = -d / p; m[2][2] -= m[1][2] * d; m[2][3] -= m[1][3] * d;
    d = m[3][1];
    m[3][0] -= m[1][0] * d; m[3][1] = -d / p; m[3][2] -= m[1][2] * d; m[3][3] -= m[1][3] * d;
    p = m[2][2];
    m[2][0] /= p; m[2][1] /= p; m[2][3] /= p;
    m[2][2] = 1.0f / p;
    d = m[0][2];
    m[0][0] -= m[2][0] * d; m[0][1] -= m[2][1] * d; m[0][2] = -d / p; m[0][3] -= m[2][3] * d;
    d = m[1][2];
    m[1][0] -= m[2][0] * d; m[1][1] -= m[2][1] * d; m[1][2] = -d / p; m[1][3] -= m[2][3] * d;
    d = m[3][2];
    m[3][0] -= m[2][0] * d; m[3][1] -= m[2][1] * d; m[3][2] = -d / p; m[3][3] -= m[2][3] * d;
    p = m[3][3];
    m[3][0] /= p; m[3][1] /= p; m[3][2] /= p;
    m[3][3] = 1.0f / p;
    d = m[0][3];
    m[0][0] -= m[3][0] * d; m[0][1] -= m[3][1] * d; m[0][2] -= m[3][2] * d; m[0][3] = -d / p;
    d = m[1][3];
    m[1][0] -= m[3][0] * d; m[1][1] -= m[3][1] * d; m[1][2] -= m[3][2] * d; m[1][3] = -d / p;
    d = m[2][3];
    m[2][0] -= m[3][0] * d; m[2][1] -= m[3][1] * d; m[2][2] -= m[3][2] * d; m[2][3] = -d / p;
}

/* GS sprite packet: GIF tag, PRIM, RGBAQ, two XYZ2 corners (offset 0x700 / 0xe40). */
extern const unsigned long D_002001B0[2];                     /* GIF tag (still emitted by asm) */
void func_0011C918(unsigned long *p, short *r, unsigned int color)
{
    short x = r[0], y = r[1];

    p[0] = D_002001B0[0];
    p[1] = D_002001B0[1];
    p[2] = 0x46;
    p[3] = color;
    p[4] = ((unsigned long)(x + 0x700) << 4) | ((unsigned long)(y + 0xE40) << 19);
    p[5] = ((unsigned long)(x + r[2] + 0x700) << 4) | ((unsigned long)(y + r[3] + 0xE40) << 19);
}

extern char D_00333870[];
extern short D_001D8090[4];
extern void func_00109148(void);
extern void func_00109130(void);
extern void func_0013FAD8(void *gs, int a, int b, int c, int d, int e, int f, int g, int h);
extern void func_0013F9C8(void *gs, int a, int b, int c, int d, int e);
extern unsigned long *func_0010A070(int size);
extern void func_001095A8(unsigned long *p, int n);

void func_0011C990(void)
{
    unsigned long *p;

    func_00109148();
    func_0013FAD8(D_00333870, 1, 0, 0, 2, 0, 0, 1, 1);
    func_00109130();
    p = func_0010A070(0x30);
    func_0011C918(p, D_001D8090, -1);
    func_001095A8(p, 3);
    func_00109148();
    func_0013FAD8(D_00333870, 1, 6, 0, 0, 0, 0, 1, 2);
    func_0013F9C8(D_00333870, 0, 2, 0, 1, 0);
    func_00109130();
}

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_002001B0);

#include "game/texture.h"
typedef struct HHLightWork { float dir[4], col[4]; } HHLightWork;
typedef struct HHLight { char pad0[228]; HHLightWork *work; } HHLight;

/* Engine/library calls used by the draw (names inferred from use). */
extern unsigned int func_00134040(HHMaterial *mat);            /* material RGBA (alpha in bits 24..31) */
extern float (*func_00111B38(void *camera))[4];                /* camera world->clip matrix */
extern float func_00112FF8(void *camera);                      /* camera projection scale */
extern void func_00117E30(void *light, float *dir);            /* directional light: direction */
extern void func_00118060(void *light, float *dir, HHModel *obj); /* point light: direction to obj */
extern void func_00117EF8(void *light, float *col, HHModel *obj, float w); /* point light: colour */
extern void sceVu0Normalize(float *v0, float *v1);               /* sceVu0Normalize */
extern void sceVu0AddVector(float *v0, float *v1, float *v2);
extern void sceVu0ScaleVector(float *v0, float *v1, float t);      /* sceVu0ScaleVector */
extern void sceVu0InversMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1); /* sceVu0InversMatrix */
extern void sceVu0TransposeMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1); /* sceVu0TransposeMatrix */
extern void sceVu0UnitMatrix(sceVu0FMATRIX m);                    /* sceVu0UnitMatrix */
static inline void hhVu0Normalize(float *v0, float *v1) { sceVu0Normalize(v0, v1); }
static inline void hhVu0UnitMatrix(sceVu0FMATRIX m) { sceVu0UnitMatrix(m); }
static inline void hhVu0InversMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1) { sceVu0InversMatrix(m0, m1); }
static inline void hhVu0TransposeMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1) { sceVu0TransposeMatrix(m0, m1); }
static inline void hhVu0ScaleVector(float *v0, float *v1, float t) { sceVu0ScaleVector(v0, v1, t); }
static inline void hhVu0AddVector(float *v0, float *v1, float *v2) { sceVu0AddVector(v0, v1, v2); }
extern void func_00135180(HHModel *self, float *lightdir);     /* bone matrices */
extern void func_0011C590(sceVu0FMATRIX m0, sceVu0FMATRIX m1); /* inverse */
extern float func_0013C880(void);                              /* fog far */
extern float func_0013C870(void);                              /* fog near */
extern void func_0010A518(void);
extern void func_0010A528(void);
extern void func_00142BA0(unsigned int *tag);
extern int func_001099D8(void);
extern int func_001097F0(int addr, void *q, int n);
extern int func_00109490(unsigned int *chain);                /* DMA kick */
extern void func_0013FE00(void *gs, int on);
extern void func_0013FC20(void *gs, int a, int b, int on);
extern int func_001BDCE0(void);                                /* rand */
extern int D_00215828;                                         /* frame parity */
extern float D_002A9280[4][4];
extern float D_001D8040[4];
extern char D_001D7FF0[];
extern char D_00333980[];

#define HHMO_DRAW_LIGHT(slot) {                                                                   \
    if (md->lightx[slot].value && !(mats->flags & 2)) {                                           \
        func_00118060(md->light[slot], (float *)(pkt + 20 + slot * 4), self);                     \
        func_00117EF8(md->light[slot], (float *)(pkt + 68 + slot * 4), self, md->lightw[slot]);   \
    } else if (md->light[slot] != NULL && !(mats->flags & 2)) {                                   \
        func_00117E30(md->light[slot], (float *)(pkt + 20 + slot * 4));                           \
        *(HHQword *)(pkt + 68 + slot * 4) = *(HHQword *)((HHLight *)md->light[slot])->work->col;  \
    } else {                                                                                      \
        ((float *)pkt)[68 + slot * 4] = 0;                                                        \
        ((float *)pkt)[69 + slot * 4] = 0;                                                        \
        ((float *)pkt)[70 + slot * 4] = 0;                                                        \
    }                                                                                             \
}

/* Draw callback: cull by bounding sphere, fill this frame's packet header (VU mem[0..31]: matrices,
 * lights, fog, microprogram reference), set block textures, then kick the DMA chains (plus extra
 * passes for md->i400). */
#ifdef EVA2_DESKTOP
/* Models the PS2 does not draw must not use up the game's random numbers. */
static int beside_rand(void)
{
    static unsigned int seed = 1;

    seed = seed * 1103515245 + 12345;
    return seed >> 16;
}

int desktop_light_attack;

/* Whether a triangle is between the two ends of a line. The program's x, y and w are as good as places in the room. */
static int crosses(int line, float (*corner)[4], unsigned short *triangle)
{
    float *from = desktop_aim.from[line], way[3], p[3][3], n[3], d, t;
    int i, j, sides = 0;

    for (j = 0; j < 3; j++)
        way[j] = desktop_aim.to[line][j] - from[j];
    for (i = 0; i < 3; i++) {                   /* seen from the start of the line */
        float *c = corner[triangle[i]];

        p[i][0] = c[0] - 2048.0f * c[3] - from[0];
        p[i][1] = c[1] - 2048.0f * c[3] - from[1];
        p[i][2] = c[3] - from[2];
    }
#define CROSS_TO(o, a, b) (o[0] = a[1] * b[2] - a[2] * b[1], o[1] = a[2] * b[0] - a[0] * b[2], o[2] = a[0] * b[1] - a[1] * b[0])
#define DOT(a, b) (a[0] * b[0] + a[1] * b[1] + a[2] * b[2])
    for (i = 0; i < 3; i++) {
        CROSS_TO(n, p[i], p[(i + 1) % 3]);
        d = DOT(n, way);
        sides |= d > 0.0f ? 1 : d < 0.0f ? 2 : 0;
    }
    if (sides != 1 && sides != 2)
        return 0;
    for (j = 0; j < 3; j++) {
        p[1][j] -= p[0][j];
        p[2][j] -= p[0][j];
    }
    CROSS_TO(n, p[1], p[2]);
    d = DOT(n, way);
    t = d ? DOT(n, p[0]) / d : -1.0f;
#undef CROSS_TO
#undef DOT
    return t > 0.0f && t < 1.0f;
}

/* Whether the point of a click is on the model, and nearer than the last one there was. Most models are not
 * drawn where they are seen from the back, as a room's ceiling from above. */
static void aim_at(int who, float (*corner)[4], float (*facing)[4], unsigned char *both, unsigned short (*triangle)[3], int count)
{
    int i, j, k;

    if (desktop_aim.line) {
        for (i = 0; i < count; i++)
            desktop_aim.blocked |= crosses(0, corner, triangle[i]) || crosses(1, corner, triangle[i]);
        return;
    }

    for (i = 0; i < count; i++) {
        float part[3], sum = 0.0f, whole = 0.0f;
        int sides = 0;

        for (j = 0; j < 3; j++) {               /* how much of the triangle's other corners is at the point */
            float *a = corner[triangle[i][(j + 1) % 3]], *b = corner[triangle[i][(j + 2) % 3]];
            float ax = a[0] - desktop_aim.x * a[3], ay = a[1] - desktop_aim.y * a[3];
            float bx = b[0] - desktop_aim.x * b[3], by = b[1] - desktop_aim.y * b[3];

            part[j] = ax * by - ay * bx;
            sides |= part[j] > 0.0f ? 1 : part[j] < 0.0f ? 2 : 0;
            sum += part[j];
        }
        if (sides != 1 && sides != 2)
            continue;
        if (!both[triangle[i][0]]) {
            float *a = corner[triangle[i][0]], *b = corner[triangle[i][1]], *c = corner[triangle[i][2]], *n = facing[triangle[i][0]];
            float px = b[0] - a[0], py = b[1] - a[1], pw = b[3] - a[3], qx = c[0] - a[0], qy = c[1] - a[1], qw = c[3] - a[3];
            float x = py * qw - pw * qy, y = pw * qx - px * qw, w = px * qy - py * qx;

            if ((x * n[0] + y * n[1] + w * n[3] > 0.0f) != (x * a[0] + y * a[1] + w * a[3] < 0.0f))
                continue;
        }
        for (k = 0; k < 3; k++)
            whole += part[k] / sum * corner[triangle[i][k]][3];
        if (whole > 0.05f && whole < desktop_aim.w)
            desktop_aim.w = whole, desktop_aim.who = who;
    }
}

/* A model as posed for this picture. Each corner follows the model, or one or two of the eight bones its
 * block uses, as in the vertex programs (notes/vu1_1cce10.md). For the lighting, or without lamps for a click. */
static void light_model(HHModel *self, HHModelWork *md, int kind, float (*lamp)[4])
{
    static float corner[8192][4], facing[8192][4];
    static unsigned short triangle[8192][3];
    static unsigned char both[8192];            /* seen from both sides */
    HHMesh *mh = md->mesh;
    short (*ver)[4] = md->ver, (*uv)[4] = md->uv;
    signed char (*nor)[4] = md->nor;
    sceVu0FMATRIX *bone = &md->bonemtx[mh->local * D_00215828];
    HHMeshMat *mats = (HHMeshMat *)(mh->tbl + mh->n6 + mh->texturecount);
    sceVu0FMATRIX whole;
    int b, i, j, k, count = 0;

    if (kind == LIGHT_GIANT && mh->local) {         /* the bones for this picture. Drawing makes them only later. */
        static sceVu0FMATRIX dir;

        func_00135180(self, (float *)dir);
    }
    if (mh->nver > 8192)
        return;
    if (!mh->local)
        hhVu0MulMatrix(whole, func_00111B20(func_00139138()->camera), func_00121C00(self));
    for (b = 0; b < mh->n6; b++) {
        HHMeshBlock *block = (HHMeshBlock *)((char *)mh + mh->blk[b]);
        int first = block->start, end = first + block->range.fields.count;

        for (i = first; i < end && i < mh->nver; i++) {
            float p[3];

            for (j = 0; j < 3; j++)
                p[j] = ver[i][j] * mh->scale + mh->ofs[j];
            both[i] = mats[block->mat].b6 >> 7;
            for (k = 0; k < 4; k++)
                corner[i][k] = facing[i][k] = 0;
            for (j = 0; j < (mh->local ? 2 : 1); j++) {
                float weight = mh->local ? uv[i][2 + j] * (1.0f / 4096.0f) : 1.0f;
                float (*m)[4] = whole;

                if (mh->local) {
                    int which = block->bone[((j ? nor[i][3] : ver[i][3]) >> 2) & 7];

                    if (uv[i][2 + j] == 0 || which == 255)
                        continue;
                    m = bone[which];
                }
                for (k = 0; k < 4; k++) {
                    corner[i][k] += (m[0][k] * p[0] + m[1][k] * p[1] + m[2][k] * p[2] + m[3][k]) * weight;
                    facing[i][k] += (m[0][k] * nor[i][0] + m[1][k] * nor[i][1] + m[2][k] * nor[i][2]) * weight;
                }
            }
            if (i < first + 2 || count == 8192)
                continue;
            for (k = 0; k < 3; k++)     /* strips repeat a corner to go on elsewhere */
                if (*(int *)&ver[i - k][0] == *(int *)&ver[i - (k + 1) % 3][0] && ver[i - k][2] == ver[i - (k + 1) % 3][2])
                    break;
            if (k < 3)
                continue;
            triangle[count][0] = i - 2;
            triangle[count][1] = i - 1;
            triangle[count++][2] = i;
        }
    }
    if (lamp == NULL)
        aim_at(kind, corner, facing, both, triangle, count);
    else
        desktop_light_model(kind, corner, kind == LIGHT_GIANT ? facing : 0, mh->nver, triangle, count, lamp);
}

/* In attack scenes the Evas, the angels and what they hold have lamps. The city has its light painted in. */
static void light_giant(HHModel *self, HHModelWork *md, HHMeshMat *mats)
{
    unsigned int block[84] __attribute__((aligned(16))) = {0};
    unsigned int *pkt = block;
    float lamp[7][4];

    HHMO_DRAW_LIGHT(0);
    HHMO_DRAW_LIGHT(1);
    HHMO_DRAW_LIGHT(2);
    func_001BCF94(lamp[0], pkt + 20, 48);
    func_001BCF94(lamp[3], pkt + 68, 48);
    lamp[6][0] = 1.0f;
    light_model(self, md, LIGHT_GIANT, lamp);
}

/* The sky and the views from windows are painted on shells around everything else: as wide as they
 * are far, with nothing near the middle. */
static int light_is_sky(HHMesh *mh, short (*ver)[4])
{
    float size = mh->scale * 32768.0f, near = 1e18f, far = 0.0f, low[3] = {1e18f, 1e18f, 1e18f}, high[3] = {-1e18f, -1e18f, -1e18f};
    int i, k;

    if (mh->local || size < 5.0f)
        return 0;
    for (i = 0; i < mh->nver; i++) {
        float r = 0.0f;

        for (k = 0; k < 3; k++) {
            float p = ver[i][k] * mh->scale + mh->ofs[k];
            r += p * p;
            low[k] = p < low[k] ? p : low[k];
            high[k] = p > high[k] ? p : high[k];
        }
        if (r < size * size * 0.25f)
            return 0;
        near = r < near ? r : near;
        far = r > far ? r : far;
    }
    if (high[0] - low[0] < 2.0f || high[2] - low[2] < 2.0f)     /* a wall */
        return 0;
    return size * size > far * 0.49f && near > far * 0.25f;
}
#endif

void HahiGModelDraw(HHModel *self, HHModelWork *md)
{
    HHMesh *mh;
    HHMeshMat *mats;
    int *textures;
    unsigned int *pkt, *q;
    float (*ws)[4];
    float (*lightdir)[4];
    sceVu0FMATRIX inv, mt;
    sceVu0FVECTOR c, o;
    HHVec8 sv;
    float uv[2];
    sceVu0FVECTOR v;
    TexInfo **last;
    unsigned char *hdr;
    int i, k, f, j;
#ifdef EVA2_DESKTOP
    int beside = (self->flags & 0x30) != 0x10 || md != self->work;  /* only for the wider picture */
    int light = LIGHT_NONE, who = 0;
    float lamp[7][4];
#endif

#line 2850
    HH_CHECK(md != NULL);
#line 2852
    HH_CHECK(self->objtype == HHMO_OBJTYPE);
    if (md->mesh == NULL || (func_00134040(md->mat[0]) >> 24) == 0)
        return;
#ifdef EVA2_DESKTOP
    if (desktop_lighting()) {
        who = desktop_light_kind((struct HHObject *)self);
        light = who & 255;
        if (light == LIGHT_BLOB && md->i400 <= 0)
            return;
    }
#endif
    mh = md->mesh;
#ifdef EVA2_DESKTOP
    if (desktop_lighting()) {                       /* also what the picture does not show, for its shadow */
        desktop_light_camera(func_00111B20(func_00139138()->camera));
        mats = (HHMeshMat *)(mh->tbl + mh->n6 + mh->texturecount);
        if (desktop_light_attack && md->i400 <= 0 && !(mats->flags & 2) && (md->light[0] || md->light[1] || md->light[2])) {
            if (!(mh->flags & 1) && (func_00134040(md->mat[0]) >> 24) >= 0x60)      /* 1: see-through, like a lens */
                light_giant(self, md, mats);
        } else if (md->i400 > 0 ? desktop_light_attack : light_is_sky(mh, md->ver)) {   /* i400: a glow around it */
            static float none[7][4];

            light_model(self, md, LIGHT_SHINES, none);
        } else if (!light && !mh->local && md->i400 <= 0 && !(mats->flags & 1) && desktop_light_windows()) {
            static float none[7][4];                /* mats 1: see-through, like a window */

            light_model(self, md, LIGHT_ROOM, none);
        }
    }
#endif
    if ((self->flags >> 1) & 1) {
        float w, r, rad;

        ws = func_00111B20(func_00139138()->camera);
        hhVu0UnitMatrix(mt);
        if (!mh->local)
            hhVu0MulMatrix(mt, ws, func_00121C00(self));
        else {
            hhVu0MulMatrix(D_002A9280, func_00121C00(*md->bones), md->local);
            hhVu0MulMatrix(mt, ws, D_002A9280);
        }
        hhVu0CopyVector(o, mh->ofs);
        o[3] = 1.0f;
        hhVu0ApplyMatrix(c, mt, o);
        w = 1.0f / c[3];
        c[0] = c[0] * w - 2048.0f + 256.0f;
        c[1] = c[1] * w - 2048.0f + 224.0f;
        sv = self->scale;
        if (sv.f[0] < 0.0f)
            r = -sv.f[0];
        else
            r = sv.f[0];
        if (sv.f[1] < 0.0f) {
            if (r < -sv.f[1])
                r = -sv.f[1];
        } else if (r < sv.f[1])
            r = sv.f[1];
        if (sv.f[2] < 0.0f) {
            if (r < -sv.f[2])
                r = -sv.f[2];
        } else if (r < sv.f[2])
            r = sv.f[2];
        if (w < 0.0f)
            w = -w;
        rad = mh->scale * 32768.0f * r * w * func_00112FF8(func_00139138()->camera) * 1.06f;
        if (BESIDE_SCREEN(c[0], rad) || c[1] < -rad * 512.0f / 448.0f ||
            rad * 512.0f / 448.0f + 448.0f < c[1] || c[3] < -mh->scale * 32768.0f * r)
            return;
#ifdef EVA2_DESKTOP
        if (c[0] < -rad || rad + 512.0f < c[0])
            beside = 1;
#endif
    }
    func_0012E410("HahiGModelDraw");
    textures = mh->tbl + mh->n6;
    mats = (HHMeshMat *)(textures + mh->texturecount);
    pkt = md->i416 ? md->pktbuf[D_00215828] : md->pktbuf[2 + D_00215828];
    if (mh->flags & 0x40) {
        short *dst = md->ver;

        for (i = 0; i < mh->nver; i++) {
            v[0] = ((short *)md->ext)[i * 3 + 1] * md->morphw[0];
            v[1] = ((short *)md->ext)[i * 3 + 2] * md->morphw[0];
            v[2] = ((short *)md->ext)[i * 3 + 3] * md->morphw[0];
            for (k = 1; k < ((short *)md->ext)[0]; k++) {
                v[0] += ((short *)md->ext)[(mh->nver * k + i) * 3 + 1] * md->morphw[k];
                v[1] += ((short *)md->ext)[(mh->nver * k + i) * 3 + 2] * md->morphw[k];
                v[2] += ((short *)md->ext)[(mh->nver * k + i) * 3 + 3] * md->morphw[k];
            }
            dst[i * 4 + 0] = v[0] + 0.5f;
            dst[i * 4 + 1] = v[1] + 0.5f;
            dst[i * 4 + 2] = v[2] + 0.5f;
        }
    }
    hhVu0CopyMatrix((float (*)[4])(pkt + 4), func_00121C00(self));
    HHMO_DRAW_LIGHT(0);
    HHMO_DRAW_LIGHT(1);
    HHMO_DRAW_LIGHT(2);
#ifdef EVA2_DESKTOP
    if (light == LIGHT_PERSON) {
        func_001BCF94(lamp[0], pkt + 20, 48);
        func_001BCF94(lamp[3], pkt + 68, 48);
    }
#endif
    if (mh->flags & 4) {
        float (*cm)[4] = func_00121C00(func_00139138()->camera);
        float (*om)[4] = func_00121C00(self);

        ((float *)pkt)[108] = cm[3][0] - om[3][0];
        ((float *)pkt)[109] = cm[3][1] - om[3][1];
        ((float *)pkt)[110] = cm[3][2] - om[3][2];
        ((float *)pkt)[111] = 1.0f;
        hhVu0Normalize((float *)(pkt + 108), (float *)(pkt + 108));
        hhVu0AddVector((float *)(pkt + 108), (float *)(pkt + 20), (float *)(pkt + 108));
        hhVu0ScaleVector((float *)(pkt + 108), (float *)(pkt + 108), 0.5f);
        hhVu0Normalize((float *)(pkt + 108), (float *)(pkt + 108));
        hhVu0InversMatrix(inv, self->local);
        hhVu0ApplyMatrix((float *)(pkt + 108), inv, (float *)(pkt + 108));
    }
    lightdir = (float (*)[4])(pkt + 20);
    ((float *)pkt)[32] = ((float *)pkt)[33] = ((float *)pkt)[34] = 0.0f;
    ((float *)pkt)[35] = 1.0f;
    hhVu0TransposeMatrix(lightdir, lightdir);
    {
        HHMaterial *mat0;
        unsigned int a;

        if (md->light[3] != NULL && md->i400 == 0 && !(mats->flags & 2)) {
            *(HHQword *)(pkt + 80) = *(HHQword *)((HHLight *)md->light[3])->work->col;
            mat0 = md->mat[0];
        } else {
            mat0 = md->mat[0];
            if (!mat0->tex)
                ((float *)pkt)[82] = ((float *)pkt)[81] = ((float *)pkt)[80] = 1.9921875f;
            else
                ((float *)pkt)[82] = ((float *)pkt)[81] = ((float *)pkt)[80] = 1.0f;
        }
        a = func_00134040(mat0) >> 24;
        ((float *)pkt)[83] = a * (1.0f / 128.0f);
    }
    if (mh->local)
        func_00135180(self, (float *)lightdir);
    hhVu0CopyMatrix((float (*)[4])(pkt + 36), func_00111B20(func_00139138()->camera));
#ifdef EVA2_DESKTOP
    if (desktop_lighting()) {
        if (light == LIGHT_PERSON && mh->kind < 5) {
            lamp[6][0] = ((float *)pkt)[83];
            light_model(self, md, mh->local ? who : who - LIGHT_PERSON + LIGHT_PART, lamp);
        }
    }
    if (desktop_aim.on && md->i400 <= 0 && !(mats->flags & 1)) {
        int kind = desktop_light_kind((struct HHObject *)self);

        if (!desktop_aim.seen)
            hhVu0CopyMatrix(desktop_aim.screen, func_00111B20(func_00139138()->camera));
        desktop_aim.seen = 1;
        if (kind != LIGHT_BLOB && (desktop_aim.line ? (kind & 255) != LIGHT_PERSON : kind != (LIGHT_PERSON | desktop_aim.skip << 8)) && !light_is_sky(mh, md->ver))
            light_model(self, md, (kind & 255) == LIGHT_PERSON ? kind >> 8 : 0, NULL);
    }
#endif
    if (!mh->local)
        hhVu0CopyMatrix((float (*)[4])(pkt + 52), func_00111B38(func_00139138()->camera));
    else {
        func_0011C590(D_002A9280, func_00111B20(func_00139138()->camera));
        hhVu0MulMatrix((float (*)[4])(pkt + 52), func_00111B38(func_00139138()->camera), D_002A9280);
    }
    hhVu0CopyMatrix((float (*)[4])(pkt + 84), self->local);
    hhVu0CopyVector((float *)(pkt + 104), D_001D8040);
    {
        float far = func_0013C880();
        ((float *)pkt)[124] = 1.0f / (far - func_0013C870());
    }
    last = NULL;
    ((float *)pkt)[125] = 1677700.0f - func_0013C880();
#ifdef EVA2_DESKTOP
    pkt[127] = desktop_lighting() && desktop_light_attack && md->f424 == 0.0f && md->i400 <= 0 && (mh->local || !(mh->flags & 2)) &&
               ((mh->flags & 4) || md->light[0] || md->light[1] || md->light[2]) ?         /* see func_0011A0E0 */
               LIGHT_HIGHLIGHT + (mh->local != 0) + (mh->kind < 5 ? 0 : 2) + (md->i412 ? 4 : 0) + (mh->flags & 4 ? 0 : 8) : 0;
#endif
    {
        unsigned int *prog = (unsigned int *)func_0011A0E0(self);
        pkt += 136;
        *pkt++ = *(unsigned short *)prog | 0x30000000;
        *pkt++ = (uint32)(prog + 4);
        *pkt = 0;
        pkt[1] = prog[3];
    }
    /* Approved matching exception. Keep the material table in s8 across the block loop. */
    __asm__("" : "+r"(mats));
    func_0010A518();
    pkt = md->i416 ? md->chainA[D_00215828] : md->chainB[D_00215828];
    for (j = 0; j < mh->n6; j++) {
        TexInfo **tex;
        unsigned int *q;

        i = D_001D7FE8 ? mh->n6 - j - 1 : j;
        hdr = (unsigned char *)md->mesh + mh->blk[i];
        tex = (TexInfo **)md->mat[*hdr]->tex;
        if (tex == NULL) {
            if (md->i416)
                q = md->pktbuf[D_00215828] + md->blkofs[i];
            else
                q = md->pktbuf[2 + D_00215828] + md->blkofs[i];
            ((float *)q)[10] = (float)(mats[*hdr].b6 >> 7);
            ((float *)q)[54] = (float)(mats[*hdr].b6 >> 7);
        } else {
            TexInfo *t;

            if (md->i416) {
                if (last != tex && func_0010A5A8(*tex)) {
                    last = tex;
                    func_00142BA0(pkt + md->texofs[j]);
                } else
                    pkt[md->texofs[j]] = 0x10000000;
            }
            if (md->i416)
                q = md->pktbuf[D_00215828] + md->blkofs[i];
            else
                q = md->pktbuf[2 + D_00215828] + md->blkofs[i];
            t = *tex;
            {
                unsigned long x = t->tex0.v, y = t->tex1.v;

                ((unsigned long *)q)[0] = x;
                ((unsigned long *)q)[1] = y;
            }
            {
                unsigned long x = t->tex0.v, y = t->tex1.v;

                ((unsigned long *)q)[22] = x;
                ((unsigned long *)q)[23] = y;
            }
            if (md->uvflags & 1) {
                HHMaterial *m0 = md->mat[0];
                uv[0] = m0->u;
                uv[1] = m0->v;
                ((float *)q)[8] = uv[0];
                ((float *)q)[53] = uv[1];
                ((float *)q)[52] = uv[0];
                ((float *)q)[9] = uv[1];
            }
            if (t->mip > 0) {
                {
                    unsigned long x = t->miptbp1, y = t->miptbp2;

                    ((unsigned long *)q)[6] = x;
                    ((unsigned long *)q)[7] = y;
                }
                {
                    unsigned long y = t->miptbp2, x = t->miptbp1;

                    ((unsigned long *)q)[28] = x;
                    ((unsigned long *)q)[29] = y;
                }
            }
        }
    }
    func_0010A528();
    func_001099D8();
    if (md->i400 > 0) {
        q = (unsigned int *)func_0010A070(16);
        q[0] = 0;
        ((float *)q)[3] = 1.0f;
        func_001097F0(0x20, q, 1);
    }
    if (!(md->zflags & 2))
        func_0013FAD8(D_00333870, 1, 6, 0, 0, 0, 0, 1, 1);
    else {
        if (!((func_00134040(md->mat[0]) >> 24) == 0x80 || (mats->flags & 1) ||
              md->i392 || (md->i396 & 3))) {
            func_0013FAD8(D_00333870, 1, 0, 0, 2, 0, 0, 1, 3);
            func_00109130();
            if (md->i416)
                func_001BCF94(md->pktbuf[2 + D_00215828], md->pktbuf[D_00215828], (char *)md->pktbuf[1] - (char *)md->pktbuf[0]);
            func_001099D8();
            func_00109490(md->chainB[D_00215828]);
            func_001099D8();
            func_0013FAD8(D_00333870, 1, 6, 0, 0, 0, 0, 1, 2);
            func_00109130();
        } else {
            if (md->i392 == 0) {
                if ((md->i396 & 1) || (mh->flags & 2))
                    func_0013FAD8(D_00333870, 1, 6, 0x7E, 1, 0, 0, 1, 3);
                else
                    func_0013FAD8(D_00333870, 1, 5, 0x80, 1, 0, 0, 1, 3);
                func_00109130();
            }
        }
    }
    f = 0;
    if (!(md->zflags & 1) || (mh->flags & 0x20)) {
        f = 1;
        func_0013FC20(D_00333870, 0xA8, 0x30, 1);
    }
    if (mats->flags & 1) {
        func_0013FC20(D_00333870, 0xA8, 0x30, 1);
        f = 1;
        func_0013F9C8(D_00333870, 0, 2, 0, 1, 0);
    }
    func_001099D8();
    if (mh->flags & 2) {
        f = 1;
        func_0013FE00(D_00333980, 0);
    }
    if (f)
        func_00109130();
    func_001097F0(0x1F, D_001D7FF0, 1);
    if (md->i416)
        func_00109490(md->chainA[D_00215828]);
    else
        func_00109490(md->chainB[D_00215828]);
    f = 0;
    func_001099D8();
    if (md->i400 > 0) {
        func_0013F9C8(D_00333870, 0, 2, 0, 1, 0);
        func_0013FAD8(D_00333870, 1, 5, 0x80, 1, 0, 0, 1, 3);
        func_00109130();
        for (i = 0; i < md->i400; i++) {
            int r;

            q = (unsigned int *)func_0010A070(16);
            ((float *)q)[0] = (i + 1) * (md->f404 / md->i400);
            {
                unsigned int a = func_00134040(md->mat[0]) >> 24;
#ifdef EVA2_DESKTOP
                r = beside ? beside_rand() : func_001BDCE0();
#else
                r = func_001BDCE0();
#endif
                ((float *)q)[3] = ((float)md->i408 / md->i400) * a * (1.0f / 128.0f) * (1.0f / 128.0f) *
                                  ((r % 256) * (1.0f / 256.0f) + 0.5f);
            }
            func_001099D8();
            func_001097F0(0x20, q, 1);
            if (md->i416)
                func_001BCF94(md->pktbuf[2 + D_00215828], md->pktbuf[D_00215828], (char *)md->pktbuf[1] - (char *)md->pktbuf[0]);
            func_00109490(md->chainB[D_00215828]);
        }
        f = 1;
        func_001099D8();
        func_0013F9C8(D_00333870, 0, 1, 0, 1, 0);
    }
    if (mh->flags & 2) {
        f = 1;
        func_0013FE00(D_00333980, 1);
    }
    if (mats->flags & 1) {
        func_0013FC20(D_00333870, 0xA8, 0x30, 0);
        f = 1;
        func_0013F9C8(D_00333870, 0, 1, 0, 1, 0);
    }
    if (!(md->zflags & 1) || (mh->flags & 0x20)) {
        f = 1;
        func_0013FC20(D_00333870, 0xA8, 0x30, 0);
    }
    if (f)
        func_00109130();
    func_001099D8();
    func_0012E5E0("HahiGModelDraw");
}
#undef HHMO_DRAW_LIGHT

#ifdef EVA2_DESKTOP
/* Walls and floors that go on for a wider picture. Some cameras stand outside a room and look in
 * past a wall that is left out. The room ends where that wall would be, just beside the 4:3 picture.
 * This continues the edges of a model that lie in the plane of the missing wall, straight on with
 * their own textures, colours and lights. With `camera` it is a photo behind windows: the new part is
 * moved towards that camera, where it looks the same but covers what is in its way. A photo's two sides
 * do not fit together, so where it ends it goes on mirrored. */
#define CONTINUE_STEPS 6
#define CONTINUE_EDGES 64      /* as many as a packet has blocks */
typedef struct Continued {
    HHModel *model;
    int axis, on;
    float at, length, closer;        /* `closer` is under 1 for a photo */
    void *camera;
    HHModelWork work;                /* the model's own, but with the new mesh, made when first drawn */
} Continued;
typedef struct ContinuedEdge {
    int a, b, inside, mat;          /* vertices; `inside` is the triangle's third */
    float step[3], uv[2];           /* the way on, per step */
    float along;                    /* where between a and b the inner corner is */
    float back, fold;               /* steps before the edge: the inner corner, a photo's end */
} ContinuedEdge;
static Continued continued[24];

/* The triangles' edges in the plane, each with the direction its triangle is wound in */
static int continued_edges(HHModel *self, int axis, float at, ContinuedEdge *edge)
{
    HHMesh *m = self->work->mesh;
    short (*ver)[4] = self->work->ver;
    float (*world)[4] = func_00121C00(self);
    int b, i, k, j, count = 0;

    for (b = 0; b < m->n6; b++) {
        HHMeshBlock *block = (HHMeshBlock *)((char *)m + m->blk[b]);

        for (i = 0; i + 2 < block->range.fields.count; i++) {
            int v[3], in[3];

            for (k = 0; k < 3; k++) {
                float far = world[3][axis] - at;

                v[k] = block->start + i + (i & 1 && k ? 3 - k : k);
                for (j = 0; j < 3; j++)
                    far += (ver[v[k]][j] * m->scale + m->ofs[j]) * world[j][axis];
                in[k] = far < 0.02f && far > -0.02f;
            }
            if (in[0] + in[1] + in[2] != 2)
                continue;
            for (k = 0; in[k]; k++)
                ;
            edge[count].a = v[(k + 1) % 3];
            edge[count].b = v[(k + 2) % 3];
            edge[count].inside = v[k];
            edge[count].mat = block->mat;
            for (j = 0; j < 3 && ver[edge[count].a][j] == ver[edge[count].b][j]; j++)
                ;
            if (j < 3 && ++count == CONTINUE_EDGES)
                return count;
        }
    }
    return count;
}

/* The way from the triangle's inner corner to its edge, at a right angle to the edge */
static void continued_step(HHModelWork *w, ContinuedEdge *e, float length)
{
    short (*ver)[4] = w->ver, (*uv)[4] = w->uv;
    float along = 0, wide = 0, far = 0;
    int j;

    for (j = 0; j < 3; j++) {
        float side = ver[e->b][j] - ver[e->a][j];

        along += side * (ver[e->inside][j] - ver[e->a][j]);
        wide += side * side;
    }
    along /= wide;
    e->along = along;
    for (j = 0; j < 3; j++) {
        e->step[j] = (ver[e->a][j] + (ver[e->b][j] - ver[e->a][j]) * along - ver[e->inside][j]) * w->mesh->scale;
        far += e->step[j] * e->step[j];
    }
    far = length / sqrtf(far);
    e->back = 1.0f / far;
    for (j = 0; j < 3; j++)
        e->step[j] *= far;
    for (j = 0; j < 2; j++)
        e->uv[j] = (uv[e->a][j] + (uv[e->b][j] - uv[e->a][j]) * along - uv[e->inside][j]) * far;

    /* 4096 is the photo's width. It ends half a texel early, or the other side would blend in. */
    e->fold = 0;
    if (e->uv[0] != 0) {
        int on = e->uv[0] > 0, end = uv[e->a][0] & ~4095;

        wide = (uv[e->a][0] - (on ? end - 8 : end + 4096 + 8)) / e->uv[0];
        if (wide < e->back)
            e->fold = wide;
    }
}

/* A wire: its edges are all at one end of it. Its sides go on together, or they would spread. */
static void continued_wire(HHModelWork *w, ContinuedEdge *edge, int count, float length)
{
    short (*ver)[4] = w->ver;
    float step[3], wide = 0.05f / w->mesh->scale, far = 0;
    int i, j;

    for (j = 0; j < 3; j++) {
        step[j] = 0;
        for (i = 0; i < count; i++) {
            float a = ver[edge[i].a][j] - ver[edge->a][j], b = ver[edge[i].b][j] - ver[edge->a][j];

            if (a > wide || a < -wide || b > wide || b < -wide)
                return;
            step[j] += (a + b) / 2 - (ver[edge[i].inside][j] - ver[edge->a][j]);
        }
        far += step[j] * step[j];
    }
    far = length / sqrtf(far);
    for (i = 0; i < count; i++)
        for (j = 0; j < 3; j++)
            edge[i].step[j] = step[j] * far;
}

/* Where a row of the new part is, in steps from the edge */
static float continued_row(Continued *c, ContinuedEdge *e, int row)
{
    float over = 0.6f / (c->length / CONTINUE_STEPS);  /* the edge can be hidden behind something */

    if (c->closer == 1.0f)
        return row ? row : -0.005f / (c->length / CONTINUE_STEPS);  /* over the model, so no gap shows */
    if (!row)
        return e->fold > over ? -e->fold : -over;
    return (CONTINUE_STEPS + e->fold) * (row - 1) / (CONTINUE_STEPS - 1) - e->fold;
}

/* Four bytes, a normal or a colour, at a place back in the model. `sign` is 0x80 for signed ones. */
static void continued_shade(void *shade, void *all, int sign, ContinuedEdge *e, float along)
{
    unsigned char *to = shade, (*from)[4] = all;
    float back = along < -e->back ? 1.0f : -along / e->back;
    int j;

    for (j = 0; j < 4; j++) {
        int a = from[e->a][j] ^ sign, b = from[e->b][j] ^ sign, in = from[e->inside][j] ^ sign;

        to[j] = (int)((to[j] ^ sign) + (in - (a + (b - a) * e->along)) * back + 0.5f) ^ sign;
    }
}

static HHMesh *continued_mesh(Continued *c)
{
    HHModelWork *w = c->model->work;
    HHMesh *m = w->mesh, *made;
    ContinuedEdge edge[CONTINUE_EDGES];
    short (*ver)[4] = w->ver, (*uv)[4] = w->uv, (*to_ver)[4], (*to_uv)[4];
    int *nor = w->nor, *col = w->col, *to_nor, *to_col;
    float (*world)[4] = func_00121C00(c->model);
    float size = 0, low[3], high[3], eye[3], one = c->length / CONTINUE_STEPS;
    int count = continued_edges(c->model, c->axis, c->at, edge), total = count * (CONTINUE_STEPS + 1) * 2;
    int head = (char *)&m->tbl[count] - (char *)m, tail, data, i, j, k, n;

    if (!count)
        return NULL;
    tail = m->texturecount * sizeof(int) + m->materialcount * sizeof(HHMeshMat);
    data = (head + tail + 15) & ~15;
    n = data + count * sizeof(HHMeshBlock) + total * 8 * 2 + ((total + 3) & ~3) * 4 * 2;
    made = func_0014A420(n);
    func_001BD148(made, 0, n);
    func_001BCF94(made, m, (char *)m->blk - (char *)m);
    made->n6 = count;
    made->nver = total;
    func_001BCF94((char *)made + head, m->tbl + m->n6, tail);
    for (i = 0; i <= count; i++)
        made->blk[i] = data + i * sizeof(HHMeshBlock);
    to_ver = (short (*)[4])((char *)made + made->blk[count]);
    to_nor = (int *)(to_ver + total);
    to_uv = (short (*)[4])(to_nor + ((total + 3) & ~3));
    to_col = (int *)(to_uv + total);

    for (j = 0; j < 3; j++) {
        eye[j] = 0;
        for (k = 0; k < 3 && c->camera; k++)
            eye[j] += (func_00121C00(c->camera)[3][k] - world[3][k]) * world[j][k];
        low[j] = 1e9f;
        high[j] = -1e9f;
    }
    for (i = 0; i < count; i++)
        continued_step(w, &edge[i], one);
    continued_wire(w, edge, count, one);
    for (i = 0; i < count; i++) {
        for (n = 0; n < 4; n++)
            for (j = 0; j < 3; j++) {
                float p = ver[n & 1 ? edge[i].b : edge[i].a][j] * m->scale + m->ofs[j] +
                          edge[i].step[j] * continued_row(c, &edge[i], n & 2 ? CONTINUE_STEPS : 0);

                p = eye[j] + (p - eye[j]) * c->closer;
                low[j] = p < low[j] ? p : low[j];
                high[j] = p > high[j] ? p : high[j];
            }
    }
    for (j = 0; j < 3; j++) {
        made->ofs[j] = (low[j] + high[j]) / 2;
        size += (high[j] - low[j]) * (high[j] - low[j]);
    }
    made->scale = sqrtf(size) / 2 / 32000.0f;

    for (i = 0; i < count; i++) {
        ContinuedEdge *e = &edge[i];
        HHMeshBlock *block = (HHMeshBlock *)((char *)made + made->blk[i]);
        int first = i * (CONTINUE_STEPS + 1) * 2, whole[2];

        block->mat = e->mat;
        block->start = first;
        block->range.fields.count = (CONTINUE_STEPS + 1) * 2;
        for (j = 0; j < 8; j++)
            block->bone[j] = 255;
        for (j = 0; j < 2; j++)     /* whole repeats, to keep it in 16 bits */
            whole[j] = (int)(uv[e->a][j] + e->uv[j] * CONTINUE_STEPS / 2) & ~4095;
        for (n = 0; n < (CONTINUE_STEPS + 1) * 2; n++) {
            int from = n & 1 ? e->a : e->b, to = first + n;
            float step = continued_row(c, e, n / 2);
            float along = c->closer < 1.0f && step > -e->fold ? -2 * e->fold - step : step;

            for (j = 0; j < 3; j++) {
                float p = ver[from][j] * m->scale + m->ofs[j] + e->step[j] * step;

                to_ver[to][j] = (eye[j] + (p - eye[j]) * c->closer - made->ofs[j]) / made->scale;
            }
            for (j = 0; j < 2; j++)
                to_uv[to][j] = uv[from][j] + e->uv[j] * along - whole[j];
            to_nor[to] = nor[from];
            to_col[to] = col[from];
            if (c->closer < 1.0f) {     /* lit as at that place in the photo */
                continued_shade(&to_nor[to], nor, 0x80, e, along);
                continued_shade(&to_col[to], col, 0, e, along);
            }
        }
    }
    return made;
}

/* Continue a model past the plane where world axis `axis` is `at`, until the camera changes. */
void desktop_model_continue(void *model, int axis, float at, float length, void *camera)
{
    Continued *c, *unused = NULL;

    for (c = continued; c < continued + sizeof(continued) / sizeof(continued[0]); c++) {
        if (c->model == model && c->axis == axis && c->at == at) {
            c->on = 1;
            return;
        }
        if (!c->model)
            unused = c;
    }
    if (!unused)
        return;
    c = unused;
    c->model = model;
    c->axis = axis;
    c->at = at;
    c->length = length;
    c->closer = camera ? 0.65f : 1.0f;
    c->camera = camera;
    c->on = 1;
    c->work.mesh = NULL;
}

void desktop_model_continue_none(void)
{
    int i;

    for (i = 0; i < sizeof(continued) / sizeof(continued[0]); i++)
        continued[i].on = 0;
}

static void continued_make(Continued *c)
{
    HHModelWork *w = c->model->work, *own = &c->work;
    HHMesh *m = w->mesh;
    int i;

    c->on = 0;
    if (!m || m->local || (m->flags & 0x50) != 0x10 ||
        !(m = continued_mesh(c)))
        return;
    *own = *w;
    own->mesh = m;
    own->ver = (char *)m + m->blk[m->n6];
    own->nor = (char *)own->ver + m->nver * 8;
    own->uv = (char *)own->nor + ((m->nver + 3) & ~3) * 4;
    own->col = (char *)own->uv + m->nver * 8;
    for (i = 0; i < 4; i++)
        own->pktbuf[i] = NULL;
    c->model->work = own;
    hh_model_mesh_packet_create(c->model);
    c->model->work = w;
    c->on = 1;
}

/* After the model itself was drawn */
void desktop_model_continue_draw(void *model)
{
    HHModel *self = model;
    Continued *c;

    if (self->objtype != HHMO_OBJTYPE)
        return;
    for (c = continued; c < continued + sizeof(continued) / sizeof(continued[0]); c++) {
        HHModelWork own;

        if (c->model != self || !c->on)
            continue;
        if (c->camera) {            /* the first picture after a cut is still the last camera's */
            float *to = func_00121C00(c->camera)[3], *now = func_00121C00(func_00139138()->camera)[3];
            float x = to[0] - now[0], y = to[1] - now[1], z = to[2] - now[2];

            if (x * x + y * y + z * z > 0.0001f)
                continue;
        }
        if (!c->work.mesh)
            continued_make(c);
        if (!c->on)
            continue;
        own = c->work;
        c->work = *self->work;      /* the game may have changed its lights and materials */
        c->work.mesh = own.mesh;
        c->work.ver = own.ver;
        c->work.nor = own.nor;
        c->work.uv = own.uv;
        c->work.col = own.col;
        c->work.ext = own.ext;
        func_001BCF94(c->work.pktbuf, own.pktbuf, sizeof(own.pktbuf));
        func_001BCF94(c->work.chainA, own.chainA, sizeof(own.chainA));
        func_001BCF94(c->work.chainB, own.chainB, sizeof(own.chainB));
        c->work.blkofs = own.blkofs;
        c->work.texofs = own.texofs;
        HahiGModelDraw(self, &c->work);
    }
}

static void continued_free(HHModel *self)
{
    Continued *c;

    for (c = continued; c < continued + sizeof(continued) / sizeof(continued[0]); c++) {
        if (c->model != self)
            continue;
        if (c->work.mesh) {
            func_0014A530(c->work.pktbuf[0]);
            func_0014A530(c->work.mesh);
        }
        c->model = NULL;
        c->on = 0;
    }
}
#endif

extern HHModel *hhObjectCreate(void);
extern void func_00122820(void *obj, void *draw);              /* draw callback set */
extern void func_001213D8(void *obj, int show);
extern void func_00122A40(void *obj, int flags);
extern void func_001229B8(void *obj, int a, int b);
void HahiGModelDraw(); void func_0011C2F8();

/* Constructor. */
HHModel *func_0011DDA0(void)
{
    HHModel *self = hhObjectCreate();
    HHModelWork *w;
    int i;

    hhObjectDrawPrioSet(self, 0x80);
    func_00122820(self, HahiGModelDraw);
    self->work = func_001191C0(0, 0x1C0);
    hhMemCommentSet(self->work, "Model Data");
    self->objtype = HHMO_OBJTYPE;
    self->work->mesh = 0;
    self->work->pktbuf[0] = 0;
    self->work->light[0] = func_00139138()->light[0];
    self->work->light[1] = func_00139138()->light[1];
    self->work->light[2] = func_00139138()->light[2];
    self->work->light[3] = func_00139138()->light[3];
    w = self->work;
    w->lightw[0] = 1.0f;
    w->lightw[1] = 1.0f;
    w->lightw[2] = 1.0f;
    w->lightw[3] = 1.0f;
    w->i416 = 1;
    w->zflags = 3;
    w->i392 = 0;
    w->i396 = 0;
    w->buf312 = 0;
    w->bones = 0;
    w->bonemtx = 0;
    w->i400 = 0;
    w->i412 = 0;
    w->mat = 0;
    w->f424 = 0;
    w->uvflags = 0;
    for (i = 0; i < 3; i++)
        w->lightx[i].value = 0;
    self->free_func = func_0011C2F8;
    func_001213D8(self, 0);
    func_00122A40(self, 0);
    func_001229B8(self, 2, 2);
    return self;
}

HHModel *func_0011DDA0();

HHModel *func_0011DF08(void)
{
    HHModel *m = func_0011DDA0();

    hhObjectDrawPrioSet(m, 0x7E);
    m->work->i396 |= 1;
    return m;
}

void func_0011DF50(void) {
}

/* "fh != -1" check (reporter 0x1051d0; file string still emitted by asm) */
#define HH_FH_CHECK(e) HH_CHECK(e)
extern int func_0013C398(int id);
extern int hhMeshOpenByID(int id);
extern void func_0013C430(int fh);
void func_0011C098(HHModel *self, int fh);

void func_0011DF58(HHModel *self, int id)
{
    int fh = func_0013C398(id);

#line 3697
    HH_FH_CHECK(fh != -1);
    func_0011C098(self, fh);
    func_0013C430(fh);
}

void func_0011DFC0(HHModel *self, int id)
{
    int fh = hhMeshOpenByID((id & 0xFFFFFF) | 0x15000000);

#line 3713
    HH_FH_CHECK(fh != -1);
    func_0011C098(self, fh);
    func_0013C430(fh);
}

void *func_0011ABF8(int msg);
extern void *D_002A92C0, *D_002A92C4, *D_002A92C8;
extern void func_00120FF8(int type, void *msg, void *lookup);
extern void *func_00119868(int a, int size);
extern void func_00119C70(void *pool, const char *name);
extern void *func_00117E70(void);                 /* light create */
extern void hhLightColorRGBSet(void *light, float r, float g, float b);
extern int D_002A92D0[2];
extern void func_0013C250(void);

/* Class init: object type, work pool, default lights. */
void func_0011E038(void)
{
    func_00120FF8(HHMO_OBJTYPE, func_0011AA90, func_0011ABF8);
    D_002A92C0 = func_00119868(0, 0x1C0);
    func_00119C70(D_002A92C0, "Model");
    D_002A92C4 = func_00117E70();
    hhLightColorRGBSet(D_002A92C4, 0, 0, 0);
    D_002A92C8 = func_00117E70();
    hhLightColorRGBSet(D_002A92C4, 1.0f, 1.0f, 1.0f); /* sic: colours the first light again */
    D_002A92D0[0] = 0;
    D_002A92D0[1] = 0;
    return func_0013C250();
}

extern void hhMeshExit(void);
extern void hhObjectDestroy(void *obj);
extern void func_00119CB8(void *pool);

void func_0011E0F0(void)
{
    hhMeshExit();
    hhObjectDestroy(D_002A92C8);
    hhObjectDestroy(D_002A92C4);
    func_00119CB8(D_002A92C0);
}

/* Assign a light to slot i (whole ring for grouped models). */
void func_0011E130(HHModel *self, int i, void *light)
{
    HHModel *o;
    HHModelWork *w;

    if (HHMO_GROUPED(self)) {
        o = self;
        do {
            if (o->objtype == HHMO_OBJTYPE) {
                w = o->work;
                w->light[i] = light;
                w->lightx[i].value = 0;
            }
            o = o->next;
        } while (o != self);
    } else {
        if (self->objtype != HHMO_OBJTYPE)
            goto end;
        w = self->work;
        w->light[i] = light;
        w->lightx[i].value = 0;
    }
end:
    return;
}

extern const char D_00200140[];                                 /* "メモリが確保できません。" */
extern int D_001D8098[8][3];                              /* box corners */
extern int D_001D80F8[16];                                /* box vertex corners (a strip) */

/* Replace the model's mesh with a box of the given size and colour. */
void hhModelBoxCreate(HHModel *self, unsigned int col, float size)
{
    HHModelWork *md = self->work;
    HHMesh *m;
    short *ver;
    unsigned char *nor;
    unsigned short *rgba;
    int i;

    if (md->mesh)
        func_0014A530(md->mesh);
    md->mesh = func_0014A420(0x850);
#line 3842
    HH_ASSERT_S(md->mesh != NULL, "md->mesh != NULL", D_00200140);
    m = md->mesh;
    m->materialcount = 1;
    m->n6 = 1;
    m->texturecount = 0;
    m->local = 0;
    m->blk[1] = 0x50;
    m->nver = 16;
    m->blk[0] = 0x40;
    m->scale = size * 0.5f;
    m->ofs[1] = 0;
    m->ofs[2] = 0;
    m->ofs[0] = 0;
    {
        char *blk = (char *)md->mesh + m->blk[0];

        *blk = 0;
        *(short *)(blk + 4) = 16;
        *(short *)(blk + 2) = 0;
    }
    md->mat = func_001191C0(0, 16);
    hhMemCommentSet(md->mat, D_00200160);
    md->bonemtx = 0;
    md->mat[0] = func_00133C10();
    func_00134038(md->mat[0], col);
    m = md->mesh;
    {
        int nv = m->nver;
        int off = m->blk[m->n6];

        md->ver = (char *)m + off;
        off += ((nv + 1) >> 1) * 16;
        md->nor = (char *)m + off;
        off += ((nv + 3) >> 2) * 16;
        md->uv = (char *)m + off;
        off += ((nv + 1) >> 1) * 16;
        md->col = (char *)m + off;
    }
    ver = md->ver;
    nor = md->nor;
    rgba = md->col;
    for (i = 0; i < m->nver; i++) {
        ver[i * 4 + 3] = 0;
        ver[i * 4 + 0] = D_001D8098[D_001D80F8[i]][0];
        ver[i * 4 + 1] = D_001D8098[D_001D80F8[i]][1];
        ver[i * 4 + 2] = D_001D8098[D_001D80F8[i]][2];
        nor[i * 4 + 0] = D_001D8098[D_001D80F8[i]][0] * 73.3234406f;
        nor[i * 4 + 1] = D_001D8098[D_001D80F8[i]][1] * 73.3234406f;
        nor[i * 4 + 2] = D_001D8098[D_001D80F8[i]][2] * 73.3234406f;
        nor[i * 4 + 3] = 0;
        rgba[i] = ((col & 0xFF) >> 3) | ((col >> 6) & 0x3E0) | ((col >> 9) & 0x7C00) | 0x8000;
    }
    hh_model_mesh_packet_create(self);
}

extern void func_00134100(HHMaterial *mat, int alpha);       /* material alpha */
void hhModelAlphaSet(HHModel *self, int i, int alpha)
{
    HHModelWork *w;
    HHMesh *m;
    int k;

#line 3941
    HHMO_ASSERT_SELF(self);
#line 3944
    HHMO_ASSERT_TYPE(self);
    w = self->work;
    m = w->mesh;
    if (i == -1) {
        for (k = 0; k < m->materialcount; k++)
            func_00134100(w->mat[k], alpha);
    } else
        func_00134100(w->mat[i], alpha);
    if (alpha != 0x80) {
        if (m->flags & 2) {
            if (self->drawprio == 0x80)
                hhObjectDrawPrioSet(self, 0x7F);
        } else if (self->drawprio == 0x80)
            hhObjectDrawPrioSet(self, 0x7E);
    } else if (w->i396 == 0 && self->drawprio == 0x7E)
        hhObjectDrawPrioSet(self, 0x80);
}

void func_0011E710(HHModel *self, int i, void *light, int x)
{
    HHModel *o;
    HHModelWork *w;

    if (HHMO_GROUPED(self)) {
        o = self;
        do {
            if (o->objtype == HHMO_OBJTYPE) {
                w = o->work;
                w->light[i] = light ? light : D_002A92C4;
                w->lightx[i].value = x;
            }
            o = o->next;
        } while (o != self);
    } else {
        if (self->objtype != HHMO_OBJTYPE)
            goto end;
        w = self->work;
        w->light[i] = light ? light : D_002A92C4;
        w->lightx[i].value = x;
    }
end:                            /* keeps the store out of the return's delay slot */
    return;
}

void func_0011E7C0(HHModel *self, int i, float wgt)
{
    HHModel *o;
    HHModelWork *w;

    if (HHMO_GROUPED(self)) {
        o = self;
        do {
            if (o->objtype == HHMO_OBJTYPE) {
                w = o->work;
                w->lightw[i] = wgt;
            }
            o = o->next;
        } while (o != self);
    } else {
        if (self->objtype != HHMO_OBJTYPE)
            goto end;
        w = self->work;
        w->lightw[i] = wgt;
    }
end:                            /* keeps the store out of the return's delay slot */
    return;
}

extern void func_00133F08(HHMaterial *mat, int tex); /* material texture set */
void hhModelMaterialTextureChange(HHModel *self, int i, int t)
{
    HHModelWork *w;
    HHMesh *m;

#line 4057
    HHMO_ASSERT_SELF(self);
#line 4060
    HHMO_ASSERT_TYPE(self);
    w = self->work;
    m = w->mesh;
    {
        int *tl = m->tbl + m->n6;
        func_00133F08(w->mat[i], tl[t]);
    }
}

void hhModelAlphaDoubleDisable(HHModel *self, int v)
{
#line 4087
    HHMO_ASSERT_SELF(self);
#line 4090
    HHMO_ASSERT_TYPE(self);
    self->work->i392 = v;
}

void * hhModelVerDataGet(HHModel *self)
{
#line 4109
    HHMO_ASSERT_TYPE(self);
    return self->work->ver;
}

void * hhModelNorDataGet(HHModel *self)
{
#line 4128
    HHMO_ASSERT_TYPE(self);
    return self->work->nor;
}

void * hhModelUVDataGet(HHModel *self)
{
#line 4146
    HHMO_ASSERT_TYPE(self);
    return self->work->uv;
}

void * hhModelColDataGet(HHModel *self)
{
#line 4164
    HHMO_ASSERT_TYPE(self);
    return self->work->col;
}

unsigned short hhModelVerCountGet(HHModel *self)
{
#line 4181
    HHMO_ASSERT_TYPE(self);
    return self->work->mesh->nver;
}

void hhModelVerOffsetGet(HHModel *self, float *v)
{
#line 4201
    HHMO_ASSERT_TYPE(self);
    hhVu0CopyVector(v, self->work->mesh->ofs);
}

float hhModelVerScaleGet(HHModel *self)
{
#line 4221
    HHMO_ASSERT_TYPE(self);
    return self->work->mesh->scale;
}

extern void func_00134140(HHMaterial *mat, float u, float v); /* material UV offset */
void hhModelUVOffsetSet(HHModel *self, int i, float u, float v)
{
    HHModelWork *w;
    HHMesh *m;
    int k;

#line 4247
    HHMO_ASSERT_TYPE(self);
    w = self->work;
    m = w->mesh;
    if (i == -1) {
        for (k = 0; k < m->materialcount; k++)
            func_00134140(w->mat[k], u, v);
    } else
        func_00134140(w->mat[i], u, v);
    if (u != 0.0f || v != 0.0f)
        w->uvflags |= 1;
}

unsigned char hhModelTextureCountGet(HHModel *self)
{
#line 4277
    HHMO_ASSERT_TYPE(self);
    return self->work->mesh->texturecount;
}

int hhModelTextureGet(HHModel *self, int i)
{
    HHMesh *m;

#line 4299
    HHMO_ASSERT_TYPE(self);
    m = self->work->mesh;
    {
        int *t = m->tbl + m->n6;
        return t[i];
    }
}

int *hhModelTextureListGet(HHModel *self)
{
    HHMesh *m;

#line 4315
    HHMO_ASSERT_TYPE(self);
    m = self->work->mesh;
    return m->tbl + m->n6;
}

extern int D_001D7FE0;
extern int func_00130A98(int tex, int arg);
void func_0011F0A8(HHMesh *m)
{
    int i;
    int *t = m->tbl + m->n6;

    for (i = 0; i < m->texturecount; i++)
        t[i] = func_00130A98(t[i], D_001D7FE0);
}

extern void func_00130728(int tex);
void func_0011F128(HHMesh *m)
{
    int i;
    int *t = m->tbl + m->n6;

    for (i = 0; i < m->texturecount; i++)
        func_00130728(t[i]);
}

void func_0011F1A0(HHModel *self, int v)
{
    HHModel *o;

    if (self->objtype == HHMO_OBJTYPE) {
        HHModelWork *w = self->work;
        if (w->i412 != v) {
            w->i412 = v;
            if (w->mesh)
                hh_model_mesh_packet_create(self);
        }
    }
    if (HHMO_GROUPED(self)) {
        for (o = self->next; o != self; o = o->next)
            if (o->objtype == HHMO_OBJTYPE)
                func_0011F1A0(o, v);
    }
}

void func_0011F258(void) {
}

float func_0011F260(void)
{
    return 1.0f;
}

void func_0011F270(void) {
}

void *func_0011F278(HHModel *self, int i)
{
    return self->work->light[i];
}

void func_0011F290(HHModel *self, float f)
{
    self->work->f424 = f;
}

void func_0011F2A0(HHModel *self, int v)
{
    HHModelWork *w = self->work;

    w->i400 = v;
    if (v) {
        if (self->drawprio != 0x7E)
            return hhObjectDrawPrioSet(self, 0x7E);
    } else if (w->i396 == 0 && self->drawprio != 0x80)
        return hhObjectDrawPrioSet(self, 0x80);
}

void func_0011F308(HHModel *self, float f)
{
    self->work->f404 = f;
}

void func_0011F318(HHModel *self, int v)
{
    self->work->i408 = v;
}

unsigned short func_0011F328(HHModel *self)
{
    HHMesh *m = self->work->mesh;

    if (m)
        return m->flags;
    return 0;
}

void hhModelZWriteEnableSet(HHModel *self, int on)
{
#line 4669
    HHMO_ASSERT_TYPE(self);
    if (on)
        self->work->zflags |= 1;
    else
        self->work->zflags &= ~1;
}

void hhModelZTestEnableSet(HHModel *self, int on)
{
#line 4685
    HHMO_ASSERT_TYPE(self);
    if (on)
        self->work->zflags |= 3;
    else
        self->work->zflags &= ~3;
}

/* The asserts' strings, placed after the function's own name string:
 * "selfにモデルオブジェクト以外が渡されました", "hhObjectTypeGet( source ) == HHMO_OBJTYPE",
 * "sourceにモデルオブジェクト以外が渡されました". */
extern const char D_002003F8[], D_00200428[], D_00200458[];

/* Copy the light slots of `source`. */
void hhModelLightAssign(HHModel *self, HHModel *source)
{
    HHModelWork *d, *sw;
    int i;

#line 4707
    HH_ASSERT_S(self->objtype == HHMO_OBJTYPE, D_001FFFD8, D_002003F8);
#line 4709
    HH_ASSERT_S(source->objtype == HHMO_OBJTYPE, D_00200428, D_00200458);
    d = self->work;
    sw = source->work;
    /* Walked from the weight slot; the light and parameter slots are copied as pointers (one
     * alias set), so the parameter load waits for the light store. */
    for (i = 0; i < 4; i++) {
        float *wd = &d->lightw[i], *ws = &sw->lightw[i];
        ((void **)wd)[-4] = ((void **)ws)[-4];              /* light[i] */
        *wd = *ws;
        ((void **)wd)[20] = ((void **)ws)[20];              /* lightx[i] */
    }
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_002003F8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200428);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200458);

/* Give self's materials the textures that source's materials use (matched by texture handle). */
void hhModelMaterialAssign(HHModel *self, HHModel *source)
{
    HHModelWork *ws, *wsrc;
    HHMesh *mhself, *mhsource;
    int *tself, *tsrc;
    int i, j;

#line 4735
    HH_ASSERT_S(self->objtype == HHMO_OBJTYPE, D_001FFFD8, D_002003F8);
#line 4737
    HH_ASSERT_S(source->objtype == HHMO_OBJTYPE, D_00200428, D_00200458);
    ws = self->work;
    wsrc = source->work;
    mhself = ws->mesh;
    mhsource = wsrc->mesh;
    if (mhself && mhsource) {
#line 4750
        HH_ASSERT_S(mhself->materialcount == mhsource->materialcount, "mhself->materialcount == mhsource->materialcount", "マテリアルの数が一致しません");
#line 4752
        HH_ASSERT_S(mhself->texturecount == mhsource->texturecount, "mhself->texturecount == mhsource->texturecount", "テクスチャの数が一致しません");
        tself = mhself->tbl + mhself->n6;
        tsrc = mhsource->tbl + mhsource->n6;
        for (i = 0; i < mhself->materialcount; i++) {
            if (wsrc->mat[i]->tex == 0)
                func_00133F08(ws->mat[i], 0);
            else {
                for (j = 0; j < mhself->texturecount; j++) {
                    if (wsrc->mat[i]->tex == tsrc[j]) {
                        func_00133F08(ws->mat[i], tself[j]);
                        break;
                    }
                }
            }
        }
    }
}

/* hhobject's .rodata starts 16-byte aligned in the original link (8 zero bytes after this file's last
 * string, emitted by hhModelMaterialAssign above); its splat-generated data object is only 8-aligned, so
 * pad here. (Not at the end of the file: the old assembler corrupts a macro in the last function's
 * delay slot when the section switches right after it.) */
__asm__(".section .rodata\n.balign 16\n.previous");

void func_0011F818(void) {
}

extern void *D_002BFBC0[64];
extern int D_002BFCC0;
void func_0011F820(void *p)
{
    if (D_002BFCC0 < 64)
        D_002BFBC0[D_002BFCC0++] = p;
}
