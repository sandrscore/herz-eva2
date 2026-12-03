#include "common.h"

#ifndef NULL
#define NULL 0
#endif

/* Model work and mesh, as far as the bone code uses them (full layouts in hhmodel.c). */
typedef struct HHBoneMesh {
    char pad0[7];
    unsigned char nbone;            /* +7 */
    char pad8[2];
    unsigned short flags;           /* +10: 0x4 bones are not placed in the world */
} HHBoneMesh;

typedef struct HHBoneModelWork {
    char pad0[0x40];
    sceVu0FMATRIX m40;              /* +0x40 */
    sceVu0FMATRIX m80;              /* +0x80 */
    char padC0[0x100 - 0xC0];
    HHBoneMesh *mesh;               /* +0x100 */
    char pad104[0x138 - 0x104];
    sceVu0FMATRIX *origmtx;         /* +0x138 bone rest matrices */
    sceVu0FMATRIX *bonemtx;         /* +0x13C [4][nbone]: view (double buffer), then local */
    HHObject **bones;               /* +0x140 */
} HHBoneModelWork;

extern int D_00215828;                                          /* packet buffer index */
extern int D_001D8238;                                          /* bone matrices changed */
extern void func_001988F8(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2); /* sceVu0MulMatrix */
extern void func_00198B88(sceVu0FMATRIX m0, sceVu0FMATRIX m1);                /* sceVu0CopyMatrix */
extern void func_00198BF0(sceVu0FMATRIX m);                                    /* sceVu0UnitMatrix */
extern void func_001339E0(sceVu0FMATRIX out, sceVu0FMATRIX m);                  /* inverse */
extern float (*func_00121C00(void *obj))[4];                    /* object world matrix */
extern HHObject *func_001234C8(HHObject *self);                 /* parent */
extern float (*func_00111B20(void *camera))[4];                 /* camera view matrix */
typedef struct HHScene { void *camera; void *light[4]; } HHScene;
extern HHScene *func_00139138(void);                            /* current scene */
static inline void hhVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2) { func_001988F8(m0, m1, m2); }
static inline void hhVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1) { func_00198B88(m0, m1); }
static inline void hhVu0UnitMatrix(sceVu0FMATRIX m) { func_00198BF0(m); }

extern int func_001433A8(const char *fmt, ...);                 /* printf */

INCLUDE_ASM("asm/nonmatchings/hahig/hhbone", func_00134C90);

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
