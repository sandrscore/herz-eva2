#include "common.h"
#include "battle.h"

void func_battle_01F57378(int a, int b)
{
    func_00153C10(a, b);
    func_00152ED8(a);
}

int func_battle_01F573A0(int a, int b, int c)
{
    return func_battle_01F573C0(a, (char *) b, c, 0x80808080);
}

HHObject *func_battle_01F573C0(int a, char *buf, int c, int d)
{
    HHObject *n;

    n = hhPrimCreate(a);
    func_001229B8(n, 2, 2);
    func_001340A8(*(void **) n->work, buf, 0);
    func_0012B7A0(n);
    func_battle_01F57558(n, c, D_battle_01F64428, (unsigned int) d);
    func_0012B4A8(n);
    return n;
}

int func_battle_01F57458(int a, int b, int c)
{
    return func_battle_01F57478(a, (char *) b, c, 0x80808080);
}

HHObject *func_battle_01F57478(int a, char *buf, int c, int d)
{
    short buf2[8];
    HHObject *n;

    n = hhPrimCreate(a);
    func_001229B8(n, 2, 2);
    func_001340A8(*(void **) n->work, buf, 0);
    buf2[0] = 0;
    buf2[1] = 0;
    func_0012B7A0(n);
    func_battle_01F575F8(n, c, buf2, (unsigned int) d);
    func_0012B4A8(n);
    return n;
}

int func_battle_01F57518(HHObject *obj)
{
    return func_001340F0(*(void **) obj->work);
}

int func_battle_01F57538(HHObject *obj)
{
    return func_001340F8(*(void **) obj->work);
}

void func_battle_01F57558(HHObject *obj, int b, short *p, unsigned int d)
{
    void *mat = *(void **) obj->work;
    short sz[4];
    func_00133F68(mat, b);
    func_00134048(mat, sz);
    p[2] = p[0] + sz[2];
    p[3] = p[1] + sz[3];
    hhPrimAddTRect(obj, b, p, d);
}

void func_battle_01F575F8(HHObject *obj, int b, BtPrimInfo2 *self, unsigned int d)
{
    short r[4];
    void *f = *(void **) obj->work;
    func_00133F68(f, b);
    func_00134048(f, r);
    self->x0 -= r[2] / 2;
    self->x2 -= r[3] / 2;
    self->x4 = self->x0 + r[2];
    self->x6 = self->x2 + r[3];
    func_0012D878(obj, b, (short *) self, d);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F576D0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F57818);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F57990);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F57AA0);

void func_battle_01F57BC0(void)
{
    int i = 0;
loop:
    i = func_0015B4F8((GmMenuItem *) D_battle_01F64430, 4, 0x4000, 0x4000, i);
    if (i >= 0) {
        D_battle_01F64430[i].x4();
        goto loop;
    }
}

void func_battle_01F57C38(void)
{
    HHObject *obj;

    obj = hhPrimCreate(0xA);
    func_0012B7A0(obj);
    func_battle_01F57AA0(obj, 0x64, 0x32, 0x40404040);
    func_0012B4A8(obj);
    obj->pos[0] = 256.0f;
    obj->pos[1] = 224.0f;
    obj->flags |= 0x440000;
    func_001213D8(obj, 1);
    func_battle_01F3E7E8();
    hhObjectDestroy(obj);
}

void func_battle_01F57CC8(void)
{
    HHObject *obj;

    obj = hhPrimCreate(0xA);
    func_0012B7A0(obj);
    func_battle_01F576D0(obj, 0x64, 0x2000, 0x40404040);
    func_0012B4A8(obj);
    obj->pos[0] = 256.0f;
    obj->pos[1] = 224.0f;
    obj->flags |= 0x440000;
    func_001213D8(obj, 1);
    func_battle_01F3E7E8();
    hhObjectDestroy(obj);
}

void func_battle_01F57D58(void)
{
    HHObject *obj;

    obj = hhPrimCreate(0xA);
    func_0012B7A0(obj);
    func_battle_01F57990(obj, 0x64, 0x40404040);
    func_0012B4A8(obj);
    obj->pos[0] = 256.0f;
    obj->pos[1] = 224.0f;
    obj->flags |= 0x440000;
    func_001213D8(obj, 1);
    func_battle_01F3E7E8();
    hhObjectDestroy(obj);
}

void func_battle_01F57DE8(void)
{
    HHObject *obj;

    obj = hhPrimCreate(0xA);
    func_0012B7A0(obj);
    func_battle_01F57818(obj, 0x64, 0x80808080, 0x32, 0x20202020);
    func_0012B4A8(obj);
    obj->pos[0] = 256.0f;
    obj->pos[1] = 224.0f;
    obj->flags |= 0x440000;
    func_001213D8(obj, 1);
    func_battle_01F3E7E8();
    hhObjectDestroy(obj);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btprim", D_battle_01F77EF0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btprim", D_battle_01F77F00);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btprim", D_battle_01F77F10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btprim", D_battle_01F77F20);
