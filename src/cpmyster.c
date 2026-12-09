/* cpmyster.c: per-person mystery levels (24 mysteries, levels 0..3). */
#include "common.h"
#include "game_assert.h"

extern char *func_001596F8(int id);                             /* gmchara.c: person record lookup */
extern int func_00159D20(void);                                 /* the stat player */
extern void func_00167F58(int a, int b);
extern void func_001683C8(int n);                               /* weighted pick: clear */
extern void func_00168410(int k, int v);                        /* weighted pick: set weight */
extern int func_001684A8(int n);                                /* weighted pick: draw */
extern int func_00169A50(int k, int lev);

unsigned char *func_001670F0(int id)
{
    char *person = func_001596F8(id);
#line 30
    ASSERT(person);
    return (unsigned char *)(person + 152);
}

int func_00167140(int cid, int k)
{
    return func_001670F0(cid)[k];
}

void func_00167170(int cid, int k, int lev)
{
    func_001670F0(cid)[k] = lev;
}

/* Raise a mystery's level (up to 3). */
int func_001671A8(int cid, int k)
{
    int lev = func_00167140(cid, k);

    if (lev < 3) {
        if (cid == func_00159D20())
            func_00167F58(2, 30);
        func_00167170(cid, k, lev + 1);
        return 1;
    }
    return 0;
}

/* Pick a mystery that is one below lev. */
int func_00167220(int cid, int lev)
{
    int k;

    func_001683C8(0);
    for (k = 1; k < 25; k++) {
        if (lev - 1 == func_00167140(cid, k))
            func_00168410(k, func_00169A50(k, lev));
    }
    return func_001684A8(0);
}

int func_001672B0(int cid)
{
    unsigned char *lev = func_001670F0(cid);
    int k, n = 0;

    for (k = 1; k < 25; k++)
        n += lev[k];
    return n;
}
