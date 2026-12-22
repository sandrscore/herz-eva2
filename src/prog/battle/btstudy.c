#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btstudy", func_battle_01F15F58);

void func_battle_01F15FC0(void)
{
    hhTaskKill((HHTask *) D_battle_01F79020->xC);
    func_00114F88(D_battle_01F79020->x8);
    func_00162560(D_battle_01F79020->x0);
    func_00162580(D_battle_01F79020->x4);
}

void func_battle_01F16000(int a, int b)
{
    func_battle_01F16058(a, b);
    D_battle_01F79020->x10 += 1;
    do {
        hhTaskTrans();
    } while (D_battle_01F79020->x14 != 1);
}

void func_battle_01F16058(int a, int b)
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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btstudy", func_battle_01F16710);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btstudy", func_battle_01F169C8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btstudy", func_battle_01F16C48);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btstudy", func_battle_01F16F70);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btstudy", func_battle_01F17280);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btstudy", func_battle_01F17420);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btstudy", func_battle_01F17AC0);

void func_battle_01F17BA8(void)
{
    func_battle_01F42CE8();
    func_battle_01F17BD0();
    func_battle_01F42D28();
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btstudy", func_battle_01F17BD0);
