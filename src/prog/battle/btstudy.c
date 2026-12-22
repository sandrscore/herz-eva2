#include "common.h"
#include "battle.h"

void func_battle_01F15F58(void)
{
    D_battle_01F79020->x0 = func_00162570();
    D_battle_01F79020->x4 = func_00162590();
    func_00162580(3);
    D_battle_01F79020->x8 = hhFileArchiveLoad("btl/study.har");
    D_battle_01F79020->x14 = 0;
    D_battle_01F79020->x10 = 0;
    D_battle_01F79020->xC = hhTaskMake(func_battle_01F160A0, 0xA);
    func_battle_01F16058();
}

void func_battle_01F15FC0(void)
{
    hhTaskKill((HHTask *) D_battle_01F79020->xC);
    func_00114F88(D_battle_01F79020->x8);
    func_00162560(D_battle_01F79020->x0);
    func_00162580(D_battle_01F79020->x4);
}

void func_battle_01F16000(int a)
{
    func_battle_01F16058();
    D_battle_01F79020->x10 += 1;
    do {
        hhTaskTrans();
    } while (D_battle_01F79020->x14 != 1);
}

void func_battle_01F16058(void)
{
    do {
        hhTaskTrans();
    } while (D_battle_01F79020->x14 != 2);
}

void func_battle_01F160A0(void)
{
    BtStudyInfo local[1];
    func_001BD148(local, 0, 0x7C);
    func_battle_01F16160(local);
    func_battle_01F17738(0);
    func_00161928();
    func_00162560(D_battle_01F79020->x0 + 0x20);
    func_battle_01F17738(0);
    func_battle_01F16570((BtStudyInfo3 *) local);
    func_battle_01F16710((BtStudyInfo4 *) local);
    func_battle_01F169C8((BtStudyInfo5 *) local);
    func_battle_01F17738(1);
    func_battle_01F16C48((BtStudyInfo6 *) local);
    func_battle_01F16F70((BtStudyInfo7 *) local);
    func_battle_01F17280((BtStudyInfo8 *) local);
    func_battle_01F17420((BtStudyInfo9 *) local);
    func_battle_01F17738(0);
    func_00161928();
    func_00162560(D_battle_01F79020->x0);
    func_battle_01F16458((BtStudyInfo2 *) local);
loop_1:
    func_battle_01F17738(2);
    goto loop_1;
}

void func_battle_01F16160(BtStudyInfo *self)
{
    self->x0 = func_battle_01F57458(0x3E, (int) D_battle_01F5AFA8, 0);
    self->x4 = func_battle_01F57458(0x3E, (int) D_battle_01F5AFB8, 0);
    self->x8 = func_battle_01F57458(0x3E, (int) D_battle_01F5AFC8, 0);
    self->xC = func_battle_01F57458(0x3E, (int) D_battle_01F5AFC8, 1);
    self->x10 = func_battle_01F57458(0x3E, (int) D_battle_01F5AFC8, 2);
    self->x14 = func_battle_01F57458(0x3E, (int) D_battle_01F5B088, 0);
    self->x18 = func_battle_01F57458(0x3E, (int) D_battle_01F5B088, 1);
    self->x1C = func_battle_01F57458(0x3E, (int) D_battle_01F5B088, 2);
    self->x20 = func_battle_01F57458(0x3E, (int) D_battle_01F5AFD8, 0);
    self->x24 = func_battle_01F57458(0x3E, (int) D_battle_01F5AFE8, 0);
    self->x28 = func_battle_01F57458(0x3E, (int) D_battle_01F5AFF8, 0);
    self->x2C = func_battle_01F57458(0x3E, (int) D_battle_01F5AFF8, 1);
    self->x30 = func_battle_01F57458(0x3E, (int) D_battle_01F5B008, 0);
    self->x34 = func_battle_01F57458(0x3E, (int) D_battle_01F5B008, 1);
    self->x38 = func_battle_01F57458(0x3E, (int) D_battle_01F5B018, 0);
    self->x3C = func_battle_01F57458(0x3E, (int) D_battle_01F5B018, 1);
    self->x40 = func_battle_01F57458(0x40, (int) D_battle_01F5B028, 2);
    self->x44 = func_battle_01F57458(0x3E, (int) D_battle_01F5B028, 0);
    self->x48 = func_battle_01F57458(0x3E, (int) D_battle_01F5B028, 1);
    self->x4C = func_battle_01F57458(0x3E, (int) D_battle_01F5B038, 0);
    self->x50 = func_battle_01F57458(0x3E, (int) D_battle_01F5B038, 1);
    self->x54 = func_battle_01F57458(0x40, (int) D_battle_01F5B048, 0);
    self->x58 = func_battle_01F57458(0x40, (int) D_battle_01F5B048, 1);
    self->x5C = func_battle_01F57458(0x40, (int) D_battle_01F5B048, 2);
    self->x60 = func_battle_01F57458(0x40, (int) D_battle_01F5B048, 3);
    self->x64 = func_battle_01F57458(0x40, (int) D_battle_01F5B058, 0);
    self->x68 = func_battle_01F57458(0x40, (int) D_battle_01F5B068, 0);
    self->x6C = func_battle_01F57458(0x40, (int) D_battle_01F5B078, 0);
    self->x70 = func_battle_01F57458(0x40, (int) D_battle_01F5B078, 1);
    self->x74 = func_battle_01F57458(0x40, (int) D_battle_01F5B078, 2);
    self->x78 = func_battle_01F57458(0x40, (int) D_battle_01F5B078, 3);
}

void func_battle_01F16458(BtStudyInfo2 *self)
{
    hhObjectDestroy((HHObject *) self->x0);
    hhObjectDestroy((HHObject *) self->x4);
    hhObjectDestroy((HHObject *) self->x8);
    hhObjectDestroy((HHObject *) self->xC);
    hhObjectDestroy((HHObject *) self->x10);
    hhObjectDestroy((HHObject *) self->x14);
    hhObjectDestroy((HHObject *) self->x18);
    hhObjectDestroy((HHObject *) self->x1C);
    hhObjectDestroy((HHObject *) self->x20);
    hhObjectDestroy((HHObject *) self->x24);
    hhObjectDestroy((HHObject *) self->x28);
    hhObjectDestroy((HHObject *) self->x2C);
    hhObjectDestroy((HHObject *) self->x30);
    hhObjectDestroy((HHObject *) self->x34);
    hhObjectDestroy((HHObject *) self->x38);
    hhObjectDestroy((HHObject *) self->x3C);
    hhObjectDestroy((HHObject *) self->x40);
    hhObjectDestroy((HHObject *) self->x44);
    hhObjectDestroy((HHObject *) self->x48);
    hhObjectDestroy((HHObject *) self->x4C);
    hhObjectDestroy((HHObject *) self->x50);
    hhObjectDestroy((HHObject *) self->x54);
    hhObjectDestroy((HHObject *) self->x58);
    hhObjectDestroy((HHObject *) self->x5C);
    hhObjectDestroy((HHObject *) self->x60);
    hhObjectDestroy((HHObject *) self->x64);
    hhObjectDestroy((HHObject *) self->x68);
    hhObjectDestroy((HHObject *) self->x6C);
    hhObjectDestroy((HHObject *) self->x70);
    hhObjectDestroy((HHObject *) self->x74);
    hhObjectDestroy((HHObject *) self->x78);
}

void func_battle_01F16570(BtStudyInfo3 *self)
{
    int i = 0;
    int y0 = func_battle_01F57538(self->x0) / 2 + 0x76;
    int y1 = func_battle_01F57538(self->x0) / 2 + 0x28;
    btObjPosSet(self->x0, 256.0f, y0);
    btObjPosSet(self->x4, 256.0f, func_battle_01F57538(self->x4) / 2 + 0xD0);
    func_battle_01F59258(self->x0, 0x28);
    func_battle_01F17738(0xB);
    func_battle_01F59258(self->x4, 0x28);
    func_battle_01F17738(0xC);
    for (; i <= 40; i++) {
        hhTaskTrans();
        if (func_battle_01F42DD8() != 0) {
            i = 40;
        }
        self->x0->pos[1] = func_0014FAA0(y0, y1, i, 40);
        self->x0->flags |= 0x440000;
        func_battle_01F592F0(self->x4, func_0014FAA0(0xFF, 0, i, 40));
    }
    func_001213D8(self->x4, 0);
}

static inline void btObjPosI(HHObject *o, int x, int y)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->flags |= 0x440000;
}
void func_battle_01F16710(BtStudyInfo4 *arg0)
{
    int cx = 0x100;
    int y, x, x2, w1, w2, h0, h1, g1, h2, g2, h3, g3;
    y = func_battle_01F57538(arg0->x0);
    h0 = func_battle_01F57538(arg0->x8);
    y += h0 / 2;
    y += 0x30;
    btObjPosI(arg0->x8, cx, y);
    x = cx - func_battle_01F57518(arg0->x8) / 2;
    h1 = func_battle_01F57538(arg0->x18);
    g1 = func_battle_01F57538(arg0->x8);
    y += h1 / 2;
    y += g1 / 2;
    y += 4;
    btObjPosI(arg0->x18, x, y);
    x2 = func_battle_01F57518(arg0->x8) / 2 + cx;
    btObjPosI(arg0->x1C, x2, y);
    h2 = func_battle_01F57538(arg0->xC);
    g2 = func_battle_01F57538(arg0->x18);
    y += h2 / 2;
    y += g2 / 2;
    y += 4;
    btObjPosI(arg0->xC, x, y);
    btObjPosI(arg0->x10, x2, y);
    h3 = func_battle_01F57538(arg0->x20);
    g3 = func_battle_01F57538(arg0->xC);
    y += h3 / 2;
    y += g3 / 2;
    y += 4;
    btObjPosI(arg0->x20, cx, y);
    func_battle_01F59258(arg0->x8, 0x3C);
    func_battle_01F177A0(arg0->x18);
    func_battle_01F59258(arg0->xC, 0x3C);
    func_battle_01F177D8(arg0->x18, 1);
    func_battle_01F177A0(arg0->x1C);
    func_battle_01F59258(arg0->x10, 0x3C);
    func_battle_01F177D8(arg0->x1C, 1);
    func_battle_01F177A0(arg0->x20);
    func_battle_01F17738(0x15);
    func_battle_01F177D8(arg0->x20, 1);
    func_battle_01F17AC0(0x3C, arg0->x8, arg0->xC, arg0->x10, arg0->x18, arg0->x1C, arg0->x20, NULL);
}

static inline void posI(HHObject *o, int x, int y)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->flags |= 0x440000;
}
static inline void posFI(HHObject *o, float x, int y)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->flags |= 0x440000;
}
static inline void posFF(HHObject *o, float x, float y)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->flags |= 0x440000;
}
void func_battle_01F169C8(BtStudyInfo5 *arg0)
{
    int x, y;
    float x2, y2;
    int h0, h1, g1, h2, g2, h3, g3;
    x = func_battle_01F57518(arg0->x24) / 2;
    y = func_battle_01F57538(arg0->x0);
    h0 = func_battle_01F57538(arg0->x24);
    y += h0 / 2;
    x += 0x10;
    y += 0x28;
    posI(arg0->x24, x, y);
    h1 = func_battle_01F57518(arg0->x28);
    g1 = func_battle_01F57518(arg0->x24);
    x += h1 / 2;
    x += g1 / 2;
    h2 = func_battle_01F57538(arg0->x24);
    x2 = x + 0x10;
    g2 = func_battle_01F57538(arg0->x28);
    x += 0x18;
    y -= h2 / 2;
    y += g2 / 2;
    y2 = y + 0x28;
    y += 0x20;
    posI(arg0->x28, x, y);
    posFF(arg0->x30, x2, y2);
    h3 = func_battle_01F57538(arg0->x2C);
    g3 = func_battle_01F57538(arg0->x28);
    y += h3 / 2;
    y += g3 / 2;
    posI(arg0->x2C, x, y + 0x40);
    posFI(arg0->x34, x2, y + 0x38);
    func_battle_01F59258(arg0->x24, 0x3C);
    func_battle_01F17870(arg0->x28);
    hhTaskSleep(0x3C);
    func_battle_01F59258(arg0->x30, 0x3C);
    func_battle_01F17870(arg0->x2C);
    hhTaskSleep(0x3C);
    func_battle_01F59258(arg0->x34, 0x3C);
    func_battle_01F17738(0x1F);
    func_battle_01F178D0(arg0->x28);
    func_battle_01F178D0(arg0->x2C);
    func_battle_01F17AC0(0x3C, arg0->x0, arg0->x24, arg0->x28, arg0->x30, arg0->x2C, arg0->x34, NULL);
}

void func_battle_01F16C48(BtStudyInfo6 *self)
{
    int h1, g1, h2, g2, h3, g3, y, y2, i, c;
    y = func_battle_01F57538(self->x4) / 2 + 0x24;
    btObjPosSet(self->x4, 256.0f, y);
    h1 = func_battle_01F57538(self->x38);
    g1 = func_battle_01F57538(self->x4);
    y2 = y + h1 / 2 + g1 / 2;
    btObjPosSet(self->x38, func_battle_01F57518(self->x38) / 2 + 0x20, y2 + 0x10);
    btObjPosSet(self->x3C, 0x1F0 - func_battle_01F57518(self->x3C) / 2, y2 + 0x10);
    btObjPosSet(self->x40, 256.0f, y2 + 0x10);
    h2 = func_battle_01F57538(self->x44);
    g2 = func_battle_01F57538(self->x4);
    y += h2 / 2;
    y += g2 / 2;
    y += 0x20;
    btObjPosSet(self->x44, 256.0f, y);
    btObjPosSet(self->x48, 256.0f, y);
    h3 = func_battle_01F57538(self->x4C);
    g3 = func_battle_01F57538(self->x44);
    y += h3 / 2;
    y += g3 / 2;
    y += 0x20;
    btObjPosSet(self->x4C, 256.0f, y);
    btObjPosSet(self->x50, 256.0f, y);
    func_battle_01F59258(self->x4, 0x3C);
    func_battle_01F17738(0x29);
    for (i = 0; i <= 0x3C; i++) {
        hhTaskTrans();
        c = func_0014FAA0(0, 0xFF, i, 0x3C);
        func_battle_01F592F0(self->x38, c);
        func_battle_01F592F0(self->x3C, c);
        func_battle_01F592F0(self->x40, c);
    }
    func_battle_01F177A0(self->x44);
    func_battle_01F177A0(self->x4C);
    func_battle_01F17738(0x2A);
    func_battle_01F177D8(self->x44, 0);
    func_battle_01F177D8(self->x4C, 0);
    hhTaskSleep(0x1E);
    func_battle_01F177A0(self->x48);
    func_battle_01F177A0(self->x50);
    func_battle_01F17738(0x2B);
    func_battle_01F177D8(self->x48, 0);
    func_battle_01F177D8(self->x50, 0);
    func_battle_01F17AC0(0x3C, self->x38, self->x3C, self->x40, NULL);
}

static inline int next0(int y, int a, int b)
{
    y += a / 2;
    y += b / 2;
    return y;
}
static inline int first2(int y, int a)
{
    y += a / 2;
    y += 0x26;
    return y;
}
void func_battle_01F16F70(BtStudyInfo7 *arg0)
{
    int y, xl, xr;
    int x = 256;
    y = first2(func_battle_01F57538((HHObject *) arg0->x4), func_battle_01F57538((HHObject *) arg0->x54));
    btObjPosSet((HHObject *) arg0->x54, x, y);
    y = next0(y, func_battle_01F57538((HHObject *) arg0->x54), func_battle_01F57538((HHObject *) arg0->x14));
    btObjPosSet((HHObject *) arg0->x14, x, y);
    y = next0(y, func_battle_01F57538((HHObject *) arg0->x14), func_battle_01F57538((HHObject *) arg0->x58));
    btObjPosSet((HHObject *) arg0->x58, x, y);
    xl = x - func_battle_01F57518((HHObject *) arg0->x58) / 2;
    xr = x + func_battle_01F57518((HHObject *) arg0->x58) / 2;
    y = next0(y, func_battle_01F57538((HHObject *) arg0->x58), func_battle_01F57538((HHObject *) arg0->x18));
    btObjPosSet((HHObject *) arg0->x18, xl, y);
    btObjPosSet((HHObject *) arg0->x1C, xr, y);
    y = next0(y, func_battle_01F57538((HHObject *) arg0->x18), func_battle_01F57538((HHObject *) arg0->x5C));
    btObjPosSet((HHObject *) arg0->x5C, xl, y);
    btObjPosSet((HHObject *) arg0->x60, xr, y);
    func_battle_01F59258((HHObject *) arg0->x54, 0x3C);
    func_battle_01F177A0((HHObject *) arg0->x14);
    func_battle_01F59258((HHObject *) arg0->x58, 0x3C);
    func_battle_01F177D8((HHObject *) arg0->x14, 1);
    func_battle_01F177A0((HHObject *) arg0->x18);
    func_battle_01F59258((HHObject *) arg0->x5C, 0x3C);
    func_battle_01F177D8((HHObject *) arg0->x18, 1);
    func_battle_01F177A0((HHObject *) arg0->x1C);
    func_battle_01F59258((HHObject *) arg0->x60, 0x3C);
    func_battle_01F177D8((HHObject *) arg0->x1C, 1);
    func_battle_01F17738(0x33);
    func_battle_01F17AC0(0x3C, arg0->x54, arg0->x58, arg0->x5C, arg0->x60, arg0->x14, arg0->x18, arg0->x1C, 0);
}

static inline int half(HHObject *o)
{
    return func_battle_01F57538(o) / 2;
}
static inline int next(int y, int a, int b)
{
    y += a / 2;
    y += b / 2;
    y += 0x10;
    return y;
}
static inline int first(int y, int a)
{
    y += a / 2;
    y += 0x44;
    return y;
}
void func_battle_01F17280(BtStudyInfo8 *arg0)
{
    int y;
    y = first(func_battle_01F57538((HHObject *) arg0->x4), func_battle_01F57538((HHObject *) arg0->x64));
    btObjPosSet((HHObject *) arg0->x64, 256.0f, y);
    y = next(y, func_battle_01F57538((HHObject *) arg0->x14), func_battle_01F57538((HHObject *) arg0->x64));
    btObjPosSet((HHObject *) arg0->x14, 256.0f, y);
    y = next(y, func_battle_01F57538((HHObject *) arg0->x68), func_battle_01F57538((HHObject *) arg0->x14));
    btObjPosSet((HHObject *) arg0->x68, 256.0f, y);
    func_battle_01F59258((HHObject *) arg0->x64, 0x3C);
    func_battle_01F177A0((HHObject *) arg0->x14);
    func_battle_01F59258((HHObject *) arg0->x68, 0x3C);
    func_battle_01F177D8((HHObject *) arg0->x14, 1);
    func_battle_01F17988((HHObject *) arg0->x68);
    func_battle_01F17738(0x3D);
    func_battle_01F179E8((HHObject *) arg0->x68);
    func_battle_01F17AC0(0x3C, arg0->x64, arg0->x68, arg0->x14, 0);
}

void func_battle_01F17420(BtStudyInfo9 *arg0)
{
    int y, xl, xr;
    int x = 256;
    y = first2(func_battle_01F57538((HHObject *) arg0->x4), func_battle_01F57538((HHObject *) arg0->x6C));
    btObjPosSet((HHObject *) arg0->x6C, x, y);
    y = next0(y, func_battle_01F57538((HHObject *) arg0->x6C), func_battle_01F57538((HHObject *) arg0->x14));
    btObjPosSet((HHObject *) arg0->x14, x, y);
    y = next0(y, func_battle_01F57538((HHObject *) arg0->x14), func_battle_01F57538((HHObject *) arg0->x70));
    btObjPosSet((HHObject *) arg0->x70, x, y);
    xl = x - func_battle_01F57518((HHObject *) arg0->x70) / 2;
    xr = x + func_battle_01F57518((HHObject *) arg0->x70) / 2;
    y = next0(y, func_battle_01F57538((HHObject *) arg0->x70), func_battle_01F57538((HHObject *) arg0->x18));
    btObjPosSet((HHObject *) arg0->x18, xl, y);
    btObjPosSet((HHObject *) arg0->x1C, xr, y);
    y = next0(y, func_battle_01F57538((HHObject *) arg0->x18), func_battle_01F57538((HHObject *) arg0->x74));
    btObjPosSet((HHObject *) arg0->x74, xl, y);
    btObjPosSet((HHObject *) arg0->x78, xr, y);
    func_battle_01F59258((HHObject *) arg0->x6C, 0x3C);
    func_battle_01F177A0((HHObject *) arg0->x14);
    func_battle_01F59258((HHObject *) arg0->x70, 0x3C);
    func_battle_01F177D8((HHObject *) arg0->x14, 1);
    func_battle_01F177A0((HHObject *) arg0->x18);
    func_battle_01F59258((HHObject *) arg0->x74, 0x3C);
    func_battle_01F177D8((HHObject *) arg0->x18, 1);
    func_battle_01F177A0((HHObject *) arg0->x1C);
    func_battle_01F59258((HHObject *) arg0->x78, 0x3C);
    func_battle_01F177D8((HHObject *) arg0->x1C, 1);
    func_battle_01F17738(0x47);
    func_battle_01F17AC0(0x3C, arg0->x4, arg0->x6C, arg0->x70, arg0->x74, arg0->x78, arg0->x14, arg0->x18, arg0->x1C, 0);
}

void func_battle_01F17738(int a)
{
    int n;

    D_battle_01F79020->x14 = 2;
    n = D_battle_01F79020->x10;
    do {
        hhTaskTrans();
    } while (D_battle_01F79020->x10 == n);
    D_battle_01F79020->x14 = 1;
    hhTaskTrans();
}

void func_battle_01F177A0(HHObject *obj)
{
    func_battle_01F592F0(obj, 0xFF);
    func_00122880(obj, (void (*)(HHObject *, void *)) func_battle_01F17818);
}

void func_battle_01F177D8(HHObject *obj, int b)
{
    func_00122880(obj, NULL);
    func_001213D8(obj, b);
}

void func_battle_01F17818(HHObject *obj)
{
    unsigned int n;

    n = D_001D3A38;
    if ((n % 14U) == 0) {
        func_001213D8(obj, (n / 14U) & 1);
    }
}

void func_battle_01F17870(HHObject *obj)
{
loop_1:
    if (D_001D3A38 & 0x7F) {
        hhTaskTrans();
        if (func_battle_01F42DD8() == 0) {
            goto loop_1;
        }
    }
    func_00122880(obj, (void (*)(HHObject *, void *)) func_battle_01F17900);
}

void func_battle_01F178D0(HHObject *obj)
{
    func_00122880(obj, NULL);
    func_battle_01F592F0(obj, 0xFF);
}

void func_battle_01F17900(int a)
{
    func_battle_01F592F0((HHObject *) a, (int) (128.0f - (cosf((((((btBit(D_001D3A38, 0x7F)) << 9) + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f) * 128.0f)));
}

void func_battle_01F17988(HHObject *obj)
{
    if (D_001D3A38 & 0x3F) {
        do {
            hhTaskTrans();
        } while (D_001D3A38 & 0x3F);
    }
    func_00122880(obj, (void (*)(HHObject *, void *)) func_battle_01F17A18);
}

void func_battle_01F179E8(HHObject *obj)
{
    func_00122880(obj, NULL);
    func_battle_01F592F0(obj, 0xFF);
}

void func_battle_01F17A18(HHObject *obj)
{
    int c = (int) (func_001B51E8(((int) (((((int) D_001D3A38 & 0x3F) << 10) + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f) * 64.0f + 128.0f);
    func_battle_01F593A0(obj, c | (c << 8) | (c << 16) | (c << 24));
}

void func_battle_01F17AC0(int a, ...)
{
    hh_va_list ap;
    HHObject *o;
    int i, c;
    for (i = 0; i <= a; i++) {
        hhTaskTrans();
        if (func_battle_01F42DD8() != 0) {
            i = a;
        }
        c = func_0014FAA0(0xFF, 0, i, a);
        __builtin_stdarg_start(ap, a);
        while ((o = __builtin_va_arg(ap, HHObject *)) != NULL) {
            func_battle_01F592F0(o, c);
        }
    }
}

void func_battle_01F17BA8(void)
{
    func_battle_01F42CE8();
    func_battle_01F17BD0();
    func_battle_01F42D28();
}

void func_battle_01F17BD0(void)
{
    func_battle_01F15F58();
    func_battle_01F582C8(1, "はい…、分かりました。\nすぐ行きます。");
    func_battle_01F582C8(4, "ハイ、シンちゃん。\nみんなお待ちかねよ〜。");
    func_battle_01F582C8(1, "また、戦闘訓練ですか？");
    func_battle_01F582C8(4, "今日はシミュレーションじゃないのよ。$nそれに、もうその必要はないと思うわ。");
    func_battle_01F582C8(4, "といっても、今日の訓練は、\nお勉強なんだけどネ。");
    func_battle_01F582C8(1, "何を勉強するんですか？");
    func_battle_01F582C8(4, "今日教えるのは、大きく分けて二つ。");
    func_battle_01F16000(0);
    func_battle_01F16000(1);
    func_battle_01F582C8(4, "一つはあなたのΑΤとエヴァの関係。");
    func_battle_01F16000(2);
    func_battle_01F582C8(4, "もう一つはエヴァとパイロット間の\nフィードバックよ。");
    func_battle_01F582C8(1, "…はい。");
    func_battle_01F582C8(4, "じゃあ、一つ目。\nパイロットのΑΤと\nエヴァの関係から説明するわ。");
    func_battle_01F16000(3);
    func_battle_01F582C8(4, "ΑΤの高さは、直接エヴァの\nシンクロ率とΑΤフィールドの\n高さに比例しているの。$nシンクロ率は攻撃力、\nΑΤフィールドは防御力ね。");
    func_battle_01F582C8(1, "…じゃあ、僕のΑΤが高いと\nエヴァの攻撃力と防御力が上がる…。");
    func_battle_01F16000(4);
    func_battle_01F582C8(4, "その通り、さすがネ！\nあなたのΑΤ次第でエヴァは\n強くも弱くもなるってことよ。");
    func_battle_01F582C8(4, "戦闘の技術も大切だけど、\n使徒に勝つにはあなたの心の状態、\nΑΤがより大きな鍵になるの。$nだから、エヴァのパイロットは\n日頃からΑΤを高めるよう\n努めないといけないのよ。");
    func_battle_01F16000(5);
    func_battle_01F16000(6);
    func_battle_01F582C8(4, "で…、もう一つがエヴァと\nパイロット間のフィードバックね。");
    func_battle_01F16000(7);
    func_battle_01F582C8(4, "エヴァはあなたが動きを頭の中に思い\n描くだけで操縦出来るでしょ？$nそれはエヴァとパイロットの神経を\n接続してあなたのイメージをエヴァ\nにフィードバックしているからなの。");
    func_battle_01F16000(9);
    func_battle_01F582C8(4, "で、ここからが本題なんだけど、\nエヴァがダメージを受けたとき、\n幻痛が起こるでしょ？");
    func_battle_01F582C8(1, "ああ、あの感覚は\nそのために起こるんですね。");
    func_battle_01F582C8(4, "あれはエヴァのダメージが神経接続\nを通じて、あなたにフィードバック\nされているからなの。");
    func_battle_01F16000(9);
    func_battle_01F582C8(4, "あなたにフィードバックされた\nダメージは不快な記憶を生み、\nあなたのΑΤは低下する。$nΑΤが低下すると………、");
    func_battle_01F582C8(1, "エヴァのシンクロ率と\nΑΤフィールドも落ちてしまう。");
    func_battle_01F582C8(4, "ご名答！");
    func_battle_01F582C8(4, "エヴァの耐久力が残っていても、\nΑΤが落ちればエヴァの戦闘力も\nそれに比例して低下し、");
    func_battle_01F16000(0xA);
    func_battle_01F582C8(4, "シンクロ率が１５以下になると、\nもう、エヴァを動かせなくなるわ。");
    func_battle_01F582C8(1, "…動かせなくなる？");
    func_battle_01F16000(0xB);
    func_battle_01F582C8(4, "逆にあなたが使徒に\nダメージを与えると、\n気分が高揚してΑΤが上昇する。");
    func_battle_01F16000(0xC);
    func_battle_01F16000(0xD);
    func_battle_01F582C8(4, "とにかくエヴァで使徒に勝つため\nには、あなたのΑΤがすごーく\n重要って事をよく覚えておいて。");
    func_battle_01F582C8(1, "…はい。");
    func_battle_01F582C8(4, "はい。\nじゃあ、基本的なお勉強は\nコレでおしまい。$n応用はあなた自身が\n実戦の中で学んでいくのよ。");
    func_battle_01F15FC0();
}
