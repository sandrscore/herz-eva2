#include "common.h"

#ifndef NULL
#define NULL 0
#endif

/* HahiG sample: primitives. */
typedef struct HHSampleMenu {
    const char *name;
    void (*func)(void);
} HHSampleMenu;
typedef struct HHSampleVec { float v[4]; } HHSampleVec;   /* word-aligned copy */
typedef struct HHScene HHScene;

extern short D_001D8440[];                                      /* rectangle */
extern float D_001D8448[];                                      /* triangle */
extern void func_0013D638(HHSampleMenu *menu, int n);           /* run a sample menu */
extern void func_0013D798(const char *msg);                      /* show a message, wait for circle */
extern void *func_001BD148(void *d, int c, int n);              /* memset */
extern int hhFileArchiveLoad(const char *name);
extern void func_00114F88(int arc);                             /* archive free */
extern HHObject *hhObjectCreate(void);
extern HHObject *hhObjectLoadByID(HHObject *parent, int id);
extern void hhObjectDestroy(HHObject *obj);
extern void hhObjectEulerSet(HHObject *self, int x, int y, int z);
extern void func_001213D8(HHObject *obj, int show);
extern void func_001214E0(HHObject *self, HHObject *parent);    /* parent set */
extern void func_00122A40(HHObject *self, int layer);
extern HHObject *func_00112B20(void);                           /* camera create */
extern void func_00112DA0(HHObject *camera, HHObject *target);  /* camera target */
extern HHScene *func_00139138(void);                            /* current scene */
extern void func_00139158(HHScene *scene, HHObject *camera);    /* scene camera set */
extern int func_0012A358(int port);                             /* pad trigger bits */
extern void hhTaskTrans(void);
extern HHObject *func_00132938(int cols, int rows, int prio);   /* text object */
extern void hhTextPrintf(HHObject *self, const char *fmt, ...);
extern HHObject *hhPrimCreate(int prio);
extern void func_0012B458(HHObject *prim);                      /* primitive reset */
extern void func_0012B7A0(HHObject *prim);                      /* primitive begin */
extern void func_0012B4A8(HHObject *prim);                      /* primitive end */
extern void hhPrimAddFRect(HHObject *prim, short *rect, unsigned int col);
extern void hhPrimAddFLine(HHObject *prim, int x0, int y0, int x1, int y1, unsigned int col);
extern void hhPrimAddFTri(HHObject *prim, float *tri, unsigned int col);
void func_0013DAD8(void);
void func_0013DBF8(void);
void func_0013DDC0(void);

static inline void hh_sample_pos_set(HHObject *obj, float *pos)
{
    *(HHSampleVec *)obj->pos = *(HHSampleVec *)pos;
    obj->flags |= 0x440000;
}

void func_0013DA80(void)
{
    HHSampleMenu menu[3] = {
        { "２Ｄプリミティブの生成", func_0013DAD8 },
        { "３Ｄプリミティブの生成", func_0013DBF8 },
        { "３Ｄ空間に２Ｄプリミティブを出す", func_0013DDC0 },
    };

    func_0013D638(menu, 3);
}





/* A rectangle, ten lines, cleared, then a rectangle in another colour. */
void func_0013DAD8(void)
{
    HHObject *prim = hhPrimCreate(1);
    int i, y;

    func_001213D8(prim, 1);
    func_0012B7A0(prim);
    hhPrimAddFRect(prim, D_001D8440, 0xFFFF0000);
    func_0012B4A8(prim);
    func_0013D798("○で次");
    func_0012B7A0(prim);
    for (i = 0, y = 24; i < 10; i++, y += 20)
        hhPrimAddFLine(prim, 0, y, 0x200, y, 0xFF00A000);
    func_0012B4A8(prim);
    func_0013D798("○で次");
    func_0012B458(prim);
    func_0013D798("○で次");
    func_0012B7A0(prim);
    hhPrimAddFRect(prim, D_001D8440, 0xFF0000FF);
    func_0012B4A8(prim);
    func_0013D798(NULL);
    do {                        /* the original does not tail-call */
        hhObjectDestroy(prim);
    } while (0);
}

/* A triangle in 3D, spinning until circle is pressed. */
void func_0013DBF8(void)
{
    sceVu0FVECTOR campos = { 0.0f, 1.0f, 2.0f, 1.0f };
    sceVu0FVECTOR pos = { 0 };
    HHObject *prim, *camera;
    int rot = 0;

    prim = hhPrimCreate(10);
    func_0012B458(prim);
    func_0012B7A0(prim);
    hhPrimAddFTri(prim, D_001D8448, 0x800000FF);
    func_0012B4A8(prim);
    func_00122A40(prim, 0);
    hh_sample_pos_set(prim, pos);
    hhObjectEulerSet(prim, 0, 0, 0);
    prim->scale[2] = 0.1f;
    prim->scale[1] = 0.1f;
    prim->scale[0] = 0.1f;
    prim->flags |= 0x440000;
    prim->flags = (prim->flags & ~0x200000) | 0x200000;
    camera = func_00112B20();
    func_00139158(func_00139138(), camera);
    hh_sample_pos_set(camera, campos);
    func_00112DA0(camera, prim);
    func_001213D8(prim, 1);
    do {
        hhTaskTrans();
        hhObjectEulerSet(prim, 0, rot, 0);
        rot += 0xB6;
    } while (!(func_0012A358(0) & 0x20));
    hhObjectDestroy(camera);
    hhObjectDestroy(prim);
}


#ifdef NON_MATCHING /* registers: the camera-position initializer copy uses v1/a1/v0 instead of v0/v1/a1 */
/* 2D objects (text, lines) parented to a 3D model follow it. */
void func_0013DDC0(void)
{
    sceVu0FVECTOR pos = { 0 };
    sceVu0FVECTOR campos = { 0.0f, 1.0f, 2.0f, 1.0f };
    int kage, penpen, i;
    HHObject *root, *model, *camera, *target, *text, *prim;

    pos[3] = 1.0f;
    func_0013D798("まずは３Ｄモデルを表示する。");
    kage = hhFileArchiveLoad("chara/kage.har");
    penpen = hhFileArchiveLoad("chara/penpen00.har");
    root = hhObjectCreate();
    model = hhObjectLoadByID(root, 0x10000);
    hh_sample_pos_set(root, pos);
    func_001213D8(model, 1);
    camera = func_00112B20();
    func_00139158(func_00139138(), camera);
    hh_sample_pos_set(camera, campos);
    target = hhObjectCreate();
    hh_sample_pos_set(root, pos);
    func_00112DA0(camera, target);
    func_0013D798("単体で２Ｄ系オブジェクトを生成する。");
    text = func_00132938(10, 1, 10);
    text->pos[0] = 50.0f;
    text->pos[1] = 0;
    text->flags |= 0x440000;
    func_001213D8(text, 1);
    hhTextPrintf(text, "ﾊｧﾊｧ(´Д｀)");
    prim = hhPrimCreate(3);
    func_0012B7A0(prim);
    hhPrimAddFLine(prim, 0, 0xE0, 0, -0xE0, 0xFF00A0FF);
    hhPrimAddFLine(prim, -30, 0, 30, 0, 0xFF00A0FF);
    hhPrimAddFLine(prim, -30, 100, 30, 100, 0xFF00A0FF);
    hhPrimAddFLine(prim, -30, -100, 30, -100, 0xFF00A0FF);
    func_0012B4A8(prim);
    func_001213D8(prim, 1);
    func_0013D798("そして接続。");
    func_001214E0(text, model);
    func_001214E0(prim, model);
    func_0013D798("３Ｄモデルを動かすと…");
    for (i = 0; i < 126; i++) {
        hhTaskTrans();
        pos[0] -= 0.01f;
        hh_sample_pos_set(root, pos);
    }
    func_0013D798(NULL);
    hhObjectDestroy(camera);
    hhObjectDestroy(root);
    hhObjectDestroy(model);
    hhObjectDestroy(text);
    hhObjectDestroy(prim);
    func_00114F88(penpen);
    do {                        /* the original does not tail-call */
        func_00114F88(kage);
    } while (0);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_203360", func_0013DDC0);
#endif
