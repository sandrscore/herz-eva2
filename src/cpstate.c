/* cpstate.c: per-person state (state and sub-state, a counter, a level value and a
 * mask of the persons someone knows). */
#include "common.h"
#include "game_assert.h"

typedef struct CharaState {
    unsigned char state;            /* +0x60 in the person record */
    unsigned char sub;
    unsigned char count;
    unsigned char day;
    unsigned char level;
    unsigned char pad[3];
    int known;                      /* +0x68 bit per person */
} CharaState;

extern char *func_001596F8(int id);                             /* gmchara.c: person record lookup */
extern int func_0015C948(void);
extern int func_00159D20(void);                                 /* the stat player */

void func_001670C8(int cid, int v);
int func_00166EA8(int v);

CharaState *func_00166B30(int id)
{
    char *person = func_001596F8(id);
#line 26
    ASSERT(person);
    return (CharaState *)(person + 96);
}

int func_00166B80(int cid)
{
    return func_00166B30(cid)->state;
}

void func_00166BA0(int cid, int v)
{
    func_00166B30(cid)->state = v;
}

int func_00166BC8(int cid)
{
    return func_00166B30(cid)->sub;
}

void func_00166BE8(int cid, int v)
{
    func_00166B30(cid)->sub = v;
}

int func_00166C10(int cid)
{
    int st = func_00166B80(cid);

    if (st == 1)
        return 1;
    return st == 2;
}

int func_00166C40(int cid)
{
    int st = func_00166B80(cid);
    int sub = func_00166BC8(cid);

    if (st != 2)
        return 0;
    return sub == 1;
}

int func_00166C90(int cid)
{
    int st = func_00166B80(cid);

    if (st == 3)
        return 1;
    return st == 4;
}

int func_00166CC8(int cid)
{
    return func_00166B30(cid)->count;
}

void func_00166CE8(int cid, int v)
{
    func_00166B30(cid)->count = v;
}

void func_00166D10(int cid)
{
    func_00166CE8(cid, func_00166CC8(cid) + 1);
}

void func_00166D40(int cid)
{
    int day = func_0015C948();

    func_00166BA0(cid, 4);
    func_00166BE8(cid, 1);
    func_00166D10(cid);
    func_001670C8(cid, day);
}

void func_00166D98(int cid)
{
    int day = func_0015C948();

    func_00166BA0(cid, 4);
    func_00166BE8(cid, 2);
    func_00166D10(cid);
    func_001670C8(cid, day);
}

int func_00166DF0(int cid)
{
    return func_00166B30(cid)->level;
}

void func_00166E10(int cid, int v)
{
    CharaState *st = func_00166B30(cid);

    if (v < 0)
        v = 0;
    if (v > 255)
        v = 255;
    st->level = v;
}

void func_00166E50(int cid, int n)
{
    func_00166E10(cid, func_00166DF0(cid) + n);
}

int func_00166E88(int cid)
{
    return func_00166EA8(func_00166DF0(cid));
}

int func_00166EA8(int v)
{
    if (v == 0)
        return 0;
    if (v < 13)
        return 1;
    if (v < 37)
        return 2;
    return 3;
}

void func_00166ED8(void)
{
    int cid;

    for (cid = 1; cid < 17; cid++)
        func_00166B30(cid)->known = 0;
}

int func_00166F10(int cid, int other)
{
    int known = func_00166B30(cid)->known;
    int m = 1 << other;

    return (known & m) != 0;
}

/* The stat player knows everyone; anyone else knows the stat player. */
void func_00166F48(int cid)
{
    int pl = func_00159D20();
    int known, i;

    if (pl == cid) {
        known = 0;
        for (i = 1; i < 17; i++) {
            if (i != pl)
                known |= 1 << i;
        }
    } else {
        known = 1 << pl;
    }
    func_00166B30(cid)->known = known;
}

void func_00166FD0(int cid, int other)
{
    CharaState *st = func_00166B30(cid);

    st->known &= ~(1 << other);
}

/* The persons in a state, at most max; returns the count. */
int func_00167010(int state, char *out, int max)
{
    int n, cid;

    if (max <= 0)
        return 0;
    n = 0;
    for (cid = 1; cid < 17; cid++) {
        if (func_00166B80(cid) == state) {
            out[n++] = cid;
            if (n >= max)
                break;
        }
    }
    return n;
}

int func_001670A8(int cid)
{
    return func_00166B30(cid)->day;
}

void func_001670C8(int cid, int v)
{
    func_00166B30(cid)->day = v;
}
