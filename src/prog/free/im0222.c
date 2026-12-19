#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 222: the player is told who has met whom. */

void func_free_01F0C948(Im *im)
{
    int act = im->act;
    int pas = im->pas;
    int me, i, n, key;

    func_free_01F02C38(im, act, 1, act, pas);
    func_free_01F02C38(im, pas, 2, pas, act);
    func_free_01F02C38(im, act, 3, act, pas);
    if (im->kind) {
    n = 0;
    me = act == func_00159D20() ? act : pas;
    func_free_01F01F80(im);
    for (i = 1; i < CP_MAX; i++)
        if (me != i && func_001682D0(me, i))
            n++;
    switch (n) {
    case 1:
        key = 4;
        break;
    case 2:
        key = 5;
        break;
    case 3:
        key = 6;
        break;
    case 4:
        key = 7;
        break;
    case 5:
        key = 8;
        break;
    case 6:
        key = 9;
        break;
    case 7:
        key = 10;
        break;
    case 8:
        key = 11;
        break;
    case 9:
        key = 12;
        break;
    case 10:
        key = 13;
        break;
    case 11:
        key = 14;
        break;
    default:
        key = 0;
        break;
    }
    if (key)
        func_free_01F0CAC0(im, key);
    }
}

/* Show a text on a dark screen. */
void func_free_01F0CAC0(Im *im, unsigned char key)
{
    char *s = func_00168B18(im, key);

    func_00169CC8(0x64, 1);
    func_00181978(0x4000, 0x4000, 21, 7, 0x30);
    func_00181A58(s);
    func_00181B78();
    func_00181A20();
    func_00169BC8(0x64);
}
