#include "common.h"
#include "battle.h"

static inline int onF(int v, int z)
{
    return v != z;
}
void func_battle_01F28BF8(BtDemotInfo *arg0, BtEnv *arg1)
{
    int on, kind, r, m;
    *(int *) &arg0->x2C = *(int *) &arg1->x208->x12C;
    func_battle_01F29190((int *) &arg0->xC);
    func_battle_01F29190((int *) &arg0->x10);
    func_battle_01F291D8(arg0);
    on = btFlagGet(arg1->flag, 1);
    if (on) {
        func_battle_01F0E5F8(arg1, 0xF);
        func_battle_01F0CAC0(arg1, 0);
    }
    hhTaskSleep(4);
    kind = 0;
    if (*(int *) &arg0->x18 == 2) {
        kind = 1;
    }
    if (func_battle_01F44C50()) {
        kind = 2;
    }
    r = func_battle_01F28F28(*(int *) &arg0->x0);
    if (r) {
        func_battle_01F50768();
    } else {
        func_battle_01F4FF60(kind, *(int *) &arg0->x1C, *(int *) &arg0->x20);
        func_battle_01F4FF90(0);
    }
    hhTaskTrans();
    {
        int f = *(int *) ((char *) arg1 + 0x230);
        *(int *) &arg0->x30 |= f;
    }
    func_battle_01F24FE8(arg0);
    if (!r) {
        func_battle_01F4FF90(1);
    }
    if (!func_battle_01F28E00(arg0)) {
        func_battle_01F26C30(arg0);
        while (func_battle_01F28358()) {
            hhTaskTrans();
            if (func_battle_01F3E868()) {
                func_battle_01F28A40();
                break;
            }
        }
        func_battle_01F259B8();
    }
    if (*(int *) &arg0->x30 != 0) {
        func_0017A0E0();
    }
    if (r) {
        func_battle_01F507A8();
    } else {
        func_battle_01F4FFB0();
    }
    hhTaskSleep(4);
    if (on) {
        func_battle_01F0CAC0(arg1, 1);
        m = 0xF;
        if (*(int *) &arg1->x218 != 0) {
            m &= ~4;
        }
        if (onF(btFlagGet(arg1->flag, 36), 0)) {
            m &= ~6;
        }
        func_battle_01F0E768(arg1, m);
    }
}

int func_battle_01F28E00(BtDemotInfo *self)
{
    char *t;
    int i;
    int r;
    switch (self->x0) {
    case 0x7E:
        t = (char *) &D_battle_01F60518;
        break;
    case 0x7F:
        t = (char *) &D_battle_01F6051B;
        break;
    case 0x80:
        t = (char *) &D_battle_01F6051E;
        break;
    case 0x81:
        t = (char *) &D_battle_01F60521;
        break;
    default:
        return 0;
    }
    r = 0;
    for (i = 0; i < 3; i++) {
        self->x0 = t[i];
        func_battle_01F26C30(self);
        while (func_battle_01F28358() != 0) {
            hhTaskTrans();
            if (func_battle_01F3E868() != 0) {
                r = 1;
                func_battle_01F28A40();
                break;
            }
        }
        func_battle_01F259B8();
        if (r != 0) {
            break;
        }
    }
    return 1;
}

int func_battle_01F28F28(int a)
{
    switch (a) {
    case 0xF:
    case 0x14:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x39:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x52:
        return 1;
    default:
        return 0;
    }
}

int func_battle_01F28F60(void)
{
    char buf[32];
    int n2;

    if (func_battle_01F44AB0() != 0) {
        return 2;
    }
    if (func_battle_01F44BA8() != 0) {
        return 0;
    }
    if (func_battle_01F44AF0() != 0) {
        return 2;
    }
    func_0015AE90(buf);
    n2 = func_battle_01F28FE0((BtDemoskInfo *) buf);
    if (func_battle_01F44C78() != 0) {
        n2 = (n2 == 0) ? 1 : n2;
    }
    return n2;
}

int func_battle_01F28FE0(BtDemoskInfo *self)
{
    if (func_battle_01F29060(self, 5, 0x1E) >= 0) {
        if (func_battle_01F29060(self, 0x11, 0) < 0) {
            return 0;
        }
        if (func_battle_01F29060(self, 0x13, 0x1E) < 0) {
            return 1;
        }
        goto block_7;
    }
block_7:
    return 2;
}

int func_battle_01F29060(BtDemoskInfo *self, int b, int c)
{
    if (self->xC < b)
        return -1;
    if (self->xC > b)
        return 1;
    if (self->x10 < c)
        return -1;
    return self->x10 > c;
}

void func_battle_01F290A0(int a)
{
    int d[8];
    func_0015AE90((GmDate *) d);
    switch (a) {
    default:
        func_001051D0("btdemom.c", 0x130, "0");
    case 0:
        d[3] = 0xD;
        break;
    case 1:
        d[3] = 0x11;
        break;
    case 2:
        d[3] = 0x14;
        break;
    }
    func_0015AEC0((GmDate *) d);
}

int func_battle_01F29128(BtUnit *unit)
{
    int n = unit->x60.z / 0.1f;
    BtWork *w = unit->xAC->x208;
    int r = 2;
    if (w->xDC != &w->x104) {
        r = n < w->xDC->xE * 2 / 3;
    }
    return r;
}

void func_battle_01F29190(int *p)
{
    if ((*p == 2) && (func_00164CA0(0xA25) != 0)) {
        *p = 0x24;
    }
}

void func_battle_01F291D8(BtDemotInfo *self)
{
    if (self->x0 == 0x31) {
        self->x8 = 0;
    }
}

__asm__(".align 3");

int func_battle_01F291F0(BtDemoskInfo2 *self, BtUnit *unit)
{
    if (btFlagGet(unit->flag, 9)) {
        switch (self->x0) {
        case 2:
            self->x0 = 0x1B;
            break;
        case 3:
            self->x0 = 0x1C;
            break;
        case 4:
            self->x0 = 0x1A;
            break;
        case 5:
            self->x0 = 0x1D;
            break;
        default:
            func_001433A8("暴走中につき、デモ(%s)スキップ\n", func_battle_01F56410(self->x0));
            return 1;
        case 48:
            break;
        }
    }
    return 0;
}

int func_battle_01F292A0(BtDemoskInfo2 *self, BtUnit *unit)
{
    if (btFlagGet(unit->flag, 8)) {
        self->x28 = 1;
        switch (self->x0) {
        case 2:
            self->x0 = 0x1B;
            break;
        case 3:
            self->x0 = 0x1C;
            break;
        case 4:
            self->x0 = 0x1D;
            break;
        case 5:
            self->x0 = 0x1A;
            break;
        default:
            func_001433A8("ダミープラグ中につき、デモ(%s)スキップ\n", func_battle_01F56410(self->x0));
            return 1;
        case 48:
            break;
        }
    }
    return 0;
}
