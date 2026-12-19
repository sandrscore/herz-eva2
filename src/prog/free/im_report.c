#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 870: writing a proposal. */

/* How much harder or easier each subject is. */
int D_free_01F7DA58[5] = {0, -10, 10, -30, 30};
ImChoice D_free_01F7DA70[4] = {{1, 0xC00}, {2, 0x8080}, {3, 0x4100}, {4, 0x1002}};

int func_free_01F1B438(int cid, int what)
{
    int mod = D_free_01F7DA58[what];
    int skill = func_00165A38(cid, 2);
    int r = func_0010CC00(100);

    func_001433A8("IM-0870: 意見書の作成\n");
    func_001433A8("事務技能： (%d)\n", skill);
    func_001433A8("補正数値： (%d)\n", mod);
    func_001433A8("乱数獲得： (%d)\n", r);
    if (r < skill + mod)
        func_001433A8("＞意見書の作成に成功！ (%d)\n", what);
    else
        func_001433A8("＞意見書の作成に失敗！\n");
    return r < skill + mod;
}

int func_free_01F1B518(int cid)
{
    return func_free_01F39AC8(cid, D_free_01F7DA70, 4);
}

int func_free_01F1B538(void)
{
    int r;

    func_00161070();
    func_00161198(0, 1, "ＥＶＡ修理効率の\n見直し");
    func_00161198(1, 2, "ＥＶＡ支援施設の\n修復効率の見直し");
    func_00161198(2, 3, "ネルフ対人防衛\n施設の増強");
    func_00161198(3, 4, "自販機商品の\n納入業者を変更");
    r = func_00161348();
    func_001614C8();
    return r;
}

void func_free_01F1B5C0(Im *im)
{
    int cid = im->act;
    int what, n;

    func_free_01F02C38(im, 0, 1, 0, 0);
    if (im->kind)
        what = func_free_01F1B538();
    else
        what = func_free_01F1B518(im->act);
    func_free_01F052E8(cid, func_free_01F0E020(cid));
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    imMotionAuto(cid, func_free_01F0DFB8(cid));
    imFadeIn(im);
    if (func_free_01F1B438(im->act, what)) {
        func_00167900(im->act, what);
        n = what * 2;
    } else {
        n = what * 2 + 1;
    }
    func_free_01F02C38(im, im->act, n, im->act, 0);
    func_free_01F052D0(cid, func_free_01F0DFB8(cid));
}

void func_free_01F1B6C8(Im *im)
{
    func_free_01F1B5C0(im);
}
