/* "Day N" display between days, and the movie player call. */
#include "common.h"
#include "game_assert.h"

#define NULL ((void *)0)

extern struct PadWork D_00215800;
#define PAD_HOLD (((unsigned short *)&D_00215800)[2])

extern void *func_0014A420(unsigned int n);                     /* malloc */
extern void func_0014A530(void *p);                             /* free */
extern int func_0014B898(const char *name, int x, int y, int prio); /* sprite from archive */
extern int func_0014B9D8(int no);                               /* width */
extern void func_0014B988(int no);                              /* free */
extern void func_0014B410(int no);                              /* show */
extern int func_001509E0(const char *name);                     /* archive load */
extern void func_00150A50(int arc);                             /* archive free */
extern void func_00169BC8(int id);                              /* fade off */
extern void func_00169BE0(const char *by, int id, int time);
extern void func_00169C48(int id, int time);
extern void hhTaskSleep(int n);
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void func_00105868(void);
extern char *func_00146F08(const char *name, int mode);
extern void func_0012E3C0();
extern void func_0012E168(int on);
extern void func_00184528(void);
extern void func_00184628(void);
extern void func_00184688(char *p);

int *func_00183378(int day, int kind, int prio);
void func_00183528(int *spr);
void func_00183588(int *spr);
int func_001835F8(int day);

/* Shows "Day N" for two seconds. */
void func_00183298(int day, int kind)
{
    int arc = func_001509E0("game/subtitle.har");
    int *spr = func_00183378(day, kind, 0x30);

    func_00183528(spr);
    func_00169BE0("DaysDisplayOpt", 4, 0x30);
    hhTaskSleep(120);
    func_00169C48(4, 0x30);
    func_00183588(spr);
    func_00150A50(arc);
    func_00169BC8(4);
}

int *func_00183338(int day, int prio)
{
    return func_00183378(day, func_001835F8(day), prio);
}

/* The sprites of "Day N"; kind 1 and 2 are special days. */
#line 59
#ifdef NON_MATCHING /* the -1 fill value is loaded before the loop counter */
int *func_00183378(int day, int kind, int prio)
{
    int d[2];
    char buf[64];
    int *ret = func_0014A420(12);
    int i, x;

    ASSERT(ret!=NULL);
    for (i = 2; i >= 0; i--)
        ret[i] = -1;
    if (kind == 2) {
        ret[0] = func_0014B898("day12", 0x4000, 0xB4, prio);
    } else if (kind == 1) {
        ret[0] = func_0014B898("day11", 0x4000, 0xB4, prio);
    } else {
        d[1] = day / 10 % 10;
        d[0] = day % 10;
        if (d[1]) {
            func_001BE248(buf, "day0%1d", d[1]);
            ret[1] = func_0014B898(buf, 0x9C, 0xB4, prio);
            x = func_0014B9D8(ret[1]) + 0x9C;
        } else {
            x = 0xB0;
        }
        func_001BE248(buf, "day0%1d", d[0]);
        ret[2] = func_0014B898(buf, x, 0xB4, prio);
        ret[0] = func_0014B898("day10", x + func_0014B9D8(ret[2]), 0xB4, prio);
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/daysdisp", func_00183378);
#endif

void func_00183528(int *spr)
{
    int i;

    for (i = 0; i < 3; i++)
        if (spr[i] != -1)
            func_0014B410(spr[i]);
}

void func_00183588(int *spr)
{
    int i;

    for (i = 0; i < 3; i++)
        if (spr[i] != -1)
            func_0014B988(spr[i]);
    func_0014A530(spr);
}

int func_001835F8(int day)
{
    if (day == 0x1000)
        return 2;
    return day == 1;
}

void func_00183618(const char *name)
{
    func_0012E3C0();
    func_00184528();
    func_00184688(func_00146F08(name, 0));
    func_00184628();
    func_0012E168(1);
}

int func_00183668(void)
{
    func_00105868();
    if (PAD_HOLD & 0x800)
        return 1;
    return 0;
}
