/* cpmoney.c — per-person money. Decompiled; matches SLPS-25299 byte-for-byte. */
#include "common.h"
#include "game_assert.h"

#define MONEY_MAX 999999

extern char *func_001596F8(int id);     /* gmchara.c: person record lookup */

int *func_00165780(int id)
{
    char *person = func_001596F8(id);
#line 33
    ASSERT(person);
    return (int *)(person + 108);
}

int func_001657D0(int money)
{
    if (money < 0)
        money = 0;
    if (money > MONEY_MAX)
        money = MONEY_MAX;
    return money;
}

int func_001657F0(int id)
{
    return *func_00165780(id);
}

void func_00165810(int id, int money)
{
    int *p = func_00165780(id);
    *p = func_001657D0(money);
}

void func_00165850(int id, int delta)
{
    func_00165810(id, func_001657F0(id) + delta);
}

void func_00165888(int id, int delta)
{
    func_00165810(id, func_001657F0(id) - delta);
}
