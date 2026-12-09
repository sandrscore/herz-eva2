#include "common.h"

/* unk_20c498: person predicates over the state (cpstate) and flag bits (cpflag). */

extern int func_001583A0(int cid);
extern int func_00164CA0(int id);
extern int func_00166B80(int cid);                              /* cpstate */
extern int func_00166BC8(int cid);
extern int func_00166C10(int cid);
extern int func_00166C90(int cid);
extern int func_001677C8(int cid);                              /* cpflag: bits */

int func_00167FA0(int cid)
{
    return func_00166C10(cid);
}

int func_00167FB8(int cid)
{
    return func_00166C90(cid);
}

int func_00167FD0(int cid)
{
    return func_00166B80(cid) == 0;
}

int func_00167FF0(int cid)
{
    return func_00166B80(cid) == 1;
}

int func_00168018(int cid)
{
    return func_00166B80(cid) == 2;
}

int func_00168040(int cid)
{
    return func_00166B80(cid) == 3;
}

int func_00168068(int cid)
{
    return func_00166B80(cid) == 4;
}

int func_00168090(int cid)
{
    if (cid == 1)
        return 1;
    if (cid == 2)
        return 1;
    if (cid == 3)
        return 1;
    if (cid == 12)
        return 1;
    if (cid == 13)
        return 1;
    if (cid == 14)
        return 1;
    return cid == 15;
}

int func_001680D8(int cid)
{
    return func_00168090(cid) == 0;
}

#ifdef NON_MATCHING /* the last case's flag test becomes sltu; the original branches and shares case 13's return 0 */
int func_001680F8(int cid)
{
    switch (cid) {
    case 1:
    case 2:
    case 3:
        return 1;
    case 13:
        if (func_00164CA0(0xA09))
            return 1;
        break;
    case 15:
        if (func_00164CA0(0xA0A))
            return 1;
        return 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_20c498", func_001680F8);
#endif

int func_00168178(int a, int b)
{
    volatile int v = func_001583A0(a);

    return v != func_001583A0(b);
}

int func_001681B8(int a, int b)
{
    if (a == 1 && b == 5)
        return 1;
    if (a == 5 && b == 1)
        return 1;
    return 0;
}

int func_001681F8(int cid)
{
    if (func_00166B80(cid) != 4)
        return 0;
    return func_00166BC8(cid) == 1;
}

int func_00168240(int a, int b)
{
    int kind;

    switch (a) {
    case 4:
    case 7:
        kind = 1;
        break;
    case 8:
    case 9:
    case 10:
        kind = 2;
        break;
    default:
        kind = 0;
        break;
    }
    if (kind == 1 && b < 7 && b >= 5)
        return 1;
    if (kind == 2 && b < 8 && b >= 4)
        return 1;
    return 0;
}

int func_001682D0(int cid, int k)
{
    return (func_001677C8(cid) >> k) & 1;
}

int func_00168300(int a, int b, int k)
{
    return ((func_001677C8(a) & func_001677C8(b)) >> k) & 1;
}
