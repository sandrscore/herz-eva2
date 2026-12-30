#include "common.h"
#include "im.h"
#ifdef EVA2_DESKTOP
#include "desktop_notice.h"
#endif

/* What kind of game the player is playing: points are counted for each kind, and the one
 * with the most becomes the mode of the next day. */

struct GameCount {
    int mode;
    int x4;
    int point[10];                  /* of modes 1 to 10 */
};

extern GameCount D_0038C088;

GameCount *func_free_01F1F460(void)
{
    return &D_0038C088;
}

int func_free_01F1F470(int cid, int other)
{
    if (!func_00168090(cid))
        return 0;
    return func_00168090(other) != 0;
}

int func_free_01F1F4A8(int cid)
{
    if (cid == CP_HIKARI)
        return 0;
    if (cid == CP_TOJI)
        return 0;
    return cid != CP_KENSUKE;
}

void func_free_01F1F4D0(int mode)
{
    func_00167F00(mode);
    func_free_01F3DA10();
    func_free_01F3DA70();
}

void func_free_01F1F4F8(void)
{
    int cid = func_00159D20();
    int v = func_free_01F42B60(func_00159538(cid));

    if (v == 2)
        func_00167F58(2, 12);
    if (v == 4)
        func_00167F58(4, 5);
    v = func_00152BC8(cid);
    if (v < 30)
        func_00167F58(6, 3);
    if (v < 40)
        func_00167F58(6, 3);
}

void func_free_01F1F5B0(void)
{
    GameCount *g = func_free_01F1F460();
    int *p = g->point;
    int i, mode;

    for (i = 9; i >= 0; i--)
        *p++ = 0;
    func_00167F58(7, 30);
    mode = func_0017AF40();
    if (mode >= 0) {
        func_001433A8("庵野モードが強制設定されました。[%d->%d]\n", g->mode, mode);
        g->mode = mode;
    } else if (g->mode == 8) {
        g->mode = 9;
    }
}

void func_free_01F1F660(void)
{
    GameCount *g = func_free_01F1F460();
    int cid, day, i, max, best;

    if (g->mode == 8 || g->mode == 10)
        return;
    if (func_free_01F1F4A8(func_00159D20())) {
        if (!func_001655D8(3))
            func_00167F58(1, func_0015C948() * 10);
        if (!func_001655D8(41))
            func_00167F58(6, func_0015C948() * 5);
    }
    day = func_0015C948();
    for (cid = 1; cid < CP_MAX; cid++) {
        if (func_00166C40(cid))
            func_00167F58(6, func_00166DF0(cid) * 5);
        if (func_00166B80(cid) == 4) {
            switch (func_00166BC8(cid)) {
            case 1:
                if (day >= 2 && day - 1 == func_001670A8(cid))
                    func_00167F58(6, 50);
                break;
            case 2:
                if (day == func_001670A8(cid))
                    func_00167F58(6, 50);
                break;
            }
        }
    }
    best = 1;
    max = 0;
    for (i = 1; i < 11; i++) {
        int n = g->point[i - 1];

        if (!func_free_01F3E680(i))
            n /= 4;
        if (i == g->mode)
            n /= 2;
        if (max < n) {
            max = n;
            best = i;
        }
    }
    g->mode = best;
}

/* An event the player was in. */
void func_free_01F1F890(Im *im)
{
    int end;

#ifdef EVA2_DESKTOP
    notice_action(im->number, im->pad2, im->act, im->pas);
#endif
    if (im->act == func_00159D20() || im->pas == func_00159D20()) {
        int act = im->act;
        int pas = im->pas;
        int kind = func_00169030(im->number);

        if (kind == 1 && func_00168178(act, pas))
            func_00167F58(1, 4);
        if (kind == 2)
            func_00167F58(2, 6);
        if (kind == 3)
            func_00167F58(3, 10);
        if (kind == 4 && func_free_01F1F470(act, pas))
            func_00167F58(4, 4);
        if (func_001681B8(act, pas))
            func_00167F58(5, 4);
    }
    GM_NO_SIBCALL(end);
}
