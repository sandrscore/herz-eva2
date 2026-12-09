/* cpflag.c: per-person flags and the person-to-person relation masks. */
#include "common.h"
#include "game_assert.h"

typedef struct CharaFlag {
    int flags;                      /* +0xE0 in the person record */
    int x4;
    int met;                        /* +0x08 bit per person, kept symmetric */
    int pair;                       /* +0x0C bit per person, kept symmetric */
    int bits;                       /* +0x10 */
} CharaFlag;

extern char *func_001596F8(int id);                             /* gmchara.c: person record lookup */

CharaFlag *func_00167400(int id)
{
    char *person = func_001596F8(id);
#line 25
    ASSERT(person);
    return (CharaFlag *)(person + 224);
}

void func_00167450(int cid, int mask, int on)
{
    CharaFlag *f = func_00167400(cid);

    if (!on)
        f->flags &= ~mask;
    else
        f->flags |= mask;
}

int func_001674A8(int cid, int mask)
{
    return (func_00167400(cid)->flags & mask) != 0;
}

void func_001674D8(int cid, int on)
{
    func_00167450(cid, 1, on);
}

int func_001674F8(int cid)
{
    return func_001674A8(cid, 1);
}

void func_00167510(void)
{
    CharaFlag *f;
    int cid;

    for (cid = 1; cid < 17; cid++) {
        f = func_00167400(cid);
        f->met = 0;
        f->pair = 0;
    }
}

int func_00167550(int cid, int other)
{
    int m = 1 << other;

    return (func_00167400(cid)->met & m) != 0;
}

void func_00167588(int cid, int other)
{
    CharaFlag *f;

    f = func_00167400(cid);
    f->met |= 1 << other;
    f = func_00167400(other);
    f->met |= 1 << cid;
}

void func_001675F8(int cid)
{
    CharaFlag *f;
    int i;

    for (i = 1; i < 17; i++) {
        f = func_00167400(i);
        if (cid == i)
            f->met = 0;
        else
            f->met &= ~(1 << cid);
    }
}

int func_00167668(int cid, int other)
{
    int m = 1 << other;

    return (func_00167400(cid)->pair & m) != 0;
}

void func_001676A0(int cid, int other)
{
    CharaFlag *f;

    f = func_00167400(cid);
    f->pair |= 1 << other;
    f = func_00167400(other);
    f->pair |= 1 << cid;
}

void func_00167710(int cid)
{
    CharaFlag *f;
    int i;

    for (i = 1; i < 17; i++) {
        f = func_00167400(i);
        if (cid == i)
            f->pair = 0;
        else
            f->pair &= ~(1 << cid);
    }
}

void func_00167780(int cid, int v)
{
    func_00167400(cid)->x4 = v;
}

int func_001677A8(int cid)
{
    return func_00167400(cid)->x4;
}

int func_001677C8(int cid)
{
    return func_00167400(cid)->bits;
}

void func_001677E8(int cid, int k, int on)
{
    CharaFlag *f = func_00167400(cid);

    if (!on)
        f->bits &= ~(1 << k);
    else
        f->bits |= 1 << k;
}

int func_00167848(int cid)
{
    return func_00167400(cid)->bits;
}

void func_00167868(int cid, int v)
{
    func_00167400(cid)->bits = v;
}
