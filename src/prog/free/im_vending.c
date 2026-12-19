#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Buying a drink from the machine. */

int D_free_01F7DA10[CP_MAX] = {0, 8, 8, 10, 9, 9, 10, 9, 9, 9, 9, 9, 8, 8, 8, 10, 8};

int func_free_01F1AB68(void)
{
    return func_free_01F057B0();
}

int func_free_01F1AB80(int cid)
{
    int item = D_free_01F7DA10[cid];
    int price = func_001652D0(item);

    if (func_001657F0(cid) < price)
        item = 0;
    return item;
}

int func_free_01F1ABE0(int cid)
{
    return func_00165C68(cid) >= 16;
}

void func_free_01F1AC08(Im *im, const char *msg)
{
    if (im->kind)
        func_0014FC38(msg);
}

void func_free_01F1AC38(Im *im)
{
    int cid, item;

    if (func_free_01F1ABE0(im->act)) {
        func_free_01F1AC08(im, "持ち物がいっぱいです。");
        return;
    }
    func_free_01F3BFE8(im->act, im->number);
    func_free_01F3C6B8(im->act);
    func_free_01F3C788(im->act);
    cid = im->act;
    if (cid == func_00159D20())
        item = func_free_01F1AB68();
    else
        item = func_free_01F1AB80(im->act);
    if (item) {
        func_00165888(im->act, func_001652D0(item));
        func_00165E08(im->act, item);
        func_free_01F03038(im->act, item);
        func_free_01F052E8(im->act, 0x3C0);
    }
    func_free_01F04358(im);
    func_free_01F03AD8(im, 2);
    func_free_01F3C218(im->act);
    imFadeIn(im);
}
