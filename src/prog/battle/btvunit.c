#include "common.h"
#include "battle.h"

void func_battle_01F51910(BtEnv *env, int b, int c)
{
    struct Vu { short x, y; int h1, h2; HHTextFont *f; HHObject *o; HHObject *t; int x18; int x1C; } *s = (struct Vu *) env;
    HHObject *o;
    s->x = b;
    s->y = c;
    s->h1 = func_00130BF8("vunit1.hpt", 0);
    s->h2 = func_00130BF8("vunit2.hpt", 0);
    s->f = (HHTextFont *) func_battle_01F407F0((int) D_battle_01F64250);
    s->o = hhPrimCreate(0x3E);
    btObjPosSet(s->o, b, c);
    s->t = func_00132968(s->f, 8, 1, 0x3D);
    o = s->t;
    o->pos[0] = 92.0f;
    o->pos[1] = 19.0f;
    o->flags |= 0x440000;
    btObjScaleSet(s->t, 0.95f, 0.95f, 0.95f);
    func_001214E0(s->t, s->o);
    s->x18 = 0;
    s->x1C = -1;
}

void func_battle_01F51A48(BtEnv *env)
{
    hhObjectDestroy(*(HHObject **) ((char *) env + 0x14));
    hhObjectDestroy(*(HHObject **) ((char *) env + 0x10));
    func_00130728(*(HHTex **) ((char *) env + 4));
    func_00130728(*(HHTex **) ((char *) env + 8));
    hhTaskSleep(2U);
    func_00116708(*(HHFontSet **) ((char *) env + 0xC));
}

void func_battle_01F51A98(BtEnv *env, int b)
{
    func_001213D8(*(HHObject **) ((char *) env + 0x10), b);
    func_001213D8(*(HHObject **) ((char *) env + 0x14), b);
}

void func_battle_01F51AD8(BtVunitInfo *self, int b)
{
    func_00123280((HHObject *) self->x10, b);
    func_00123280((HHObject *) self->x14, b);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btvunit", func_battle_01F51B18);

int func_battle_01F51CA8(int a)
{
    switch (a) {
    case 3:
        return 7;
    case 4:
        return 8;
    case 7:
        return 9;
    case 8:
        return 0xA;
    case 9:
        return 0xB;
    case 10:
        return 0xC;
    default:
        return -1;
    }
}

void func_battle_01F51D08(BtVunitInfo3 *self)
{
    BtVunitInfo2 *info;
    short n;

    info = self->x18;
    if (info != NULL) {
        n = info->x20;
        if (self->x1C != n) {
            self->x1C = (int) n;
            hhTextPrintf((HHObject *) self->x14, "%l%3d", n);
        }
    }
}
