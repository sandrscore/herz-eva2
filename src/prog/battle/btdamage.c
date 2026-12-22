#include "common.h"
#include "battle.h"

HHObject *func_battle_01F534B8(BtDamageInfo *self, int b)
{
    HHObject *o = func_battle_01F53608(self, b);
    func_battle_01F59368(func_battle_01F536D8(self, b + 1), o);
    func_battle_01F59368(((HHObject *(*)(BtDamageInfo *, int)) func_battle_01F53540)(self, b - 1), o);
    return o;
}

void func_battle_01F53528(HHObject *obj)
{
    hhObjectDestroy(obj);
}

HHObject *func_battle_01F53540(BtDamageInfo *self, int b)
{
    unsigned char *f = *(unsigned char **) ((char *) func_00131BD8() + 0x20);
    int h = f[7];
    int nx, ny, y;
    HHObject *o;
    nx = (short) self->x0 / f[6] + 1;
    if (self->x6 > self->x8) {
        ny = self->x8 / h + 1;
        y = self->x6 - self->x8;
    } else {
        ny = self->x6 / h + 1;
        y = self->x8 - self->x6;
    }
    o = (HHObject *) func_00132938(nx, ny, b);
    btObjPosSet(o, 0, y);
    return o;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdamage", func_battle_01F53608);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdamage", func_battle_01F536D8);

void func_battle_01F53818(HHObject *obj, char *fmt, ...)
{
    hh_va_list ap;
    HHObject *t = func_00122C88(obj, 0x5854);
    __builtin_stdarg_start(ap, fmt);
    func_00132330(t, fmt, ap);
}

void func_battle_01F53888(HHObject *obj, int b)
{
    func_00132B60(func_00122C88(obj, 0x5854U), b);
}

void func_battle_01F538B8(HHObject *obj, int b, int c)
{
    HHObject *obj2;

    obj2 = func_00122C88(obj, 0x5854U);
    obj2->flags |= 0x440000;
    obj2->pos[0] = (float) b;
    obj2->pos[1] = (float) c;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdamage", D_battle_01F76600);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdamage", func_battle_01F53918);
