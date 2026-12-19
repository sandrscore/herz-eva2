#include "common.h"
#include "im.h"

static void func_free_01F405D0(int menu, void *arg)
{
    int *v = arg;
    int n = func_0014E530(menu) + 1;

    if (D_00215814 & 0x8000) {
        v[n] = func_0014FBD0(v[n] - 1, 0, 999);
        func_0014E508(menu);
    }
    if (D_00215814 & 0x2000) {
        v[n] = func_0014FBD0(v[n] + 1, 0, 999);
        func_0014E508(menu);
    }
}

#ifdef NON_MATCHING /* which of the constants 1 and 2 is hoisted out of the loop (diff 6) */
/* Edits the intervals. */
void func_free_01F406A8(void)
{
    int v[6];
    int i;
    int cur;
    int state;

    for (i = 1; i < 6; i++)
        v[i] = func_0017AE98(i);
    cur = 0;
    do {
        int menu = func_0014DAB0(0x4000, 0x4000, 4, 5, -1);

        state = 1;
        func_0014E2D8(menu, func_free_01F405D0, v);
        func_0014DD50(menu, "体力 %3d\n", v[1]);
        func_0014DD50(menu, "水分 %3d\n", v[2]);
        func_0014DD50(menu, "睡眠 %3d\n", v[3]);
        func_0014DD50(menu, "生理 %3d\n", v[4]);
        func_0014DD50(menu, "清潔 %3d\n", v[5]);
        cur = func_0014DDF8(menu, cur);
        switch (func_0014E5F8(menu)) {
        case 0:
            break;
        case 1:
            state = 2;
            break;
        default:
            state = 0;
            break;
        }
        func_0014DC50(menu);
    } while (state == 0);
    if (state == 1) {
        for (i = 1; i < 6; i++)
            func_0017AEB0(i, v[i]);
        for (i = CP_SHINJI; i < CP_MAX; i++)
            func_free_01F40580(i);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fcintedit", func_free_01F406A8);
#endif
