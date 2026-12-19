#include "common.h"
#include "im.h"

/* Messages and small services of the event scripts. */

void func_free_01F029A8(Im *im, int person, const char *msg)
{
    if (im->kind)
        func_001623E0(person, im->act, im->pas, im->trd, msg);
}

/* Wait up to frames for someone to come into the actor's room. */
int func_free_01F029F0(Im *im, int frames)
{
    int t;

    for (t = 0; t < frames; t++) {
        func_free_01F3B170(im, 1);
        hhTaskTrans();
        if (func_free_01F4D168(func_free_01F4D128(im->act), 0) > 1)
            return 1;
    }
    return 0;
}

int func_free_01F02A78(Im *im, int frames)
{
    int r;

    fmCharaMotionNotetrackSEONIgnoreSet(im->act, 1);
    r = func_free_01F029F0(im, frames);
    fmCharaMotionNotetrackSEONIgnoreSet(im->act, 0);
    return r;
}

/* Frame the partner. */
void func_free_01F02AD0(Im *im)
{
    if (im->kind) {
        if (im->act == func_00159D20())
            func_free_01F72FE0(im->pas, 1);
        if (im->pas == func_00159D20())
            func_free_01F72FE0(im->act, 1);
    }
}

void func_free_01F02B48(Im *im)
{
    if (im->kind)
        func_free_01F72FF8();
}
