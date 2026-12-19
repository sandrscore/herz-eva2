#include "common.h"
#include "im.h"
#include "gmgame.h"
#include "fcevent.h"

/* Picks the next angel. */
#define ANGEL_ASSERT(line, e) ((e) ? (void)0 : func_001051D0("fcangel.c", line, #e))

extern AngelEntry *D_free_01FD3448;
#define _entrydat D_free_01FD3448

static int func_free_01F3EDB8(AngelEntry *entry);
static int func_free_01F3EDC0(AngelEntry *entry);
static int func_free_01F3EE08(AngelEntry *entry);

static int (*rates[])(AngelEntry *) = { func_free_01F3EDB8, func_free_01F3EDC0, func_free_01F3EE08 };

void func_free_01F3E9E8(void)
{
    AngelEntry *entry;

    _entrydat = func_free_01F6D808();
    for (entry = _entrydat; entry->uid; entry++)
        ;
}

void func_free_01F3EA48(void)
{
}

int func_free_01F3EA50(void)
{
    AngelEntry *entry;
    AngelEntry *pick;
    int total;

    ANGEL_ASSERT(101, _entrydat!=NULL);
    if (func_free_01F3EE58())
        return 0;
    if (D_00333A30.body.next_angel) {
        int uid = D_00333A30.body.next_angel;

        D_00333A30.body.next_angel = 0;
        return uid;
    }
    pick = 0;
    total = 0;
    for (entry = _entrydat; entry->uid; entry++) {
        if (func_free_01F3EBF0(entry)) {
            int rate = func_free_01F3ED18(entry);

            total += rate;
            if (func_0010CC00(total) < rate)
                pick = entry;
        }
    }
    if (pick)
        return pick->uid;
    return 0;
}

void func_free_01F3EB48(int uid)
{
    D_00333A30.body.next_angel = uid;
}

int func_free_01F3EB58(void)
{
    return D_00333A30.body.next_angel;
}

/* Is there an angel that may come? */
int func_free_01F3EB68(int unused)
{
    AngelEntry *entry;
    int found;

    ANGEL_ASSERT(176, _entrydat!=NULL);
    entry = _entrydat;
    found = 0;
    while (entry->uid) {
        if (func_free_01F3EBF0(entry++)) {
            found = 1;
            break;
        }
    }
    return found;
}

int func_free_01F3EBF0(AngelEntry *entry)
{
    int i;

    if (!entry->on)
        return 0;
    if (entry->off)
        return 0;
    if (func_00165630(entry->uid))
        return 0;
    for (i = 0; i < 3; i++) {
        if (entry->alive[i] && func_00166B80(entry->alive[i]) != 1)
            return 0;
    }
    for (i = 0; i < 2; i++) {
        if (entry->unit[i] && !func_0015CFF0(entry->unit[i]))
            return 0;
    }
    if (entry->event && !func_001655D8(entry->event))
        return 0;
    if (entry->flag && !func_00164CA0(D_free_01F85D08[entry->flag]))
        return 0;
    return 1;
}

int func_free_01F3ED18(AngelEntry *entry)
{
    int rate = entry->rate[func_00167EE0()];

    if (entry->boost && func_001655D8(entry->event))
        rate = rate * entry->percent / 100;
    return rate * rates[entry->cond](entry) / 100;
}

static int func_free_01F3EDB8(AngelEntry *entry)
{
    return 100;
}

static int func_free_01F3EDC0(AngelEntry *entry)
{
    static int percent[5] = { 10, 100, 200, 400, 600 };

    int rank = (func_00152BC8(CP_SHINJI) - 1) / 20;

    return percent[rank];
}

static int func_free_01F3EE08(AngelEntry *entry)
{
    if (func_00166B80(func_00159D20()) == 3 && func_00166BC8(func_00159D20()) == 2)
        return 1000;
    return 100;
}

/* Nobody is able to fight. */
int func_free_01F3EE58(void)
{
    if (func_free_01F3EEC0(CP_SHINJI) || func_0015D390(CP_ASUKA) || func_0015D390(CP_REI) || func_0015D390(CP_TOJI))
        return 0;
    return !func_0015D390(CP_KAWORU);
}

int func_free_01F3EEC0(int cid)
{
    if (!func_00167FA0(cid))
        return 0;
    if (!func_001680F8(cid))
        return 0;
    return func_0015CFF0(func_0015CD38(cid)) != 0;
}
