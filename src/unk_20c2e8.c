#include "common.h"

/* unk_20c2e8: monthly salaries, game counters, person predicates and the weighted pick
 * table's removal. */

typedef struct Salary {
    unsigned char kind;             /* 1: paid to the person, 2: sets the payday flags */
    unsigned char day;              /* payday */
    unsigned char tax;              /* pays a sixtieth back */
    unsigned char pad;
    int salary;
} Salary;

typedef struct GameCount {
    int x0;
    int n[1];
} GameCount;

typedef struct PickEntry {
    unsigned short k;
    unsigned short w;
} PickEntry;

typedef struct PickTable {
    PickEntry e[64];
    int n;                          /* +0x100 */
    int total;                      /* +0x104 */
    int mode;                       /* +0x108 */
} PickTable;

extern Salary D_001DD640[17];
extern GameCount D_0038C088;
extern PickTable D_0031C310;

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_0015B000(void);                                 /* day */
extern int func_0015B040(void);                                 /* month */
extern int func_0015B060(void);                                 /* year */
extern int func_0015B198(void (*fn)(void), unsigned int period, unsigned int start, unsigned int mask);
extern int func_00159D20(void);                                 /* the stat player */
extern int func_001583A0(int cid);
extern void func_00164C18(int id, int on);                      /* game flag */
extern int func_00164CA0(int id);
extern int func_001657F0(int id);                               /* cpmoney: money */
extern void func_00165850(int id, int delta);                   /* cpmoney: earn */
extern void func_00165888(int id, int delta);                   /* cpmoney: pay */
extern int func_00166B80(int cid);                              /* cpstate */
extern int func_00166BC8(int cid);
extern int func_00166C10(int cid);
extern int func_00166C90(int cid);
extern int func_001677C8(int cid);                              /* cpflag: bits */
extern void func_00167B88(int cid);                             /* cpreport: pay debts */

int func_00167E10(int cid);

void func_00167C10(int day)
{
    int cid, pay;

    func_001433A8("gmSalaryUpdate: date:[%04d/%02d/%02d]\n", func_0015B060(), func_0015B040(), func_0015B000());
    for (cid = 1; cid < 17; cid++) {
        func_001433A8("[%2d]:(%8d)->", cid, func_001657F0(cid));
        if (func_00166C10(cid)) {
            pay = func_00167E10(cid);
            if (day == D_001DD640[cid].day) {
                if (D_001DD640[cid].kind == 1) {
                    func_00165850(cid, pay);
                    func_00159D20();
                    if (cid == 4)
                        func_00167B88(4);
                }
                if (D_001DD640[cid].kind == 2) {
                    if (cid == 1)
                        func_00164C18(0xA15, 1);
                    if (cid == 2)
                        func_00164C18(0xA16, 1);
                }
            }
            if (cid != func_00159D20() && D_001DD640[cid].tax)
                func_00165888(cid, pay / 60);
        }
        func_001433A8("(%8d)\n", func_001657F0(cid));
    }
}

void func_00167DC0(void)
{
    func_00167C10(func_0015B000());
}

void func_00167DE0(void)
{
    func_0015B198(func_00167DC0, 0x5A0, 0, 1);
}

void func_00167E08(void)
{
}

int func_00167E10(int cid)
{
    int pay = D_001DD640[cid].salary;

    if (func_00164CA0(0xA01)) {
        switch (cid) {
        case 1:
            pay += 1000;
            break;
        case 2:
            pay += 1000;
            break;
        case 4:
            pay += 40000;
            break;
        }
    }
    return pay;
}

void func_00167EA0(void)
{
    func_00167C10(func_0015B000());
}

GameCount *func_00167EC0(void)
{
    return &D_0038C088;
}

void func_00167ED0(void)
{
}

void func_00167ED8(void)
{
}

int func_00167EE0(void)
{
    return func_00167EC0()->x0;
}

void func_00167F00(int v)
{
    func_00167EC0()->x0 = v;
}

int func_00167F28(int k)
{
    return func_00167EC0()->n[k];
}

void func_00167F58(int k, int v)
{
    func_00167EC0()->n[k] += v;
}

int func_00167FA0(int cid)
{
    return func_00166C10(cid);
}

int func_00167FB8(int cid)
{
    return func_00166C90(cid);
}

int func_00167FD0(int cid)
{
    return func_00166B80(cid) == 0;
}

int func_00167FF0(int cid)
{
    return func_00166B80(cid) == 1;
}

int func_00168018(int cid)
{
    return func_00166B80(cid) == 2;
}

int func_00168040(int cid)
{
    return func_00166B80(cid) == 3;
}

int func_00168068(int cid)
{
    return func_00166B80(cid) == 4;
}

int func_00168090(int cid)
{
    if (cid == 1)
        return 1;
    if (cid == 2)
        return 1;
    if (cid == 3)
        return 1;
    if (cid == 12)
        return 1;
    if (cid == 13)
        return 1;
    if (cid == 14)
        return 1;
    return cid == 15;
}

int func_001680D8(int cid)
{
    return func_00168090(cid) == 0;
}

#ifdef NON_MATCHING /* gcc cross-jumps the two flag-check cases into one call; the original keeps them apart */
int func_001680F8(int cid)
{
    switch (cid) {
    case 1:
    case 2:
    case 3:
        return 1;
    case 13:
        if (func_00164CA0(0xA09))
            return 1;
        return 0;
    case 15:
        if (func_00164CA0(0xA0A))
            return 1;
        return 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_20c2e8", func_001680F8);
#endif

int func_00168178(int a, int b)
{
    volatile int v = func_001583A0(a);

    return v != func_001583A0(b);
}

int func_001681B8(int a, int b)
{
    if (a == 1 && b == 5)
        return 1;
    if (a == 5 && b == 1)
        return 1;
    return 0;
}

int func_001681F8(int cid)
{
    if (func_00166B80(cid) != 4)
        return 0;
    return func_00166BC8(cid) == 1;
}

int func_00168240(int a, int b)
{
    int kind;

    switch (a) {
    case 4:
    case 7:
        kind = 1;
        break;
    case 8:
    case 9:
    case 10:
        kind = 2;
        break;
    default:
        kind = 0;
        break;
    }
    if (kind == 1 && b < 7 && b >= 5)
        return 1;
    if (kind == 2 && b < 8 && b >= 4)
        return 1;
    return 0;
}

int func_001682D0(int cid, int k)
{
    return (func_001677C8(cid) >> k) & 1;
}

int func_00168300(int a, int b, int k)
{
    return ((func_001677C8(a) & func_001677C8(b)) >> k) & 1;
}

void func_00168350(int i)
{
    int j;

    D_0031C310.total -= D_0031C310.e[i].w;
    for (j = i; j < D_0031C310.n; j++)
        __builtin_memcpy(&D_0031C310.e[j], &D_0031C310.e[j + 1], sizeof(PickEntry));
    D_0031C310.n--;
}

void func_001683C8(int mode)
{
    func_001BD148(&D_0031C310, 0, sizeof(D_0031C310));
    D_0031C310.mode = mode;
}
