#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 605: ringing at a door to be let in. */

void func_free_01F168A8(Im *im)
{
    if (im->xC4)
        func_free_01F04578(im, 0x12);
}

/* The event for entering a place: 0 when it is one's own home. */
int func_free_01F168D0(int cid, int home)
{
    if (home == 2) {
        if (cid == CP_SHINJI)
            return 0;
        if (cid == CP_ASUKA)
            return 0;
        if (cid == CP_MISATO)
            return 0;
        return 0x25D;
    }
    if (home == 19) {
        if (cid == CP_REI)
            return 0;
        return 0x240;
    }
    return 0;
}

void func_free_01F16920(Im *im)
{
    func_free_01F06640(im, 0, "im/im060501.zpt", 0x4000, 0x4000, 0x48);
    func_free_01F06780(im, 0);
    func_free_01F02C38(im, im->act, 2, im->act, 0);
    func_free_01F3D188(im->pas, 1);
}

void func_free_01F16988(Im *im)
{
    func_00169C48(0x63, 0x30);
    func_free_01F06640(im, 0, "im/im060502.zpt", 0x4000, 0x4000, 0x48);
    func_free_01F06780(im, 0);
    func_free_01F03938(im);
    func_free_01F02C38(im, im->act, 2, im->act, 0);
    func_free_01F03968(im);
    func_free_01F3D188(im->pas, 1);
}

void func_free_01F16A10(Im *im)
{
    func_free_01F3D118(im->pas, 1);
}

void func_free_01F16A30(Im *im)
{
    int door;
    int i;

    func_free_01F04578(im, 0x13);
    door = func_free_01F4F130(im->act);
    for (i = 0; i < 20; i++) {
        int cid = func_free_01F404C0(door);

        if (cid) {
            func_free_01F02DE8(im, cid);
            switch (im->kind) {
            case 1:
                func_free_01F16920(im);
                break;
            case 2:
                func_free_01F16988(im);
                break;
            default:
                func_free_01F16A10(im);
                break;
            }
            return;
        }
        func_free_01F03AD8(im, 1);
    }
    if (im->kind) {
        func_free_01F06640(im, 0, "im/im060501.zpt", 0x4000, 0x4000, 0x48);
        func_free_01F06780(im, 0);
        func_free_01F02C38(im, im->act, 2, im->act, 0);
        func_free_01F02C38(im, 0, 3, 0, 0);
        func_free_01F067A8(im, 0);
    }
    func_free_01F04328(im);
    im->xC4 = 1;
}

/* Whether going from one map to another enters a home. */
int func_free_01F16B88(int from, int to)
{
    int home = func_free_01F42B60(from);

    if (home != func_free_01F42B60(to)) {
        switch (to) {
        case 2:
        case 19:
            return 1;
        }
    }
    return 0;
}

int func_free_01F16BE8(int cid, int from, int to)
{
    if (func_free_01F16B88(from, to)) {
        int n = func_free_01F168D0(cid, to);

        if (n) {
            int r = 1;

            if (n == 0x25D) {
                if (cid == func_00159D20()) {
                    r = func_free_01F39090(cid, 0, 0x25D);
                } else if (!func_free_01F3CD40(3)) {
                    func_free_01F3CD80(cid, 3);
                    r = func_free_01F39090(cid, 0, 0x25D);
                    func_free_01F3CD98(cid);
                }
            }
            if (n == 0x240) {
                if (cid == func_00159D20()) {
                    r = func_free_01F39090(cid, 0, 0x240);
                } else if (!func_free_01F3CD40(2)) {
                    func_free_01F3CD80(cid, 3);
                    r = func_free_01F39090(cid, 0, 0x240);
                    func_free_01F3CD98(cid);
                }
            }
            return r;
        }
    }
    return 0;
}

void func_free_01F16D20(Im *im, int r)
{
    im->xC4 = r;
    if (r == 0) {
        if (func_00168C10(im, 0x240))
            func_free_01F12A58(im);
        if (func_00168C10(im, 0x25D))
            func_free_01F168A8(im);
    }
    func_free_01F067A8(im, 0);
    if (im->kind)
        func_00169BE0("im0605_free", 0x63, 0x30);
}

void func_free_01F16DB8(Im *im)
{
    if (im->kind) {
        int cid = im->act;

        if (cid == func_00159D20())
            func_free_01F02C38(im, im->act, 1, im->act, 0);
        else
            func_free_01F02C38(im, 0, 2, 0, 0);
    }
}

void func_free_01F16E48(Im *im)
{
    func_free_01F16D20(im, 1);
}

void func_free_01F16E60(Im *im)
{
    func_free_01F16D20(im, 1);
}

void func_free_01F16E78(Im *im)
{
    func_free_01F16D20(im, 0);
}
