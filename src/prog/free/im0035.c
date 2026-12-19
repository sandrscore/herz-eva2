#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 35: the labyrinth of the heart. */

#define CENTER 0x4000
#define MAP_HEART 25
#define EV_HEART 35

typedef struct HeartText {
    int key[3];                     /* three lines */
    int pic[3];                     /* im/im0035NN.zpt after each */
} HeartText;

/* Two clouds that scroll over the screen. */
struct HeartFog {
    int no[2];
    float x;
    float speed;
};

extern char D_free_01FB60B0[];                      /* a picture's file name */
extern int D_free_01FB60D0;
extern HeartFog D_free_01FB60D8;

/* The good ending, then by confidence from high to low. */
HeartText D_free_01F7CA90 = {{1, 6, 11}, {1, 6, 11}};
HeartText D_free_01F7CAA8 = {{2, 7, 12}, {2, 7, 0}};
HeartText D_free_01F7CAC0 = {{3, 8, 13}, {3, 8, 0}};
HeartText D_free_01F7CAD8 = {{4, 9, 14}, {4, 9, 0}};
HeartText D_free_01F7CAF0 = {{5, 10, 15}, {5, 10, 0}};
Vec4 D_free_01F7CB10 = {0.0f, 0.0f, 0.0f, 1.0f};

/* May this person see the good ending? */
int func_free_01F093F8(int cid)
{
    if (cid > 0) {
        if (cid < 5)
            return 1;
        if (cid == CP_PENPEN && func_00159D20() == cid)
            return 1;
    }
    return 0;
}

char *func_free_01F09458(int no)
{
    func_001BE248(D_free_01FB60B0, "im/im0035%02d.zpt", no + 50);
    return D_free_01FB60B0;
}

void func_free_01F09498(Im *im, int no)
{
    int spr = func_0014B898(func_free_01F09458(no), CENTER, CENTER, 0x1E);

    func_0014B410(spr);
    hhTaskSleep(120);
    func_0014B988(spr);
}

void func_free_01F094E8(Im *im, int no)
{
    int spr = func_0014B898(func_free_01F09458(no), CENTER, CENTER, 0x1E);

    func_0014B410(spr);
    hhTaskSleep(180);
    func_0014B988(spr);
}

/* Stop everyone who is not part of it. */
void func_free_01F09538(Im *im)
{
    int i;

    if (im->kind == 0) {
        D_free_01FB60D0 = func_free_01F30CF8(func_00159D20());
        func_free_01F30CB8(func_00159D20(), -1);
        func_free_01F30FE8(func_00159D20());
    }
    for (i = 1; i < CP_MAX; i++)
        if (i != func_00159D20() && i != im->act && i != im->pas)
            func_free_01F30FE8(i);
    func_free_01F3B300();
}

void func_free_01F095E0(Im *im)
{
    int i;

    func_free_01F3B318();
    if (im->kind == 0) {
        func_free_01F30CB8(func_00159D20(), D_free_01FB60D0);
        func_free_01F310A0(func_00159D20());
    }
    for (i = 1; i < CP_MAX; i++)
        if (i != func_00159D20() && i != im->act && i != im->pas)
            func_free_01F310A0(i);
}

void LabyrinthOfHeart(Im *im)
{
    float height[17] = {0.0f, 0.09f, 0.09f, 0.09f, 0.13f, 0.09f, 0.09f, 0.15f, 0.13f,
                        0.09f, 0.09f, 0.09f, 0.09f, 0.09f, 0.09f, 0.09f, 0.09f};
    float pos[4], ppos[4];
    int act = im->act;
    int pmap = 0, pdir = 0;
    int map, dir, light, curmap;

    if (func_free_01F4D168(MAP_HEART, 0) > 0) {
        func_001433A8("im0035 心の迷宮に誰かいる\n");
        return;
    }
    if (im->kind == 0 && !func_free_01F0A090())
        return;
    func_free_01F09538(im);
    map = func_free_01F4D128(act);
    func_free_01F4D1E8(act, pos);
    dir = func_free_01F4D228(act);
    func_free_01F43E30(act, MAP_HEART);
    func_001433A8("心の迷宮予約\n");
    if (im->kind)
        func_free_01F01F80(im);
    if (act != func_00159D20()) {
        pmap = func_free_01F4D128(func_00159D20());
        func_free_01F4D1E8(func_00159D20(), ppos);
        pdir = func_free_01F4D228(func_00159D20());
        func_001433A8("-------------im0035 save map player(%d)[map = %d] \n", func_00159D20(),
                      func_free_01F4D128(func_00159D20()));
    }
    func_00169C48(0x5F, 20);
    light = func_free_01F5A328();
    func_free_01F748D0();
    curmap = func_free_01F59880();
    func_free_01F43E30(act, MAP_HEART);
    func_free_01F435B8(MAP_HEART, 0);
    D_free_01F7CB10.z = height[act];
    func_free_01F4BB70(act, &D_free_01F7CB10);
    func_free_01F4BBF0(act, 0);
    func_free_01F4B850(act, 0x320, __FUNCTION__);
    hhTaskSleep(10);
    func_free_01F627F0(act, "PELV");
    func_free_01F5AAB0(0);
    func_free_01F5A378(0);
    func_00169BE0(__FUNCTION__, 0x5F, 48);
    LabyrinthOfHeartText(im);
    func_00169C48(0x5F, 48);
    func_free_01F43E30(act, map);
    if (act != func_00159D20()) {
        func_001433A8("---------------------------------------------player[%d] \n", pmap);
        func_free_01F43E30(func_00159D20(), pmap);
    }
    func_free_01F435B8(curmap, 0);
    if (act != func_00159D20()) {
        func_free_01F4BB70(func_00159D20(), ppos);
        func_free_01F4BBF0(func_00159D20(), pdir);
        func_free_01F4B708(func_00159D20(), 0x30, __FUNCTION__);
    }
    func_free_01F4BB70(act, pos);
    func_free_01F4BBF0(act, dir);
    func_free_01F4B850(act, 0x30, __FUNCTION__);
    func_free_01F5A378(light);
    func_00169BE0(__FUNCTION__, 0x5F, 20);
    func_free_01F74830();
    if (im->kind == 0)
        func_free_01F74AE8(1);
    hhTaskTrans();
    func_free_01F095E0(im);
}

void func_free_01F09A98(Im *im, int on, int a, int b, int c)
{
    func_free_01F02CA8(im, on, a, b, c);
}

#ifdef NON_MATCHING /* argument order of the func_001579C8 call */
void LabyrinthOfHeartText(Im *im)
{
    HeartText *t;
    int act = im->act;
    int good = 0;
    int at, kind, fog, who, emo, power;
    char *order;

    at = func_00152BC8(act);
    if (im->kind == 0) {
        func_001688F0(im);
        func_00168818(im, EV_HEART);
    } else if (im->number != EV_HEART) {
        func_free_01F03A48(im, EV_HEART);
    }
    if (at >= 60 && func_00164CA0(0xA08) && func_free_01F093F8(act)) {
        good = 1;
        t = &D_free_01F7CA90;
    } else if (at >= 70) {
        t = &D_free_01F7CAA8;
    } else if (at >= 40) {
        t = &D_free_01F7CAC0;
    } else if (at >= 20) {
        t = &D_free_01F7CAD8;
    } else {
        t = &D_free_01F7CAF0;
    }
    func_free_01F09A98(im, act, t->key[0], act, act);
    func_free_01F09498(im, t->pic[0]);
    func_free_01F5A378(1);
    func_free_01F09A98(im, act, t->key[1], act, act);
    func_free_01F09498(im, t->pic[1]);
    func_free_01F5A378(2);
    func_free_01F09A98(im, act, t->key[2], act, act);
    if (good) {
        kind = im->kind;
        func_free_01F09498(im, t->pic[2]);
        func_free_01F5A378(0);
        func_free_01F4B748(act, 0x10, 30, __FUNCTION__);
        hhTaskSleep(60);
        func_free_01F09A98(im, act, 16, act, act);
        func_00138370(4, 48);
        hhTaskSleep(4);
        func_free_01F40D00(18);
        fog = func_free_01F09F28();
        func_001383C0(4, 48);
        order = func_free_01F0A008(act);
        im->kind = 1;
        func_00163930(1);
        func_free_01F01FA8(im, 1);
        while ((who = *order++) != 0) {
            if (func_001682D0(act, who)) {
                func_free_01F02050(im, act, 1);
                func_free_01F09A98(im, who, 17, who, act);
                func_free_01F01F80(im);
            }
        }
        func_free_01F094E8(im, 12);
        func_free_01F02050(im, act, 1);
        func_free_01F02008(im, act, 1, 1);
        hhTaskSleep(24);
        func_free_01F09A98(im, act, 18, act, act);
        func_free_01F01F80(im);
        im->kind = kind;
        func_free_01F094E8(im, 13);
        func_00169BB0(4);
        func_free_01F09FC0(fog);
        func_free_01F03238(im);
    } else {
        if (at >= 70) {
            emo = 0x11;
            power = 200;
        } else if (at >= 40) {
            emo = 0x16;
            power = 250;
        } else if (at >= 20) {
            emo = 0x23;
            power = 350;
        } else {
            emo = 0x2D;
            power = 500;
        }
        func_001579C8(act, -1, 0, act, act, EV_HEART, emo, power);
        func_00152ED8(act);
    }
    if (im->kind == 0)
        func_001688F0(im);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im0035", LabyrinthOfHeartText);
#endif

void func_free_01F09E70(Im *im)
{
    LabyrinthOfHeart(im);
    func_free_01F03AD8(im, 5);
}

void func_free_01F09EA0(Im *im)
{
    LabyrinthOfHeart(im);
}

void func_free_01F09EB8(HeartFog *f)
{
    int x;

    f->x += f->speed;
    if (f->x >= 512.0f)
        f->x -= 512.0f;
    x = f->x;
    func_0014B4A0(f->no[0], x);
    func_0014B4A0(f->no[1], x - 512);
}

int func_free_01F09F28(void)
{
    D_free_01FB60D8.x = 0.0f;
    D_free_01FB60D8.speed = 0.291f;
    D_free_01FB60D8.no[0] = func_0014B898("im/im003501.zpt", 0, CENTER, 0x4A);
    D_free_01FB60D8.no[1] = func_0014B898("im/im003501.zpt", 512, CENTER, 0x4A);
    func_0014B410(D_free_01FB60D8.no[0]);
    func_0014B410(D_free_01FB60D8.no[1]);
    return func_00145498((void (*)(void *))func_free_01F09EB8, &D_free_01FB60D8);
}

void func_free_01F09FC0(int task)
{
    func_0014B988(D_free_01FB60D8.no[0]);
    func_0014B988(D_free_01FB60D8.no[1]);
    func_00145530(task);
}

/* In which order the others congratulate. */
char D_free_01F7CB20[16] = {4, 2, 3, 7, 11, 12, 14, 13, 15, 16, 9, 10, 8, 6, 5, 0};
char D_free_01F7CB30[16] = {1, 4, 7, 12, 16, 9, 10, 8, 6, 5, 3, 14, 15, 13, 11, 0};
char D_free_01F7CB40[16] = {4, 2, 7, 11, 12, 14, 13, 15, 16, 9, 10, 8, 6, 5, 1, 0};
char D_free_01F7CB50[16] = {1, 6, 5, 9, 10, 8, 2, 16, 3, 12, 14, 13, 15, 7, 11, 0};
char D_free_01F7CB60[16] = {1, 6, 5, 9, 10, 8, 15, 3, 2, 7, 11, 14, 13, 12, 4, 0};
char D_free_01F7CB70[4] = {0, 0, 0, 0};

char *func_free_01F0A008(int cid)
{
    switch (cid) {
    case CP_SHINJI:
        return D_free_01F7CB20;
    case CP_ASUKA:
        return D_free_01F7CB30;
    case CP_REI:
        return D_free_01F7CB40;
    case CP_MISATO:
        return D_free_01F7CB50;
    case CP_PENPEN:
        return D_free_01F7CB60;
    default:
        return D_free_01F7CB70;
    }
}

/* Is nothing in the way: nobody near the player is in a motion that must not be interrupted? */
int func_free_01F0A090(void)
{
    if (!func_free_01F0A0B8())
        return 0;
    return func_free_01F4AEA0();
}

int D_free_01F7CB78[29] = {
    0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80, 0x90, 0xA0, 0xB0, 0xC0, 0xD0, 0xE0, 0xF0, 0x100,
    0x110, 0x120, 0x130, 0x140, 0x650, 0x490, 0x4A0, 0x4B0, 0x4C0, 0x4D0, 0x4E0, 0x4F0, 0x500,
};

int func_free_01F0A0B8(void)
{
    int cid, i, mot;

    for (cid = 1; cid < CP_MAX; cid++) {
        if (cid == func_00159D20())
            continue;
        if (!func_free_01F590A0(func_free_01F4D128(func_00159D20()), func_free_01F4D128(cid)))
            continue;
        mot = func_free_01F66720(cid) & 0xFFFFFF;
        for (i = 0; i < 29; i++)
            if (D_free_01F7CB78[i] == mot)
                break;
        if (i == 29)
            return 0;
    }
    return 1;
}
