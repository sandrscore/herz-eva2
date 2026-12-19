#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 501 and 502: studying in the classroom. */

void func_free_01F11890(int cid, Vec4 *pos)
{
    if (cid == CP_SHINJI)
        pos->z -= 0.18f;
    else
        pos->z -= 0.1f;
}

void func_free_01F118C8(Im *im)
{
    int act = im->act;
    int pas = im->pas;

    if (func_0010CC00(func_001801A0(act)) <= 0)
        func_00180210(act);
    if (func_0010CC00(func_001801A0(pas)) <= 0)
        func_00180210(pas);
}

int func_free_01F11940(int cid)
{
    int v = func_001801A0(cid);

    if (v >= 26)
        return 0;
    if (v >= 16)
        return 1;
    if (v >= 6)
        return 2;
    return 3;
}

int func_free_01F11988(int a, int b)
{
    int v = func_001801A0(a) + func_001801A0(b);

    if (v >= 54)
        return 0;
    if (v >= 40)
        return 1;
    if (v >= 24)
        return 2;
    if (v >= 10)
        return 3;
    return 4;
}

int func_free_01F119F8(int cid)
{
    switch (cid) {
    case CP_SHINJI:
        return 0xD9;
    case CP_ASUKA:
        return 0xDA;
    case CP_REI:
        return 0xDB;
    case CP_HIKARI:
        return 0xDC;
    case CP_TOJI:
        return 0xDD;
    case CP_KENSUKE:
        return 0xDE;
    case CP_KAWORU:
        return 0xDF;
    default:
        ASSERT_AT("../im/im0501.c", 0x57, 0);
    }
}

int func_free_01F11A90(Im *im)
{
    int act = im->act;
    int pas = im->pas;
    int sit, stand;
    Vec4 pos, pos2;
    int dir, dir2;

    if (pas == CP_REI || pas == CP_KAWORU) {
        sit = act;
        stand = pas;
    } else {
        sit = pas;
        stand = act;
    }
    func_free_01F3C190(sit, func_free_01F119F8(sit));
    func_free_01F3C850(sit, &pos, &dir);
    func_free_01F3C850(sit, &pos2, &dir2);
    pos2.w = pos.w = 1.0f;
    pos2.x -= 0.8f;
    dir2 = (dir2 + 0x5555) % 0x10000;
    if (im->kind) {
        func_free_01F04358(im);
        func_free_01F4BB70(sit, &pos);
        func_free_01F4BBF0(sit, dir);
        func_free_01F4BB70(stand, &pos2);
        func_free_01F4BBF0(stand, dir2);
        func_free_01F10150(sit, 12, 0x580);
        func_free_01F4B850(sit, 0x1000580, "LocateKeep_im0501");
        func_free_01F4B850(stand, 0x600, "LocateKeep_im0501");
        func_free_01F3C8E8(sit, 1);
        imFadeIn(im);
    } else {
        func_free_01F4C518(sit, 0x15, &pos, dir, 0);
        func_free_01F4C518(stand, 0x15, &pos2, dir2, 0);
        func_free_01F4C880(sit);
        func_free_01F4C880(stand);
        func_free_01F052E8(sit, 0x580);
    }
    return sit;
}

void func_free_01F11C78(Im *im)
{
    int act = im->act;
    int pas = im->pas;
    int a = func_free_01F11940(act);
    int b = func_free_01F11940(pas);
    int both = func_free_01F11988(act, pas);
    int sit, stand;

    func_free_01F02C38(im, act, 1, act, pas);
    func_free_01F01F80(im);
    sit = func_free_01F11A90(im);
    if (sit != act)
        stand = act;
    else
        stand = pas;
    func_free_01F052E8(sit, 0x1000610);
    imMotionAuto(stand, 0x350);
    func_free_01F02C38(im, act, a + 2, act, pas);
    func_free_01F02C38(im, pas, b + 2, pas, act);
    func_free_01F02C38(im, act, a + 6, act, pas);
    func_free_01F02C38(im, pas, b + 6, pas, act);
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    imFadeIn(im);
    func_free_01F02C38(im, 0, both + 10, 0, 0);
    func_free_01F118C8(im);
    imMotionAuto(stand, 0x2000350);
    func_free_01F052E8(sit, 0x4000580);
    func_free_01F10088(sit, func_free_01F11890);
}
