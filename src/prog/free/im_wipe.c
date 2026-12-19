#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Waking someone up; Misato takes more. */

void func_free_01F12898(int cid, int other)
{
    if (other == CP_MISATO)
        func_free_01F052E8(cid, 0x410);
    else
        func_free_01F052E8(cid, 0x570);
}

void func_free_01F128C8(int cid, int other)
{
    if (other == CP_MISATO)
        func_free_01F052E8(cid, 0x4000410);
    else
        func_free_01F052E8(cid, 0x2000570);
}

void func_free_01F12908(Im *im)
{
    func_free_01F3CC40(im->act, im->pas);
    func_free_01F12898(im->act, im->pas);
    imFadeInTrap(im);
    fcAIStateNextReserve(im->pas, 0x257);
}

void func_free_01F12950(Im *im)
{
    func_free_01F128C8(im->act, im->pas);
}

void func_free_01F12970(Im *im)
{
    if (func_00152C40(im->act, im->pas) < 500)
        func_free_01F042F0(im, 291);
}

void func_free_01F129C0(Im *im)
{
    int cid = im->act;

    if (cid == func_00159D20())
        func_free_01F40FD8();
    func_free_01F128C8(im->pas, im->act);
    func_free_01F052E8(im->act, 0x30002D0);
    fmCharaHitcheckExtentionReset(im->act);
    fcAIStateNextReserve(im->act, 0);
    fcLocateFree(im->act);
}

void func_free_01F12A38(Im *im)
{
    func_free_01F128C8(im->pas, im->act);
}

void func_free_01F12A58(Im *im)
{
    if (im->xC4)
        func_free_01F04578(im, 0x20);
}
