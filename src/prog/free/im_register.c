#include "common.h"
#include "im.h"
#include "im_trace.h"

/* At the register. */

const char *D_free_01F7D9C0[3] = {"支払う", "支払わない", 0};

/* The shopkeeper's state. */
void func_free_01F19030(int state)
{
    func_free_01F4A2A8(0x34, state, 0);
}

void func_free_01F19050(Im *im)
{
    int cid = im->act;
    char buf[32];
    int have = func_001657F0(cid);
    int sum = func_free_01F78A90(cid);

    func_001507C8(buf, "%D", sum);
    func_free_01F03A20(im, "$o", buf);
    func_free_01F02008(im, 0x13, 1, 2);
    func_free_01F02C38(im, cid, 1, cid, cid);
    func_free_01F19030(3);
    func_free_01F02C38(im, 0x13, 2, 0x13, cid);
    if (have == 0) {
        func_free_01F02C38(im, 0, 8, 0, 0);
    } else if (func_001615B0(D_free_01F7D9C0) == 0) {
        if (have >= sum) {
            func_free_01F02C38(im, 0, 3, 0, 0);
            func_free_01F19030(4);
            func_0010FBB0(0x1051);
            hhTaskSleep(60);
            func_free_01F02C38(im, 0x13, 4, 0x13, cid);
            func_00165888(cid, func_free_01F78A90(cid));
            func_free_01F78B08(cid);
            func_free_01F78860(cid);
        } else {
            func_001507C8(buf, "%D", have);
            func_free_01F03A20(im, "$o", buf);
            func_free_01F02C38(im, 0, 3, 0, 0);
            func_free_01F02C38(im, 0x13, 5, 0x13, cid);
            func_free_01F02C38(im, 0, 6, 0, 0);
            func_free_01F19030(1);
        }
    } else {
        func_free_01F02C38(im, 0, 7, 0, 0);
        func_free_01F19030(1);
    }
    func_free_01F01F80(im);
}

void func_free_01F19288(Im *im)
{
    int cid = im->act;

    func_00165888(cid, func_free_01F78A90(cid));
    func_free_01F78B08(cid);
    func_free_01F78860(cid);
}

void func_free_01F192C8(Im *im)
{
    int cid = im->act;

    if (!func_free_01F3CA50(cid, 0x2EB)) {
        if (im->kind)
            func_00161CF8(0, "レジの前は混雑しているようだ。");
        return;
    }
    func_free_01F3BFE8(cid, 0x2EB);
    func_free_01F3C6B8(cid);
    func_free_01F3C788(cid);
    if (cid == func_00159D20())
        func_free_01F19050(im);
    else
        func_free_01F19288(im);
    func_free_01F03BB0(im);
    func_free_01F3C218(cid);
}

/* Talking to the shopkeeper. */
void func_free_01F19398(Im *im)
{
    int cid = im->act;
    int i;

    if (!func_free_01F3CA50(cid, 0x2EB)) {
        if (im->kind)
            func_00161CF8(0, "レジの前は混雑しているようだ。");
        return;
    }
    func_free_01F3BFE8(cid, 0x2EB);
    func_free_01F3C6B8(cid);
    func_free_01F3C788(cid);
    func_free_01F02008(im, 0x13, 1, 2);
    func_free_01F19030(3);
    for (i = 1; i < 9; i++)
        func_free_01F02C38(im, 0x13, i, 0x13, cid);
    func_free_01F19030(2);
    func_free_01F01F80(im);
    func_free_01F3C218(cid);
}
