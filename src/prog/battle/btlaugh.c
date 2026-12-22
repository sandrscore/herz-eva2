#include "common.h"
#include "battle.h"

void func_battle_01F35DD0(BtLaughInfo *self, BtUnit *unit)
{
    int *p = (int *) ((char *) unit->xAC + 0x60);
    self->x0 = unit;
    self->x14 = 0.1f;
    self->x1C = 0.1f;
    self->x18 = p[0] * 0.1f - 0.1f;
    self->x20 = p[1] * 0.1f - 0.1f;
    self->x4 = 0;
}

void func_battle_01F35E20(int a)
{

}

void func_battle_01F35E28(BtLaughInfo2 *self, int b, int c)
{
    b = (b < 0) ? 0 : b;
    b = (b < 0x33) ? b : 0x32;
    self->x4 = b;
    self->x8 = c;
    self->xC = 0;
    self->x10 = 0.2f;
}

void func_battle_01F35E60(BtUnitWork *uw, int b)
{
    *(int *) &uw->x4 = 1;
    uw->x8 = b + func_0010CC00(0x2000) - 0x1000;
    uw->xC = 0;
    *(float *) &uw->x10 = 0.1f;
}

static inline float btCos(int a)
{
    return cosf((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
static inline float btSin(int a)
{
    return func_001B51E8((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
int func_battle_01F35EC0(BtLaughInfo *arg0)
{
    BtUnit *u = (BtUnit *) arg0->x0;
    BtEnv *env = u->xAC;
    BtPos p;
    int v[12];
    int d;
    if (arg0->x4 == 0) {
        return 0;
    }
    if (arg0->xC == 0) {
        d = (func_0010CC00(0x38E4) + 0x71C) / 2;
        func_battle_01F36F28(u, func_0010CC00(2) != 0 ? u->x70 + d : u->x70 - d);
    }
    if (func_battle_01F360E8(u) == 0) {
        p = u->x60;
        p.x += arg0->x10 * btCos(arg0->x8);
        if (p.x < arg0->x14) {
            p.x = arg0->x14;
        }
        if (p.x > arg0->x18) {
            p.x = arg0->x18;
        }
        p.z += arg0->x10 * btSin(arg0->x8);
        if (p.z < arg0->x1C) {
            p.z = arg0->x1C;
        }
        if (p.z > arg0->x20) {
            p.z = arg0->x20;
        }
        if (func_battle_01F36148(v, env, &p) == 0 && func_battle_01F38190(u, &p) == 0) {
            func_battle_01F36360(v, env);
            arg0->x4 -= 10;
            if (arg0->x4 > 0) {
                arg0->x10 *= 0.5f;
                arg0->xC++;
                goto end;
            }
        }
    }
    arg0->x4 = 0;
end:
    return 1;
}

int func_battle_01F360E8(BtUnit *unit)
{
    if (unit->x9C == NULL) {
        return 0;
    }
    if (func_battle_01F3BF18(unit) == 0) {
        return 0;
    }
    return func_battle_01F51060((BtPos *) unit->x9C) <= 0.2f;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btlaugh", D_battle_01F70F30);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btlaugh", func_battle_01F36148);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btlaugh", func_battle_01F36360);
