#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 200: taking a bath. */

void func_free_01F0BFC0(int cid)
{
    func_00180388(cid, 5, 75);
    func_001803D8(cid, 1, 10);
    func_001803D8(cid, 2, 10);
    func_00180388(cid, 3, 10);
}

void func_free_01F0C018(Im *im)
{
    func_free_01F06640(im, 0, "im/im020001.zpt", 0x4000, 0x4000, 0x48);
    func_00169B08(0x64, 0x30, 0, 0x60);
    func_free_01F06780(im, 0);
    func_00169B98(0x64);
    func_free_01F04578(im, 29);
    func_free_01F02098(im, 180);
    func_free_01F02C38(im, im->act, 2, im->act, 0);
    func_00169C48(0x47, 20);
    func_free_01F41428(0);
    func_free_01F066D8(im, 0);
    func_00169BC8(0x64);
    func_00169BC8(0x47);
    func_free_01F0BFC0(im->act);
    func_free_01F03BB0(im);
    func_free_01F02C38(im, 0, 1, 0, 0);
    func_free_01F4F098(im->act, 0x20);
}

void func_free_01F0C110(Im *im)
{
    func_free_01F0BFC0(im->act);
    func_free_01F03BB0(im);
}

void func_free_01F0C140(Im *im)
{
    if (im->act == func_00159D20())
        func_free_01F0C018(im);
    else
        func_free_01F0C110(im);
}
