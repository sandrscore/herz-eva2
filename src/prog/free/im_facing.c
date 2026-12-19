#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F1C090(Im *im)
{
    imFadeInTrap(im);
    func_free_01F038B0(im, 0);
    imMotionAuto(im->pas, func_free_01F0E0F0(im->pas));
    func_free_01F038B0(im, 1);
}

/* One side turns away, then the other. */
void func_free_01F1C0E0(Im *im, int side)
{
    int cid;

    if (side)
        cid = im->pas;
    else
        cid = im->act;
    func_free_01F038E8(im, side);
    imMotionAuto(cid, func_free_01F0DFB8(cid));
    hhTaskSleep(60);
    func_free_01F038E8(im, !side);
}

void func_free_01F1C150(Im *im)
{
    func_free_01F1C0E0(im, 0);
}

void func_free_01F1C168(Im *im)
{
    func_free_01F1C0E0(im, 1);
}
