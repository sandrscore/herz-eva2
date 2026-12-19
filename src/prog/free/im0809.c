#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 809: giving a present. */

#define gmCharaItemSize func_00165C68

void func_free_01F1AFD0(Im *im)
{
    int cid = im->act;
    int pas = im->pas;
    int item;

    if (gmCharaItemSize(cid) == 0)
        func_001501B0("gmCharaItemSize(cid)", "../im/im0809.c", 20, "");
    item = func_free_01F0B310(cid, 6);
    imEffect(im);
    func_00167780(cid, 0);
    func_free_01F03A20(im, "$o", func_001652F0(item));
    func_free_01F02C38(im, 0, 2, 0, 0);
    func_free_01F0B368(pas, item);
}
