#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Working on MAGI's data. */

/* Chance of each card of D_free_01F7D9F0, by job. */
signed char D_free_01F7D9D0[3] = {0, 0, 30};
signed char D_free_01F7D9D8[3] = {0, 20, 50};
signed char D_free_01F7D9E0[3] = {0, 40, 20};
signed char D_free_01F7D9E8[3] = {20, 30, 50};
int D_free_01F7D9F0[3] = {0x33, 0x32, 0x31};
const char *D_free_01F7DA00[3] = {"データベースの\n閲覧", "データ改ざん箇所\nの検証", "暗号の解析と解除"};

int func_free_01F1A6B8(int job)
{
    signed char *rate;
    int i;

    switch (job) {
    case 0:
        rate = D_free_01F7D9D0;
        break;
    case 1:
        rate = D_free_01F7D9D8;
        break;
    case 2:
        rate = D_free_01F7D9E0;
        break;
    case 3:
        rate = D_free_01F7D9E8;
        break;
    default:
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (func_0010CC00(100) < rate[i])
            return D_free_01F7D9F0[i];
    }
    return 0;
}

void func_free_01F1A7A8(Im *im)
{
    int cid = im->act;
    const char *text[4];
    int v, job, r;

    func_free_01F02C38(im, 0, 1, 0, 0);
    v = func_00165A38(cid, 3);
    text[0] = D_free_01F7DA00[0];
    text[1] = v >= 20 ? D_free_01F7DA00[1] : 0;
    text[2] = v >= 50 ? D_free_01F7DA00[2] : 0;
    text[3] = 0;
    job = func_001615B0(text);
    func_free_01F052E8(cid, func_free_01F0E020(cid));
    func_free_01F04358(im);
    r = func_free_01F02A78(im, func_free_01F03B98(im));
    imMotionAuto(cid, func_free_01F0DFB8(cid));
    imFadeIn(im);
    if (r) {
        func_free_01F02C38(im, 0, 6, 0, 0);
        if (fcAIStateModeGet(cid) == 3)
            func_free_01F0E2E8(im);
    } else {
        int item = 0;

        fcAIStateIM0777IntervalSet(cid, 120);
        if (func_00165C68(cid) < 16)
            item = func_free_01F1A6B8(job);
        if (item == 0) {
            func_free_01F02C38(im, cid, 3, cid, 0);
            func_free_01F02C38(im, 0, 5, 0, 0);
        } else {
            func_free_01F03A20(im, "$o", func_001652F0(item));
            func_free_01F02C38(im, cid, 2, cid, 0);
            func_free_01F02C38(im, 0, 4, 0, 0);
            func_00165E08(cid, item);
        }
        func_free_01F052D0(cid, func_free_01F0DFB8(cid));
    }
}

void func_free_01F1A9C0(Im *im)
{
    int cid = im->act;
    int v = func_00165A38(cid, 3);
    int job, item;

    for (;;) {
        int r = func_0010CC00(100);

        if (r < 10 && v >= 0) {
            job = 0;
            break;
        }
        if (r < 50 && v >= 20) {
            job = 1;
            break;
        }
        if (r <= 100 && v >= 50) {
            job = 2;
            break;
        }
    }
    func_free_01F052E8(cid, func_free_01F0E020(cid));
    if (func_free_01F02A78(im, func_free_01F03B98(im))) {
        if (fcAIStateModeGet(cid) == 3)
            func_free_01F0E2E8(im);
        return;
    }
    fcAIStateIM0776IntervalSet(cid, 120);
    func_free_01F052E8(cid, func_free_01F0DFB8(cid));
    item = func_free_01F1A6B8(job);
    if (item) {
        if (func_00165C68(cid) >= 16)
            func_00166450(cid);
        func_00165E08(cid, item);
    }
}

void func_free_01F1AB28(Im *im)
{
    if (im->kind)
        func_free_01F19D68(im, func_free_01F1A7A8);
    else
        func_free_01F19D68(im, func_free_01F1A9C0);
}
