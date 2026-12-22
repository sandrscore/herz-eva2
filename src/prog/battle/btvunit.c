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

static inline void btObjPosXSet(HHObject *o, float x)
{
    o->pos[0] = x;
    o->flags |= 0x440000;
}
static inline int btVuId(int id, int on)
{
    return on ? 0x22 : id;
}
void func_battle_01F51B18(BtVunitInfo3 *arg0, BtVunitInfo2 *arg1)
{
    short r[4];
    short q[4];
    struct Vn { int id; char *name; int col; } *e;
    void *t;
    HHObject *o;
    int k;
    e = (struct Vn *) func_battle_01F3FD58(btVuId(arg1->x4, arg1->x8), D_battle_01F63FF0, 0xA8, 0xC);
    o = arg0->x10;
    func_0012B458(o);
    func_0012B7A0(o);
    func_001340A8(*(void **) o->work, e->name, 0);
    t = *(void **) o->work;
    func_00133F68(t, e->col);
    func_00134048(t, r);
    q[0] = 5;
    q[1] = 5;
    q[2] = r[2] + 5;
    q[3] = r[3] + 5;
    hhPrimAddFRect(o, q, 0x60000000);
    q[0] = 0;
    q[1] = 0;
    func_battle_01F57558(o, e->col, q, 0x80808080);
    if (arg1->x4 == 0x16) {
        k = func_battle_01F51CA8(arg1->x40);
        if (k >= 0) {
            q[0] = 0;
            q[1] = 0x24;
            func_battle_01F57558(o, k, q, 0x80808080);
        }
    }
    func_0012B4A8(o);
    arg0->x18 = arg1;
    btObjPosXSet(arg0->x14, r[2] - 0x2A);
    func_battle_01F51D08(arg0);
}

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
