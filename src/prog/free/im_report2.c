#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Reading a proposal. */

/* What is said about each subject: by the reader, then when it is carried out. */
int D_free_01F7DA80[2][5] = {{0, 1, 2, 3, 4}, {0, 11, 12, 13, 14}};
ImChoice D_free_01F7DAA8[2] = {{0, 0x480}, {1, 0x1008}};

int func_free_01F1B6E0(int cid)
{
    return func_free_01F39AC8(cid, D_free_01F7DAA8, 2);
}

int func_free_01F1B700(void)
{
    int r;

    func_00161070();
    func_00161178(0, "関係各所に\n作業指示を出す");
    func_00161178(1, "意見書を\nごみ箱に捨てる");
    r = func_00161348();
    func_001614C8();
    return r;
}

void func_free_01F1B758(int what)
{
    if (what == 1)
        func_0016D560();
    if (what == 2)
        func_0016D5C8();
    if (what == 3)
        func_0015CA38(6);
    if (what == 4)
        func_0015CAA8();
}

void func_free_01F1B7C8(Im *im)
{
    int cid = im->act;
    int what = func_00167978(cid);
    int drop;

    func_free_01F02C38(im, cid, D_free_01F7DA80[0][what], cid, 0);
    func_free_01F052E8(cid, func_free_01F0E020(cid));
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    imFadeIn(im);
    if (im->kind)
        drop = func_free_01F1B700();
    else
        drop = func_free_01F1B6E0(cid);
    if (!drop) {
        func_free_01F02C38(im, cid, 9, cid, 0);
        func_free_01F02C38(im, 0, 10, 0, 0);
        func_free_01F02C38(im, 0, D_free_01F7DA80[1][what], 0, 0);
        func_free_01F1B758(what);
    } else {
        func_free_01F02C38(im, cid, 15, cid, 0);
    }
    func_00167A08(cid);
    func_free_01F052E8(cid, func_free_01F0DFB8(cid));
}

void func_free_01F1B920(Im *im)
{
    func_free_01F1B7C8(im);
}

void func_free_01F1B938(Im *im)
{
    func_free_01F1B7C8(im);
}
