#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 740: somebody has come into the player's home. */

/* Whether the player is in the same area as a map. */
int func_free_01F18490(int map)
{
    return func_free_01F42B60(func_00159538(func_00159D20())) == func_free_01F42B60(map);
}

/* Whether cid lives there. */
int func_free_01F184E0(int cid, int map)
{
    switch (map) {
    case 2:
        if (cid == CP_SHINJI)
            return 1;
        if (cid == CP_ASUKA)
            return 1;
        if (cid == CP_MISATO)
            return 1;
        break;
    case 19:
        if (cid == CP_REI)
            return 1;
        break;
    }
    return 0;
}

int func_free_01F18540(int cid, int map, int way)
{
    if (cid != func_00159D20() && way == 0x1F && func_free_01F184E0(func_00159D20(), map) == 1 && func_free_01F18490(map))
        return 1;
    return 0;
}

/* Wait up to n minutes for the player, then talk. */
void func_free_01F185C0(Im *im, int map, int n, void (*talk)(Im *))
{
    int i;

    for (i = 0; i < n; i++) {
        if (!func_free_01F18490(map))
            break;
        if (func_free_01F4AEA0()) {
            func_free_01F02B70(im, 1);
            imMotionAuto(im->act, 0x600);
            imMotionAuto(im->pas, 0x600);
            talk(im);
            func_free_01F02B70(im, 0);
            break;
        }
        func_free_01F03AD8(im, 1);
    }
}

void func_free_01F18688(Im *im)
{
    int cid;

    func_free_01F03938(im);
    func_free_01F02C38(im, im->act, 1, im->act, im->pas);
    if (func_0015C928() == 1 && im->act == CP_MISATO && im->pas == CP_SHINJI && !func_00164CA0(0xA10)) {
        func_free_01F02C38(im, im->act, 4, im->act, im->pas);
        func_00164C18(0xA10, 1);
    }
    cid = im->act;
    func_free_01F02C38(im, 0, func_free_01F184E0(cid, func_free_01F4D128(cid)) ? 3 : 2, im->act, im->pas);
    func_free_01F03968(im);
}

void func_free_01F18758(Im *im)
{
    func_free_01F185C0(im, func_00159538(im->act), 20, func_free_01F18688);
}

void func_free_01F18798(int cid, int map, int way)
{
    if (func_free_01F18540(cid, map, way) && cid != func_00159D20())
        fcIMFlowExecWithScriptBackup(cid, 0, 0x2E4);
    if (func_0015C928() == 1 && cid == func_00159D20() && way == 0x1F) {
        func_00164C18(0xA10, 1);
        func_00164C18(0xA11, 1);
    }
}
