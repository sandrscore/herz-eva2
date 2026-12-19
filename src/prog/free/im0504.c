#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 504: talking at sunset, in pictures. */

int func_free_01F11E18(int cid, int other)
{
    int v = func_00152CB0(cid, other);

    if (v >= 1000)
        return 0;
    if (v >= 500)
        return 1;
    if (v >= 0)
        return 2;
    return 3;
}

int func_free_01F11E60(int a, int b)
{
    int v = func_00152CB0(a, b) + func_00152CB0(b, a);

    if (v >= 2000)
        return 0;
    if (v >= 1000)
        return 1;
    if (v >= 500)
        return 2;
    if (v >= 0)
        return 3;
    return 4;
}

void func_free_01F11EE0(Im *im, int cid, int slot, int pri)
{
    int pic;
    char *name;

    switch (cid) {
    case CP_SHINJI:
        pic = func_00164CA0(0xA25) ? 8 : 3;
        break;
    case CP_REI:
        pic = 5;
        break;
    case CP_ASUKA:
        pic = 4;
        break;
    case CP_TOJI:
        pic = 6;
        break;
    case CP_KAWORU:
        pic = 7;
        break;
    default:
        return;
    }
    name = func_0016DA78();
    func_001BE248(name, "im/im0504%02d.zpt", pic);
    func_free_01F06640(im, slot, name, 0x4000, 0x4000, pri);
    func_0016DA90(name);
}

void func_free_01F11FE8(Im *im)
{
    int act = im->act;
    int pas = im->pas;
    int a = func_free_01F11E18(act, pas);
    int b = func_free_01F11E18(pas, act);

    func_free_01F02C38(im, act, 1, act, pas);
    func_free_01F01F80(im);
    func_free_01F748D0();
    func_free_01F04358(im);
    func_free_01F41428(0);
    func_free_01F06640(im, 0, "im/im050401.zpt", 0x4000, 0x4000, 0x48);
    func_free_01F06740(im, 0);
    imFadeIn(im);
    func_free_01F06640(im, 1, "im/im050402.zpt", 0x4000, 0x4000, 0x45);
    func_free_01F06780(im, 1);
    func_free_01F02C38(im, pas, b * 2 + 2, pas, act);
    func_free_01F02C38(im, act, a * 2 + 3, act, pas);
    func_free_01F11EE0(im, pas, 2, 0x46);
    func_free_01F06740(im, 2);
    func_free_01F067A8(im, 1);
    func_free_01F066D8(im, 1);
    func_free_01F02C38(im, pas, b * 2 + 10, pas, act);
    func_free_01F11EE0(im, act, 3, 0x47);
    func_free_01F06740(im, 3);
    func_free_01F067A8(im, 2);
    func_free_01F066D8(im, 2);
    func_free_01F02C38(im, act, a * 2 + 11, act, pas);
    func_free_01F067A8(im, 3);
    func_free_01F066D8(im, 3);
    func_free_01F02C38(im, 0, func_free_01F11E60(act, pas) + 18, 0, 0);
    func_free_01F04358(im);
    func_free_01F066D8(im, 0);
    func_free_01F03BB0(im);
    func_free_01F41428(1);
    imFadeIn(im);
    func_free_01F74830();
}

void func_free_01F12228(Im *im)
{
    func_free_01F0F888(im->act, im->pas);
    func_free_01F03BB0(im);
}

void func_free_01F12258(Im *im)
{
    if (im->kind)
        func_free_01F11FE8(im);
    else
        func_free_01F12228(im);
}
