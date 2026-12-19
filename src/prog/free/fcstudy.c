#include "common.h"
#include "im.h"

/* By chance, a person learns something or forgets it. */
void func_free_01F40860(int cid, int rate)
{
    if (func_00168090(cid) && func_0010CC00(func_001801A0(cid)) < rate)
        func_00180210(cid);
}

void func_free_01F408D0(int cid)
{
    if (func_00168090(cid)) {
        int n = func_001801A0(cid);

        if (func_0010CC00(32) < n)
            func_00180250(cid);
    }
}
