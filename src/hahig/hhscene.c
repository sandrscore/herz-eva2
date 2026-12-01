/* hhscene.c — hahig scene API (mostly unimplemented stubs in this build). */
#include "common.h"

/* Scene: current camera and the four light slots models start from (names inferred). */
typedef struct HHScene {
    void *camera;               /* +0 */
    void *light[4];             /* +4 three directional + ambient */
    int i20;                    /* +20 */
    int i24;                    /* +24 */
    float f28;                  /* +28 */
    void *obj;                  /* +32 draw-priority object */
    int prio;                   /* +36 */
} HHScene;
typedef struct HHSceneObj {
    char pad0[212];
    void (*free_func)();        /* +212 */
    char pad1[228 - 216];
    void *work;                 /* +228 */
    char pad2[244 - 232];
    unsigned short objtype;     /* +244 */
} HHSceneObj;
#define HHCS_OBJTYPE 0x4353 /* 'CS' */
extern void *hhMemPoolAlloc(void *pool);
extern void hhMemPoolFree(void *pool, void *p);
extern void *func_00119868(int a, int size);                  /* pool create */
extern void func_00119C70(void *pool, const char *name);
extern void func_00119CB8(void *pool);                         /* pool destroy */
extern HHSceneObj *hhObjectCreate(void);
extern void hhObjectDestroy(void *obj);
extern void hhObjectDrawPrioSet(void *obj, int prio);
extern void func_00122820(void *obj, void *draw);              /* draw callback set */
extern void func_001213D8(void *obj, int show);
extern void func_001236D8(void *obj, const char *name);        /* object name */
extern void func_00120FF8(int type, void *msg, void *lookup);
extern void *func_00112B20(void);                              /* camera create */
extern void *func_00117AE0(float *dir);                        /* directional light create */
extern void *func_00117E70(void);                              /* light create */
extern void hhLightColorRGBSet(void *light, float r, float g, float b);
extern void *D_002C5DE0;                                       /* scene pool */
extern HHScene *D_002C5DE4;                                    /* default scene */
extern HHScene *D_002C5DE8;                                    /* current scene */
extern void *D_002C5DEC;                                       /* default camera */
extern void *D_002C5DF0[4];                                    /* default lights */
extern HHSceneObj *D_002C5E00[2];                              /* scene controllers */
void func_00138AC8(); void func_001388F8(); void func_00138AD0(); void func_00138B90();
void func_00138998(); void func_001389F8();
HHScene *func_00138C00(void);
void func_00138C50(HHScene *scene);
HHScene *func_00139138(void);
void func_00139158(HHScene *scene, void *camera);

int hhSceneAssign(void)
{
#line 247
    return HH_ASSERTMSG(FALSE, ("未実装"));
}

HHScene *func_00138C00(void)
{
    HHScene *sc = hhMemPoolAlloc(D_002C5DE0);

    sc->camera = 0;
    sc->light[0] = 0;
    sc->light[1] = 0;
    sc->light[2] = 0;
    sc->light[3] = 0;
    sc->i20 = 0;
    sc->i24 = 0;
    sc->obj = 0;
    sc->prio = 0x77;
    return sc;
}

void func_00138C50(HHScene *scene)
{
    hhMemPoolFree(D_002C5DE0, scene);
}

int hhSceneDispArea(void)
{
#line 292
    return HH_ASSERTMSG(FALSE, ("未実装"));
}

int hhSceneEnable(void)
{
#line 304
    return HH_ASSERTMSG(FALSE, ("未実装"));
}

int hhSceneModelAdd(void)
{
#line 317
    return HH_ASSERTMSG(FALSE, ("未実装"));
}

int hhSceneModelRemove(void)
{
#line 329
    return HH_ASSERTMSG(FALSE, ("未実装"));
}

int hhSceneDefaultFlgSet(void)
{
#line 340
    return HH_ASSERTMSG(FALSE, ("未実装"));
}

/* Class init: scene pool, default scene, camera and lights, controller objects. */
void func_00138E28(void)
{
    /* y33 and amb are permuter-found temporaries: they only steer gcc's register allocation. */
    float y33;
    void *amb;
    float v[4];
    void *l;
    D_002C5DE0 = func_00119868(0, sizeof(HHScene));
    y33 = 3.3f;
    func_00119C70(D_002C5DE0, "Scene");
    D_002C5DE4 = func_00138C00();
    D_002C5DE8 = D_002C5DE4;
    l = func_00112B20();
    D_002C5DEC = l;
    func_00139158(func_00139138(), l);
    v[0] = 4.0f;
    v[1] = 3.7f;
    v[2] = 0.4f;
    v[3] = 0;
    D_002C5DF0[0] = func_00117AE0(v);
    hhLightColorRGBSet(D_002C5DF0[0], 0.15f, 0.15f, 0.13f);
    l = D_002C5DF0[0];
    func_00139138()->light[0] = l;
    v[0] = -4.6f;
    v[1] = y33;
    v[2] = -2.6f;
    v[3] = 0;
    D_002C5DF0[1] = func_00117AE0(v);
    hhLightColorRGBSet(D_002C5DF0[1], 0.09f, 0.09f, 0.08f);
    l = D_002C5DF0[1];
    func_00139138()->light[1] = l;
    v[0] = -1.1f;
    v[1] = 0.4f;
    v[2] = 0;
    v[3] = 0;
    D_002C5DF0[2] = func_00117AE0(v);
    hhLightColorRGBSet(D_002C5DF0[2], 0.12f, 0.11f, 0.11f);
    l = D_002C5DF0[2];
    func_00139138()->light[2] = l;
    D_002C5DF0[3] = func_00117E70();
    hhLightColorRGBSet(D_002C5DF0[3], 0.3f, 0.3f, 0.3f);
    amb = D_002C5DF0[3];
    l = amb;
    func_00139138()->light[3] = l;
    D_002C5E00[0] = hhObjectCreate();
    D_002C5E00[0]->objtype = HHCS_OBJTYPE;
    hhObjectDrawPrioSet(D_002C5E00[0], 0x88);
    func_00122820(D_002C5E00[0], func_00138AD0);
    func_001213D8(D_002C5E00[0], 1);
    D_002C5E00[1] = hhObjectCreate();
    D_002C5E00[1]->objtype = HHCS_OBJTYPE;
    hhObjectDrawPrioSet(D_002C5E00[1], 0x78);
    func_00122820(D_002C5E00[1], func_00138B90);
    func_001213D8(D_002C5E00[1], 1);
    func_00120FF8(HHCS_OBJTYPE, func_00138998, func_001389F8);
}

/* Class exit. */
void func_001390B8(void)
{
    hhObjectDestroy(D_002C5DEC);
    hhObjectDestroy(D_002C5DF0[0]);
    hhObjectDestroy(D_002C5DF0[1]);
    hhObjectDestroy(D_002C5DF0[2]);
    hhObjectDestroy(D_002C5DF0[3]);
    hhObjectDestroy(D_002C5E00[0]);
    hhObjectDestroy(D_002C5E00[1]);
    func_00138C50(D_002C5DE4);
    func_00119CB8(D_002C5DE0);
}

HHScene *func_00139138(void)
{
    return D_002C5DE8;
}

HHScene *func_00139148(void)
{
    return D_002C5DE4;
}

void func_00139158(HHScene *scene, void *camera)
{
    if (camera == 0) {
        scene->camera = D_002C5DEC;
        return;
    }
    scene->camera = camera;
}

void func_00139178(HHScene *scene, int v)
{
    scene->i20 = v;
}

HHSceneObj *func_00139180(void *work)
{
    HHSceneObj *o = hhObjectCreate();

    o->objtype = HHCS_OBJTYPE;
    o->work = work;
    o->free_func = func_00138AC8;
    func_001236D8(o, "SCENECONTROLLER");
    return o;
}

void func_001391E0(HHScene *scene, float f)
{
    HHSceneObj *o;

    scene->f28 = f;
    o = hhObjectCreate();
    func_00122820(o, func_001388F8);
    hhObjectDrawPrioSet(o, 1);
    o->work = scene;
    func_001213D8(o, 1);
}

void func_00139240(HHScene *scene, int prio)
{
    if (scene->prio != prio) {
        scene->prio = prio;
        if (scene->obj)
            hhObjectDrawPrioSet(scene->obj, prio);
    }
}
