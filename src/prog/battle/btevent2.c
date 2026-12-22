#include "common.h"
#include "battle.h"

void func_battle_01F1E318(BtEnv *env)
{
    D_battle_01F790A0 = env;
    func_00182E78((GmEventArg *) D_battle_01F790B0, (int) func_battle_01F1F4C0);
}

__asm__(".align 3");

void func_battle_01F1E348(BtUnit *unit, int b, BtPos *pos)
{
    switch (b) {
    default:
        func_001051D0("btevent2.c", 0x88, "0");
    case 1:
        func_battle_01F1EB78(unit);
        return;
    case 3:
        func_battle_01F1EBB0((BtEvent2Info5 *) unit);
        return;
    case 4:
        func_battle_01F1EBE8((BtEvent2Info6 *) unit);
        return;
    case 2:
        func_battle_01F1EC20((BtEvent2Info7 *) unit);
        return;
    case 5:
        func_battle_01F1EC58((BtEvent2Info8 *) unit);
        return;
    case 6:
        if (!btFlagGet(unit->xAC->flag, 0)) {
            func_battle_01F1EC90((BtEvent2Info9 *) unit, (int) pos);
            return;
        }
        if (func_00159D20() == 4) {
            func_battle_01F1ECD0((BtEvent2Info10 *) unit, (int) pos);
        }
        break;
    }
}

void func_battle_01F1E480(BtUnit *unit, int b, BtPos *pos)
{
    func_battle_01F1F5A0(0);
    func_battle_01F1E348(unit, b, pos);
    func_battle_01F1F5A0(1);
}

void func_battle_01F1E4D8(BtUnit *unit)
{
    func_battle_01F1F5A0(0);
    func_battle_01F1F300(unit);
    func_battle_01F1F5A0(1);
}

void func_battle_01F1E510(int a)
{
    func_battle_01F1F2C8((BtEvent2Info18 *) a);
}

static inline int btIsId(BtUnit *u, int id)
{
    return u->x4 == id;
}
void func_battle_01F1E528(BtUnit *arg0, BtUnit *arg1, int arg2)
{
    if (arg0->x4 == 0xF) {
        if (btFlagGet(arg1->flag, 3)) {
            func_battle_01F1F0D8(arg1, arg2);
            return;
        }
        if (btFlagGet(arg1->flag, 6)) {
            func_battle_01F1F150((BtEvent2Info22 *) arg1, arg2);
            return;
        }
        if (arg1->x4 == 0x10) {
            func_battle_01F1F208((BtEvent2Info24 *) arg1, arg2);
            return;
        }
        if (arg1->x4 == 0x12) {
            func_battle_01F1F150((BtEvent2Info22 *) arg1, arg2);
            return;
        }
    } else if (arg1->x4 == 0xF) {
        if (btFlagGet(arg0->flag, 3)) {
            func_battle_01F1F0A0((BtEvent2Info20 *) arg0, arg2);
            return;
        }
        if (arg0->x4 == 0x13) {
            func_battle_01F1F110((BtEvent2Info21 *) arg0, arg2);
            return;
        }
        if (arg0->x4 == 0x10) {
            func_battle_01F1F1C8((BtEvent2Info23 *) arg0, arg2);
            return;
        }
    } else {
        if (btFlagGet(arg0->flag, 3)) {
            func_battle_01F1ED10((BtEvent2Info11 *) arg0, arg2);
            return;
        }
        if (btFlagGet(arg1->flag, 3)) {
            func_battle_01F1ED58((BtEvent2Info11 *) arg1, arg2);
            return;
        }
        if (arg0->x4 == 0x13) {
            if (btFlagGet(arg0->xAC->flag, 0)) {
                func_battle_01F1F238((BtEvent2Info25 *) arg0, arg2);
            } else {
                func_battle_01F1EDD0((BtEvent2Info13 *) arg0, arg2);
            }
            return;
        }
        if (btFlagGet(arg1->flag, 6)) {
            if (btFlagGet(arg0->xAC->flag, 0)) {
                func_battle_01F1F270((BtEvent2Info26 *) arg1, arg2);
            } else {
                func_battle_01F1EE18((BtEvent2Info14 *) arg1, arg2);
            }
            return;
        }
        if (arg0->x4 == 0x11) {
            func_battle_01F1EE58((BtEvent2Info15 *) arg0, arg2);
            return;
        }
        if (arg1->x4 == 0x11) {
            func_battle_01F1EE98((BtEvent2Info16 *) arg1, arg2);
            return;
        }
        if (arg1->x4 == 0x12) {
            func_battle_01F1F270((BtEvent2Info26 *) arg1, arg2);
            return;
        }
    }
    func_001433A8("unit:%s ,target:%s\n", func_battle_01F566B0(arg0->x4), func_battle_01F566B0(arg1->x4));
    func_001051D0("btevent2.c", 0x10B, "0");
}

void func_battle_01F1E7B0(BtUnit *unit, BtEvent2Info *self)
{
    if (unit->x4 == 0xF) {
        if (btFlagGet(&self->x14, 6)) {
            func_battle_01F1F190(self);
            return;
        }
    } else if (btFlagGet(&self->x14, 6)) {
        if (btFlagGet(unit->xAC->flag, 0)) {
            func_battle_01F1F2A0((BtEvent2Info27 *) self);
        } else {
            func_battle_01F1EED8(self);
        }
        return;
    } else if (self->x4 == 0x11) {
        func_battle_01F1EF10(self);
        return;
    }
    func_001051D0("btevent2.c", 0x128, "0");
}

void func_battle_01F1E858(BtUnit *unit, BtEvent2Info2 *self, int c)
{
    int f = btFlagGet(unit->flag, 23);
    btFlagOn(unit->flag, 23);
    if (!btFlagGet(unit->xAC->flag, 0) && btFlagGet(unit->flag, 4)) {
        func_battle_01F0FBD0(unit->xAC);
        func_battle_01F10460(unit->xAC);
        func_battle_01F1F5A0(0);
        func_battle_01F1EAC0(unit, self, f);
        if (self->x24 == 0) {
            if (!btFlagGet(unit->xAC->flag, 29)) {
                btFlagOn(unit->xAC->flag, 29);
                if (func_battle_01F44AB0() == 0 && func_battle_01F44BA8() == 0) {
                    func_battle_01F0E560(unit->xAC);
                    func_battle_01F3B7D8(unit, (int) unit->xAC, 0x3A);
                }
            }
            func_battle_01F1EB20();
        }
        func_battle_01F1F5A0(1);
        hhTaskSleep(2);
        func_battle_01F1C838(unit, unit->xAC);
        return;
    }
    func_battle_01F1EAC0(unit, self, f);
    if (self->x24 != 0) {
        return;
    }
    func_battle_01F1EB20();
}

void func_battle_01F1E9B8(int a)
{
    func_battle_01F1EB40((BtEvent2Info4 *) a);
}

void func_battle_01F1E9D0(BtUnit *unit)
{
    BtEnv *e = unit->xAC;
    if (btFlagGet(unit->flag, 32)) {
        return;
    }
    btFlagOn(unit->flag, 32);
    if (btFlagGet(e->flag, 0)) {
        return;
    }
    if (e->x0 == 2) {
        if (btFlagGet(e->flag, 32)) {
            return;
        }
        btFlagOn(e->flag, 32);
        func_battle_01F1F5A0(0);
        func_battle_01F1B8E0((int) e);
        func_battle_01F1F018((void *) unit);
        func_battle_01F1B8B8();
        func_battle_01F1F5A0(1);
    } else {
        func_battle_01F1F018((void *) unit);
    }
}

void func_battle_01F1EA90(int a)
{
    func_battle_01F1EF48((BtEvent2Info13 *) a);
}

void func_battle_01F1EAA8(int a)
{
    func_battle_01F1EF80((BtEvent2Info14 *) a);
}

void func_battle_01F1EAC0(BtUnit *unit, BtEvent2Info2 *self, int c)
{
    Event ev;
ev.x18 = unit->x4;
ev.x14 = unit->xC;
ev.x3C = unit->x24;
ev.x40 = self->x24;
ev.x10 = (c != 0) ? 0 : 0x13;
    func_battle_01F1F420(&ev, (self->x4 == 0xF) ? 0x2E : 0);
}

void func_battle_01F1EB20(void)
{
    char buf[128];
    func_battle_01F1F440(buf, 1);
}

void func_battle_01F1EB40(BtEvent2Info4 *self)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1F420(&ev, 2);
}

void func_battle_01F1EB78(BtUnit *unit)
{
    Event ev;

    ev.x18 = unit->x4;
    *(enum BtPid *) &ev.x14 = unit->xC;
    func_battle_01F1F420(&ev, 3);
}

void func_battle_01F1EBB0(BtEvent2Info5 *self)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1F420(&ev, 4);
}

void func_battle_01F1EBE8(BtEvent2Info6 *self)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1F420(&ev, 5);
}

void func_battle_01F1EC20(BtEvent2Info7 *self)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1F420(&ev, 6);
}

void func_battle_01F1EC58(BtEvent2Info8 *self)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1F420(&ev, 7);
}

void func_battle_01F1EC90(BtEvent2Info9 *self, int b)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1DDC0(&ev, (BtEvent2Info *) b);
    func_battle_01F1F420((Event *) &ev, 8);
}

void func_battle_01F1ECD0(BtEvent2Info10 *self, int b)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1DDC0(&ev, (BtEvent2Info *) b);
    func_battle_01F1F420((Event *) &ev, 0x30);
}

void func_battle_01F1ED10(BtEvent2Info11 *self, int b)
{
    Event ev;

    ev.x44 = b;
    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1EDA0(&ev, self, 0x26);
    func_battle_01F1F420((Event *) &ev, 9);
}

void func_battle_01F1ED58(BtEvent2Info11 *self, int b)
{
    Event ev;

    ev.x44 = b;
    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1EDA0(&ev, self, 0x27);
    func_battle_01F1F420((Event *) &ev, 0xA);
}

void func_battle_01F1EDA0(BtEvent2Info12 *self, BtUnit *unit, int c)
{
    self->x10 = btFlagGet(unit->flag, c) ? 0x10 : 0;
}

void func_battle_01F1EDD0(BtEvent2Info13 *self, int b)
{
    Event ev;

    ev.x44 = b;
    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1DDC0(&ev, (BtEvent2Info *) (self + 6));
    func_battle_01F1F420((Event *) &ev, 0xB);
}

void func_battle_01F1EE18(BtEvent2Info14 *self, int b)
{
    Event ev;

    ev.x44 = b;
    ev.x18 = self->x4;
    func_battle_01F1DDC0(&ev, (BtEvent2Info *) (self + 12));
    func_battle_01F1F420((Event *) &ev, 0xC);
}

void func_battle_01F1EE58(BtEvent2Info15 *self, int b)
{
    Event ev;

    ev.x44 = b;
    ev.x18 = self->x4;
    func_battle_01F1DDC0(&ev, (BtEvent2Info *) (self + 12));
    func_battle_01F1F420((Event *) &ev, 0xD);
}

void func_battle_01F1EE98(BtEvent2Info16 *self, int b)
{
    Event ev;

    ev.x44 = b;
    ev.x18 = self->x4;
    func_battle_01F1DDC0(&ev, (BtEvent2Info *) (self + 12));
    func_battle_01F1F420((Event *) &ev, 0xE);
}

void func_battle_01F1EED8(BtEvent2Info *self)
{
    Event ev;

    ev.x18 = self->x4;
    func_battle_01F1DDC0(&ev, self + 4);
    func_battle_01F1F420((Event *) &ev, 0xF);
}

void func_battle_01F1EF10(BtEvent2Info *self)
{
    Event ev;

    ev.x18 = self->x4;
    func_battle_01F1DDC0(&ev, self + 4);
    func_battle_01F1F420((Event *) &ev, 0x10);
}

void func_battle_01F1EF48(BtEvent2Info17 *self)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1F420(&ev, 0x11);
}

void func_battle_01F1EF80(BtEvent2Info18 *self)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1F420(&ev, 0x12);
}

void func_battle_01F1EFB8(BtUnit *unit)
{
    Event ev;

    ev.x18 = unit->x4;
    *(enum BtPid *) &ev.x14 = unit->xC;
    func_battle_01F1F420(&ev, 0x13);
}

void func_battle_01F1EFF0(BtUnit *unit)
{
    Event ev;

    ev.x18 = unit->x4;
    func_battle_01F1F420(&ev, 0x14);
}

void func_battle_01F1F018(BtUnit *unit)
{
    Event ev;
    ev.x18 = unit->x4;
    ev.x14 = unit->xC;
    func_battle_01F1F420(&ev, 0x15);
    btFlagOn((char *) unit->xAC + 4, 7);
}

void func_battle_01F1F068(BtEvent2Info19 *self)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1F420(&ev, 0x16);
}

void func_battle_01F1F0A0(BtUnit *unit, int b)
{
    Event ev;
    ev.x18 = unit->x4;
    ev.x14 = unit->xC;
    ev.x44 = b;
    func_battle_01F1F420(&ev, 0x1E);
}

void func_battle_01F1F0D8(BtUnit *unit, int b)
{
    Event ev;
    ev.x18 = unit->x4;
    ev.x14 = unit->xC;
    ev.x44 = b;
    func_battle_01F1F420(&ev, 0x1F);
}

void func_battle_01F1F110(BtEvent2Info21 *self, int b)
{
    Event ev;

    ev.x44 = b;
    ev.x18 = self->x4;
    func_battle_01F1DDC0(&ev, (BtEvent2Info *) (self + 12));
    func_battle_01F1F420((Event *) &ev, 0x20);
}

void func_battle_01F1F150(BtEvent2Info22 *self, int b)
{
    Event ev;

    ev.x44 = b;
    ev.x18 = self->x4;
    func_battle_01F1DDC0(&ev, (BtEvent2Info *) (self + 12));
    func_battle_01F1F420((Event *) &ev, 0x21);
}

void func_battle_01F1F190(BtEvent2Info *self)
{
    Event ev;

    ev.x18 = self->x4;
    func_battle_01F1DDC0(&ev, self + 4);
    func_battle_01F1F420((Event *) &ev, 0x22);
}

void func_battle_01F1F1C8(BtEvent2Info23 *self, int b)
{
    Event ev;

    ev.x44 = b;
    ev.x18 = self->x4;
    func_battle_01F1DDC0(&ev, (BtEvent2Info *) (self + 12));
    func_battle_01F1F420((Event *) &ev, 0x23);
}

void func_battle_01F1F208(BtEvent2Info24 *self, int b)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x44 = b;
    func_battle_01F1F420(&ev, 0x24);
}

void func_battle_01F1F238(BtUnit *unit, int b)
{
    Event ev;
    ev.x18 = unit->x4;
    ev.x14 = unit->xC;
    ev.x44 = b;
    func_battle_01F1F420(&ev, 0x25);
}

void func_battle_01F1F270(BtEvent2Info26 *self, int b)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x44 = b;
    func_battle_01F1F420(&ev, 0x26);
}

void func_battle_01F1F2A0(BtEvent2Info27 *self)
{
    Event ev;

    ev.x18 = self->x4;
    func_battle_01F1F420(&ev, 0x29);
}

void func_battle_01F1F2C8(BtEvent2Info28 *self)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1F420(&ev, 0x2B);
}

void func_battle_01F1F300(BtUnit *unit)
{
    Event ev;

    ev.x18 = unit->x4;
    *(enum BtPid *) &ev.x14 = unit->xC;
    func_battle_01F1F420(&ev, 0x2C);
}

void func_battle_01F1F338(BtUnit *unit)
{
    Event ev;

    ev.x18 = unit->x4;
    *(enum BtPid *) &ev.x14 = unit->xC;
    func_battle_01F1F420(&ev, 0x2D);
}

void func_battle_01F1F370(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    if (btFlagGet(unit->flag, 4)) {
        func_battle_01F1F5A0(0);
        func_battle_01F1B8E0((int) env);
        func_battle_01F1F3E8(unit);
        func_battle_01F1B8B8();
        func_battle_01F1F5A0(1);
        return;
    }
    func_battle_01F1F3E8(unit);
}

void func_battle_01F1F3E8(BtUnit *unit)
{
    Event ev;

    ev.x18 = unit->x4;
    *(enum BtPid *) &ev.x14 = unit->xC;
    func_battle_01F1F420(&ev, 0x2F);
}

void func_battle_01F1F420(int a, int b)
{
    D_battle_01F790A4 = 1;
    func_battle_01F1F440((Event *) a, b);
}

void func_battle_01F1F440(Event *ev, int b)
{
    char buf[32];
    BtWork *work;

    work = D_battle_01F790A0->x208;
    ev->xC = (int) D_battle_01F790B0;
    ev->x0 = 2;
    ev->x4 = b;
    if (work != NULL) {
        func_battle_01F35A30(ev, work);
    }
    D_battle_01F790FC = func_battle_01F1F5C8(b);
    func_battle_01F58F68(ev, buf);
}

void func_battle_01F1F4C0(BtEvent2Info29 *self, int b, int c, int d, int e)
{
    BtEnv *env;
    BtReport *report;
    int n;
    int n2;
    int n3;
    int n4;

    env = D_battle_01F790A0;
    report = env->x20C;
    n = self->x0;
    n2 = self->x4;
    n3 = self->x8;
    if (report != NULL) {
        if (D_battle_01F790A4 != 0) {
            D_battle_01F790A4 = 0;
            n4 = func_battle_01F4EA98(report, n, D_battle_01F790FC);
            D_battle_01F790A8 = n4;
            if (n4 != 0) {
                func_battle_01F4EC70(env->x20C, n3, (char *) n2);
            }
        } else if (D_battle_01F790A8 != 0) {
            func_battle_01F4EBC8(report, n);
            func_battle_01F4EC70(env->x20C, n3, (char *) n2);
        }
    }
}

void func_battle_01F1F5A0(int a)
{
    D_battle_01F790B0[0] = (a != 0) ? (int) func_battle_01F1F4C0 : 0;
}

int func_battle_01F1F5C8(int a)
{
    char *p;
    for (p = &D_battle_01F5D570; p < &D_battle_01F5D570 + 82; p += 2) {
        if (p[0] == a) {
            return p[1];
        }
    }
    return 0x63;
}

void func_battle_01F1F618(int a, int b)
{
    void *t;
    D_battle_01F63440->x208 = NULL;
    func_battle_01F1E318(D_battle_01F63440);
    D_battle_01F63440->x20C = func_battle_01F4E898();
    t = hhTaskMake(func_battle_01F1F910, 0xA);
    func_battle_01F1F680();
    hhTaskKill(t);
    func_battle_01F4E8C8((int) D_battle_01F63440->x20C);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C850);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C868);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C878);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C890);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C8B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C8D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C8F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C920);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C948);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C970);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C990);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C9B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C9E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CA08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CA30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CA48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CA60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CA78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CA88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CAB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CAD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CAF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CB18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CB40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CB68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CB90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CBB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CBE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CC08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CC20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CC38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CC50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CC70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CC88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CCA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CCB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CCD0);

struct Et { char *name; void (*f)(); int kind; };
struct EtT { struct Et e[37]; };
void func_battle_01F1F680(void)
{
    BtUnit a, b, c, d, e;
    int n;
    int cur = 0;
    int i, w;
    int k;
    w = func_0014DAB0(0x4000, 0x20, 0x14, 8, -1);
    for (i = 0; i < 37; i++) {
        func_0014DD50(w, ((struct Et *) D_battle_01F5D5C8)[i].name);
    }
loop:
    {
        void (*f)();
        func_0014E438(w);
        cur = func_0014DDF8(w, cur);
        func_0014E4A0(w);
        if (cur < 0) {
            goto end;
        }
        {
            k = ((struct EtT *) D_battle_01F5D5C8)->e[cur].kind;
            f = ((struct EtT *) D_battle_01F5D5C8)->e[cur].f;
            switch (k) {
            default:
                func_001051D0("btevent2.c", 0x510, "0");
            case 1:
                if (func_battle_01F1F940((BtEvent2Info30 *) &b) != 0 && func_battle_01F1FAD8(&b.x24) != 0 && func_battle_01F1FAD8(&a.x24) != 0) {
                    f(&b, &a);
                }
                break;
            case 3:
                if (func_battle_01F1F9A8((int) &b) != 0) {
                    f(&b, &b.x60);
                }
                break;
            case 0:
                f();
                break;
            case 2:
                if (func_battle_01F1F940((BtEvent2Info30 *) &b) != 0) {
                    f(&b);
                }
                break;
            case 8:
                if (((int (*)(int)) func_battle_01F1F9C8)((int) &d) != 0) {
                    f(&d);
                }
                break;
            case 9:
                if (func_battle_01F1FA08((int) &e) != 0) {
                    f(&e);
                }
                break;
            case 4:
                if (func_battle_01F1F940((BtEvent2Info30 *) &b) != 0 && func_battle_01F1FA28(&n) != 0) {
                    f(&b, n);
                }
                break;
            case 5:
                if (((int (*)(int)) func_battle_01F1F9E8)((int) &d) != 0 && func_battle_01F1FA28(&n) != 0) {
                    f(&d, n);
                }
                break;
            case 6:
                if (((int (*)(int)) func_battle_01F1F9C8)((int) &d) != 0 && func_battle_01F1FA28(&n) != 0) {
                    f(&d, n);
                }
                break;
            case 7:
                if (func_battle_01F1FA08((int) &e) != 0 && func_battle_01F1FA28(&n) != 0) {
                    f(&e, n);
                }
                break;
            case 10:
                c.x4 = 0x10;
                if (func_battle_01F1FA28(&n) != 0) {
                    f(&c, n);
                }
                break;
            }
        }
        goto loop;
    }
end:
    func_0014DC50(w);
}

void func_battle_01F1F910(void)
{
    while (1) {
        hhTaskTrans();
        func_battle_01F4ECF0(D_battle_01F790A0->x20C);
    }
}

int func_battle_01F1F940(BtEvent2Info30 *self)
{
    int n2;

    n2 = func_battle_01F426C8(D_battle_01F5D788, &self->x4, 0x4000, 0x20);
    if (n2 != 0) {
        self->xC = func_0015CCC0(self->x4);
    }
    return n2;
}

int func_battle_01F1F9A8(int a)
{
    return func_battle_01F1FB88((BtEvent2Info20 *) a, D_battle_01F5D7A0);
}

void func_battle_01F1F9C8(int a)
{
    func_battle_01F1FB88((BtEvent2Info20 *) a, D_battle_01F5D7B8);
}

void func_battle_01F1F9E8(int a)
{
    func_battle_01F1FB88((BtEvent2Info20 *) a, D_battle_01F5D7D0);
}

int func_battle_01F1FA08(int a)
{
    return func_battle_01F1FB88((BtEvent2Info20 *) a, D_battle_01F5D7D8);
}

int func_battle_01F1FA28(int *p)
{
    int f = func_0014F398(0x4000, 0x20);
    int r;
    if (*p <= 0) {
        *p = 1;
    }
    if (*p > 1000) {
        *p = 1000;
    }
    func_0014F638(f, *p);
    func_0014F5E8(f, 1);
    func_0014F610(f, 1000);
    r = func_0014F758(f);
    func_0014F500(f);
    if (r < 0) {
        return 0;
    }
    *p = r;
    return 1;
}

int func_battle_01F1FAD8(short *p)
{
    int f = func_0014F398(0x4000, 0x20);
    if (*p < 0) {
        *p = 0;
    }
    if (*p > 100) {
        *p = 100;
    }
    func_0014F638(f, *p);
    func_0014F5E8(f, 0);
    func_0014F610(f, 100);
    *p = func_0014F758(f);
    func_0014F500(f);
    return 1;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD58);

int func_battle_01F1FB88(BtUnit *arg0, int *arg1)
{
    int n;
    int cur = 0, k = 0;
    struct Il { int v[1]; };
    int w, x, z;
    int *p;
    for (n = 0; arg1[n] != 0; n++) {
        k = arg1[n] == arg0->x4 ? n : k;
    }
    x = arg0->x60.x / 3.2f;
    if (x < 0) {
        x = 0;
    }
    if (x >= 8) {
        x = 7;
    }
    z = 15 - (int) (arg0->x60.z / 2.7999998f);
    if (z <= 0) {
        z = 1;
    }
    if (z >= 16) {
        z = 15;
    }
    w = func_0014DAB0(0x4000, 0x20, 0xA, 4, -1);
loop:
    p = (int *) (k * 4 + (int) arg1);
    func_0014E3C0(w);
    func_0014DD50(w, "●決定");
    func_0014DD50(w, "UNIT :%s", func_battle_01F566B0(*p));
    func_0014DD50(w, "AREA1:%s", D_battle_01F5D7E0[x]);
    func_0014DD50(w, "AREA2:%s", func_001527C8(z));
    cur = func_0014DDF8(w, cur);
    switch (cur) {
    case 0:
        arg0->x4 = *p;
        arg0->x60.x = x * 3.2f;
        arg0->x60.z = (16 - z) * 2.7999998f;
        break;
    case 1:
        if (++k >= n) {
            k = 0;
        }
        goto loop;
    case 2:
        if (++x >= 8) {
            x = 0;
        }
        goto loop;
    case 3:
        if (++z >= 16) {
            z = 1;
        }
        goto loop;
    }
    func_0014DC50(w);
    return cur == 0;
}
