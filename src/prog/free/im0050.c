#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 50: the favour of im0045.c is granted. */

/* What the third person hears. */
int func_free_01F0B2C0(Im *im)
{
    switch (im->detail) {
    case 0:
        return 1;
    case 1:
        return im->feel + 2;
    case 2:
        return 7;
    }
    return 0;
}

/* Give away an item of the class; returns it. */
int func_free_01F0B310(int cid, int mask)
{
    if (cid == func_00159D20())
        return func_00166790(cid, mask);
    return func_00166530(cid, mask);
}

void func_free_01F0B368(int cid, int ino)
{
    if (func_00165C68(cid) < 16) {
        func_00165E08(cid, ino);
    } else if (cid != func_00159D20()) {
        func_00166450(cid);
        func_00165E08(cid, ino);
    }
}

int func_free_01F0B3F8(Im *im)
{
    int yen, ino;

    switch (im->favour) {
    case FAVOUR_MONEY:
        func_free_01F03A20(im, "$o", func_free_01F0A7E0(im->pas));
        yen = func_free_01F0A7F8(im->pas);
        func_00165888(im->act, yen);
        func_00165850(im->pas, yen);
        return 1;
    case FAVOUR_ITEM:
        if (!func_00165C68(im->act))
            func_001501B0("gmCharaItemSize(arg->active)", "../im/im0050.c", 0x5B, "arg->im0045_sub:(%d)\n", im->detail);
        ino = func_free_01F0B310(im->act, func_free_01F0A858(im->detail));
        func_free_01F0B368(im->pas, ino);
        func_free_01F03A20(im, "$o", func_001652F0(ino));
        return im->detail + 2;
    case FAVOUR_MESSAGE:
        func_free_01F03A20(im, "$c", func_001695D8(im->act, im->whom));
        if (im->detail == 1)
            func_free_01F03A20(im, "$o", func_free_01F0A980(im->feel));
        func_00167350(im->act, im->whom, im->pas, func_free_01F0B2C0(im));
        return im->detail + 5;
    case FAVOUR_FRIEND:
        func_00157D68(im->act, im->whom);
        return 8;
    }
    return 0;
}

void func_free_01F0B5B0(Im *im)
{
    int n = func_free_01F0B3F8(im);

    func_free_01F03910(im, "$0", n);
}
