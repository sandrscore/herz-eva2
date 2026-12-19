#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 599: sleeping, hour by hour. */

/* What kind of sleep by time of day (four hours each) and tiredness. */
int D_free_01F7D4A0[6][4] = {{7, 6, 5, 2}, {4, 3, 2, 1}, {2, 1, 0, 0}, {3, 2, 1, 0}, {4, 3, 2, 1}, {8, 7, 6, 3}};
int D_free_01F7D500[2] = {0x6, 0x14};

int func_free_01F14BF0(int cid)
{
    return cid == CP_PENPEN;
}

/* How many hours. */
int func_free_01F14C00(int cid)
{
    int h = func_0015AFE0();
    int v = func_00180300(cid, 3);
    int a = func_0014FBD0(h / 4, 0, 5);
    int b = func_0014FBD0(v / 25, 0, 3);

    switch (D_free_01F7D4A0[a][b]) {
    case 0:
        h = func_00152690(1, 2);
        break;
    case 1:
        h = func_00152690(1, 2) + 1;
        break;
    case 2:
        h = func_00152690(1, 2) + 2;
        break;
    case 3:
        h = func_00152690(1, 2) + 3;
        break;
    case 4:
        h = func_00152690(1, 2) + 4;
        break;
    case 5:
        h = func_00152690(1, 4) + 3;
        break;
    case 6:
        h = func_00152690(1, 4) + 4;
        break;
    case 7:
        h = func_00152690(1, 4) + 5;
        break;
    case 8:
        h = func_00152690(1, 4) + 6;
        break;
    }
    return h;
}

void func_free_01F14D98(int cid)
{
    if (func_free_01F14BF0(cid)) {
        func_free_01F40530(cid, 1, 0);
        func_free_01F40530(cid, 2, 6);
        func_free_01F40530(cid, 3, 0);
        func_free_01F40530(cid, 4, 6);
    } else {
        func_free_01F40530(cid, 1, 6);
        func_free_01F40530(cid, 2, 6);
        func_free_01F40530(cid, 3, 0);
        func_free_01F40530(cid, 4, 6);
    }
}

void func_free_01F14E48(Im *im, int half)
{
    int pillow = func_00166868(im->act, 0x28) != 0;
    int n = func_free_01F14C00(im->act);
    int i, cid, t;

    func_001433A8("IM-0599: 睡眠時間は %d 時間です。\n", n);
    func_free_01F14D98(im->act);
    for (i = 0; i < n; i++) {
        func_00180388(im->act, 3, (100 - func_00180300(im->act, 3)) / 6 + pillow + 2);
        cid = im->act;
        if (func_free_01F14BF0(cid))
            func_00180388(cid, 1, 10);
        t = func_free_01F03B98(im);
        if (half)
            t /= 2;
        func_free_01F03AD8(im, t);
    }
}

int func_free_01F14F70(void)
{
    int n;

    func_00161070();
    func_00161598();
    func_00161178(0, "眠り続ける");
    func_00161178(1, "起きる");
    n = func_00161348();
    func_001614C8();
    return n;
}

/* Close what stands open. */
void func_free_01F14FD0(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        int no = D_free_01F7D500[i];

        if (func_free_01F69530(no)) {
            int a = func_free_01F6A8A8(no);
            int b = func_free_01F6A8D8(no);

            if (a == 1 && b == 2)
                func_free_01F4A2A8(no, 2, 0);
        }
    }
}

int func_free_01F15080(Im *im)
{
    func_00169C48(0x3F, 0x30);
    while (1) {
        func_free_01F14E48(im, 0);
        func_00152ED8(im->act);
        if (func_free_01F38D60())
            return 1;
        func_00169AC0(0x63, 0x40);
        func_00169BE0("im0599_pc", 0x3F, 0x30);
        if (func_free_01F14F70())
            break;
        func_00169C48(0x3F, 0x30);
        func_00169BC8(0x63);
        func_free_01F14FD0();
    }
    func_free_01F14FD0();
    func_00169BE0("im0599_pc", 0x63, 0x18);
    return 0;
}

int func_free_01F15150(Im *im)
{
    int v;

    do {
        func_free_01F14E48(im, 0);
        v = func_00180300(im->act, 3);
    } while (v < func_0010CC00(100));
    return 0;
}

void func_free_01F151B0(int cid, Vec4 *pos)
{
    pos->z -= 0.2f;
}

void func_free_01F151D0(Im *im)
{
    int cid = im->act;
    int r;

    if (cid == func_00159D20())
        r = func_free_01F15080(im);
    else
        r = func_free_01F15150(im);
    if (r == 0) {
        cid = im->act;
        if (cid == func_00159D20())
            func_free_01F40FD8();
        func_free_01F052E8(im->act, 0x30002D0);
        fmCharaHitcheckExtentionReset(im->act);
    }
    func_free_01F10088(im->act, func_free_01F151B0);
}

void func_free_01F15268(Im *im)
{
    int v;

    do {
        func_free_01F14E48(im, func_free_01F1DEE8(im->act));
        v = func_00180300(im->act, 3);
    } while (v < func_0010CC00(100));
}
