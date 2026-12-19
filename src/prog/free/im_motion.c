#include "common.h"
#include "im.h"

/* Motions of events. */

extern int D_free_01F7AAA0[][2];                    /* the two motions each event starts with */

void imMotionAuto(int cid, int mot)
{
    func_free_01F4B708(cid, mot, __FUNCTION__);
}

void func_free_01F052D0(int cid, int mot)
{
    func_free_01F4DDB0(cid, mot);
}

void func_free_01F052E8(int cid, int mot)
{
    imMotionAuto(cid, mot);
    func_free_01F052D0(cid, mot);
}

void func_free_01F05320(int number, int *mot)
{
    mot[0] = D_free_01F7AAA0[number][0];
    mot[1] = D_free_01F7AAA0[number][1];
}

void imMotionSet(Im *im)
{
    int mot[2];

    if (im->number < 0)
        return;
    func_free_01F05320(im->number, mot);
    if (mot[0] && im->act)
        func_free_01F4B798(im->act, mot[0], __FUNCTION__);
    if (mot[1] && im->pas)
        func_free_01F4B798(im->pas, mot[1], __FUNCTION__);
}

/* Wait until the motion is over, at most limit frames. */
void func_free_01F053C8(int cid, int limit)
{
    int t, go;

    for (t = 0;;) {
        go = t < limit;
        t++;
        if (!go || !func_free_01F62730(cid))
            return;
        hhTaskTrans();
    }
}

void func_free_01F05430(Im *im)
{
    int mot[2];

    func_free_01F05320(im->number, mot);
    if (mot[0])
        fmCharaMotionRelax(im->act);
    if (mot[1])
        fmCharaMotionRelax(im->pas);
}

/* Both do the same motion; wait until it ends. */
void func_free_01F05488(int a, int b, int mot)
{
    int id;

    imMotionAuto(a, mot);
    imMotionAuto(b, mot);
    id = mot & 0xFFFFFF;
    do {
        hhTaskTrans();
        if (!func_free_01F62730(a))
            break;
        if (!func_free_01F62730(b))
            break;
    } while ((func_free_01F4BA40(a) & 0xFFFFFF) == id || (func_free_01F4BA40(b) & 0xFFFFFF) == id);
}
