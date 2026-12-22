#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 595: taking a bath; the player may be thrown out. */

void func_free_01F140B8(Im *im)
{
    const char *pic;

    switch (im->act) {
    case CP_SHINJI:
        pic = "im/im059501.zpt";
        break;
    case CP_ASUKA:
        pic = "im/im059502.zpt";
        break;
    case CP_MISATO:
        pic = "im/im059503.zpt";
        break;
    case CP_PENPEN:
        pic = "im/im059504.zpt";
        break;
    default:
        pic = 0;
        break;
    }
    if (pic) {
        func_free_01F06640(im, 0, pic, 0x4000, 0x4000, 0x30);
        func_free_01F04578(im, 9);
        func_free_01F06780(im, 0);
        func_free_01F02098(im, 200);
        func_free_01F067A8(im, 0);
        func_free_01F066D8(im, 0);
    }
}

int func_free_01F14198(void)
{
    return func_00159538(func_00159D20()) == 7;
}

void func_free_01F141C8(void)
{
    func_00169C48(0x1F, 0x30);
    func_free_01F3D078(func_00159D20(), 0);
    func_00169BE0("RoomOut", 0x1F, 0x30);
}

void func_free_01F14210(Im *im, int soap)
{
    func_free_01F03BB0(im);
    func_00180388(im->act, 5, 65);
    func_001803D8(im->act, 1, 10);
    func_001803D8(im->act, 2, 10);
    func_00180388(im->act, 3, 10);
    if (soap && func_00166868(im->act, 0x1A))
        func_00180388(im->act, 5, 15);
}

void func_free_01F142B8(Im *im)
{
    int n = func_free_01F3BF18(im->act, im->number);

    if (n == 0) {
        func_free_01F3BFE8(im->act, im->number);
        func_free_01F04488(im);
        func_free_01F3CB98(im->act);
        func_free_01F3C9E0(im->act);
        func_00169070(im);
        func_free_01F14210(im, 1);
        func_free_01F140B8(im);
        func_free_01F3CAE0(im->act);
        imFadeInWithBgm(im);
        func_free_01F02C38(im, im->act, 1, im->act, im->act);
        fcLocateFree(im->act);
    }
    if (n > 0)
        func_free_01F02C38(im, 0, 5, 0, 0);
}

/* Ask the player to leave the bath; 0: stay. */
static inline int askOut(Im *im)
{
    int out;

    if (func_00180300(im->act, 5) >= 20) {
        out = 0;
        func_free_01F03938(im);
        func_free_01F02C38(im, im->act, 2, im->act, im->pas);
        func_free_01F03968(im);
    } else {
        out = 1;
        func_free_01F03938(im);
        func_free_01F02C38(im, im->act, 3, im->act, im->pas);
        func_free_01F03968(im);
    }
    return out;
}

#ifdef NON_MATCHING /* one word: askOut's 0 is copied from n, known to be zero there; writing n gives the constant again */
void func_free_01F14398(Im *im)
{
    int go = 0;
    int n = func_free_01F3BF18(im->act, im->number);

    if (n == 0) {
        go = 1;
        func_free_01F3BFE8(im->act, im->number);
        if (func_00159538(func_00159D20()) == 7) {
            if (func_free_01F4AEA0()) {
                func_free_01F02B70(im, 1);
                func_free_01F02488(im);
                go = askOut(im);
                if (go == 1)
                    func_free_01F141C8();
                func_free_01F02B70(im, 0);
            } else {
                go = 0;
            }
        }
    }
    if (go == 1) {
        func_free_01F3CB98(im->act);
        func_free_01F4A2A8(0x70, 1, im->act);
        func_free_01F4A2A8(0x73, 1, im->act);
        func_00169070(im);
        func_free_01F14210(im, 1);
        if (func_free_01F14198()) {
            while (!func_free_01F4AEA0())
                func_free_01F03AD8(im, 1);
            if (func_free_01F14198()) {
                func_free_01F02B70(im, 1);
                imMotionAuto(im->pas, 0x10);
                func_free_01F03938(im);
                func_free_01F02C38(im, im->act, 4, im->act, im->pas);
                func_free_01F03968(im);
                func_free_01F141C8();
                func_free_01F02B70(im, 0);
            }
        }
        func_free_01F4A2A8(0x70, 2, im->act);
        func_free_01F4A2A8(0x73, 2, im->act);
        func_free_01F3CAE0(im->act);
    }
    if (n == 0)
        fcLocateFree(im->act);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im0595", func_free_01F14398);
#endif

void func_free_01F145F8(Im *im)
{
    int cid = im->act;

    if (cid == func_00159D20())
        func_free_01F142B8(im);
    else
        func_free_01F14398(im);
}
