#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Handing over an item. */

/* What the receiver remembers, by kind of item. */
void func_free_01F17688(Im *im)
{
    int pas = im->pas;
    int act = im->act;
    int item = func_00166808(pas, im->sno);
    int kind, v;

    switch (func_001652B0(item)) {
    case 12:
        v = (func_00152C78(act, pas) + func_00152C40(act, pas)) * 3 / 10;
        kind = 0x10;
        if (v < 0) {
            v = -v;
            kind = 0x14;
        }
        break;
    case 6:
    case 8:
    case 10:
    case 11:
    case 13:
        v = (func_00152C78(act, pas) + func_00152C08(act, pas)) * 3 / 10;
        kind = 1;
        if (v < 0) {
            v = -v;
            kind = 0xD;
        }
        break;
    case 16:
        v = func_00152C78(act, pas) * 3 * 2 / 10;
        kind = 1;
        if (v < 0) {
            v = -v;
            kind = 2;
        }
        break;
    case 15:
        v = func_00152C08(act, pas) * 3 * 2 / 10;
        kind = 5;
        if (v < 0) {
            v = -v;
            kind = 2;
        }
        break;
    case 5:
        v = func_00152C40(act, pas) * 3 * 2 / 10;
        kind = 5;
        if (v < 0) {
            v = -v;
            kind = 2;
        }
        break;
    case 3:
        v = sqrtf(100.0f - func_00159970(act)) * 50.0f;
        kind = 1;
        break;
    default:
        return;
    }
    func_00157A70(act, -1, 0, act, pas, im->number, (unsigned short)item, kind, v);
}

void func_free_01F178B8(Im *im)
{
    int item = func_00166808(im->pas, im->sno);

    func_free_01F03A20(im, "$o", func_001652F0(item));
}

void func_free_01F17908(Im *im)
{
    int item = func_00166808(im->pas, im->sno);
    int cid;

    func_00165EC8(im->pas, im->sno);
    cid = im->act;
    if (func_00165C68(cid) >= 16 && cid != func_00159D20())
        func_00166450(cid);
    func_00165E08(cid, item);
}

void func_free_01F17988(Im *im)
{
    func_free_01F178B8(im);
    func_free_01F02C38(im, im->act, 1, im->act, im->pas);
    func_free_01F02C38(im, 0, 2, 0, 0);
    func_free_01F17688(im);
    func_free_01F17908(im);
}

void func_free_01F179E8(Im *im)
{
    func_free_01F178B8(im);
    func_free_01F02C38(im, im->act, 1, im->act, im->pas);
    func_free_01F02C38(im, 0, 2, 0, 0);
    func_free_01F17908(im);
}

void func_free_01F17A40(Im *im)
{
    func_free_01F17688(im);
}

void func_free_01F17A58(Im *im)
{
    func_free_01F17988(im);
}

void func_free_01F17A70(Im *im)
{
    func_free_01F17988(im);
}
