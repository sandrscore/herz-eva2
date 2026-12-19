#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 423 to 430: a present. */

#define item_invalid 0

/* What each person gives. */
int D_free_01F7D288[CP_MAX] = {0, 0, 1, 0, 5, 0, 0x27, 9, 0x19, 0, 0, 0, 0x18, 0x1E, 0xF, 0, 0, 0};

void func_free_01F10BE8(Im *im)
{
    char *buf = func_0016DA78();
    int item = D_free_01F7D288[im->act];
    const char *name;

    ASSERT_AT("../im/im0423.c", 0x33, item!=item_invalid);
    func_00165E08(im->pas, item);
    name = func_001697A8(im->act);
    func_001507C8(buf, "%sは、\n%sを渡した。", name, func_001652F0(item));
    func_free_01F029A8(im, 0, buf);
    func_0016DA90(buf);
}

void func_free_01F10CA8(Im *im)
{
    func_free_01F10BE8(im);
}

void func_free_01F10CC0(Im *im)
{
    func_free_01F10BE8(im);
}

void func_free_01F10CD8(Im *im)
{
    func_free_01F10BE8(im);
}

void func_free_01F10CF0(Im *im)
{
    func_free_01F10BE8(im);
}

void func_free_01F10D08(Im *im)
{
    func_free_01F10BE8(im);
}

void func_free_01F10D20(Im *im)
{
    func_free_01F10BE8(im);
}

void func_free_01F10D38(Im *im)
{
    func_free_01F10BE8(im);
}

void func_free_01F10D50(Im *im)
{
    func_free_01F10BE8(im);
}
