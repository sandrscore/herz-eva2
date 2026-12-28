#include "common.h"
#include "im.h"
#include "im_trace.h"
#include "desktop_pointer.h"

/* Taking a drink from the refrigerator. */

#define INO_JUICE 8
#define INO_BEER 11

/* Nobody but the people who live there. */
int func_free_01F12F70(int cid)
{
    if (cid == CP_SHINJI)
        return 0;
    if (cid == CP_ASUKA)
        return 0;
    if (cid == CP_MISATO)
        return 0;
    return cid != CP_PENPEN;
}

int func_free_01F12FA0(int cid)
{
    if (cid == CP_PENPEN)
        return INO_JUICE;
    return func_00168090(cid) ? INO_JUICE : INO_BEER;
}

/* Misato says something new every three hours. */
int func_free_01F12FD8(int cid)
{
    if (cid == CP_MISATO && func_00152BC8(cid) > 30) {
        int h = func_0015AFE0();
        int last = func_00164CA0(0);

        if (h / 3 != last / 3) {
            func_00164C18(0, h);
            return h / 3 + 1;
        }
    }
    return 0;
}

int func_free_01F13078(int ino)
{
    int n;

    func_00161070();
    if (ino == INO_JUICE)
        func_00161178(0, "ジュースを飲む");
    else
        func_00161178(0, "ビールを飲む");
    func_00161178(1, "冷蔵庫を閉める");
    DESKTOP_BACK(1);
    n = func_00161348();
    func_001614C8();
    return n;
}

void func_free_01F130F0(Im *im)
{
    if (im->kind)
        func_free_01F02C38(im, im->act, 3, im->act, 0);
    else
        func_free_01F03AD8(im, 2);
}

void func_free_01F13130(Im *im)
{
    int cid = im->act;
    int ino, drank, n;

    func_free_01F3BFE8(cid, im->number);
    func_free_01F3C6B8(cid);
    ino = func_free_01F12FA0(cid);
    func_free_01F03038(cid, ino);
    if (im->kind) {
        func_free_01F3CDB0(6, 1);
        func_free_01F052E8(cid, 0x3E0);
        imMotionAuto(cid, 0x10003E0);
        if (func_free_01F13078(ino) == 0) {
            func_free_01F02C38(im, cid, 1, cid, 0);
            func_free_01F3CDB0(6, 0);
            func_free_01F052E8(cid, 0x20003E0);
            n = func_free_01F12FD8(cid);
            if (n > 0)
                func_free_01F02C38(im, cid, 4, cid, n);
            else
                func_free_01F02C38(im, cid, 2, cid, 0);
            drank = 1;
        } else {
            func_free_01F3CDB0(6, 0);
            func_free_01F052E8(cid, 0x20003D0);
            func_free_01F03AD8(im, 2);
            drank = 0;
        }
    } else {
        func_free_01F3CDB0(6, 1);
        func_free_01F052E8(cid, 0x10003E0);
        func_free_01F052E8(cid, 0x20003E0);
        func_free_01F3CDB0(6, 0);
        drank = 1;
    }
    if (drank == 1) {
        func_0015C9B8(func_001652D0(ino));
        func_001650E0(cid, ino);
    }
    func_free_01F04358(im);
    func_free_01F03AD8(im, 2);
    fcLocateFree(cid);
    imFadeIn(im);
}

void func_free_01F13300(Im *im)
{
    int out = func_free_01F12F70(im->act);

    if (out) {
        func_free_01F130F0(im);
        return;
    }
    if (!out)
        func_free_01F13130(im);
}
