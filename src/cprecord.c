/* cprecord.c: a person's record value (1..32). */
#include "common.h"
#include "game_assert.h"

extern char *func_001596F8(int cid);                            /* gmchara.c: person record lookup */
extern int func_0014FBD0(int v, int lo, int hi);                /* clamp */

int *func_00180150(int cid)
{
    char *person = func_001596F8(cid);

#line 26
    ASSERT(person);
    return (int *)(person + 0x100);
}

int func_001801A0(int cid)
{
    return func_0014FBD0(*func_00180150(cid), 1, 32);
}

void func_001801C8(int cid, int v)
{
    int *p = func_00180150(cid);

    *p = func_0014FBD0(v, 1, 32);
}

void func_00180210(int cid)
{
    func_001801C8(cid, func_0014FBD0(func_001801A0(cid) + 1, 1, 32));
}

void func_00180250(int cid)
{
    func_001801C8(cid, func_0014FBD0(func_001801A0(cid) - 1, 1, 32));
}
