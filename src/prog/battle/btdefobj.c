#include "common.h"
#include "battle.h"

struct Dn { struct Dn *next; int pad[7]; };
static inline struct Dn *dnNew(void)
{
    struct Dn *p;
    if (*(struct Dn **) &D_battle_01FE5A90 == NULL) {
        func_001051D0("btdefobj.c", 0x36, "free!=NULL");
    }
    p = *(struct Dn **) &D_battle_01FE5A90;
    *(struct Dn **) &D_battle_01FE5A90 = p->next;
    return p;
}
static inline float texScale(HHTex *t)
{
    return 0.3f / func_00130DE8(t, 0);
}
void func_battle_01F52C68(void)
{
    int i;
    struct Dn **h = (struct Dn **) &D_battle_01FE5A90;
    struct Dn *t = (struct Dn *) &D_battle_01FE59F0;
    HHTex **x;
    float f, g;
    *(struct Dn **) &D_battle_01FE5A90 = NULL;
    for (i = 0; i < 5; i++) {
        ((struct Dn *) &D_battle_01FE59F0)[i].next = *(struct Dn **) &D_battle_01FE5A90;
        *(struct Dn **) &D_battle_01FE5A90 = &((struct Dn *) &D_battle_01FE59F0)[i];
    }
    x = (HHTex **) &D_battle_01FE5A98;
    x[0] = func_00130BF8("bugyo1.hpt", 0);
    x[1] = func_00130BF8("bugyo2.hpt", 0);
    x[2] = func_00130BF8("bugyo3.hpt", 0);
    D_battle_01FE5AA4 = texScale(x[0]);
    D_battle_01FE5AA8 = texScale(x[1]);
}

void func_battle_01F52D70(void)
{
    func_00130728((HHTex *) D_battle_01FE5A98->x0);
    func_00130728((HHTex *) D_battle_01FE5A98->x4);
    func_00130728((HHTex *) D_battle_01FE5A98->x8);
}

BtCable *func_battle_01F52DA8(BtDefobjInfo *arg0, int arg1)
{
    struct Dn *p = dnNew();
    func_battle_01F52E58((BtCable *) p, arg0);
    return (BtCable *) p;
}

void func_battle_01F52E20(BtCable *cable)
{
    func_battle_01F52FF0(cable);
    *(BtCable **) cable = *(BtCable **) &D_battle_01FE5A90;
    *(BtCable **) &D_battle_01FE5A90 = cable;
}

void func_battle_01F52E58(BtCable *cable, BtDefobjInfo *self)
{
    int i;
    cable->x4 = hhObjectCreate();
    hhObjectEulerSet(cable->x4, 0x4000, 0, 0);
    btObjPosVec(cable->x4, &self->x60);
    cable->x8 = (BtUnit *) func_battle_01F52F48();
    func_001214E0((HHObject *) cable->x8, cable->x4);
    func_00122880((HHObject *) cable->x8, (void (*)(HHObject *, void *)) func_battle_01F53188);
    ((HHObject *) cable->x8)->userparam = cable;
    *(int *) &cable->xC = -1;
    for (i = 0; i < 3; i++) {
        (&cable->x10)[i] = 0;
    }
    btFlagOn((char *) &cable->x1C, 0);
    btFlagOn((char *) &cable->x1C, 1);
    func_battle_01F53090(cable);
}

HHObject *func_battle_01F52F48(void)
{
    HHObject *o = hhPrimCreate(0x76);
    func_001229B8(o, 2, 2);
    func_00122A40(o, 0);
    btObjScaleSet(o, D_battle_01FE5AA4, D_battle_01FE5AA4, D_battle_01FE5AA4);
    return o;
}

void func_battle_01F52FF0(BtCable *cable)
{
    hhObjectDestroy((HHObject *) cable->x8);
    hhObjectDestroy(cable->x4);
}

void func_battle_01F53020(BtCable *cable, int b)
{
    btFlagSet((char *) cable + 0x1C, 1, b);
    func_battle_01F53090(cable);
}

void func_battle_01F53058(BtCable *cable, int b)
{
    btFlagSet((char *) cable + 0x1C, 0, b);
    func_battle_01F53090(cable);
}

void func_battle_01F53090(BtCable *cable)
{
    int n;
    char n2;

    n2 = (char) cable->x1C;
    n = (n2 & 1) && (n2 & 2);
    func_001213D8((HHObject *) cable->x8, n);
}

void func_battle_01F530C0(BtDefobjInfo2 *self, int b)
{
    int i;
    struct Dv { int pad[4]; int v[3]; } *d = (struct Dv *) self;
    for (i = 0; i < 3 && d->v[i] != b; i++) {
        if (d->v[i] == 0) {
            d->v[i] = b;
        }
    }
}

int func_battle_01F53110(BtDefobjInfo3 *self, int b)
{
    int i;
    int j;
    for (i = 0; i < 3; i++) {
        if (self->x10[i] == b) {
            for (j = i; j < 2; j++) {
                self->x10[j] = self->x10[j + 1];
            }
            self->x10[2] = 0;
            break;
        }
    }
    return self->x10[0] == 0;
}

void func_battle_01F53188(int a, BtDefobjInfo4 *self)
{
    short p[4];
    HHObject *o;
    int t;
    self->xC++;
    switch (self->xC) {
    case 0:
        t = (int) D_battle_01FE5A98->x0;
        break;
    case 30:
        t = D_battle_01FE5A9C;
        break;
    case 38:
        t = D_battle_01FE5AA0;
        break;
    case 45:
        self->xC = 29;
        return;
    default:
        return;
    }
    o = (HHObject *) self->x8;
    func_00133F08(*(void **) o->work, (HHTex *) t);
    func_0012B458(o);
    func_0012B7A0(o);
    p[0] = 0;
    p[1] = 0;
    func_battle_01F575F8(o, 0, (void *) p, 0x80808080);
    func_0012B4A8(o);
}
