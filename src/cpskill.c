/* cpskill.c: per-person skill levels (eCharaSkillMax skills, levels MINLEVEL..MAXLEVEL). */
#include "common.h"
#include "game_assert.h"

enum { eCharaSkillMax = 5 };
#define MINLEVEL 0
#define MAXLEVEL 99

extern char *func_001596F8(int id);                             /* gmchara.c: person record lookup */
extern int func_00165FE8(int id, int sno);
extern int func_0014FBD0(int v, int lo, int hi);                /* clamp */
extern int func_0010CC00(int n);                                /* random below n */

int *func_001658C0(int id)
{
    char *person = func_001596F8(id);
#line 32
    ASSERT(person);
    return (int *)(person + 112);
}

int func_00165910(int lev)
{
    if (lev < MINLEVEL)
        lev = MINLEVEL;
    if (lev > MAXLEVEL)
        lev = MAXLEVEL;
    return lev;
}

int func_00165928(int id, int sno)
{
    int *p;

#line 73
    ASSERT(sno<eCharaSkillMax);
    p = func_001658C0(id) + sno;
    return *p;
}

void func_00165988(int id, int sno, int lev)
{
    int *p;

#line 97
    ASSERT(sno<eCharaSkillMax);
    ASSERT(lev>=MINLEVEL);
    ASSERT(lev<=MAXLEVEL);
    p = func_001658C0(id) + sno;
    *p = lev;
}

int func_00165A38(int id, int sno)
{
    return func_00165910(func_00165928(id, sno) + func_00165FE8(id, sno));
}

void func_00165A88(int id, int sno, int lev)
{
    func_00165988(id, sno, lev);
}

int func_00165AA0(int id, int sno, int n)
{
    int old = func_00165928(id, sno);
    int lev = func_0014FBD0(old + n, MINLEVEL, MAXLEVEL);

    func_00165988(id, sno, lev);
    return lev - old;
}

int func_00165B10(int id, int sno)
{
    int lev = func_00165928(id, sno);

    if (lev < MAXLEVEL && lev < func_0010CC00(100))
        return 1;
    return 0;
}
