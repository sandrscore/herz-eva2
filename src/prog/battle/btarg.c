#include "common.h"
#include "battle.h"

void func_battle_01F447A0(void)
{
    int *ptr;
    int n;
    int n2;

    ptr = D_battle_01F63208;
    n2 = 0x27;
    do {
        n = *ptr;
        ptr += 1;
        n2 -= 1;
        func_battle_01F582C8(0, (BtImInfo *) n);
    } while (n2 >= 0);
}

void func_battle_01F447F0(void)
{
    int i = 0;
loop:
    i = func_0015B4F8((GmMenuItem *) D_battle_01F632A8, 2, 0x4000, 0x4000, i);
    if (i >= 0) {
        D_battle_01F632A8[i].x4();
        goto loop;
    }
}

void func_battle_01F44868(BtMainInfo *self)
{
    int n;
    D_battle_01FBED3C = self;
    func_battle_01F44A30((BtArgInfo *) &self->x44);
    switch (func_battle_01F449A0()) {
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xF:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
        break;
    default:
        func_001051D0("btarg.c", 0x27, "0");
        break;
    }
    D_battle_01FBED3C->xD = 0;
    n = D_battle_01FBED3C->x4C;
    if (func_battle_01F42E58(n) != 0) {
        if (n < 1) {
            n = 1;
        }
        if (n > 17) {
            n = 17;
        }
        D_battle_01FBED3C->x4C = n;
    }
    if (func_0015C948() - 1 >= 9) {
        func_00164C18(0xA24, 1);
    }
}

int func_battle_01F44958(void)
{
    int n2;

    n2 = D_battle_01FBED3C->x4C;
    func_battle_01F42E58(n2);
    return n2;
}

int func_battle_01F44990(void)
{
    return D_battle_01FBED3C->x48;
}

int func_battle_01F449A0(void)
{
    return D_battle_01FBED3C->x44;
}

int func_battle_01F449B0(int a)
{
    if ((unsigned int) a >= 2U) {
        func_001051D0("btarg.c", 0x7C, "index>=0 && index<2");
    }
    return *(int *) ((char *) ((BtMainInfo *) ((char *) D_battle_01FBED3C + (a * 4))) + 0x50);
}

void func_battle_01F44A08(int a)
{
    D_battle_01FBED3C->x44 = a;
}

void func_battle_01F44A18(int a)
{
    D_battle_01FBED3C->x4C = a + 1;
}

void func_battle_01F44A30(BtArgInfo *self)
{
    func_001433A8("btArgDump(%p)\n", self);
    func_001433A8("battle_id:$%x\n", self->x0);
    func_001433A8("variation:$%x\n", self->x4);
    func_001433A8("angel_number:%d\n", self->x8);
    func_001433A8("pilot[0];$%x\n", self->xC);
    func_001433A8("pilot[1]:$%x\n", self->x10);
}

int func_battle_01F44AB0(void)
{
    int n2;

    n2 = 0;
    if (func_battle_01F449A0() == 6) {
        n2 = func_battle_01F44990() == 3;
    }
    return n2;
}

int func_battle_01F44AF0(void)
{
    int n2;

    n2 = 0;
    if (func_battle_01F449A0() == 6) {
        n2 = func_battle_01F44990() == 8;
    }
    return n2;
}

int func_battle_01F44B30(void)
{
    return func_battle_01F449A0() == 0x17;
}

int func_battle_01F44B58(void)
{
    return func_battle_01F449A0() == 0x18;
}

int func_battle_01F44B80(void)
{
    return func_battle_01F449A0() == 9;
}

int func_battle_01F44BA8(void)
{
    int n2;

    n2 = 0;
    if (func_battle_01F449A0() == 6) {
        n2 = func_battle_01F44990() == 5;
    }
    return n2;
}

int func_battle_01F44BE8(void)
{
    int n2;

    n2 = 0;
    if (func_battle_01F449A0() == 7) {
        n2 = func_battle_01F44990() == 6;
    }
    return n2;
}

int func_battle_01F44C28(void)
{
    return func_battle_01F449A0() == 0xF;
}

int func_battle_01F44C50(void)
{
    return func_battle_01F449A0() == 0x1D;
}

int func_battle_01F44C78(void)
{
    return func_battle_01F449A0() == 0xB;
}

int func_battle_01F44CA0(void)
{
    return func_battle_01F449A0() == 8;
}

int func_battle_01F44CC8(void)
{
    return func_battle_01F449A0() == 0x1B;
}

void func_battle_01F44CF0(int a)
{
    D_battle_01FBED3C->x8 = a;
    D_battle_01FBED3C->xD = 1;
}

void func_battle_01F44D08(BtWork *work)
{
    struct Wk { int x0, x4; int x8[3]; float x14[3]; int x20[3]; int x2C[3]; short x38[3]; char p[0xF2]; int x130[5]; } *w = (struct Wk *) work;
    int i;
    work->xD4 = 0;
    w->x0 = 0;
    for (i = 0; i < 3; i++) {
        w->x14[i] = 0;
        w->x8[i] = 0;
        w->x20[i] = 0;
        w->x38[i] = -1;
    }
    work->xC8 = 0;
    work->xCC = 0;
    work->x128 = 0;
    func_battle_01F454B8();
    func_battle_01F43228(&work->xE0, 0);
    func_battle_01F43228(&work->x104, 1);
    if (func_battle_01F44AB0() == 0 && func_battle_01F44BA8() == 0) {
        func_battle_01F43BD8(&work->xE0);
        func_battle_01F43BD8(&work->x104);
    }
    if (func_battle_01F44AB0() != 0 || func_battle_01F44BA8() != 0) {
        func_battle_01F43B90(&work->xE0);
        func_battle_01F43B90(&work->x104);
    }
    if (func_battle_01F449A0() == 15) {
        work->xDC = &work->x104;
        work->x88 = 0;
    } else {
        work->xDC = &work->xE0;
        work->x88 = func_battle_01F41BB8();
    }
    if (func_00164CA0(0xA0C) != 0 && func_00164CA0(0xA27) == 0) {
        func_00164C18(0xA27, 0);
        btFlagOn(&work->x2, 5);
    }
    if (func_battle_01F449A0() == 8) {
        func_00164C18(0xA28, 1);
    }
    for (i = 4; i >= 0; i--) {
        w->x130[i] = 0;
    }
}
