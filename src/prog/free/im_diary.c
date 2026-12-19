#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Thinking alone: of nothing, of someone, or of oneself. */

int func_free_01F13A68(int cid, int *list)
{
    int i, n = 0;

    for (i = 1; i <= 16; i++)
        if (cid != i && func_001682D0(cid, i) && func_00166B80(i)) {
            *list++ = i;
            n++;
        }
    return n;
}

int func_free_01F13AF0(Im *im)
{
    int cid = im->act;

    if (func_free_01F03F70(im, 35) || func_0010CC00(func_00152BC8(cid) + 1) > func_0015C830())
        return func_0010CC00(3) == 0 ? 1 : 2;
    return 0;
}

int func_free_01F13B60(int cid)
{
    int list[20];
    int n = func_free_01F13A68(cid, list);

    func_00158AF8(cid, list, n, 3);
    return list[func_0010CC00(n)];
}

void func_free_01F13BC0(Im *im)
{
    int cid = im->act;
    Mem *m = 0;
    int n, who;

    if (cid == func_00159D20())
        return;
    n = func_free_01F13AF0(im);
    if (n == 0) {
        LabyrinthOfHeart(im);
        func_free_01F03BB0(im);
        return;
    }
    switch (n) {
    case 1:
        who = func_free_01F13B60(cid);
        if (who < 0)
            return;
        m = func_0015F338(cid, who);
        break;
    case 2:
        m = func_0015F450(cid, 0);
        break;
    }
    if (m) {
        func_001523B0(m, 110, 7);
        func_00152ED8(cid);
    }
    func_free_01F03BB0(im);
}
