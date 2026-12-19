#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 593: going to bed. */

/* Misato's bed. */
Zone D_free_01F7D428 = {6, {0, 8, {{57, -437, 1}, {-45, -510}, {-55, -500}, {-55, -375}, {-45, -365},
                           {160, -365}, {170, -375}, {170, -500}, {160, -510}}}};

static inline int map_unit(float x)
{
    return floorf(x * 100.0f + 0.5f);
}

void func_free_01F13E18(Im *im)
{
    int cid = im->act;
    Vec4 pos;
    int dir;

    func_free_01F3BFE8(cid, im->number);
    if (im->kind) {
        func_free_01F40DF8(0x20);
        func_free_01F04358(im);
        func_free_01F40E30();
        func_free_01F3C850(cid, &pos, &dir);
        func_free_01F4BB70(cid, &pos);
        func_free_01F4BBF0(cid, dir);
        func_free_01F3C8E8(cid, 1);
        func_free_01F02C38(im, cid, 1, cid, 0);
        func_free_01F4B850(cid, 0x10002D0, "im0593");
        imFadeIn(im);
        func_free_01F052D0(cid, 0x10002D0);
    } else {
        if (cid == CP_MISATO)
            func_free_01F13F30(im);
        func_free_01F3C6B8(cid);
        func_free_01F052E8(cid, 0x20002D0);
    }
    func_free_01F31188(cid, 0x257);
}

/* Move the player off Misato's bed. */
void func_free_01F13F30(Im *im)
{
    static const Vec4 off = {0.8f, 0.0f, -3.43f, 1.0f};
    Vec4 pos;
    int x, z;

    while (func_free_01F4D128(func_00159D20()) == 6) {
        func_free_01F4D1E8(func_00159D20(), &pos);
        x = map_unit(pos.x);
        z = map_unit(pos.z);
        if (func_free_01F6E460(x, z, &D_free_01F7D428.area, D_free_01F7D428.area.pt) == 0)
            goto out;
        if (func_free_01F4AEA0()) {
            func_free_01F02B70(im, 1);
            func_00169C48(0x1F, 0x30);
            pos = off;
            func_free_01F4BB70(func_00159D20(), &pos);
            func_free_01F4BBF0(func_00159D20(), 0x8000);
            func_00169BE0("im0593_misato_futon", 0x1F, 0x30);
            func_free_01F02B70(im, 0);
            break;
        }
        hhTaskTrans();
    }
out:
    func_free_01F4D3F8(im->act, &D_free_01F7D428);
}
