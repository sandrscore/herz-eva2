#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Screen fades of events; only when the player takes part. */

#define FADE_IM 0x3F

void func_free_01F04358(Im *im)
{
    if (im->kind)
        func_00169C48(FADE_IM, 48);
}

void imFadeIn(Im *im)
{
    if (im->kind)
        func_00169BE0(__FUNCTION__, FADE_IM, 48);
}

void func_free_01F043D0(Im *im)
{
    if (im->kind)
        func_00169CC8(FADE_IM, 48);
}

void func_free_01F04408(Im *im)
{
    if (im->kind)
        func_00169C88(FADE_IM, 48);
}

void imFadeInTrap(Im *im)
{
    if (im->pas == func_00159D20())
        func_00169BE0(__FUNCTION__, FADE_IM, 48);
}

void func_free_01F04488(Im *im)
{
    if (im->kind == 0)
        return;
    if (func_free_01F41018())
        func_00110AC8(0x20, 48);
    func_00169C48(FADE_IM, 48);
}

void imFadeInWithBgm(Im *im)
{
    if (im->kind == 0)
        return;
    if (func_free_01F41018())
        func_00110AC8(0x7F, 48);
    func_00169BE0(__FUNCTION__, FADE_IM, 48);
}

void func_free_01F04530(Im *im)
{
    if (im->kind)
        func_00169BC8(FADE_IM);
}
