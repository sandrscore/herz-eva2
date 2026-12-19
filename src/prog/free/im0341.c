#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 341: eating in the canteen. */

#define Meal_MAX 5

typedef struct Meal {
    int food, water, sleep;
} Meal;

const char *D_free_01F7D1A0[Meal_MAX] = {"ネルフ豪華定食", "ネルフＡ定食", "目玉焼き定食", "のり定食", "すうどん"};
Meal D_free_01F7D1B8[Meal_MAX] = {{70, 40, 15}, {65, 40, 15}, {60, 40, 10}, {50, 40, 20}, {45, 40, 10}};
/* Appetite by the time of day: hungry, normal, full. */
int D_free_01F7D1F8[5] = {1, 2, 3, 0, 3};
int D_free_01F7D210[5] = {2, 3, 4, 1, 4};
int D_free_01F7D228[5] = {3, 4, 4, 2, 4};
/* Meal by appetite: pilots and Misato, the others, the commanders. */
int D_free_01F7D240[5] = {2, 3, 3, 4, 4};
int D_free_01F7D258[5] = {0, 1, 2, 3, 4};
int D_free_01F7D270[5] = {0, 0, 1, 1, 2};

const char *func_free_01F0FBB0(int meal)
{
    ASSERT_AT("../im/im0341.c", 0x1A, Meal_MAX>=meal);
    return D_free_01F7D1A0[meal];
}

int func_free_01F0FC00(void)
{
    int t = func_0015AF80();

    if (t < 360)
        return 4;
    if (t < 660)
        return 0;
    if (t < 840)
        return 1;
    if (t < 1080)
        return 2;
    if (t < 1320)
        return 3;
    return 4;
}

void func_free_01F0FC60(Im *im, int meal)
{
    Meal *m = &D_free_01F7D1B8[meal];
    int cid = im->act;

    func_00180388(cid, 1, m->food);
    func_00180388(cid, 2, m->water);
    func_001804A8(cid, 3, m->sleep);
}

int func_free_01F0FCD0(Im *im)
{
    int food = func_00180300(im->act, 1);
    int *t, *kind;
    int n;

    if (food < 30)
        t = D_free_01F7D1F8;
    else if (food < 50)
        t = D_free_01F7D210;
    else
        t = D_free_01F7D228;
    n = t[func_free_01F0FC00()];
    switch (im->act) {
    case CP_GENDO:
    case CP_FUYUTSUKI:
        kind = D_free_01F7D270;
        break;
    case CP_SHINJI:
    case CP_ASUKA:
    case CP_MISATO:
        kind = D_free_01F7D240;
        break;
    default:
        kind = D_free_01F7D258;
        break;
    }
    return kind[n];
}

#ifdef NON_MATCHING /* register and order of the two-step selection of the line */
void func_free_01F0FDB0(Im *im)
{
    int v, meal, n, t;

    if (!func_free_01F3BFE8(im->act, im->number)) {
        func_001433A8("☆ IM-0341 座席を確保できないのであきらめますた…\n");
        return;
    }
    func_free_01F0FF58(im);
    v = func_00180300(im->act, 1);
    t = v >= 20 ? 2 : 3;
    n = v >= 50 ? 1 : t;
    func_free_01F02C38(im, im->act, n, im->act, 0);
    meal = func_free_01F0FCD0(im);
    func_001433A8("食事[%s]が選択\n", func_free_01F0FBB0(meal));
    func_free_01F101A8(im->act, meal);
    func_free_01F052E8(im->act, 0x10003A0);
    func_free_01F02098(im, 120);
    func_free_01F04358(im);
    func_free_01F0FC60(im, meal);
    func_free_01F03BB0(im);
    imMotionAuto(im->act, 0x1000310);
    imFadeIn(im);
    if (im->kind)
        while (func_free_01F4BA40(im->act) != 0x1000310)
            func_free_01F02098(im, 1);
    v = func_00180300(im->act, 1);
    t = v >= 40 ? 5 : 6;
    n = 4;
    if (v < 70)
        n = t;
    func_free_01F02C38(im, im->act, n, im->act, 0);
    func_free_01F052E8(im->act, 0x4000310);
    func_free_01F10068(im);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im0341", func_free_01F0FDB0);
#endif

/* Sit down; the player is put on the chair behind a fade. */
void func_free_01F0FF58(Im *im)
{
    int cid = im->act;
    Vec4 pos;
    int dir;

    if (cid == func_00159D20()) {
        func_free_01F04358(im);
        func_free_01F3C850(cid, &pos, &dir);
        func_free_01F4BB70(cid, &pos);
        func_free_01F4BBF0(cid, dir);
        func_free_01F3C8E8(cid, 1);
        func_free_01F10150(cid, 12, 0x1000310);
        func_free_01F4B850(cid, 0x1000310, "imLocateMoveNervDining");
        imFadeIn(im);
    } else {
        func_free_01F3C6B8(cid);
        func_free_01F052E8(cid, 0x1000310);
    }
}

void func_free_01F10028(int cid, Vec4 *pos, int *dir)
{
    if (*dir == 0)
        pos->x -= 0.12f;
    else
        pos->x += 0.12f;
}

void func_free_01F10068(Im *im)
{
    func_free_01F10088(im->act, func_free_01F10028);
}

/* Leave the seat. */
void func_free_01F10088(int cid, void *hook)
{
    Vec4 pos;
    int dir, seated, n;

    if (cid == func_00159D20()) {
        seated = func_free_01F3C630(cid);
        if (seated) {
            func_free_01F3C850(cid, &pos, &dir);
            func_free_01F3C3D0(cid, &pos, &dir);
        }
        func_free_01F3C218(cid);
        if (seated) {
            func_free_01F4BB70(cid, &pos);
            func_free_01F4BBF0(cid, dir);
            n = func_free_01F6D158(func_00159538(cid), &pos, -1);
            if (n >= 0)
                func_free_01F5A378(n);
        }
    } else {
        func_free_01F3C218(cid);
    }
}

void func_free_01F10150(int cid, int part, int mot)
{
    int h = func_free_01F4A8F8(part, cid);

    func_free_01F50640(h, func_free_01F50418(cid, mot));
}

/* Chopsticks or a spoon, and the tray. */
void func_free_01F101A8(int cid, int meal)
{
    int stick = 0;
    int n;
    unsigned int seat;

    switch (meal) {
    case 0:
    case 1:
    case 2:
    case 3:
        stick = 0x7B;
        break;
    case 4:
        stick = 0x79;
        break;
    }
    func_free_01F4F170(cid, 0x7B, stick);
    n = 0;
    seat = func_free_01F4A8F8(12, cid) - 0x42;
    if (seat < 30) {
        switch (meal) {
        case 0:
            n = seat + 0x7E;
            break;
        case 1:
            n = seat + 0x9C;
            break;
        case 2:
            n = seat + 0xBA;
            break;
        case 3:
            n = seat + 0xD8;
            break;
        case 4:
        default:
            n = 0;
            break;
        }
    }
    func_free_01F4F170(cid, 0x7E, n);
}

void func_free_01F10280(Im *im)
{
    imFadeInTrap(im);
    func_free_01F038B0(im, 0);
    func_free_01F02C38(im, im->act, 1, im->act, im->pas);
    func_free_01F038B0(im, 1);
}

void func_free_01F102D0(Im *im)
{
    int meal = func_free_01F0FCD0(im);

    func_free_01F01F80(im);
    func_free_01F037F8(im);
    func_free_01F3BFE8(im->act, 341);
    func_free_01F3C6B8(im->act);
    func_free_01F052E8(im->act, 0x1000310);
    func_free_01F101A8(im->act, meal);
    func_free_01F052E8(im->act, 0x10003A0);
    func_free_01F0FC60(im, meal);
}

void func_free_01F10358(Im *im)
{
    func_free_01F038E8(im, 0);
    func_free_01F31188(im->act, 0x15E);
}
