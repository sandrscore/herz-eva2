#include "common.h"
#include "im.h"
#include "im_trace.h"
#ifdef EVA2_DESKTOP
#include "desktop_notice.h"
#endif

/* Forging papers at a terminal. */

typedef struct Paper {
    short item;
    short skill;                    /* needed */
    short myster;                   /* the mystery it helps with, */
    short level;                    /* no longer wanted from this level */
} Paper;

typedef struct PaperName {
    int item;
    const char *name;
} PaperName;

/* The next better ID card within reach, 0 when none. */
int func_free_01F19F08(int cid)
{
    int v = func_00165A38(cid, 2);

    switch (func_001663C0(cid)) {
    case 0:
        if (v >= 20)
            return 0x34;
        break;
    case 0x34:
        if (v >= 40)
            return 0x35;
        break;
    case 0x35:
        if (v >= 60)
            return 0x36;
        break;
    case 0x36:
        if (v >= 80)
            return 0x37;
        break;
    case 0x37:
        return 0;
    }
    return 0;
}

int func_free_01F19FE8(int item)
{
    switch (item) {
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
        return 1;
    default:
        return 0;
    }
}

/* What cid can forge, at most four. */
int func_free_01F1A010(int cid, int *list)
{
    Paper paper[5] = {{0x38, 30, 7, 3}, {0x39, 40, 14, 2}, {0x3C, 60, 3, 3}, {0x3A, 70, 22, 2}, {0x3B, 90, 18, 2}};
    Paper *p = paper;
    int n = 0;
    int i, card, v;

    for (i = 3; i >= 0; i--)
        list[i] = 0;
    card = func_free_01F19F08(cid);
    if (card) {
        list[0] = card;
        n = 1;
    }
    v = func_00165A38(cid, 2);
    for (i = 0; i < 5; i++, p++) {
        if (!func_00166868(cid, p->item) && func_00167140(cid, p->myster) < p->level && v >= p->skill) {
            list[n++] = p->item;
            if (n == 4)
                break;
        }
    }
    return n;
}

int func_free_01F1A188(int cid)
{
    int list[4];

    return func_free_01F1A010(cid, list) > 0;
}

const char *func_free_01F1A1A8(int item)
{
    PaperName name[9] = {
        {0x37, "ゼーレＩＤの作成"},
        {0x36, "特殊偽造ＩＤ\nの作成"},
        {0x35, "上級ネルフ職員\nＩＤの作成"},
        {0x34, "ネルフスタッフ\nＩＤの作成"},
        {0x38, "京都出張計画書\nの偽造"},
        {0x39, "第２支部視察\n計画書の偽造"},
        {0x3C, "ドイツ出張計画書\nの偽造"},
        {0x3A, "南極視察計画書\nの偽造"},
        {0x3B, "小笠原出張計画書\nの偽造"},
    };
    PaperName *p = name;
    int i;

    for (i = 0; i < 9; i++, p++) {
        if (item == p->item)
            return p->name;
    }
    return 0;
}

void func_free_01F1A2A0(Im *im)
{
    int cid = im->act;
    int list[4];
    const char *name[4];
    int n = func_free_01F1A010(cid, list);
    int i, item, card, r;

    if (n == 0) {
        func_free_01F029A8(im, 0, "現在、偽造可能な書類、ＩＤカードはありません。");
        return;
    }
    for (i = 0; i < n; i++)
        name[i] = func_free_01F1A1A8(list[i]);
    for (; i < 4; i++)
        name[i] = 0;
    item = list[func_001615B0(name)];
    card = func_free_01F19FE8(item);
    func_free_01F03A20(im, "$o", func_001652F0(item));
    func_free_01F02C38(im, 0, card ? 1 : 2, 0, 0);
    func_free_01F052E8(cid, func_free_01F0E020(cid));
    func_free_01F04358(im);
    r = func_free_01F02A78(im, func_free_01F03B98(im));
    imMotionAuto(cid, func_free_01F0DFB8(cid));
    imFadeIn(im);
    if (r) {
        func_free_01F02C38(im, 0, 5, 0, 0);
        if (fcAIStateModeGet(cid) == 3)
            func_free_01F0E2E8(im);
    } else {
        int v;

        fcAIStateIM0776IntervalSet(cid, 120);
        v = func_00165A38(cid, 2);
        if (func_0010CC00(100) < v && func_00165C68(cid) < 16) {
            func_free_01F02C38(im, cid, 3, cid, 0);
            func_free_01F02C38(im, 0, card ? 6 : 8, 0, 0);
            func_00165E08(cid, item);
#ifdef EVA2_DESKTOP
            notice_forged(cid, item);
#endif
        } else {
            func_free_01F02C38(im, cid, 4, cid, 0);
            func_free_01F02C38(im, 0, card ? 7 : 9, 0, 0);
        }
        func_free_01F052D0(cid, func_free_01F0DFB8(cid));
    }
}

void func_free_01F1A548(Im *im)
{
    int cid = im->act;
    int list[4];
    int n = func_free_01F1A010(cid, list);

    if (n) {
        int item = list[func_0010CC00(n)];

        func_free_01F052E8(cid, func_free_01F0E020(cid));
        if (func_free_01F02A78(im, func_free_01F03B98(im))) {
            if (fcAIStateModeGet(cid) == 3)
                func_free_01F0E2E8(im);
        } else {
            int v;

            fcAIStateIM0776IntervalSet(cid, 120);
            v = func_00165A38(cid, 2);
            if (func_0010CC00(100) < v) {
                if (func_00165C68(cid) >= 16)
                    func_00166450(cid);
                func_00165E08(cid, item);
            }
        }
    }
}

void func_free_01F1A658(Im *im)
{
    int cid = im->act;

    if (cid == func_00159D20())
        func_free_01F19D68(im, func_free_01F1A2A0);
    else
        func_free_01F19D68(im, func_free_01F1A548);
}
