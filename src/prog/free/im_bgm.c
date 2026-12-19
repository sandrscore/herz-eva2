#include "common.h"
#include "im.h"

/* What people hold, and music volume during events. */

void func_free_01F04560(Im *im, int kind, int arg)
{
    func_free_01F3D6E8(im->act, kind, arg);
}

void func_free_01F04578(Im *im, int kind)
{
    func_free_01F3D788(im->act, kind);
}

void func_free_01F04590(Im *im, int kind, int arg)
{
    func_free_01F3D7A0(im->act, kind, arg);
}

void func_free_01F045A8(Im *im, int kind)
{
    func_free_01F3D7F0(im->act, kind);
}

void func_free_01F045C0(Im *im)
{
    if (im->kind && !func_0017C548(3) && func_free_01F41018())
        func_00110AC8(0x40, 60);
}

void func_free_01F04618(Im *im)
{
    if (im->kind && !func_0017C548(3) && func_free_01F41018())
        func_00110AC8(0x7F, 60);
}

void func_free_01F04670(Im *im, int vol)
{
    if (im->kind && func_free_01F41018())
        func_00110AC8(vol, 60);
}

void func_free_01F046C0(Im *im)
{
    if (im->kind && func_free_01F41018())
        while (!func_00110B78())
            hhTaskTrans();
}
