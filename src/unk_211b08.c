#include "common.h"

/* Model viewer: a camera, a root, two models and three lights, each light marked by an arrow
 * (a small triangle). Its rodata holds only common-header strings. */

extern void *func_001BD148(void *p, int c, int n);              /* memset */

/* A model viewer (0x234 bytes): camera, root, two models and three lights. */
typedef struct HHLight HHLight;
typedef struct ViewVec { float v[4]; } ViewVec;                 /* word-aligned copy */

typedef struct ViewLight {
    ViewVec dir;
    ViewVec color;
} ViewLight;

typedef struct Viewer {
    HHObject *camera;               /* +0x000 */
    HHObject *root;                 /* +0x004 */
    HHObject *model[2];             /* +0x008 */
    int i10, i14;
    float f18;                      /* +0x018 (not int: the clear schedules as another type) */
    int i1C;                        /* +0x01C */
    int i20;                        /* +0x020 */
    int i24, i28;
    int i2C;                        /* +0x02C */
    char pad30[0xA4 - 0x30];
    int iA4;                        /* +0x0A4 */
    int iA8;                        /* +0x0A8 */
    int iAC;                        /* +0x0AC */
    char padB0[0x10];
    char sel[3];                    /* +0x0C0 */
    char cur;                       /* +0x0C3 */
    char use[3];                    /* +0x0C4 light in use */
    char ambientOn;                 /* +0x0C7 */
    ViewVec color[3];               /* +0x0C8 */
    ViewVec ambient;                /* +0x0F8 */
    HHLight *light[3];              /* +0x108 */
    HHObject *arrow[3];             /* +0x114 */
    char pad120[0x14];
    char b134;                      /* +0x134 */
    char pad135[0x234 - 0x135];
} Viewer;

/* The scene's lights. */
typedef struct HHScene {
    int i0;
    HHLight *light[3];              /* +0x04 */
    HHLight *ambient;               /* +0x10 */
} HHScene;

extern ViewLight D_001F1490[3];                                 /* default lights */
extern ViewVec D_001F14F0;                                      /* default ambient */
extern ViewVec D_001F1500;                                      /* root position */
extern ViewVec D_001F1510;                                      /* camera position */
extern ViewVec D_001F1520;                                      /* light off (black) */
extern float D_001F1530[];                                      /* arrow triangle */

extern HHObject *hhObjectCreate(void);
extern void hhObjectDestroy(HHObject *obj);
extern void hhObjectEulerSet(HHObject *self, int x, int y, int z);
extern HHObject *func_00112B20(void);                           /* camera create */
extern void func_00112CB8(HHObject *camera, int angle);         /* camera field of view */
extern void func_00112DA0(HHObject *camera, HHObject *target);  /* camera target */
extern HHObject *func_0011DDA0();                               /* model create */
extern HHLight *func_00117AE0(float *dir);                      /* light create */
extern void hhLightColorSet(HHLight *self, float *col);
extern void hhLightColorRGBSet(HHLight *self, float r, float g, float b);
extern void hhLightDirectionSet(HHLight *self, float *dir);
extern void func_00117CD8(HHLight *self, float *dir);           /* light direction get */
extern void func_00198988(sceVu0FVECTOR v0, sceVu0FVECTOR v1);  /* sceVu0Normalize */
extern HHScene *func_00139138(void);                            /* current scene */
extern void func_00139158(HHScene *scene, HHObject *camera);    /* scene camera set */
extern void func_001213D8(HHObject *obj, int show);
extern void func_00122A40(HHObject *self, int layer);
extern HHObject *hhPrimCreate(int prio);
extern void func_0012B458(HHObject *prim);                      /* primitive reset */
extern void func_0012B7A0(HHObject *prim);                      /* primitive begin */
extern void func_0012B4A8(HHObject *prim);                      /* primitive end */
extern void hhPrimAddFTri(HHObject *prim, float *tri, unsigned int col);
extern void func_00189160(Viewer *v);
extern void func_00189178(Viewer *v);
extern void func_001892A0(Viewer *v);
extern void func_00189308(Viewer *v);

static inline void view_pos_set(HHObject *obj, ViewVec *pos)
{
    *(ViewVec *)obj->pos = *pos;
    obj->flags |= 0x440000;
}

void func_00185930(Viewer *v);
void func_00185A60(Viewer *v);
void func_00185B20(Viewer *v);
void func_00185B58(Viewer *v);
void func_00185BB0(Viewer *v);
void func_00185CA0(Viewer *v, int no);
void func_00185D30(HHObject *arrow, HHLight *light);
HHObject *func_00185DC8(HHLight *light);

/* Sets up a viewer: camera, root, two models and three lights with arrows. */
void func_001855A0(Viewer *v)
{
    int i;

    func_001BD148(v, 0, sizeof(Viewer));
    v->camera = func_00112B20();
    v->root = hhObjectCreate();
    v->model[0] = func_0011DDA0();
    v->model[1] = func_0011DDA0();
    v->sel[0] = 0;
    v->sel[1] = 0;
    v->cur = -1;
    v->sel[2] = 0;
    v->b134 = 0;
    v->i20 = 0;
    v->i1C = 0;
    v->i2C = 0;
    v->iA4 = 0;
    view_pos_set(v->camera, &D_001F1510);
    view_pos_set(v->root, &D_001F1500);
    v->f18 = 0.0f;
    hhObjectEulerSet(v->camera, 0, 0x8000, 0);
    func_00112CB8(v->camera, 0x1E8E);
    v->iA8 = -1;
    v->iAC = -1;
    for (i = 0; i < 3; i++)
        v->light[i] = func_00117AE0(D_001F1490[i].dir.v);
    func_00185A60(v);
    func_00185B20(v);
    func_00185B58(v);
    func_00185930(v);
    do {
        func_00189160(v);
    } while (0);
}

void func_00185728(Viewer *v)
{
    int i;

    func_00189178(v);
    hhObjectDestroy(v->camera);
    hhObjectDestroy(v->root);
    hhObjectDestroy(v->model[0]);
    hhObjectDestroy(v->model[1]);
    for (i = 0; i < 3; i++)
        hhObjectDestroy((HHObject *)v->light[i]);
    func_00185BB0(v);
}

/* Copies a viewer, with its own root and models. */
void func_001857A0(Viewer *src, Viewer *dst)
{
    *dst = *src;
    dst->root = hhObjectCreate();
    dst->model[0] = func_0011DDA0();
    dst->model[1] = func_0011DDA0();
    func_001892A0(dst);
}

void func_001858B0(Viewer *v)
{
    func_00189308(v);
    hhObjectDestroy(v->root);
    hhObjectDestroy(v->model[0]);
    hhObjectDestroy(v->model[1]);
}

/* Points the camera at the root and makes it the scene's camera. */
void func_001858E8(Viewer *v)
{
    HHObject *camera;
    HHScene *scene;

    func_00112DA0(v->camera, v->root);
    camera = v->camera;
    scene = func_00139138();
    do {
        func_00139158(scene, camera);
    } while (0);
}

/* Puts the viewer's lights into the scene. */
void func_00185930(Viewer *v)
{
    HHLight *light;
    int i;

    for (i = 0; i < 3; i++) {
        hhLightColorSet(v->light[i], v->use[i] ? v->color[i].v : D_001F1520.v);
        light = v->light[i];
        func_00139138()->light[i] = light;
        func_00185CA0(v, i);
    }
    if (v->ambientOn)
        hhLightColorRGBSet(func_00139138()->ambient, v->ambient.v[0], v->ambient.v[1], v->ambient.v[2]);
    else
        hhLightColorRGBSet(func_00139138()->ambient, 0.0f, 0.0f, 0.0f);
}

void func_00185A60(Viewer *v)
{
    int i;

    for (i = 0; i < 3; i++) {
        v->use[i] = 1;
        hhLightDirectionSet(v->light[i], D_001F1490[i].dir.v);
        v->color[i] = D_001F1490[i].color;
    }
}

void func_00185B20(Viewer *v)
{
    v->ambientOn = 1;
    v->ambient = D_001F14F0;
}

void func_00185B58(Viewer *v)
{
    int i;

    for (i = 0; i < 3; i++)
        v->arrow[i] = func_00185DC8(v->light[i]);
}

void func_00185BB0(Viewer *v)
{
    int i;

    for (i = 0; i < 3; i++)
        hhObjectDestroy(v->arrow[i]);
}

void func_00185BF8(Viewer *v, int show)
{
    int i;

    for (i = 0; i < 3; i++)
        func_001213D8(v->arrow[i], show);
}

void func_00185C50(Viewer *v)
{
    int i;

    for (i = 0; i < 3; i++)
        func_00185CA0(v, i);
}

/* Shows light no's arrow, pointing along the light, while the light is in use. */
void func_00185CA0(Viewer *v, int no)
{
    if (v->use[no]) {
        func_001213D8(v->arrow[no], 1);
        func_00185D30(v->arrow[no], v->light[no]);
    } else {
        func_001213D8(v->arrow[no], 0);
    }
}

void func_00185D30(HHObject *arrow, HHLight *light)
{
    ViewVec p;
    sceVu0FVECTOR dir;
    sceVu0FVECTOR n;

    func_00117CD8(light, dir);
    func_00198988(n, dir);
    p.v[0] = -n[0];
    p.v[1] = -n[1];
    p.v[2] = -n[2];
    view_pos_set(arrow, &p);
}

/* A small triangle that marks a light. */
HHObject *func_00185DC8(HHLight *light)
{
    HHObject *prim = hhPrimCreate(10);

    func_0012B458(prim);
    func_0012B7A0(prim);
    hhPrimAddFTri(prim, D_001F1530, 0x800000FF);
    func_0012B4A8(prim);
    func_00122A40(prim, 0);
    hhObjectEulerSet(prim, 0, 0, 0);
    prim->scale[0] = prim->scale[1] = prim->scale[2] = 0.0025f;
    prim->flags |= 0x440000;
    prim->flags = (prim->flags & ~0x200000) | 0x200000;
    func_001213D8(prim, 1);
    return prim;
}
