#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 96: giving an item. */

int func_free_01F0BB58(Im *im)
{
    return func_free_01F05698(im->act, "渡すアイテムを\n選んで下さい");
}

/* The slot of the most valuable present. */
int func_free_01F0BB78(Im *im)
{
    int size = func_00165C68(im->act);
    int i, j;
    int price[2];

    ASSERT_AT("../im/im0096.c", 0x2D, size>0);
    for (i = 0; i < size; i++)
        if (func_00166A28(im->act, i) & 6)
            break;
    ASSERT_AT("../im/im0096.c", 0x39, i<size);
    for (j = i + 1; j < size; j++) {
        if (func_00166A28(im->act, j) & 6) {
            price[0] = func_00166A48(im->act, i);
            price[1] = func_00166A48(im->act, j);
            if (price[0] < price[1])
                i = j;
        }
    }
    return i;
}

void func_free_01F0BC90(Im *im)
{
    int sno;

    if (im->act == func_00159D20())
        sno = func_free_01F0BB58(im);
    else
        sno = func_free_01F0BB78(im);
    func_free_01F03A20(im, "$o", func_00165C88(im->act, sno));
    if (func_00165C68(im->pas) >= 16)
        func_001669D0(im->pas);
    func_00166A68(im->act, im->pas, sno);
}
