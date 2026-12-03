#include "common.h"

#ifndef NULL
#define NULL 0
#endif

/* HahiG sample: 2D object techniques. */
typedef struct HHSampleMenu {
    const char *name;
    void (*func)(void);
} HHSampleMenu;
typedef struct HHTex HHTex;

extern void func_0013D638(HHSampleMenu *menu, int n);           /* run a sample menu */
extern void func_0013D798(const char *msg);                      /* show a message, wait for circle */
extern HHTex *func_001306D8(void);                              /* texture create */
extern void hhTextureLoadFromFile(HHTex *t, const char *name);
extern int func_00130728(HHTex *t);                             /* texture release */
extern HHObject *func_0012FB68(int prio);                       /* sprite create */
extern void func_0012FBE8(HHObject *self, const char *name, int b); /* sprite texture part set */
extern HHObject *func_00132938(int cols, int rows, int prio);   /* text object */
extern void hhTextPuts(HHObject *self, const unsigned char *s);
extern void hhObjectDestroy(HHObject *obj);
extern void func_001213D8(HHObject *obj, int show);
extern void func_001214E0(HHObject *self, HHObject *parent);    /* parent set */
extern void hhTaskTrans(void);
void func_0013ED40(void);

static inline void hh_sample_pos_set(HHObject *obj, float x, float y)
{
    obj->pos[0] = x;
    obj->pos[1] = y;
    obj->flags |= 0x440000;
}

void func_0013ED08(void)
{
    HHSampleMenu menu[1] = {
        { "２Ｄオブジェクトの親子関係", func_0013ED40 },
    };

    func_0013D638(menu, 1);
}



/* A text object parented to a sprite moves with it. */
void func_0013ED40(void)
{
    HHTex *tex = func_001306D8();
    HHObject *spr, *text;
    int i;

    hhTextureLoadFromFile(tex, "game/game0.hmt");
    spr = func_0012FB68(10);
    func_0012FBE8(spr, "imc_01", 1);
    hh_sample_pos_set(spr, 100.0f, 100.0f);
    func_001213D8(spr, 1);
    text = func_00132938(10, 1, 10);
    hh_sample_pos_set(text, 25.0f, 5.0f);
    func_001214E0(text, spr);
    hhTextPuts(text, "絶対、大丈夫だよ。");
    func_001213D8(text, 1);
    func_0013D798("移動テスト");
    for (i = 0; i < 100; i++) {
        hh_sample_pos_set(spr, i + 100, 100.0f);
        hhTaskTrans();
    }
    func_0013D798(NULL);
    hhObjectDestroy(text);
    hhObjectDestroy(spr);
    func_00130728(tex);
}
