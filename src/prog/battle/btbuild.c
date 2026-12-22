#include "common.h"
#include "battle.h"

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btbuild", D_battle_01F715D8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F39878);

void func_battle_01F399C0(int a)
{
    func_battle_01F39B20((BtBuildInfo *) a);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F399D8);

void func_battle_01F39B20(BtBuildInfo *self)
{
    BtBuildInfo *info;
    int n;

    n = 0;
    if ((self->x4 * self->x6) > 0) {
        info = self + 6;
        do {
            n += 1;
            func_battle_01F36520(info->x0);
            info->x0 = NULL;
            info = (BtBuildInfo *) ((char *) info + 4);
        } while (n < (self->x4 * self->x6));
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btbuild", D_battle_01F716A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btbuild", D_battle_01F716B8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F39B90);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F39C98);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F39DE8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3A080);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3A108);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3A1C0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3A1F8);

void func_battle_01F3A230(BtBuildInfo2 *self, int b, int c)
{
    BtUnit *u = ((BtUnit **) ((char *) self + 0x30))[self->x4 * c + b];
    int f = btFlagGet(&self->x0, 1);
    for (; u != NULL; u = u->x0) {
        func_battle_01F36CF0(u, f);
    }
}

void func_battle_01F3A290(BtBuildInfo3 *self, int b, int c)
{
    BtUnit *u = ((BtUnit **) ((char *) self + 0x30))[self->x4 * c + b];
    int f = btFlagGet(&self->x0, 0);
    for (; u != NULL; u = u->x0) {
        func_battle_01F36DF8(u, f);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3A2F0);

int func_battle_01F3A398(BtBuildInfo5 *self, BtBuildInfo4 *info)
{
    int n;
    int n2;
    int n3;
    int n4;
    int n5;
    int n6;
    int n7;

    self->x8 = info;
    n2 = (int) ((info->x60 + 0.4f) / 0.8f);
    n = (int) ((info->x68 + 0.34999998f) / 0.69999993f);
    n7 = n2 - 1;
    n6 = n - 1;
    n4 = func_battle_01F3A4A0(self, n7, n6);
    n5 = n4 + func_battle_01F3A4A0(self, n2, n6);
    n3 = n5 + func_battle_01F3A4A0(self, n7, n);
    return n3 + func_battle_01F3A4A0(self, n2, n);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3A4A0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3A580);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3A688);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btbuild", D_battle_01F71708);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3A798);

float func_battle_01F3A870(float f, float f2)
{
    if (f2 < f) {
        return f - f2;
    }
    return f2 - f;
}

void func_battle_01F3A890(BtBuild *build, int b, int c, int d)
{
    build->x28 = 0;
    func_battle_01F3A2F0(build, func_battle_01F3A8B0, c, d);
}

void func_battle_01F3A8B0(BtBuildInfo6 *self, int b, int c)
{
    BtUnit *u;
    for (u = self->x30[self->x4 * c + b]; u != NULL; u = u->x0) {
        if (u->x4 == 0x15) {
            self->x2C[self->x28++] = u;
        }
    }
}

BtUnit *func_battle_01F3A918(BtBuild *build, BtUnit *unit)
{
    int n;
    int n2;
    int n3;
    int n4;

    build->x10 = D_battle_01F71710;
    build->x8 = unit;
    build->x14 = NULL;
    n = (int) ((unit->x60.x + 0.4f) / 0.8f);
    n2 = (int) ((unit->x60.z + 0.34999998f) / 0.69999993f);
    n3 = n2 - 1;
    n4 = n - 1;
    func_battle_01F3AA20(build, n4, n3);
    func_battle_01F3AA20(build, n, n3);
    func_battle_01F3AA20(build, n4, n2);
    func_battle_01F3AA20(build, n, n2);
    return build->x14;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3AA20);

void func_battle_01F3AAF0(BtBuild *build, BtUnit *unit)
{
    int n;
    int n2;
    int n3;
    int n4;

    build->x8 = unit;
    n2 = (int) ((unit->x60.x + 0.4f) / 0.8f);
    n = (int) ((unit->x60.z + 0.34999998f) / 0.69999993f);
    n4 = n2 - 1;
    n3 = n - 1;
    func_battle_01F3ABE0(build, n4, n3);
    func_battle_01F3ABE0(build, n2, n3);
    func_battle_01F3ABE0(build, n4, n);
    func_battle_01F3ABE0(build, n2, n);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3ABE0);

void func_battle_01F3AC80(BtBuild *build, int b)
{
    build->x1C = (int) func_battle_01F32F90;
    func_battle_01F3ACC0(build, (BtUnit *) b);
}

void func_battle_01F3ACA0(BtBuild *build, int b)
{
    build->x1C = (int) func_battle_01F33020;
    func_battle_01F3ACC0(build, (BtUnit *) b);
}

void func_battle_01F3ACC0(BtBuild *build, BtUnit *unit)
{
    int n;
    int n2;
    int n3;
    int n4;

    build->x8 = unit;
    n2 = (int) ((unit->x60.x + 0.4f) / 0.8f);
    n = (int) ((unit->x60.z + 0.34999998f) / 0.69999993f);
    n4 = n2 - 1;
    n3 = n - 1;
    func_battle_01F3ADB0(build, n4, n3);
    func_battle_01F3ADB0(build, n2, n3);
    func_battle_01F3ADB0(build, n4, n);
    func_battle_01F3ADB0(build, n2, n);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3ADB0);

void func_battle_01F3AE58(BtBuildInfo7 *self, BtAngel *angel)
{
    BtPos *pos;
    int n;
    int n2;
    int n3;
    int n4;

    pos = angel->x0;
    self->x18 = angel;
    n = (int) ((*(float *) ((char *) pos + 0x60) + 0.4f) / 0.8f);
    n2 = (int) ((*(float *) ((char *) pos + 0x68) + 0.34999998f) / 0.69999993f);
    n3 = n2 - 1;
    n4 = n - 1;
    func_battle_01F3AF48(self, n4, n3);
    func_battle_01F3AF48(self, n, n3);
    func_battle_01F3AF48(self, n4, n2);
    func_battle_01F3AF48(self, n, n2);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3AF48);

int func_battle_01F3AFD0(BtBuild *build, int b, int c, int d)
{
    build->x24 = build->x2C;
    build->x20 = build->x28;
    return func_battle_01F3B100(build, (BtPos *) b, c, d);
}

int func_battle_01F3AFF8(BtBuild *build, int b, int c, int d)
{
    build->xC = 0x16;
    return func_battle_01F3B058(build, (BtPos *) b, c, d);
}

int func_battle_01F3B018(BtBuild *build, int b, int c, int d)
{
    build->xC = 0x13;
    return func_battle_01F3B058(build, (BtPos *) b, c, d);
}

int func_battle_01F3B038(BtBuild *build, int b, int c, int d)
{
    build->xC = 0x14;
    return func_battle_01F3B058(build, (BtPos *) b, c, d);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3B058);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3B100);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3B2C8);

int func_battle_01F3B358(BtBuild *build, BtUnit *unit)
{
    int n;
    int n2;
    int n3;
    int n4;
    void *ptr;

    build->x8 = unit;
    n2 = (int) ((unit->x60.x + 0.4f) / 0.8f);
    n = (int) ((unit->x60.z + 0.34999998f) / 0.69999993f);
    n4 = n - 1;
    ptr = func_battle_01F3B458(build, n2, n);
    if (ptr == NULL) {
        ptr = func_battle_01F3B458(build, n2, n4);
        if (ptr == NULL) {
            n3 = n2 - 1;
            ptr = func_battle_01F3B458(build, n3, n);
            if (ptr == NULL) {
                ptr = func_battle_01F3B458(build, n3, n4);
            }
        }
    }
    return (int) ptr;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3B458);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbuild", func_battle_01F3B520);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btbuild", D_battle_01F71710);
