#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 575, 578 and 592: sitting down at a desk. */

int func_free_01F13CC0(Im *im)
{
    int dir = 0;

    switch (im->number) {
    case 575:
        dir = 0xC000;
        break;
    case 578:
        dir = 0;
        break;
    case 592:
        dir = 0x8000;
        break;
    }
    return dir;
}

void func_free_01F13D10(Im *im)
{
    func_free_01F3BFE8(im->act, im->number);
    func_free_01F04488(im);
    func_free_01F15CB0(im);
    func_free_01F4BBF0(im->act, func_free_01F13CC0(im));
    imFadeInWithBgm(im);
    func_free_01F3C218(im->act);
}

void func_free_01F13D70(Im *im)
{
    func_free_01F3BFE8(im->act, im->number);
    func_free_01F3C6B8(im->act);
    func_free_01F3CB98(im->act);
    func_free_01F15CB0(im);
    func_free_01F3CAE0(im->act);
    func_free_01F3C218(im->act);
}

void func_free_01F13DC0(Im *im)
{
    if (im->kind)
        func_free_01F13D10(im);
    else
        func_free_01F13D70(im);
}

void func_free_01F13DE8(Im *im)
{
    func_free_01F13DC0(im);
}

void func_free_01F13E00(Im *im)
{
    func_free_01F13DC0(im);
}
