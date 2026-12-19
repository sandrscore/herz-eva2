#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 447 to 454: a present in return. */

#define item_invalid 0

/* What each person gives. */
int D_free_01F7D2D0[CP_MAX] = {0, 0, 1, 0, 5, 0, 0x27, 9, 0x19, 0, 0, 0, 0x18, 0x1E, 0xF, 0, 0, 0};

void func_free_01F10D68(Im *im)
{
    char *buf = func_0016DA78();
    int item = D_free_01F7D2D0[im->act];
    const char *name;

    ASSERT_AT("../im/im0447.c", 0x33, item!=item_invalid);
    func_00165E08(im->pas, item);
    name = func_001697A8(im->act);
    func_001507C8(buf, "%sは、\n%sを渡した。", name, func_001652F0(item));
    func_free_01F029A8(im, 0, buf);
    func_0016DA90(buf);
}

void func_free_01F10E28(Im *im)
{
    func_free_01F10D68(im);
}

void func_free_01F10E40(Im *im)
{
    func_free_01F10D68(im);
}

void func_free_01F10E58(Im *im)
{
    func_free_01F10D68(im);
}

void func_free_01F10E70(Im *im)
{
    func_free_01F10D68(im);
}

void func_free_01F10E88(Im *im)
{
    func_free_01F10D68(im);
}

void func_free_01F10EA0(Im *im)
{
    func_free_01F10D68(im);
}

void func_free_01F10EB8(Im *im)
{
    func_free_01F10D68(im);
}

void func_free_01F10ED0(Im *im)
{
    func_free_01F10D68(im);
}
