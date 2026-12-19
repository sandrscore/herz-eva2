#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Going into the closed room of a map (a bath or toilet) and coming out. */

/* Back in front of the door. */
void func_free_01F16338(int cid)
{
    Vec4 pos;
    int dir;

    func_free_01F3C850(cid, &pos, &dir);
    dir = (dir + 0x8000) % 0x10000;
    func_free_01F4BB70(cid, &pos);
    func_free_01F4BBF0(cid, dir);
}

void func_free_01F163B0(int cid)
{
    Vec4 pos = {1.0f, 0.0f, -4.0f, 1.0f};

    func_free_01F4BB70(cid, &pos);
    func_free_01F4BBF0(cid, 0);
}

void func_free_01F16400(Im *im, void (*act)(Im *))
{
    int cid = im->act;

    if (func_free_01F3BF18(cid, im->number) == 0) {
        func_free_01F3BFE8(cid, im->number);
        func_free_01F04358(im);
        act(im);
        func_free_01F16338(cid);
        imFadeIn(im);
        func_free_01F02C38(im, cid, 1, cid, 0);
        func_free_01F3C218(cid);
    } else {
        func_free_01F02C38(im, 0, 5, 0, 0);
    }
}

/* The player leaves the room. */
void func_free_01F164C0(void)
{
    func_00169C48(0x1F, 0x30);
    func_free_01F3D078(func_00159D20(), 3);
    func_00169BE0("PlayerRoomOut", 0x1F, 0x30);
}

int func_free_01F16508(void)
{
    return func_00159538(func_00159D20()) == 20;
}

/* Ask the player to go; returns 1 when refused. */
int func_free_01F16538(Im *im, int (*urgent)(Im *))
{
    int r = 0;
    int cid = im->act;

    if (!func_free_01F16508())
        return 0;
    while (!func_free_01F4AEA0())
        func_free_01F03AD8(im, 1);
    if (func_free_01F16508()) {
        func_free_01F02B70(im, 1);
        func_free_01F03938(im);
        if (urgent(im)) {
            func_free_01F02C38(im, cid, 3, cid, func_00159D20());
            func_free_01F164C0();
        } else {
            r = 1;
            func_free_01F02C38(im, cid, 2, cid, func_00159D20());
        }
        func_free_01F03968(im);
        func_free_01F02B70(im, 0);
    }
    return r;
}

void func_free_01F16650(Im *im)
{
    int cid = im->act;

    if (func_free_01F16508()) {
        while (!func_free_01F4AEA0())
            func_free_01F03AD8(im, 1);
        if (func_free_01F16508()) {
            func_free_01F02B70(im, 1);
            imMotionAuto(func_00159D20(), 0x10);
            func_free_01F03938(im);
            func_free_01F02C38(im, cid, 4, cid, func_00159D20());
            func_free_01F164C0();
            func_free_01F03968(im);
            func_free_01F02B70(im, 0);
        }
    }
    GM_NO_SIBCALL(im);
}

void func_free_01F16728(Im *im, int (*urgent)(Im *), void (*act)(Im *))
{
    int cid = im->act;

    if (func_free_01F3BF18(cid, im->number) == 0) {
        func_free_01F3BFE8(cid, im->number);
        if (!func_free_01F16538(im, urgent)) {
            func_free_01F163B0(cid);
            func_free_01F4A2A8(0x71, 1, im->act);
            act(im);
            func_free_01F16650(im);
            func_free_01F4A2A8(0x71, 2, im->act);
            func_free_01F16338(cid);
        }
        func_free_01F3C218(cid);
    }
    GM_NO_SIBCALL(im);
}

void func_free_01F167E8(Im *im)
{
    func_free_01F16400(im, func_free_01F15CB0);
}

int func_free_01F16808(Im *im)
{
    return func_00180300(im->act, 4) < 30;
}

void func_free_01F16830(Im *im)
{
    func_free_01F16728(im, func_free_01F16808, func_free_01F15CB0);
}

void func_free_01F16858(Im *im)
{
    int cid = im->act;

    if (cid == func_00159D20())
        func_free_01F167E8(im);
    else
        func_free_01F16830(im);
}
