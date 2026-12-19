#include "common.h"
#include "free.h"
#include "shell.h"

/* The evenings with Misato in Shinji's story: each has a flag while it goes on (on) and one when
 * it is over or missed (done). */
typedef struct Visit {
    int on, done;                   /* flags */
    int (*check)(void);
    int (*begin)(void);             /* returns the event to be played, or 0 */
    void (*end)(void);
} Visit;

static int func_free_01F3B428(void), func_free_01F3B508(void);
static void func_free_01F3B530(void);
static int func_free_01F3B560(void), func_free_01F3B598(void);
static void func_free_01F3B5C0(void);
static int func_free_01F3B600(void), func_free_01F3B6A8(void);
static void func_free_01F3B6D0(void);
static int func_free_01F3B708(void), func_free_01F3B7E0(void);
static void func_free_01F3B808(void);
static int func_free_01F3B848(void), func_free_01F3B940(void);
static void func_free_01F3B968(void);

static Visit visit[5] = {
    { 0xA4A, 0xAB6, func_free_01F3B428, func_free_01F3B508, func_free_01F3B530 },
    { 0xA4B, 0xAB7, func_free_01F3B560, func_free_01F3B598, func_free_01F3B5C0 },
    { 0xA4C, 0xAB8, func_free_01F3B600, func_free_01F3B6A8, func_free_01F3B6D0 },
    { 0xA4D, 0xAB9, func_free_01F3B708, func_free_01F3B7E0, func_free_01F3B808 },
    { 0xA4E, 0xABA, func_free_01F3B848, func_free_01F3B940, func_free_01F3B968 }
};

void func_free_01F3B330(void)
{
}

void func_free_01F3B338(void)
{
}

int func_free_01F3B340(void)
{
    return 2;
}

#ifdef NON_MATCHING /* order of the first moves in the prologue (diff 8) */
/* Begins the next one and ends those that are over. Returns the event to be played, or 0. */
int func_free_01F3B348(void)
{
    int i = 0;
    int number = 0;
    Visit *v;

next:
    if (i < 5) {
        v = &visit[i++];
        if (func_00164CA0(v->on) || func_00164CA0(v->done) || !v->check())
            goto next;
        number = v->begin();
    }
    for (i = 0; i < 5; i++) {
        if (func_00164CA0(visit[i].on))
            visit[i].end();
    }
    return number;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fcvisit", func_free_01F3B348);
#endif

static int func_free_01F3B428(void)
{
    if (func_0015C928() != 1) {
        func_00164C18(0xAB6, 1);
        return 0;
    }
    if (func_0017AE68() != 1)
        return 0;
    if (func_00159D20() != CP_SHINJI) {
        func_00164C18(0xAB6, 1);
        return 0;
    }
    if (func_0015CAD8() < func_0015CAF8() / 1440 * 1440 + 900)
        return 0;
    if (func_00164CA0(0xA11)) {
        func_00164C18(0xAB6, 1);
        return 0;
    }
    return 1;
}

static int func_free_01F3B508(void)
{
    func_00164C18(0xA4A, 1);
    return 351;
}

static void func_free_01F3B530(void)
{
    int end;

    func_00164C18(0xA4A, 0);
    func_00164C18(0xAB6, 1);
    GM_NO_SIBCALL(end);
}

static int func_free_01F3B560(void)
{
    if (func_0015C928() != 1)
        return 0;
    return func_0017AE68() < 3;
}

static int func_free_01F3B598(void)
{
    func_00164C18(0xA4B, 1);
    return 0;
}

static void func_free_01F3B5C0(void)
{
    int end;

    if (func_0015C948() >= 4) {
        func_00164C18(0xA4B, 0);
        func_00164C18(0xAB7, 1);
    }
    GM_NO_SIBCALL(end);
}

#define NOT_TODAY do { return 0; } while (0)

static int func_free_01F3B600(void)
{
    if (func_0015C928() != 1) {
        func_00164C18(0xAB8, 1);
        NOT_TODAY;
    }
    if (func_0017AF18(1, 0x251)) {
        func_00164C18(0xAB8, 1);
        NOT_TODAY;
    }
    if (func_0015CAD8() < func_0015CAF8() / 1440 * 1440 + 1200)
        NOT_TODAY;
    return 1;
}

static int func_free_01F3B6A8(void)
{
    func_00164C18(0xA4C, 1);
    return 0;
}

static void func_free_01F3B6D0(void)
{
    int end;

    if (func_0017AF18(1, 0x251))
        func_00164C18(0xAB8, 1);
    GM_NO_SIBCALL(end);
}

static int func_free_01F3B708(void)
{
    int day;

    if (func_0015C928() != 1) {
        func_00164C18(0xAB9, 1);
        return 0;
    }
    if (func_0017AE68() != 1)
        return 0;
    day = func_free_01F38BB0() / 1440;
    if ((int)(func_0015CAD8() / 1440) < day)
        return 0;
    if (func_0015AFE0() >= 7 || func_0015AFE0() < 12)   /* always */
        return 1;
    return 0;
}

static int func_free_01F3B7E0(void)
{
    func_00164C18(0xA4D, 1);
    return 0;
}

static void func_free_01F3B808(void)
{
    int end;

    if (func_0015AFE0() >= 12) {
        func_00164C18(0xA4D, 0);
        func_00164C18(0xAB9, 1);
    }
    GM_NO_SIBCALL(end);
}

static int func_free_01F3B848(void)
{
    unsigned int now, from, to;

    if (func_0015C928() != 1) {
        func_00164C18(0xABA, 1);
        return 0;
    }
    if (func_0017AE68() != 2)
        return 0;
    now = func_0015CAD8();
    from = func_0015CAF8() / 1440 * 1440 + 840;
    to = func_0015CAF8() / 1440 * 1440 + 900;
    if (now < from || now >= to)
        return 0;
    if (func_00164CA0(0xA12)) {
        func_00164C18(0xABA, 1);
        return 0;
    }
    return 1;
}

static int func_free_01F3B940(void)
{
    func_00164C18(0xA4E, 1);
    return 355;
}

static void func_free_01F3B968(void)
{
    int end;

    func_00164C18(0xA4E, 0);
    func_00164C18(0xABA, 1);
    GM_NO_SIBCALL(end);
}
