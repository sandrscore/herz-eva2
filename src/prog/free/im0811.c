#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 811: letting somebody in on a mystery. */

#define MYSTERY_MAX 25

/* The mysteries cid knows more about than other. */
int func_free_01F1B0A0(int cid, int other, int *list)
{
    int n = 0;
    int i;

    func_001433A8("imTeachMysteryGet(%s(level %d)->%s(level %d))\n", func_001697A8(cid), func_001672B0(cid),
                  func_001697A8(other), func_001672B0(other));
    for (i = 1; i < MYSTERY_MAX; i++) {
        if (func_00167140(cid, i) > func_00167140(other, i))
            list[n++] = i;
    }
    func_001433A8("imTeachMysteryGet() find %d Mystery\n", n);
    return n;
}

/* One of those cid knows best. */
int func_free_01F1B1A8(int cid, int other)
{
    int list[MYSTERY_MAX];
    int best[MYSTERY_MAX];
    int r = -1;
    int cnt = func_free_01F1B0A0(cid, other, list);

    ASSERT_AT("../im/im0811.c", 51, cnt>0);
    if (cnt == 1) {
        r = list[0];
    } else if (cnt >= 2) {
        int max = 0;
        int n = 0;
        int i;

        for (i = 0; i < cnt; i++) {
            int v = func_00167140(cid, list[i]);

            if (v > max)
                max = v;
        }
        for (i = 0; i < cnt; i++) {
            if (max == func_00167140(cid, list[i]))
                best[n++] = list[i];
        }
        r = best[func_0010CC00(n)];
    }
    return r;
}

void func_free_01F1B2E0(Im *im)
{
    int act = im->act;
    int pas = im->pas;
    int nazo = func_free_01F1B1A8(act, pas);

    if (im->kind) {
        int level = func_00167140(pas, nazo);

        func_free_01F03A20(im, "$o", func_00169A08(nazo));
        func_free_01F03A20(im, "$p", func_00169A38(level + 1));
        func_free_01F03A20(im, "$q", func_00169A38(level));
        if (act == func_00159D20()) {
            func_free_01F02C38(im, 0, 2, 0, 0);
        } else {
            func_free_01F02C38(im, 0, 3, 0, 0);
            func_free_01F02C38(im, 0, 4, 0, 0);
        }
    }
    func_free_01F0B9E0(im, pas, act, nazo);
    func_00167780(act, 0);
}
