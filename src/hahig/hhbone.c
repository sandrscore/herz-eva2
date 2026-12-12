#include "common.h"

typedef struct HHBoneVec { float v[4]; } __attribute__((aligned(16))) HHBoneVec;
extern void *func_001191C0(void **adi, int size);              /* hhMemAlloc */
extern void hhMemCommentSet(void *p, const char *comment);
extern void func_00122A10(void);
extern HHObject *func_001214A8(HHObject *self, int id);         /* object by ID */
extern void func_00133068(sceVu0FMATRIX m, float *quat);        /* quaternion -> matrix */
extern void sceVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1);              /* sceVu0ApplyMatrix */
extern void sceVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float *tv);      /* sceVu0TransMatrix */
extern void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float *rot);     /* sceVu0RotMatrix */
static inline void hhVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1) { sceVu0ApplyMatrix(v0, m, v1); }
static inline void hhVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float *tv) { sceVu0TransMatrix(m0, m1, tv); }
static inline void hhVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float *rot) { sceVu0RotMatrix(m0, m1, rot); }

#ifndef NULL
#define NULL 0
#endif

/* Model work and mesh, as far as the bone code uses them (full layouts in hhmodel.c). */
typedef struct HHBoneMesh {
    char pad0[6];
    unsigned char n6;               /* +6 block count */
    unsigned char nbone;            /* +7 */
    char pad8[2];
    unsigned short flags;           /* +10: 0x4 bones are not placed in the world */
    char pad12[0x20 - 12];
    int blk[1];                     /* +0x20 n6 block offsets, then the data offset, then the bone IDs' */
} HHBoneMesh;

typedef struct HHBoneModelWork {
    sceVu0FMATRIX m00;              /* +0x00 model's own transform, inverted scale */
    sceVu0FMATRIX m40;              /* +0x40 model's own transform */
    sceVu0FMATRIX m80;              /* +0x80 parent's world matrix at setup */
    sceVu0FMATRIX local;            /* +0xC0 model relative to the first bone */
    HHBoneMesh *mesh;               /* +0x100 */
    char pad104[0x138 - 0x104];
    sceVu0FMATRIX *origmtx;         /* +0x138 bone rest matrices */
    sceVu0FMATRIX *bonemtx;         /* +0x13C [4][nbone]: view (double buffer), then local */
    HHObject **bones;               /* +0x140 */
} HHBoneModelWork;

extern int D_00215828;                                          /* packet buffer index */
extern int D_001D8238;                                          /* bone matrices changed */
extern void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2); /* sceVu0MulMatrix */
extern void sceVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);                /* sceVu0CopyMatrix */
extern void sceVu0UnitMatrix(sceVu0FMATRIX m);                                    /* sceVu0UnitMatrix */
extern void func_001339E0(sceVu0FMATRIX out, sceVu0FMATRIX m);                  /* inverse */
extern float (*func_00121C00(void *obj))[4];                    /* object world matrix */
extern HHObject *func_001234C8(HHObject *self);                 /* parent */
extern float (*func_00111B20(void *camera))[4];                 /* camera view matrix */
typedef struct HHScene { void *camera; void *light[4]; } HHScene;
extern HHScene *func_00139138(void);                            /* current scene */
static inline void hhVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2) { sceVu0MulMatrix(m0, m1, m2); }
static inline void hhVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1) { sceVu0CopyMatrix(m0, m1); }
static inline void hhVu0UnitMatrix(sceVu0FMATRIX m) { sceVu0UnitMatrix(m); }

extern int func_001433A8(const char *fmt, ...);                 /* printf */

/* Bind the model's bones: look up each bone object by ID, keep its rest matrix relative to the
 * parent, and the model's own transform. */
void func_00134C90(HHObject *self)
{
    HHBoneModelWork *w = self->work;
    HHBoneMesh *mesh = w->mesh;
    int *ids = (int *)((char *)mesh + mesh->blk[mesh->n6 + 1]);
    sceVu0FMATRIX pinv, tmp;
    sceVu0FVECTOR t;
    sceVu0FMATRIX rm, binv;
    sceVu0FVECTOR rot;
    sceVu0FMATRIX q, unit, qm, m, s;
    sceVu0FVECTOR scale, pos;
    sceVu0FMATRIX n, sm;
    sceVu0FVECTOR pos2;
    HHObject *parent, *bone;
    int i = 0;

    func_00122A10();
    w->origmtx = func_001191C0(0, mesh->nbone * sizeof(sceVu0FMATRIX));
    hhMemCommentSet(w->origmtx, "BoneOrigMatrix");
    w->bones = func_001191C0(0, mesh->nbone * sizeof(HHObject *));
    hhMemCommentSet(w->bones, "BoneNodeList");
    parent = func_001234C8(self);
    func_001339E0(pinv, func_00121C00(parent));
    for (; i < mesh->nbone; i++) {
        bone = func_001214A8(self, ids[i]);
        if (bone != NULL) {
            hhVu0CopyMatrix(w->origmtx[i], func_00121C00(bone));
            hhVu0MulMatrix(w->origmtx[i], pinv, w->origmtx[i]);
            if (i == 0) {
                func_001339E0(binv, func_00121C00(bone));
                hhVu0MulMatrix(w->local, binv, func_00121C00(self));
            }
        }
        w->bones[i] = bone;
    }

    hhVu0UnitMatrix(unit);
    func_00133068(qm, self->quat);
    hhVu0UnitMatrix(m);
    hhVu0MulMatrix(q, m, qm);
    hhVu0UnitMatrix(s);
    *(HHBoneVec *)scale = *(HHBoneVec *)self->scale;
    s[0][0] = 1.0f / scale[0];
    s[1][1] = 1.0f / scale[1];
    s[2][2] = 1.0f / scale[2];
    hhVu0MulMatrix(m, m, qm);
    hhVu0MulMatrix(m, s, m);
    hhVu0UnitMatrix(rm);
    hhVu0MulMatrix(rm, rm, qm);
    rot[0] = -3.1415926f;
    rot[1] = 0;
    rot[2] = 0;
    hhVu0RotMatrix(rm, rm, rot);
    *(HHBoneVec *)pos = *(HHBoneVec *)self->pos;
    hhVu0ApplyMatrix(t, rm, pos);
    t[0] /= scale[0];
    t[1] /= scale[1];
    t[2] /= scale[2];
    hhVu0TransMatrix(m, m, t);
    hhVu0MulMatrix(m, unit, m);
    hhVu0CopyMatrix(w->m00, m);

    hhVu0UnitMatrix(m);
    func_00133068(q, self->quat);
    *(HHBoneVec *)scale = *(HHBoneVec *)self->scale;
    *(HHBoneVec *)pos2 = *(HHBoneVec *)self->pos;
    hhVu0UnitMatrix(n);
    hhVu0RotMatrix(s, n, pos);
    hhVu0UnitMatrix(sm);
    sm[0][0] = scale[0];
    sm[1][1] = scale[1];
    sm[2][2] = scale[2];
    hhVu0MulMatrix(n, n, q);
    hhVu0MulMatrix(n, sm, n);
    hhVu0TransMatrix(n, n, pos2);
    hhVu0MulMatrix(n, m, n);
    hhVu0CopyMatrix(w->m40, n);
    hhVu0CopyMatrix(w->m80, func_00121C00(parent));
    for (i = 0; i < mesh->nbone; i++) {
        hhVu0MulMatrix(tmp, w->m00, w->origmtx[i]);
        func_001339E0(w->origmtx[i], tmp);
    }
}

/* Debug: print a 4x4 matrix. */
void func_001350D8(float m[4][4])
{
    int i;

    for (i = 3; i >= 0; i--) {
        func_001433A8("%f %f %f %f \n", m[0][0], m[0][1], m[0][2], m[0][3]);
        m++;
    }
}

/* Bone matrices for this frame, relative to the model, in view and in local space. */
void func_00135180(HHObject *obj, sceVu0FMATRIX world)
{
    HHBoneModelWork *w = obj->work;
    HHBoneMesh *mesh = w->mesh;
    sceVu0FMATRIX tmp, inv, m, pinv, view, local;
    int nb = mesh->nbone;
    sceVu0FMATRIX *vmtx = &w->bonemtx[nb * D_00215828];
    sceVu0FMATRIX *lmtx = &w->bonemtx[nb * (D_00215828 + 2)];
    HHObject *parent = func_001234C8(obj);
    HHObject *self = obj;
    int i;

    hhVu0MulMatrix(m, w->m80, w->m40);
    func_001339E0(inv, m);
    func_001339E0(pinv, func_00121C00(parent));
    hhVu0MulMatrix(view, func_00111B20(func_00139138()->camera), func_00121C00(self));
    if (!(mesh->flags & 4)) {
        hhVu0MulMatrix(local, world, self->local);
        hhVu0MulMatrix(local, local, inv);
    } else {
        hhVu0CopyMatrix(local, inv);
    }
    hhVu0MulMatrix(view, view, inv);
    local[3][0] = 0;            /* no translation */
    local[3][3] = 1.0f;
    local[3][1] = 0;
    local[3][2] = 0;
    for (i = 0; i < mesh->nbone; i++) {
        self = w->bones[i];
        if (self == NULL) {
            hhVu0UnitMatrix(vmtx[i]);
        } else {
            hhVu0MulMatrix(tmp, pinv, func_00121C00(self));
            hhVu0MulMatrix(tmp, tmp, w->origmtx[i]);
            hhVu0MulMatrix(lmtx[i], local, tmp);
            hhVu0MulMatrix(vmtx[i], view, tmp);
        }
    }
    D_001D8238 = 1;
}

/* Do segments a-b and c-d cross in the XZ plane? */
int func_00135398(float *a, float *b, float *c, float *d)
{
    if (((a[0] - b[0]) * (c[2] - a[2]) + (a[2] - b[2]) * (a[0] - c[0])) *
        ((a[0] - b[0]) * (d[2] - a[2]) + (a[2] - b[2]) * (a[0] - d[0])) > 0.0f)
        return 0;
    if (((c[0] - d[0]) * (a[2] - c[2]) + (c[2] - d[2]) * (c[0] - a[0])) *
        ((c[0] - d[0]) * (b[2] - c[2]) + (c[2] - d[2]) * (c[0] - b[0])) > 0.0f)
        return 0;
    return 1;
}

/* Side of c relative to the line a-b in the XZ plane: -1, 0 or 1. */
int func_00135448(float *a, float *b, float *c)
{
    float d = a[0] * b[2] - b[0] * a[2] + b[0] * c[2] - c[0] * b[2] + c[0] * a[2] - a[0] * c[2];

    if (d < 0.0f)
        return -1;
    if (d > 0.0f)
        return 1;
    return 0;
}
