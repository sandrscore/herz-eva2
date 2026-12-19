#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 601: using the toilet. */

/* How much is left to do by who it is. */
unsigned char D_free_01F7D920[CP_MAX] = {100, 100, 100, 100, 90, 80, 70, 90, 100, 100, 100, 90, 100, 100, 100, 100, 100};
Vec4 D_free_01F7D940 = {-2.17f, 0.0f, 2.17f, 1.0f};
int D_free_01F7D950[2] = {2, 7};

int func_free_01F158F0(void)
{
    return func_00159538(func_00159D20()) == 7;
}

void func_free_01F15920(int cid)
{
    int v = D_free_01F7D920[cid];

    if (func_00180300(cid, 4) < v)
        func_00180330(cid, 4, v);
}

int func_free_01F15988(void)
{
    Vec4 pos;

    int map = func_free_01F4D128(func_00159D20());

    switch (map) {
    case 7:
        return 1;
    case 2:
    default:
        return 0;
    }
}

/* The player's view is away from it. */
int func_free_01F159D0(void)
{
    char *cam;

    if (func_free_01F4D128(func_00159D20()) != 2)
        return 1;
    cam = func_free_01F5BD30();
    if (cam && func_001BE594(cam, "x_02_camera_01"))
        return 1;
    if (func_free_01F62730(func_00159D20()) && func_free_01F48958(4))
        return 1;
    return 0;
}

int func_free_01F15A58(void)
{
    Vec4 pos, rot;
    char *cam;
    int deg;

    if (func_free_01F4D128(func_00159D20()) != 2)
        return 0;
    if (func_free_01F62730(func_00159D20()) && func_free_01F48958(4))
        return 0;
    cam = func_free_01F5BD30();
    if (!cam)
        return 0;
    if (func_001BE594(cam, "x_02_camera_01"))
        return 0;
    func_free_01F5A790(&pos, &rot);
    deg = (int)(pos.y * 180.0f / PI) - 180;
    if (deg < -180)
        deg += 360;
    if (deg >= -120 && deg <= 164)
        return 0;
    return 1;
}

void func_free_01F15B38(void)
{
    int list[CP_MAX];
    Vec4 door;
    MapArea area;
    Vec4 pos;
    int i, j, n;

    if (func_free_01F48A28(4) && !func_free_01F6AF60(4, &door)) {
        func_free_01F49BA8(&door, &area);
        for (i = 0; i < 2; i++) {
            n = func_free_01F4D168(D_free_01F7D950[i], list);
            for (j = 0; j < n; j++) {
                func_free_01F4D1E8(list[j], &pos);
                if (func_free_01F6E460((int)floorf(pos.x * 100.0f + 0.5f), (int)floorf(pos.z * 100.0f + 0.5f), &area,
                               area.pt))
                    return;
            }
        }
        func_free_01F4A2A8(4, 2, 0);
    }
}

void func_free_01F15CB0(Im *im)
{
    func_free_01F03BB0(im);
    func_free_01F04578(im, 0xA);
    func_free_01F02098(im, 180);
    func_free_01F15920(im->act);
}

void func_free_01F15CF0(Im *im)
{
    int n = func_free_01F3BF18(im->act, im->number);

    if (n == 0) {
        func_free_01F3BFE8(im->act, im->number);
        func_free_01F04488(im);
        func_free_01F3CB98(im->act);
        func_free_01F3C9E0(im->act);
        func_00169070(im);
        func_free_01F03BB0(im);
        func_free_01F04578(im, 0xA);
        func_free_01F02098(im, 180);
        func_free_01F15920(im->act);
        func_free_01F3CAE0(im->act);
        imFadeInWithBgm(im);
        func_free_01F02C38(im, im->act, 1, im->act, 0);
        func_free_01F3C218(im->act);
    }
    if (n > 0)
        func_free_01F02C38(im, 0, 4, 0, 0);
}

/* Somebody is in there: ask whether to come in; 0 when not. */
static inline int askIn(Im *im)
{
    int in;

    func_free_01F02B70(im, 1);
    if (func_free_01F4D128(func_00159D20()) == 7)
        func_free_01F02488(im);
    if (func_00180300(im->act, 4) >= 30) {
        if (func_free_01F4D128(func_00159D20()) == 7) {
            func_free_01F03938(im);
            func_free_01F02C38(im, 0, 5, 0, 0);
            func_free_01F03968(im);
        }
        in = 0;
    } else {
        if (func_free_01F4D128(func_00159D20()) == 7) {
            func_free_01F03938(im);
            func_free_01F02C38(im, im->act, 2, im->act, im->pas);
            func_free_01F03968(im);
        }
        in = 1;
    }
    if (in == 1) {
        func_00169C48(0x1F, 0x30);
        func_free_01F3D078(func_00159D20(), 0);
        func_free_01F02C18(im);
        func_free_01F4BB70(im->act, &D_free_01F7D940);
        func_00169BE0("im0601_npc", 0x1F, 0x30);
    }
    func_free_01F02B70(im, 0);
    return in;
}

void func_free_01F15DE0(Im *im)
{
    int go = 0;
    Vec4 pos;
    int n;

    func_free_01F4D1E8(im->act, &pos);
    n = func_free_01F3BF18(im->act, im->number);
    if (n == 0) {
        go = 1;
        func_free_01F3BFE8(im->act, im->number);
        if (func_free_01F15988()) {
            if (func_free_01F4AEA0()) {
                go = askIn(im);
            } else {
                go = 0;
            }
        }
    }
    if (go == 1) {
        while (go = func_free_01F15A58(), !func_free_01F4AEA0() && go)
            hhTaskTrans();
        if (go) {
            func_free_01F02B70(im, 1);
            func_free_01F4B708(func_00159D20(), 0x30, "im0601_npc");
            func_00169C48(0x1F, 0x30);
        }
        func_free_01F02C18(im);
        func_free_01F4BB70(im->act, &D_free_01F7D940);
        func_free_01F4A2A8(0x72, 1, im->act);
        func_free_01F4A2A8(0x74, 1, im->act);
        if (func_free_01F62730(im->act))
            func_free_01F02098(im, 30);
        if (go) {
            func_00169BE0("im0601_npc", 0x1F, 0x30);
            func_free_01F02B70(im, 0);
        }
        func_00169070(im);
        func_free_01F03BB0(im);
        func_free_01F15920(im->act);
        if (func_free_01F15988()) {
            while (!func_free_01F4AEA0())
                func_free_01F03AD8(im, 1);
            if (func_free_01F15988()) {
                func_free_01F02B70(im, 1);
                imMotionAuto(im->pas, 0x10);
                if (func_free_01F4D128(func_00159D20()) == 7) {
                    func_free_01F03938(im);
                    func_free_01F02C38(im, im->act, 3, im->act, 0);
                    func_free_01F03968(im);
                }
                func_00169C48(0x1F, 0x30);
                func_free_01F3D078(func_00159D20(), 0);
                func_free_01F4BB70(im->act, &pos);
                func_free_01F02BF8(im);
                func_00169BE0("im0601_npc", 0x1F, 0x30);
                func_free_01F02B70(im, 0);
            }
        }
        while (go = func_free_01F15A58(), !func_free_01F4AEA0() && go)
            hhTaskTrans();
        if (go) {
            func_free_01F02B70(im, 1);
            func_free_01F4B708(func_00159D20(), 0x30, "im0601_npc");
            func_00169C48(0x1F, 0x30);
        }
        func_free_01F4A2A8(0x72, 2, im->act);
        func_free_01F4A2A8(0x74, 2, im->act);
        if (func_free_01F62730(im->act))
            func_free_01F02098(im, 30);
        func_free_01F4BB70(im->act, &pos);
        func_free_01F02BF8(im);
        if (go) {
            func_00169BE0("im0601_npc", 0x1F, 0x30);
            func_free_01F02B70(im, 0);
        }
    }
    if (n == 0)
        func_free_01F3C218(im->act);
}

void func_free_01F16288(Im *im)
{
    int cid = im->act;

    if (cid == func_00159D20())
        func_free_01F15CF0(im);
    else
        func_free_01F15DE0(im);
}

void func_free_01F162D8(Im *im)
{
    int t;

    func_free_01F15920(im->act);
    t = func_free_01F03B98(im);
    if (func_free_01F1DEE8(im->act))
        t /= 2;
    func_free_01F03AD8(im, t);
}
