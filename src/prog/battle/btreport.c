#include "common.h"
#include "battle.h"

BtReport *func_battle_01F4E898(void)
{
    func_battle_01F4E8E0(D_battle_01FE1820);
    return D_battle_01FE1820;
}

void func_battle_01F4E8C8(int a)
{
    func_battle_01F4E998((BtReportInfo *) a);
}

void func_battle_01F4E8E0(BtReport *report)
{
    report->x14 = func_0014C5D0(0, 0, 1, 1, -1);
    report->x18 = func_0014CFB0(0x6A, 0x135, 0x11, 3, -1);
    report->x1C = -1;
    func_0014C2F0(report->x14, 0x10, 0x134);
    func_0014C408(report->x14, 0x1E0, 0x48);
    report->x58 = D_battle_01FE18A8;
    report->x5C = (int) D_battle_01FE18A8;
    report->x4 = 1;
    report->x0 |= 2;
    report->x8 = 0;
    report->x20 = 0;
    report->x24 = 0;
    report->xC = 0;
    func_battle_01F4EB80(report);
}

void func_battle_01F4E998(BtReportInfo *self)
{
    int n;

    func_0014C610(self->x14);
    func_0014D0A0(self->x18);
    n = self->x1C;
    if (n >= 0) {
        func_0014B988(n);
        self->x1C = -1;
    }
}

void func_battle_01F4E9E8(BtReport *report, int b)
{
    int n;
    char n2;

    if (b != 0) {
        report->x0 |= 8;
    } else {
        report->x0 &= ~0x8;
    }
    func_0014C2F0(report->x14, 0x10, (b != 0) ? 0x42 : 0x134);
    func_0014CEB8(report->x18, 0x6A, (b != 0) ? 0x43 : 0x135);
    n = report->x1C;
    if (n >= 0) {
        func_0014B5A0(n, 0x10, (b != 0) ? 0x24 : 0x116);
    }
}

int func_battle_01F4EA98(BtReport *report, int b, int c)
{
    if (btFlagGet(&report->x0, 0) && c >= report->x80) {
        return 0;
    }
    switch (report->x4) {
    case 2:
        return 0;
    case 3:
        report->x7C = func_00141DA0(0);
    case 4:
        report->x4 = 0;
        break;
    case 5:
        report->x4 = 1;
        break;
    case 0:
    case 1:
        break;
    }
    report->x80 = c;
    report->x20 = 0;
    report->x24 = 0;
    report->x10 = b;
    func_battle_01F4F2F0(report, b);
    func_0014D1B8(report->x18);
    btFlagOn(&report->x0, 0);
    btFlagOn(&report->x0, 2);
    func_battle_01F4F270(report);
    return 1;
}

void func_battle_01F4EB80(BtReport *report)
{
    func_001433A8("btReportClose()\n");
    func_battle_01F4F1A0(report);
    report->x0 = (unsigned char) report->x0 & 0xFA;
    func_battle_01F4F270(report);
}

void func_battle_01F4EBC8(BtReport *report, int b)
{
    report->x10 = b;
}

void func_battle_01F4EBD0(BtReport *report, int b)
{
    if (b == 0) {
        func_battle_01F4F1A0(report);
    }
    btFlagSet((char *) &report->x0, 1, b);
    func_battle_01F4F270(report);
}

void func_battle_01F4EC28(BtReport *report, int b)
{
    char n;

    if (b != 0) {
        report->x0 |= 4;
    } else {
        report->x0 &= ~0x4;
    }
    func_battle_01F4F270(report);
}

void func_battle_01F4EC58(int a)
{
    func_battle_01F4F1A0((BtReport *) a);
}

void func_battle_01F4EC70(BtReport *report, int b, char *fmt, ...)
{
    hh_va_list ap;
    __builtin_stdarg_start(ap, fmt);
    func_battle_01F4ECC0(report, b, (int) fmt, (int) ap);
}

void func_battle_01F4ECC0(BtReport *report, int b, int c, int d)
{
    switch (report->x4) {
    case 0:
    case 1:
        func_battle_01F4F390(report, b, (char *) c, d);
        break;
    }
}

void func_battle_01F4ECF0(BtReport *report)
{
    int n;
    char n2;

    n2 = report->x0;
    if ((n2 & 1) && (n2 & 2)) {
        n = report->x4;
        switch ((unsigned int) n) {
        default:
            func_001051D0("btreport.c", 0x14B, "0");
        case 0:
            func_battle_01F4EDE0(report);
            return;
        case 1:
            func_battle_01F4EE50(report);
            return;
        case 2:
            func_battle_01F4EF58((BtReportInfo2 *) report);
            return;
        case 3:
            func_battle_01F4EFD0((BtReportInfo2 *) report);
            return;
        case 4:
            func_battle_01F4F050(report);
            return;
        case 5:
            func_battle_01F4F160(report);
            break;
        }
    }
}

void func_battle_01F4EDE0(BtReport *report)
{
    int n;
    int n2;

    n = report->x7C;
    if ((n == 4) || (n2 = func_00141DA0(n), report->x7C = n2, (n2 == 4))) {
        report->x4 = 1;
        func_battle_01F4EE50(report);
    }
}

struct Rp { int x0, x4, x8, xC; int p10[2]; int x18, x1C; int x20, x24; char *x28[4]; int x38[4]; int x48[4]; int x58, x5C; int x60, x64; char *x68; int x6C, x70, x74, x78, x7C; };
void func_battle_01F4EE50(BtReport *arg0)
{
    struct Rp *r = (struct Rp *) arg0;
    int a, c, i;
    char *b;
    i = r->x20;
    if (i < r->x24) {
        c = r->x38[i];
        a = r->x48[i];
        r->x20++;
        b = r->x28[i];
        func_battle_01F4F2F0(arg0, c);
        func_0014D1B8(r->x18);
        if (func_00161748(a) != 0 && (r->x60 = func_00182FC0(a)) > 0) {
            r->x68 = b;
            r->x6C = (int) func_001BE7EC(b);
            r->x78 = a;
            r->x64 = 0;
            r->x70 = 0;
            r->x7C = func_00141BA0(a, 0);
            r->x4 = 2;
        } else {
            func_0014D1F8(r->x18, b);
            r->x8 = 0xB4;
            r->x4 = 5;
        }
    } else {
        func_battle_01F4EB80(arg0);
    }
}

void func_battle_01F4EF58(BtReportInfo2 *self)
{
    int n;
    int n2;

    n = self->x7C;
    if ((n == 4) || (n2 = func_00141BA0(self->x78, n), self->x7C = n2, (n2 == 4))) {
        self->x74 = D_001D3A3C;
        self->x4 = 3;
        func_battle_01F4EFD0(self);
    }
}

void func_battle_01F4EFD0(BtReportInfo2 *self)
{
    int n;
    int n2;
    int n3;

    n = D_001D3A3C;
    n2 = self->x64 + (n - self->x74);
    self->x74 = n;
    self->x64 = n2;
    if (n2 < self->x60) {
        func_battle_01F4F0C8(self, self->x6C);
        return;
    }
    func_battle_01F4F0C8(self, self->x6C);
    n3 = func_00141DA0(0);
    self->x7C = n3;
    self->x4 = 4;
}

void func_battle_01F4F050(BtReport *report)
{
    int n;
    int n2;

    n = report->x7C;
    if ((n == 4) || (n2 = func_00141DA0(n), report->x7C = n2, (n2 == 4))) {
        report->x8 = 0x14;
        report->x4 = 5;
        func_battle_01F4F160(report);
    }
}

void func_battle_01F4F0C8(BtReportInfo2 *self, int b)
{
    int i = self->x70;
    int c;
    while (i < b) {
        c = ((char *) self->x68)[i];
        if (c == 0) {
            break;
        }
        i++;
        if (func_00142B08((unsigned char) c) != 0) {
            c = (c << 8) + ((unsigned char *) self->x68)[i++];
        }
#ifdef EVA2_DESKTOP
        if (c != '\n') {
            extern const unsigned char *desktop_text_ahead;
            desktop_text_ahead = (unsigned char *) self->x68 + i;
        }
#endif
        func_0014D690(self->x18, c);
    }
    self->x70 = i;
}

void func_battle_01F4F160(BtReport *report)
{
    int n;
    int n2;

    n = report->x8;
    n2 = n - 1;
    if ((n == 0) || (report->x8 = n2, (n2 == 0))) {
        func_battle_01F4EE50(report);
    }
}

void func_battle_01F4F1A0(BtReport *report)
{
    if (!btFlagGet(&report->x0, 0)) {
        return;
    }
    switch (report->x4) {
    case 1:
        return;
    case 2:
        func_00141CF0(report->x7C);
        break;
    case 3:
        report->x7C = func_00141DA0(0);
    case 4:
        while (report->x7C != 4) {
            report->x7C = func_00141DA0(report->x7C);
            hhTaskTrans();
        }
        break;
    case 5:
        return;
    }
    func_battle_01F4F0C8((BtReportInfo2 *) report, report->x6C);
    report->x8 = 0x14;
    report->x4 = 5;
}

void func_battle_01F4F270(BtReport *report)
{
    char n;

    n = report->x0;
    if ((n & 1) && (btBit(n, 2)) && (n & 4)) {
        func_0014C868(report->x14);
        func_0014D128(report->x18);
        func_0014B410(report->x1C);
        return;
    }
    func_0014C8C0(report->x14);
    func_0014D170(report->x18);
    func_0014B458(report->x1C);
}

void func_battle_01F4F2F0(BtReport *report, int b)
{
    int n;

    if (report->xC == b) {
        return;
    }
    n = report->x1C;
    report->xC = b;
    if (n >= 0) {
        func_0014B988(n);
        report->x1C = -1;
    }
    report->x1C = func_0014B898(func_00161788(b), 0x10, btFlagGet(&report->x0, 3) ? 0x24 : 0x116, 8);
    func_battle_01F4F270(report);
}

struct Rf00 { int x0[2]; int x8, xC; void * cur; int x14[4]; int n; char *mes[4]; void * c[4]; int kind[4]; char *top, *p; };
void func_battle_01F4F390(BtReport *arg0, int arg1, char *arg2, int arg3)
{
    char *p;
    int c, n;
    if (((struct Rf00 *) arg0)->p - ((struct Rf00 *) arg0)->top >= 0x400) {
        ((struct Rf00 *) arg0)->p = ((struct Rf00 *) arg0)->top;
    }
    p = ((struct Rf00 *) arg0)->p;
    ((struct Rf00 *) arg0)->p += func_001C0FC8(p, arg2, (void *) arg3) + 1;
    if (((struct Rf00 *) arg0)->n >= 4) {
        func_001433A8("%s\n", p);
    }
    if (((struct Rf00 *) arg0)->n >= 4) {
        func_001051D0("btreport.c", 0x26A, "rep->mes_num<btREPORT_MES_SIZE");
    }
    n = ((struct Rf00 *) arg0)->n;
    ((struct Rf00 *) arg0)->mes[n] = p;
    ((struct Rf00 *) arg0)->c[n] = ((struct Rf00 *) arg0)->cur;
    ((struct Rf00 *) arg0)->kind[n] = (int) arg1;
    if (arg1 != 0) {
        arg1++;
    }
    ((struct Rf00 *) arg0)->n++;
    while ((c = func_battle_01F4F548((void *) &p)) != 0) {
        if (c == 0x246E) {
            p[-2] = 0;
            if (((struct Rf00 *) arg0)->n >= 4) {
                func_001051D0("btreport.c", 0x275, "rep->mes_num<btREPORT_MES_SIZE");
            }
            if (*p == '\n') {
                p++;
            }
            n = ((struct Rf00 *) arg0)->n;
            ((struct Rf00 *) arg0)->mes[n] = p;
            ((struct Rf00 *) arg0)->c[n] = ((struct Rf00 *) arg0)->cur;
            ((struct Rf00 *) arg0)->kind[n] = (int) arg1;
            if (arg1 != 0) {
                arg1++;
            }
            ((struct Rf00 *) arg0)->n++;
        }
    }
}

int func_battle_01F4F548(unsigned char **p2)
{
    unsigned char *p = *p2;
    int c = *p++;
    if ((c >= 0x81 && c < 0xA0) || c >= 0xE0) {
        c = (c << 8) + *p++;
    } else if (c == '$') {
        if (*p == 'n') {
            c = (c << 8) + *p++;
        }
    }
    *p2 = p;
    return c;
}

void func_battle_01F4F5B0(BtReportInfo3 *self)
{
    struct Rp { char flag[8]; int n, now, cur, win, str, spr, mnow, mnum; char *s[4]; int cid[8]; void *x58, *x5C; } *s = (struct Rp *) self;
    int i;
    func_001433A8("---------btReportDump(rep:%p)\n", s);
    if (btFlagGet(s->flag, 1)) {
        func_001433A8("enable\n");
    }
    if (btFlagGet(s->flag, 0)) {
        func_001433A8("open\n");
    }
    func_001433A8("count : %d\n", s->n);
    func_001433A8("cid_now:%d\n", s->now);
    func_001433A8("cid_cur:%d\n", s->cur);
    func_001433A8("win    :%d\n", s->win);
    func_001433A8("str    :%d\n", s->str);
    func_001433A8("spr    :%d\n", s->spr);
    func_001433A8("mes_now:%d\n", s->mnow);
    func_001433A8("mes_num:%d\n", s->mnum);
    for (i = 0; i < s->mnum; i++) {
        func_001433A8("mes[%d]:cid:%d,%s\n", i, s->cid[i], s->s[i]);
    }
    func_001433A8("buf   :%p\n", s->x58);
    func_001433A8("buf_ptr:%p\n", s->x5C);
}
