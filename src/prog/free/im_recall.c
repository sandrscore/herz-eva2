#include "common.h"
#include "im.h"
#include "im_trace.h"

/* A memory the player is shown. */

struct Mem {
    unsigned int time;
    int who;
    int what;
    unsigned char type;             /* +0x0C */
    unsigned char sub;
    unsigned short tag;
    unsigned char kind;
    unsigned char rate;
    unsigned short power;
};

extern Mem D_free_01FB60E8;

void func_free_01F0BE88(Im *im, Mem *mem)
{
    if (im->kind)
        D_free_01FB60E8 = *mem;
}

void func_free_01F0BEC8(Im *im)
{
    if (im->kind)
        D_free_01FB60E8.type = 0;
}

void func_free_01F0BEE0(Im *im)
{
    int act = im->act;

    if (im->kind) {
        char *buf = func_0014A420(0x80);

        if (D_free_01FB60E8.type)
            func_0015DDE8(act, &D_free_01FB60E8, 4, buf, 0x80);
        else
            __builtin_strcpy(buf, "………");
        func_free_01F029A8(im, act, buf);
        func_0014A530(buf);
    }
}
