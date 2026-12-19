#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 507: playing a duet; one may learn something about the other. */

#define DESIRE_MAX 20

int func_free_01F12280(Im *im)
{
    int act = im->act;
    int pas = im->pas;
    int v = func_001672B0(act) + func_001672B0(pas);

    if (v >= 80)
        return 3;
    if (v >= 60)
        return 2;
    if (v >= 40)
        return 1;
    return 0;
}

int func_free_01F122E8(Im *im, int sit, int stand)
{
    Vec4 pos, pos2;
    int dir, dir2;
    int map;

    func_free_01F3C190(sit, 0xE3);
    map = func_free_01F3C7E0(sit);
    func_free_01F3C850(sit, &pos, &dir);
    func_free_01F3C850(sit, &pos2, &dir2);
    pos2.w = pos.w = 1.0f;
    pos2.x += 0.8f;
    dir2 = (dir2 + 0x5555) % 0x10000;
    if (im->kind) {
        func_free_01F748D0();
        func_00169C48(0x1F, 0x30);
        func_free_01F58178(0);
        func_free_01F4C130(stand, map, &pos2, dir2);
        func_free_01F4C130(sit, map, &pos, dir);
        func_free_01F10150(sit, 0x2E, func_free_01F0DF60(sit));
        func_free_01F4B850(sit, func_free_01F0DFB8(sit), "LocateKeep_im0507");
        func_free_01F4B850(stand, 0x600, "LocateKeep_im0507");
        func_free_01F74830();
        func_free_01F58178(1);
        func_free_01F74AE8(0);
        func_free_01F3C8E8(sit, 1);
        func_00169BE0("LocateKeep_im0507", 0x1F, 0x30);
    }
    return sit;
}

void func_free_01F12490(Im *im)
{
    int act = im->act;
    int pas = im->pas;
    int n = func_free_01F12280(im);
    int da[DESIRE_MAX];
    int db[DESIRE_MAX];
    int rate, nazo, rank;

    func_free_01F02C38(im, act, 1, act, pas);
    func_free_01F122E8(im, pas, act);
    func_free_01F052E8(pas, func_free_01F0E020(pas));
    imMotionAuto(act, 0x350);
    func_free_01F02C38(im, pas, n + 2, pas, act);
    func_free_01F02C38(im, act, n + 6, act, pas);
    func_free_01F02C38(im, pas, n + 10, pas, act);
    func_free_01F02C38(im, act, n + 14, act, pas);
    func_free_01F04358(im);
    func_free_01F03AD8(im, 60);
    imFadeIn(im);
    imMotionAuto(act, 0x2000350);
    func_free_01F052E8(pas, func_free_01F0DFB8(pas));
    func_00155B40(act);
    func_00152D08(act, da);
    rate = da[9];
    func_00155B40(pas);
    func_00152D08(pas, db);
    rate += db[9];
    if (D_001D3914 == 7)
        rate = 10000;
    if (func_0010CC00(10000) < rate && (func_free_01F127C8(im, act), nazo = func_free_01F127C8(im, pas))) {
        rank = func_00167140(pas, nazo);
        func_free_01F03A20(im, "$o", func_00169A08(nazo));
        func_free_01F03A20(im, "$p", func_00169A38(rank));
        func_free_01F02C38(im, 0, 18, 0, 0);
        func_free_01F02C38(im, pas, 20, pas, act);
    } else {
        func_free_01F02C38(im, 0, 19, 0, 0);
        func_free_01F02C38(im, pas, 21, pas, act);
    }
    func_free_01F052E8(pas, func_free_01F0E088(pas));
    func_free_01F10088(pas, func_free_01F0E290);
}

void func_free_01F12718(Im *im)
{
    if (im->kind)
        func_free_01F12490(im);
}

/* One of the mysteries CID can get closer to. */
int func_free_01F12740(int cid)
{
    int i;

    func_001683C8(0);
    for (i = 1; i < 25; i++) {
        int rank = func_00167140(cid, i);

        if (rank < 3) {
            int w = func_00169A50(i, rank + 1);

            if (w)
                func_00168410(i, w);
        }
    }
    return func_001684A8(0);
}

int func_free_01F127C8(Im *im, int cid)
{
    int nazo = func_free_01F12740(cid);

    if (nazo)
        func_free_01F0B9E0(im, cid, 0, nazo);
    return nazo;
}

void func_free_01F12828(Im *im)
{
    if (im->kind) {
        int map = func_free_01F4D128(im->act);
        int n;

        if (map == 10 || map == 27)
            n = 2;
        else
            n = 1;
        func_free_01F03910(im, "$0", n);
    }
}
