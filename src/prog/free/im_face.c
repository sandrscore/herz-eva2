#include "common.h"
#include "im.h"
#include "im_trace.h"

/* The face plate of the player's partner. */

extern int func_free_01F31600(int cid);

/* Expression for a person's strongest emotion. */
int D_free_01F7AA38[8] = {0, 1, 4, 3, 2, 9, 5, 6};

void func_free_01F01D00(void)
{
    int ino = func_free_01F057B0();

    if (ino == 0)
        return;
    func_00165E08(func_00159D20(), ino);
}

/* Ritsuko's second set of plates. */
int func_free_01F01D50(int cid)
{
    if (cid == CP_RITSUKO && !func_free_01F62D00(cid, func_free_01F4D128(cid)))
        return 1;
    return 0;
}

int func_free_01F01D98(int cid)
{
    int emo = func_001582F0(cid);

    return func_001582A8(cid, emo) >= 40 ? D_free_01F7AA38[emo] : 7;
}

#ifdef NON_MATCHING /* movz/movn of the last choice */
/* Plate size by how near the two stand. */
int func_free_01F01DF8(int a, int b)
{
    int n;

    if (func_free_01F31600(a) == 1)
        return 1;
    if (func_free_01F31600(b) == 1)
        return 1;
    n = func_00159588(a, b);
    if (n == 1)
        return 1;
    if (n != 2)
        n = 3;
    return n;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im_face", func_free_01F01DF8);
#endif

#ifdef NON_MATCHING /* one branch is bnel in the original while func_free_01F01DF8 is assembly */
void func_free_01F01E70(Im *im)
{
    im->face.slot = -1;
    im->face.chara = 0;
    im->face.expr = 0;
    im->face.size = 0;
    im->face.ofs = 0;
    if (im->pas) {
        if (im->act == func_00159D20()) {
            im->face.chara = im->pas;
            im->face.ofs = func_free_01F01D50(im->face.chara);
            im->face.expr = func_free_01F01D98(im->face.chara);
            im->face.size = func_free_01F01DF8(im->act, im->pas);
        }
        if (im->pas == func_00159D20()) {
            im->face.chara = im->act;
            im->face.ofs = func_free_01F01D50(im->face.chara);
            im->face.expr = func_free_01F01D98(im->face.chara);
            im->face.size = func_free_01F01DF8(im->pas, im->act);
        }
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im_face", func_free_01F01E70);
#endif

void func_free_01F01F30(Im *im)
{
    func_free_01F01F80(im);
}

void func_free_01F01F48(Im *im)
{
    func_00163368(im->face.slot);
    im->face.slot = -1;
    im->face.expr = 0;
}

void func_free_01F01F80(Im *im)
{
    if (im->face.slot != -1)
        func_free_01F01F48(im);
}

void func_free_01F01FA8(Im *im, int size)
{
    im->face.size = size;
}

void func_free_01F01FB0(Im *im, int size)
{
    im->face.size = size;
    func_00163688(im->face.slot, 0, size);
}

void func_free_01F01FD8(Im *im)
{
    if (im->kind)
        func_00168E20(im, im->face.chara, im->face.expr);
}

void func_free_01F02008(Im *im, int chara, int expr, int size)
{
    if (im->kind) {
        im->face.chara = chara;
        im->face.expr = expr;
        im->face.size = size;
        func_00168E20(im, im->face.chara, im->face.expr);
    }
}

void func_free_01F02050(Im *im, int chara, int size)
{
    if (im->kind) {
        im->face.chara = chara;
        im->face.size = size;
        im->face.slot = -1;
        im->face.expr = 0;
        im->face.ofs = 0;
    }
}
