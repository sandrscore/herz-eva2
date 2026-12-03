#include "common.h"

#ifndef NULL
#define NULL 0
#endif

/* HahiG sample: 3D models. */
typedef struct HHSampleMenu {
    const char *name;
    void (*func)(void);
} HHSampleMenu;
typedef struct HHSampleVec { float v[4]; } HHSampleVec;   /* word-aligned copy */
typedef struct HHScene HHScene;

extern HHSampleVec D_001D8400, D_001D8410;                      /* model and camera positions */
extern HHSampleVec D_001D8420, D_001D8430;
extern void func_0013D638(HHSampleMenu *menu, int n);           /* run a sample menu */
extern void func_0013D798(const char *msg);                      /* show a message, wait for circle */
extern int hhFileArchiveLoad(const char *name);
extern void func_00114F88(int arc);                             /* archive free */
extern HHObject *hhObjectGetByID(int id);
extern void hhObjectDestroy(HHObject *obj);
extern HHObject *func_00112B20(void);                           /* camera create */
extern void func_00112DA0(HHObject *camera, HHObject *target);  /* camera target */
extern HHScene *func_00139138(void);                            /* current scene */
extern void func_00139158(HHScene *scene, HHObject *camera);    /* scene camera set */
extern void func_001213D8(HHObject *obj, int show);
extern void func_00127490(HHObject *obj, int id);               /* motion set */
extern void func_00127648(HHObject *obj);                       /* motion play */
void func_0013D850(void);
void func_0013D958(void);

static inline void hh_sample_pos_set(HHObject *obj, HHSampleVec *pos)
{
    *(HHSampleVec *)obj->pos = *pos;
    obj->flags |= 0x440000;
}

void func_0013D808(void)
{
    HHSampleMenu menu[2] = {
        { "３Ｄモデル表示", func_0013D850 },
        { "３Ｄモデルにモーションを付ける", func_0013D958 },
    };

    func_0013D638(menu, 2);
}

/* Show a model through a camera that looks at it. */
void func_0013D850(void)
{
    int arc = hhFileArchiveLoad("chara/penpen.har");
    HHObject *model = hhObjectGetByID(0x4000);
    HHObject *camera = func_00112B20();

    func_00139158(func_00139138(), camera);
    func_00112DA0(camera, model);
    hh_sample_pos_set(model, &D_001D8400);
    hh_sample_pos_set(camera, &D_001D8410);
    func_001213D8(model, 1);
    func_0013D798(NULL);
    hhObjectDestroy(camera);
    hhObjectDestroy(model);
    do {                        /* the original does not tail-call */
        func_00114F88(arc);
    } while (0);
}

#ifdef NON_MATCHING /* scheduling: the show-call argument and the position copy registers differ around the first position set */
/* The same model playing motion 0x4030. */
void func_0013D958(void)
{
    int arc = hhFileArchiveLoad("chara/penpen.har");
    HHObject *model = hhObjectGetByID(0x4000);
    HHObject *camera;

    hh_sample_pos_set(model, &D_001D8420);
    func_001213D8(model, 1);
    func_00127490(model, 0x4030);
    func_00127648(model);
    camera = func_00112B20();
    func_00139158(func_00139138(), camera);
    func_00112DA0(camera, model);
    hh_sample_pos_set(camera, &D_001D8430);
    func_0013D798(NULL);
    hhObjectDestroy(camera);
    hhObjectDestroy(model);
    do {                        /* the original does not tail-call */
        func_00114F88(arc);
    } while (0);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_203250", func_0013D958);
#endif




