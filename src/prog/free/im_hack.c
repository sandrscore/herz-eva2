#include "common.h"
#include "im.h"
#include "im_trace.h"
#ifdef EVA2_DESKTOP
#include "desktop_notice.h"
#endif

/* Getting into MAGI at home. */

const char *D_free_01F7DAB0[4] = {"データベースの\n閲覧", "データ改ざん箇所\nの検証", "暗号の解析と解除", "ＭＡＧＩへ\nハッキング"};

void func_free_01F1B950(Im *im)
{
    int cid = im->act;
    const char *text[4];
    int v, job, se, item;

    func_free_01F02C38(im, 0, 1, 0, 0);
    v = func_00165A38(cid, 3);
    text[0] = D_free_01F7DAB0[0];
    text[1] = v >= 20 ? D_free_01F7DAB0[1] : 0;
    text[2] = v >= 50 ? D_free_01F7DAB0[2] : 0;
    text[3] = v >= 80 ? D_free_01F7DAB0[3] : 0;
    job = func_001615B0(text);
    se = func_0010FBB0(0xA044);
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    hhTaskSleep(60);
    imFadeIn(im);
    if (se != -1)
        func_0010FEE0(se);
    item = 0;
    if (func_00165C68(cid) < 16)
        item = func_free_01F1A6B8(job);
    if (item == 0) {
        func_free_01F02C38(im, cid, 3, cid, 0);
    } else {
        func_free_01F02C38(im, cid, 2, cid, 0);
        func_00165E08(cid, item);
        func_free_01F03A20(im, "$o", func_001652F0(item));
        func_free_01F02C38(im, 0, 4, 0, 0);
#ifdef EVA2_DESKTOP
        notice_deed(cid, DEED_HACKED);
#endif
    }
}

void func_free_01F1BB00(int cid)
{
    int v = func_00165A38(cid, 3);
    int job, item;

    for (;;) {
        int r = func_0010CC00(100);

        if (r < 10 && v >= 0) {
            job = 0;
            break;
        }
        if (r < 25 && v >= 20) {
            job = 1;
            break;
        }
        if (r < 50 && v >= 50) {
            job = 2;
            break;
        }
        if (r <= 100 && v >= 80) {
            job = 3;
            break;
        }
    }
    item = func_free_01F1A6B8(job);
    if (item) {
        if (func_00165C68(cid) >= 16)
            func_00166450(cid);
        func_00165E08(cid, item);
    }
}

void func_free_01F1BC10(Im *im)
{
    int cid = im->act;

    if (cid == func_00159D20())
        func_free_01F1B950(im);
}
