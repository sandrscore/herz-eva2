#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 359: someone leaves the city for good. */

extern char D_free_01FB6100[];

char *func_free_01F10680(const char *name)
{
    int t = func_0015AF80();
    int c;

    if (t < 360)
        c = '3';
    else if (t < 1020)
        c = '1';
    else if (t < 1170)
        c = '2';
    else
        c = '3';
    func_001BE248(D_free_01FB6100, "im/%s%c.zpt", name, c);
    return D_free_01FB6100;
}

void func_free_01F10700(Im *im, int cid)
{
    char buf[0x80];
    Vec4 pos;
    int spr;
    int mode = 0;

    if (im->kind == 0) {
        while (!func_free_01F4AEA0())
            func_free_01F03AD8(im, 1);
        mode = func_free_01F30CF8(func_00159D20());
        func_free_01F30CB8(func_00159D20(), -1);
        func_free_01F30FE8(func_00159D20());
    }
    func_00169C48(0x3F, 0x30);
    spr = func_0014B898(func_free_01F10680("im03590"), 0x4000, 0x4000, 0x30);
    func_0014B738(spr, 0x30);
    func_001BE248(buf, "%sは、街を出た…。\nそして、二度とネルフに戻って\n来ることはなかった…。", func_001695D8(0, cid));
    func_00161CF8(0, buf);
    func_0014B7B8(spr, 0x30);
    func_0014B988(spr);
    if (cid != func_00159D20()) {
        func_001BD148(&pos, 0, sizeof(pos));
        func_free_01F4C130(cid, 0x1F, &pos, 0);
        func_00169BE0("imGoAwayEffect", 0x3F, 0x30);
        func_free_01F30CB8(func_00159D20(), mode);
        func_free_01F310A0(func_00159D20());
    }
}

void func_free_01F10880(Im *im, int cid)
{
    func_free_01F4AF28();
    if (func_free_01F387B0())
        func_free_01F31188(cid, 0x169);
    else
        func_free_01F03238(im);
    func_free_01F4AF58();
}

void func_free_01F108E0(Im *im, int cid)
{
    func_free_01F10700(im, cid);
    func_00166BA0(cid, 3);
    func_00166BE8(cid, 2);
    if (cid == func_00159D20())
        func_free_01F10880(im, cid);
    else
        func_00169BE0("imGoAway", 0x3F, 0x30);
    func_free_01F06598(im);
}

void func_free_01F10960(Im *im)
{
    func_free_01F108E0(im, im->pas);
}

void func_free_01F10978(Im *im)
{
    func_free_01F108E0(im, im->act);
}
