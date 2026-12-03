#include "common.h"

#ifndef NULL
#define NULL 0
#endif

/* HahiG sample: sprites. */
typedef struct HHSampleMenu {
    const char *name;
    void (*func)(void);
} HHSampleMenu;
typedef struct HHTex HHTex;

extern char *D_001D8458[14];                                    /* texture part names */
extern const char D_002036F0[];                                 /* "time", shared with that list */
extern void func_0013D638(HHSampleMenu *menu, int n);           /* run a sample menu */
extern void func_0013D798(const char *msg);                      /* show a message, wait for circle */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern HHTex *func_001306D8(void);                              /* texture create */
extern void hhTextureLoadFromFile(HHTex *t, const char *name);
extern int func_00130728(HHTex *t);                             /* texture release */
extern HHObject *func_0012FB68(int prio);                       /* sprite create */
extern void func_0012FB00(HHObject *self, HHTex *tex);          /* sprite texture set */
extern void func_0012FBE8(HHObject *self, const char *name, int b); /* sprite texture part set */
extern void func_0012FA80(HHObject *self, int u, int v);        /* sprite scale centre */
extern void func_00134020(void *mat, int v);                    /* material fade */
extern void hhObjectDestroy(HHObject *obj);
extern void func_001213D8(HHObject *obj, int show);
extern void func_001214E0(HHObject *self, HHObject *parent);    /* parent set */
extern void hhTaskTrans(void);
void func_0013E1A8(void);
void func_0013E2A0(void);
void func_0013E3A0(void);
void func_0013E780(void);
void func_0013E8D0(void);

static inline void hh_sample_pos_set(HHObject *obj, float x, float y)
{
    obj->pos[0] = x;
    obj->pos[1] = y;
    obj->flags |= 0x440000;
}

/* Object flags as bits, for the one-bit fields. */
typedef struct HHObjectFlagBits {
    unsigned int lo : 21;
    unsigned int scaled : 1;        /* bit 21: scale other than 1 */
    unsigned int hi : 10;
} HHObjectFlagBits;

/* Uniform scale. */
static inline void hh_sample_scale_set(HHObject *obj, float s)
{
    obj->scale[2] = s;
    obj->scale[1] = s;
    obj->scale[0] = s;
    obj->flags |= 0x440000;
    {
        int b = 0;

        if (s != 1.0f)
            b = 1;
        ((HHObjectFlagBits *)&obj->flags)->scaled = b;
    }
}

void func_0013E130(void)
{
    HHSampleMenu menu[5] = {
        { "ロードして一枚絵表示", func_0013E1A8 },
        { "\"Packed\" テクスチャパーツの表示", func_0013E2A0 },
        { "スプライト操作関数", func_0013E3A0 },
        { "テクスチャの開放タイミング", func_0013E780 },
        { "スプライト同士の親子関係", func_0013E8D0 },
    };

    func_0013D638(menu, 5);
}








/* Load a texture and show it whole. */
void func_0013E1A8(void)
{
    HHTex *tex = func_001306D8();
    HHObject *spr;

    hhTextureLoadFromFile(tex, "game/game0.hmt");
    spr = func_0012FB68(10);
    func_0012FB00(spr, tex);
    func_001213D8(spr, 1);
    hh_sample_pos_set(spr, 0, 0);
    func_0013D798(NULL);
    hhObjectDestroy(spr);
    hhTaskTrans();
    spr = func_0012FB68(10);
    func_0012FB00(spr, tex);
    func_001213D8(spr, 1);
    hh_sample_pos_set(spr, 50.0f, 50.0f);
    func_0013D798("開放する");
    hhObjectDestroy(spr);
    do {                        /* the original does not tail-call */
        func_00130728(tex);
    } while (0);
}

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_002036D8);

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_002036E0);

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_002036E8);

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_002036F0);

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_002036F8);

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_00203700);

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_00203708);

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_00203710);

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_00203718);

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_00203720);

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_00203728);

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_00203730);

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_00203740);

INCLUDE_RODATA("asm/nonmatchings/unk_203548", D_00203750);

/* Show each named part of a packed texture. */
void func_0013E2A0(void)
{
    HHTex *tex = func_001306D8();
    HHObject *spr;
    int i;

    hhTextureLoadFromFile(tex, "game/game0.hmt");
    for (i = 0; i < 14; i++) {
        func_001433A8("Try to draw %s\n", D_001D8458[i]);
        spr = func_0012FB68(10);
        func_0012FBE8(spr, D_001D8458[i], 1);
        func_001213D8(spr, 1);
        hh_sample_pos_set(spr, 50.0f, 50.0f);
        func_0013D798("○で次のパーツを表示");
        hhObjectDestroy(spr);
    }
    do {                        /* the original does not tail-call */
        func_00130728(tex);
    } while (0);
}

#ifdef NON_MATCHING /* the scale inline's flag bit: the original sets 0/1 through a bc1f/bc1t pair and stores the flags before masking */
/* Show, hide, scale (about two centres) and fade a sprite. */
void func_0013E3A0(void)
{
    HHTex *tex = func_001306D8();
    HHObject *spr;
    int i;

    hhTextureLoadFromFile(tex, "game/game0.hmt");
    spr = func_0012FB68(10);
    func_0012FBE8(spr, D_002036F0, 1);
    hh_sample_pos_set(spr, 200.0f, 200.0f);
    func_001213D8(spr, 1);
    func_0013D798("○で表示 off。");
    func_001213D8(spr, 0);
    func_0013D798("○で表示on ");
    func_001213D8(spr, 1);
    func_0013D798("○で拡大テスト");
    for (i = 0; i < 60; i++) {
        hh_sample_scale_set(spr, i / 60.0f + 1.0f);
        hhTaskTrans();
    }
    for (i = 60; i >= 0; i--) {
        hh_sample_scale_set(spr, i / 60.0f + 1.0f);
        hhTaskTrans();
    }
    func_0013D798("○で拡大中心位置を変えてテスト");
    func_0012FA80(spr, 70, 10);
    hh_sample_pos_set(spr, 270.0f, 210.0f);
    for (i = 0; i < 60; i++) {
        hh_sample_scale_set(spr, i / 60.0f + 1.0f);
        hhTaskTrans();
    }
    for (i = 60; i >= 0; i--) {
        hh_sample_scale_set(spr, i / 60.0f + 1.0f);
        hhTaskTrans();
    }
    func_0013D798("○でフェイドアウト");
    for (i = 0; i <= 64; i++) {
        func_00134020(*(void **)spr->work, i * 4);
        hhTaskTrans();
    }
    func_0013D798("○でフェイドイン");
    for (i = 64; i >= 0; i--) {
        func_00134020(*(void **)spr->work, i * 4);
        hhTaskTrans();
    }
    func_0013D798(NULL);
    hhObjectDestroy(spr);
    do {                        /* the original does not tail-call */
        func_00130728(tex);
    } while (0);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_203548", func_0013E3A0);
#endif

#ifdef NON_MATCHING /* prologue scheduling: the file-name address and the f20 save sit in different slots */
/* A texture can be released as soon as a sprite holds it. */
void func_0013E780(void)
{
    HHTex *tex = func_001306D8();
    HHObject *spr;

    hhTextureLoadFromFile(tex, "game/game0.hmt");
    spr = func_0012FB68(10);
    func_0012FB00(spr, tex);
    func_001213D8(spr, 1);
    hh_sample_pos_set(spr, 50.0f, 50.0f);
    func_0013D798("この後にテクスチャを開放してましたが…");
    hhObjectDestroy(spr);
    func_00130728(tex);
    tex = func_001306D8();
    hhTextureLoadFromFile(tex, "game/game0.hmt");
    spr = func_0012FB68(10);
    func_0012FB00(spr, tex);
    func_001213D8(spr, 1);
    hh_sample_pos_set(spr, 50.0f, 50.0f);
    func_0013D798("スプライトにテクスチャを設定した後なら…");
    func_00130728(tex);
    func_001213D8(spr, 1);
    hh_sample_pos_set(spr, 50.0f, 50.0f);
    func_0013D798("開放可能だったりします。");
    do {                        /* the original does not tail-call */
        hhObjectDestroy(spr);
    } while (0);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_203548", func_0013E780);
#endif

#ifdef NON_MATCHING /* the scale inline's flag bit: the original sets 0/1 through a bc1f/bc1t pair and stores the flags before masking */
/* A child sprite follows its parent's moves and scale. */
void func_0013E8D0(void)
{
    HHTex *tex = func_001306D8();
    HHObject *parent, *child;
    int i;

    hhTextureLoadFromFile(tex, "game/game0.hmt");
    parent = func_0012FB68(10);
    func_0012FBE8(parent, D_002036F0, 1);
    hh_sample_pos_set(parent, 100.0f, 100.0f);
    func_001213D8(parent, 1);
    child = func_0012FB68(10);
    func_001214E0(child, parent);
    func_0012FBE8(child, D_002036F0, 1);
    hh_sample_pos_set(child, 50.0f, 50.0f);
    func_001213D8(child, 1);
    func_0013D798("○で位置移動");
    for (i = 0; i < 100; i++) {
        hh_sample_pos_set(parent, i + 100, 100.0f);
        hhTaskTrans();
    }
    func_0013D798("○で拡大縮小");
    for (i = 0; i < 60; i++) {
        hh_sample_scale_set(parent, i / 60.0f + 1.0f);
        hhTaskTrans();
    }
    for (i = 60; i >= 0; i--) {
        hh_sample_scale_set(parent, i / 60.0f + 1.0f);
        hhTaskTrans();
    }
    func_0013D798(NULL);
    hhObjectDestroy(parent);
    hhObjectDestroy(child);
    do {                        /* the original does not tail-call */
        func_00130728(tex);
    } while (0);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_203548", func_0013E8D0);
#endif
