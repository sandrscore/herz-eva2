#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 400 to 406: handing in and throwing away reports. */

#define eREPORT_INVALID 0
#define REPORT_MAX 10

void func_free_01F10A10(int cid, int from)
{
    int type = func_001678E0(from);

    ASSERT_AT("../im/im0400.c", 0x1A, type!=eREPORT_INVALID);
    {
        int size = func_00167928(cid);

        ASSERT_AT("../im/im0400.c", 0x1C, size<REPORT_MAX);
    }
    func_00167998(cid, type);
    func_00167900(from, 0);
}

void func_free_01F10AB0(int cid)
{
    int type = func_001678E0(cid);

    ASSERT_AT("../im/im0400.c", 0x32, type!=eREPORT_INVALID);
    func_00167900(cid, 0);
}

void func_free_01F10B00(Im *im)
{
    if (func_00167928(im->pas) >= REPORT_MAX)
        func_free_01F042F0(im, 401);
}

void func_free_01F10B48(Im *im)
{
    func_free_01F10A10(im->act, im->pas);
}

void func_free_01F10B68(Im *im)
{
    func_free_01F10AB0(im->pas);
}

void func_free_01F10B80(Im *im)
{
    if (func_00167928(im->pas) >= REPORT_MAX)
        func_free_01F042F0(im, 406);
}

void func_free_01F10BC8(Im *im)
{
    func_free_01F10A10(im->act, im->pas);
}
