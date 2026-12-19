#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 687: gossip: how two others get on, the player's money, or the state of the town. */

char *func_free_01F17C78(int who, int cid, int other)
{
    if (who == CP_MISATO && cid == CP_SHINJI && other == CP_GENDO)
        return "シンジくん";
    return func_001695D8(who, cid);
}

/* What a feels about b: the line to say. */
int func_free_01F17CC8(Im *im, int a, int b)
{
    int act = im->act;
    int pas = im->pas;
    int v = func_00152CB0(a, b);
    int n;

    if (v <= -800)
        n = 2;
    else if (v <= -300)
        n = 3;
    else if (v < 300)
        n = 4;
    else if (v < 800)
        n = 5;
    else
        n = 6;
    func_free_01F03A20(im, "$o", func_free_01F17C78(act, a, pas));
    func_free_01F03A20(im, "$p", func_free_01F17C78(act, b, pas));
    return n;
}

/* Two others with something between them that a can tell b. */
int func_free_01F17DB0(int a, int b, int *from, int *to)
{
    int list[CP_MAX];
    int i = 0;
    int c = 0;
    int n = func_00158B68(a, list, 1, 6);
    int x, y;
    char *an, *bn, *xn;

    func_001683C8(0);
    for (; i < n; i++) {
        int k = list[i];

        if (k == a || k == b || !func_00168300(a, b, k))
            continue;
        func_00168410(k, 1);
        if (++c == 3)
            break;
    }
    if (c == 0)
        return 0;
    x = func_001684A8(0);
    c = 0;
    n = func_00158B68(x, list, 1, 6);
    func_001683C8(0);
    for (i = 0; i < n; i++) {
        int k = list[i];

        if (k == a || k == b || k == x || !func_00168300(a, b, k) || !func_001682D0(x, k))
            continue;
        func_00168410(k, 1);
        if (++c == 3)
            break;
    }
    if (c == 0)
        return 0;
    y = func_001684A8(0);
    *from = x;
    *to = y;
    an = func_001697A8(a);
    bn = func_001697A8(b);
    xn = func_001697A8(x);
    func_001433A8("%sから%sへニュース生成成功%s−＞%s\n", an, bn, xn, func_001697A8(y));
    return 1;
}

enum { eDESTROY_LEVEL1 = 1, eDESTROY_LEVEL4 = 4 };

/* How much of the town is destroyed. */
int func_free_01F17FF0(Im *im)
{
    char line[4] = {7, 8, 9, 10};
    int level = func_0015C830();

    ASSERT_AT("../im/im0687.c", 0x87, level>=eDESTROY_LEVEL1);
    ASSERT_AT("../im/im0687.c", 0x88, level<=eDESTROY_LEVEL4);
    return line[level - 1];
}

void func_free_01F18080(Im *im)
{
    int act = im->act;
    int pas = im->pas;
    int a, b;

    if (im->kind) {
        int money = func_free_01F086A8();
        int news = func_free_01F17DB0(act, pas, &a, &b);
        int n;

        func_001683C8(0);
        func_00168410(0, 1);
        if (news)
            func_00168410(1, 1);
        if (money >= 1000)
            func_00168410(2, 1);
        func_00168410(3, 1);
        switch (func_001684A8(0)) {
        case 1:
            n = func_free_01F17CC8(im, a, b);
            break;
        case 2:
            n = 1;
            func_free_01F03A48(im, money);
            break;
        case 3:
            n = func_free_01F17FF0(im);
            break;
        case 0:
        default:
            n = 1;
            break;
        }
        func_001433A8("im0687 type = %d  text=%d\n", func_001684A8(0), n);
        if (n == 0 || n > 10) {
            func_001433A8("おかしな会話番号\n");
            n = 1;
        }
        func_free_01F02C38(im, act, n, act, pas);
    }
}
