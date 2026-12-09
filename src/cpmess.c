/* cpmess.c: per-person message state toward each other person (two bytes per person). */
#include "common.h"
#include "game_assert.h"

typedef struct CharaMess {
    unsigned char a[17];            /* +0xBC in the person record */
    unsigned char b[17];
} CharaMess;

extern char *func_001596F8(int id);                             /* gmchara.c: person record lookup */

CharaMess *func_00167300(int id)
{
    char *person = func_001596F8(id);
#line 25
    ASSERT(person);
    return (CharaMess *)(person + 188);
}

void func_00167350(int cid, int other, int b, int a)
{
    CharaMess *m = func_00167300(cid);

    m->b[other] = b;
    m->a[other] = a;
}

int func_001673A0(int cid, int other)
{
    return func_00167300(cid)->a[other];
}

int func_001673D0(int cid, int other)
{
    return func_00167300(cid)->b[other];
}
