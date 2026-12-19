#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Handing over a fixed item. */

void func_free_01F0E6C8(Im *im)
{
    func_free_01F0E728(im, 0x20);
}

void func_free_01F0E6E0(Im *im)
{
    func_free_01F0E728(im, 0x31);
}

void func_free_01F0E6F8(Im *im)
{
    func_free_01F0E728(im, 0x32);
}

void func_free_01F0E710(Im *im)
{
    func_free_01F0E728(im, 0x37);
}

void func_free_01F0E728(Im *im, int ino)
{
    char *buf = func_0016DA78();
    const char *name;

    func_00165E08(im->pas, ino);
    name = func_001697A8(im->act);
    func_001507C8(buf, "%sは、\n%sを渡した。", name, func_001652F0(ino));
    func_free_01F029A8(im, 0, buf);
    func_0016DA90(buf);
}
