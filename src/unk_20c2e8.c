#include "common.h"

/* unk_20c2e8: monthly salaries (gmSalaryUpdate). */

typedef struct Salary {
    unsigned char kind;             /* 1: paid to the person, 2: sets the payday flags */
    unsigned char day;              /* payday */
    unsigned char tax;              /* pays a sixtieth back */
    unsigned char pad;
    int salary;
} Salary;

extern Salary D_001DD640[17];

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern int func_0015B000(void);                                 /* day */
extern int func_0015B040(void);                                 /* month */
extern int func_0015B060(void);                                 /* year */
extern int func_0015B198(void (*fn)(void), unsigned int period, unsigned int start, unsigned int mask);
extern int func_00159D20(void);                                 /* the stat player */
extern void func_00164C18(int id, int on);                      /* game flag */
extern int func_00164CA0(int id);
extern int func_001657F0(int id);                               /* cpmoney: money */
extern void func_00165850(int id, int delta);                   /* cpmoney: earn */
extern void func_00165888(int id, int delta);                   /* cpmoney: pay */
extern int func_00166C10(int cid);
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
