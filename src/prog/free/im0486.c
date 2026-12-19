#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 483 to 487: taking a bath, alone or not. */

Vec4 D_free_01F7D320 = {0.0f, 0.0f, 0.0f, 0.0f};

void func_free_01F10FF0(Im *im)
{
    int cid = im->act;
    Vec4 pos;
    int n;

    if (cid == func_00159D20()) {
        func_free_01F748D0();
        func_free_01F0CE10(im);
        func_00169BC8(0x64);
    } else {
        func_free_01F03AD8(im, 2);
        func_free_01F4C130(cid, 0x15, &D_free_01F7D320, 0);
        n = func_free_01F439C8(0x1F, 0x15, cid);
        if (n >= 0)
            func_free_01F6D278(0x1F, n, &pos);
        func_free_01F4C4C8(cid, 0x15, &pos, 0);
    }
}

void func_free_01F110A8(Im *im)
{
    Vec4 pos;
    Vec4 zero;
    int cid;

    func_001BD148(&zero, 0, sizeof(zero));
    cid = im->act;
    func_free_01F0F800(cid, 0x1F, &pos);
    func_free_01F4C4C8(cid, 0x1F, &pos, 0);
    func_free_01F4C880(cid);
    func_free_01F03BB0(im);
    func_free_01F4C130(cid, 0x15, &zero, 0);
}

void func_free_01F11138(int cid)
{
    func_free_01F31188(cid, 0x1FD);
}

void func_free_01F11150(Im *im)
{
    int act = im->act;
    int pas = im->pas;
    int n, v;

    func_free_01F11138(act);
    func_free_01F11138(pas);
    func_00169C48(0x64, 0x30);
    func_free_01F3D808();
    func_free_01F06640(im, 0, "im/im048601.zpt", 0x4000, 0x4000, 0x64);
    func_free_01F06740(im, 0);
    func_free_01F06780(im, 0);
    func_free_01F3D818();
    func_free_01F03AD8(im, func_00169050(0x1FD));
    v = func_00152CB0(act, pas);
    v += func_00152CB0(pas, act);
    if (v >= 2000)
        n = 2;
    else if (v >= 1000)
        n = 3;
    else if (v >= 0)
        n = 4;
    else if (v >= -1000)
        n = 5;
    else
        n = 6;
    func_free_01F3D808();
    func_free_01F02C38(im, 0, n, 0, 0);
    func_free_01F067A8(im, 0);
    func_free_01F06760(im, 0);
    func_free_01F066D8(im, 0);
    func_free_01F3D818();
}

void func_free_01F112A8(Im *im)
{
    int pas = im->pas;

    func_free_01F31188(im->act, 0x201);
    func_free_01F31188(pas, 0x201);
}

void func_free_01F112E0(Im *im)
{
    func_free_01F01F80(im);
    if (im->kind)
        func_free_01F11150(im);
    else
        func_free_01F112A8(im);
}

void func_free_01F11320(Im *im)
{
    func_free_01F112E0(im);
}

void func_free_01F11338(Im *im)
{
    func_free_01F112E0(im);
}
