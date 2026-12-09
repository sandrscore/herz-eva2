/* cpsatis.c: a person's satisfaction values (indices 1..5, each 0..100). */
#include "common.h"
#include "game_assert.h"

typedef struct Satis {
    int val[6];                     /* +0x00 */
    int sub[6];                     /* +0x18 */
} Satis;

typedef struct SatisRec {
    char unk0[0x48];
} SatisRec;

extern SatisRec D_0031F170[];

extern char *func_001596F8(int cid);                            /* gmchara.c: person record lookup */
extern int func_0014FBD0(int v, int lo, int hi);                /* clamp */

Satis *func_00180290(int cid)
{
    char *person = func_001596F8(cid);

#line 25
    ASSERT(person);
    return (Satis *)(person + 0x30);
}

int func_001802E0(int v)
{
    return func_0014FBD0(v, 0, 100);
}

int func_00180300(int cid, int i)
{
    return func_00180290(cid)->val[i];
}

void func_00180330(int cid, int i, int v)
{
    Satis *s = func_00180290(cid);

    s->val[i] = func_001802E0(v);
    s->sub[i] = 0;
}

void func_00180388(int cid, int i, int d)
{
    int *p = &func_00180290(cid)->val[i];

    *p = func_001802E0(*p + d);
}

void func_001803D8(int cid, int i, int d)
{
    int *p = &func_00180290(cid)->val[i];

    *p = func_001802E0(*p - d);
}

int func_00180428(int cid, int i)
{
    return func_00180290(cid)->sub[i];
}

void func_00180458(int cid, int i, int v)
{
    Satis *s = func_00180290(cid);

    s->sub[i] = func_001802E0(v);
}

void func_001804A8(int cid, int i, int d)
{
    Satis *s = func_00180290(cid);

    s->sub[i] = func_001802E0(s->sub[i] + d);
}

/* Fills order[1..5] with the indices 1..5, lowest value first. */
void func_001804F8(int cid, int *order)
{
    int v[6];
    int i, j, b, a;

    for (i = 1; i < 6; i++) {
        v[i] = func_00180300(cid, i);
        order[i] = i;
    }
    for (i = 1; i < 5; i++) {
        for (j = i + 1; j < 6; j++) {
            a = order[j];
            b = order[i];
            if (v[a] < v[b]) {
                order[i] = a;
                order[j] = b;
            }
        }
    }
}

/* The index 1..5 with the lowest value. */
int func_001805D8(int cid)
{
    int v[6];
    int i, best;

    for (i = 1; i < 6; i++)
        v[i] = func_00180300(cid, i);
    best = 1;
    for (i = 2; i < 6; i++)
        if (v[i] < v[best])
            best = i;
    return best;
}

SatisRec *func_00180670(int id)
{
    if (id >= 1 && id <= 16)
        return &D_0031F170[id];
    return 0;
}
