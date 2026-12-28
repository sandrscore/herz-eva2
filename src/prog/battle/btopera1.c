#include "common.h"
#include "desktop_place.h"
#include "battle.h"
#include "desktop_pointer.h"

#ifdef EVA2_DESKTOP
static int menu_lit;                /* what is chosen is highlighted */
#else
#define menu_lit 1
#endif

void func_battle_01F01698(BtOpera1Info *self, int b)
{
    self->x0 = func_battle_01F573A0(0x34, (int) D_battle_01F64130, 1);
    self->x4 = func_battle_01F573A0(0x33, (int) D_battle_01F64130, 4);
    self->x8 = func_battle_01F573A0(0x33, (int) D_battle_01F64150, func_battle_01F54318(b));
    self->xC = func_battle_01F573A0(0x33, (int) D_battle_01F64150, func_battle_01F54390(b));
    func_battle_01F59368(self->x4, self->x0);
    func_battle_01F59368(self->x8, self->x0);
    func_battle_01F59368(self->xC, self->x0);
    btObjPosSet(self->x4, 95.0f, 25.0f);
    btObjPosSet(self->x8, 12.0f, 2.0f);
    btObjPosSet(self->xC, 95.0f, 8.0f);
}

void func_battle_01F017D8(BtOpera1Info *self)
{
    HHObject *obj;
    HHObject *obj2;

    self->x0 = func_battle_01F573A0(0x34, (int) D_battle_01F64130, 3);
    obj = func_battle_01F573A0(0x34, (int) D_battle_01F64150, 5);
    self->x8 = obj;
    func_battle_01F59368(obj, self->x0);
    obj2 = self->x8;
    obj2->pos[0] = 16.0f;
    obj2->pos[1] = 2.0f;
    obj2->flags |= 0x440000;
}

void func_battle_01F01860(BtOpera1Info2 *self)
{
    hhObjectDestroy(self->x0);
}

void func_battle_01F01878(BtOpera1Info *self, int b)
{
    func_001213D8(self->x0, b);
}

void func_battle_01F01890(BtOpera1Info *self, int b, int c)
{
    short r[4];
    HHObject *o;
    r[0] = r[1] = 0;
    o = self->x0;
    func_0012B458(o);
    func_0012B7A0(o);
    func_battle_01F57558(o, b == 0, r, 0x80808080);
    func_0012B4A8(o);
    o = self->x4;
    func_0012B458(o);
    func_0012B7A0(o);
    func_battle_01F57558(o, c != 0 ? 4 : 5, r, 0x80808080);
    func_0012B4A8(o);
}

struct S2 { short x, y, ex, ey; };
void func_battle_01F01948(HHObject *arg0, int arg1)
{
    struct S2 pos;
    HHObject *o = *(HHObject **) arg0;
    func_0012B458(o);
    func_0012B7A0(o);
    pos.x = pos.y = 0;
    func_battle_01F57558(o, (arg1 != 0) ? 2 : 3, (short *) &pos, 0x80808080U);
    func_0012B4A8(o);
}

void func_battle_01F019B8(BtOpera1Info *self, int b, int c)
{
    HHObject *obj;

    obj = self->x0;
    obj->pos[0] = (float) b;
    obj->pos[1] = (float) c;
    obj->flags |= 0x440000;
}

void func_battle_01F019E8(int *p, int b)
{
    func_battle_01F593A0((HHObject *) *p, b);
}

void func_battle_01F01A00(BtSel *sel, int b)
{
    int n;

    n = hhObjectCreate();
    sel->x0 = n;
    func_00122A40((HHObject *) n, 0x700);
    func_battle_01F01CC0(sel, b);
    func_battle_01F01FB0(sel, func_0015CD38(b));
    hhObjectGroupMasterSet(sel->x4, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x8, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->xC, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x10, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x14, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x18, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x2C, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x1C, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x20, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x24, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x28, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x30, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x34, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x38, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x3C, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x40, (HHObject *) sel->x0);
    hhObjectGroupMasterSet(sel->x44, (HHObject *) sel->x0);
    func_battle_01F02268(sel, b);
}

void func_battle_01F01B38(BtSel *sel, int b2)
{
    int k = func_0015CD38(b2);
    int a, b, n;
    hhTextPrintf((HHObject *) sel->x20, "%l退院まで　　\nあと%s日", func_001527C8(func_00166DF0(b2)));
    a = func_00152BC8(b2);
    b = func_battle_01F40A10(a);
    hhTextPrintf((HHObject *) sel->x28, "%l%s", func_001527C8(a));
    hhTextPrintf((HHObject *) sel->x3C, "%l%s", func_001527C8(a));
    hhTextPrintf((HHObject *) sel->x44, "%l%s", func_001527C8(b));
    n = func_0015D150(k);
    n = func_0015D170(k) * 100 / n;
    hhTextPrintf((HHObject *) sel->x34, "%l%s", func_001527C8(n));
}

void func_battle_01F01C60(HHObject *obj)
{
    hhObjectDestroy(*(HHObject **) obj);
}

void func_battle_01F01C78(BtSel *sel, int b)
{
    func_001213D8((HHObject *) sel->x0, b);
}

void func_battle_01F01C90(BtSel *sel, int b, int c)
{
    int n;

    n = sel->x0;
    *(float *) ((char *) n + 0x80) = (float) b;
    *(float *) ((char *) n + 0x84) = (float) c;
    *(int *) ((char *) n + 0x104) = (int) (*(int *) ((char *) n + 0x104) | 0x440000);
}

void func_battle_01F01CC0(BtSel *sel, int b)
{
    HHObject *obj;
    HHObject *obj2;
    HHObject *obj3;
    HHObject *obj4;
    HHObject *obj5;
    HHObject *obj6;
    HHObject *obj7;
    HHObject *obj8;
    HHObject *obj9;
    HHObject *obj10;
    HHObject *obj11;
    HHObject *obj12;
    HHObject *obj13;
    HHObject *obj14;

    obj = func_battle_01F573A0(0x33, (int) D_battle_01F64160, 0);
    sel->x4 = obj;
    func_001214E0(obj, (HHObject *) sel->x0);
    obj8 = sel->x4;
    obj8->pos[0] = 0.0f;
    obj8->pos[1] = 0.0f;
    obj8->flags |= 0x440000;
    obj2 = func_battle_01F573A0(0x33, (int) D_battle_01F64160, 5);
    sel->xC = obj2;
    func_001214E0(obj2, sel->x4);
    obj9 = sel->xC;
    obj9->pos[0] = 8.0f;
    obj9->pos[1] = 0.0f;
    obj9->flags |= 0x440000;
    obj3 = func_battle_01F573A0(0x33, (int) D_battle_01F64160, func_battle_01F54408(b));
    sel->x14 = obj3;
    func_001214E0(obj3, sel->x4);
    obj10 = sel->x14;
    obj10->pos[0] = 124.0f;
    obj10->pos[1] = 4.0f;
    obj10->flags |= 0x440000;
    func_battle_01F01F08(sel, b);
    obj4 = func_battle_01F573A0(0x33, (int) D_battle_01F64160, 1);
    sel->x24 = obj4;
    func_001214E0(obj4, sel->x4);
    obj11 = sel->x24;
    obj11->pos[1] = 42.0f;
    obj11->pos[0] = 24.0f;
    obj11->flags |= 0x440000;
    obj5 = func_00132938(6, 1, 0x33);
    sel->x28 = obj5;
    func_00132B60(obj5, 1);
    func_001214E0(sel->x28, sel->x24);
    obj12 = sel->x28;
    obj12->pos[0] = -22.0f;
    obj12->pos[1] = 0.0f;
    obj12->flags |= 0x440000;
    obj6 = func_battle_01F573A0(0x33, (int) D_battle_01F64160, 0xC);
    sel->x1C = obj6;
    func_001214E0(obj6, sel->x4);
    obj13 = sel->x1C;
    obj13->pos[0] = 24.0f;
    obj13->pos[1] = 84.0f;
    obj13->flags |= 0x440000;
    obj7 = func_00132938(6, 2, 0x33);
    sel->x20 = obj7;
    func_00132B60(obj7, 1);
    func_001214E0(sel->x20, sel->x1C);
    obj14 = sel->x20;
    obj14->pos[0] = 80.0f;
    obj14->pos[1] = 0.0f;
    obj14->flags |= 0x440000;
}

static inline void objPut(HHObject *o, HHObject *p, float x, float y)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->flags |= 0x440000;
    hhObjectGroupMasterSet(o, p);
}
void func_battle_01F01F08(BtSel *arg0, int arg1)
{
    int r = func_00182DB8(arg1);
    int n = 0;
    if (r == 0) {
        n = func_battle_01F58510(arg1);
    }
    arg0->x2C = func_battle_01F573A0(0x33, func_00161788(n), 0);
    func_001214E0(arg0->x2C, arg0->x4);
    objPut(arg0->x2C, (HHObject *) arg0->x0, 188.0f, 44.0f);
}

void func_battle_01F01FB0(BtSel *sel, int b)
{
    HHObject *obj;
    HHObject *obj2;
    HHObject *obj3;
    HHObject *obj4;
    HHObject *obj5;
    HHObject *obj6;
    HHObject *obj7;
    HHObject *obj8;
    HHObject *obj9;
    HHObject *obj10;
    HHObject *obj11;
    HHObject *obj12;
    HHObject *obj13;
    HHObject *obj14;
    HHObject *obj15;
    HHObject *obj16;
    HHObject *obj17;
    HHObject *obj18;

    obj = func_battle_01F573A0(0x33, (int) D_battle_01F64160, 0);
    sel->x8 = obj;
    func_001214E0(obj, (HHObject *) sel->x0);
    obj11 = sel->x8;
    obj11->pos[1] = 170.0f;
    obj11->pos[0] = 0.0f;
    obj11->flags |= 0x440000;
    obj3 = func_battle_01F573A0(0x33, (int) D_battle_01F64160, 6);
    sel->x10 = obj3;
    func_001214E0(obj3, sel->x8);
    obj12 = sel->x10;
    obj12->pos[0] = 8.0f;
    obj12->pos[1] = 0.0f;
    obj12->flags |= 0x440000;
    obj4 = func_battle_01F573A0(0x33, (int) D_battle_01F64120, func_battle_01F544F8(b));
    sel->x18 = obj4;
    func_001214E0(obj4, sel->x8);
    obj13 = sel->x18;
    obj13->pos[0] = 130.0f;
    obj13->pos[1] = 0.0f;
    obj13->flags |= 0x440000;
    obj5 = func_battle_01F573A0(0x33, (int) D_battle_01F64160, 2);
    sel->x30 = obj5;
    func_001214E0(obj5, sel->x8);
    obj14 = sel->x30;
    obj14->pos[1] = 42.0f;
    obj14->pos[0] = 24.0f;
    obj14->flags |= 0x440000;
    obj6 = func_00132938(6, 1, 0x33);
    sel->x34 = obj6;
    func_00132B60(obj6, 1);
    func_001214E0(sel->x34, sel->x30);
    obj15 = sel->x34;
    obj15->pos[0] = 84.0f;
    obj15->pos[1] = 0.0f;
    obj15->flags |= 0x440000;
    obj7 = func_battle_01F573A0(0x33, (int) D_battle_01F64160, 3);
    sel->x38 = obj7;
    func_001214E0(obj7, sel->x8);
    obj16 = sel->x38;
    obj16->pos[0] = 24.0f;
    obj16->pos[1] = 84.0f;
    obj16->flags |= 0x440000;
    obj8 = func_00132938(6, 1, 0x33);
    sel->x3C = obj8;
    func_00132B60(obj8, 1);
    func_001214E0(sel->x3C, sel->x38);
    obj17 = sel->x3C;
    obj17->pos[0] = 84.0f;
    obj17->pos[1] = 0.0f;
    obj17->flags |= 0x440000;
    obj9 = func_battle_01F573A0(0x33, (int) D_battle_01F64160, 4);
    sel->x40 = obj9;
    func_001214E0(obj9, sel->x8);
    obj18 = sel->x40;
    obj18->pos[0] = 24.0f;
    obj18->pos[1] = 126.0f;
    obj18->flags |= 0x440000;
    obj10 = func_00132938(6, 1, 0x33);
    sel->x44 = obj10;
    func_00132B60(obj10, 1);
    func_001214E0(sel->x44, sel->x40);
    obj2 = sel->x44;
    obj2->pos[0] = 84.0f;
    obj2->pos[1] = 0.0f;
    obj2->flags |= 0x440000;
}

void func_battle_01F02268(BtSel *sel, int b)
{
    func_battle_01F022B8(sel, b);
    func_battle_01F024A8(sel, func_0015CD38(b));
    func_battle_01F01B38(sel, b);
}

void func_battle_01F022B8(BtSel *sel, int b)
{
    short p[4];
    HHObject *o;
    int k, n;
    p[0] = p[1] = 0;
    o = sel->x14;
    n = func_battle_01F54408(b);
    func_0012B458(o);
    func_0012B7A0(o);
    func_battle_01F57558(o, n, p, 0x80808080);
    func_0012B4A8(o);
    hhObjectDestroy(sel->x2C);
    func_battle_01F01F08(sel, b);
    k = func_battle_01F04F68(b);
    if (k == 4) {
        n = 0x10;
        func_00123280(sel->x24, 0);
        func_00123280(sel->x28, 0);
        func_00123280(sel->x2C, 1);
        func_00123280(sel->x20, 0);
    } else if (k == 5) {
        n = 0x11;
        func_00123280(sel->x24, 1);
        func_00123280(sel->x28, 1);
        func_00123280(sel->x2C, 1);
        func_00123280(sel->x20, 0);
    } else if (k == 6) {
        n = 0xF;
        func_00123280(sel->x24, 1);
        func_00123280(sel->x28, 1);
        func_00123280(sel->x2C, 1);
        func_00123280(sel->x20, 0);
    } else if (k == 2) {
        n = 0xD;
        func_00123280(sel->x24, 1);
        func_00123280(sel->x28, 1);
        func_00123280(sel->x2C, 0);
        func_00123280(sel->x20, 1);
    } else if (k == 3) {
        n = 0xE;
        func_00123280(sel->x24, 1);
        func_00123280(sel->x28, 1);
        func_00123280(sel->x2C, 1);
        func_00123280(sel->x20, 0);
    } else {
        n = 0xC;
        func_00123280(sel->x24, 1);
        func_00123280(sel->x28, 1);
        func_00123280(sel->x2C, 1);
        func_00123280(sel->x20, 0);
    }
    o = sel->x1C;
    func_0012B458(o);
    func_0012B7A0(o);
    func_battle_01F57558(o, n, p, 0x80808080);
    func_0012B4A8(o);
}

void func_battle_01F024A8(BtSel *sel, int b)
{
    short buf[8];
    HHObject *obj;
    int n;

    buf[1] = 0;
    obj = sel->x18;
    buf[0] = 0;
    n = func_battle_01F544F8(b);
    func_0012B458(obj);
    func_0012B7A0(obj);
    func_battle_01F57558(obj, n, buf, 0x80808080U);
    func_0012B4A8(obj);
    if (func_0015CFC8(b) != 0) {
        func_00123280(sel->x30, 0);
        func_00123280(sel->x34, 0);
        func_00123280(sel->x38, 0);
        func_00123280(sel->x3C, 0);
        func_00123280(sel->x40, 0);
        func_00123280(sel->x44, 0);
        return;
    }
    func_00123280(sel->x30, 1);
    func_00123280(sel->x34, 1);
    func_00123280(sel->x38, 1);
    func_00123280(sel->x3C, 1);
    func_00123280(sel->x40, 1);
    func_00123280(sel->x44, 1);
}

void func_battle_01F025D0(int *p, int b)
{
    func_battle_01F593A0((HHObject *) *p, b);
}

struct Ew { int list_num; int id[5]; char on[5]; char ix[5]; char pad[0xC8]; };
void func_battle_01F025E8(BtWork *arg0)
{
    struct Ew ew;
    int i, k, n;
    char *p;
    func_battle_01F02ED8((int *) &ew);
    if (ew.list_num > 0) {
        if (ew.list_num <= 5) {
            goto ok;
        }
    }
    {
        func_001051D0("btopera1.c", 0x5F, "ew->list_num>0 && ew->list_num<=PILOT_MAX");
    }
ok:
    for (i = 0; i < ew.list_num; i++) {
        n = func_battle_01F452E0(arg0, ew.id[i]);
        if (n >= 0) {
            ew.on[i] = 1;
            ew.ix[i] = n;
        } else {
            ew.on[i] = 0;
            ew.ix[i] = -1;
        }
    }
    func_battle_01F029A8((BtOpera1Info3 *) &ew);
    func_battle_01F1FEC0(arg0);
loop:
    k = func_battle_01F027A8((BtOpera *) &ew);
    if (k < ew.list_num) {
        if (!func_battle_01F03038((int) &ew, k)) {
                ew.on[k] = !ew.on[k];
            func_battle_01F02C40((BtOpera *) &ew);
        }
        goto loop;
    }
    if (func_battle_01F02F90((BtOpera1Info5 *) &ew)) {
        goto loop;
    }
    func_battle_01F44EF8(arg0);
    for (i = 0; i < ew.list_num; i++) {
        if (ew.on[i]) {
            func_battle_01F44F58(arg0, ew.id[i]);
        }
    }
    func_battle_01F02D28((BtOpera1Info4 *) &ew);
    hhTaskSleep(8);
}

int func_battle_01F027A8(BtOpera *opera)
{
    int r;
#ifdef EVA2_DESKTOP
    int on;

    menu_lit = desktop_lit(0);
    opera->xD0 = -1;
#endif
    func_battle_01F3E948();
    while (1) {
        func_battle_01F028D8(opera);
        hhTaskTrans();
#ifdef EVA2_DESKTOP
        for (r = 0, on = 0; r <= opera->x0; r++) {
            int row = r < opera->x0 ? r : 5;

            if (desktop_hot(HOT_ITEM, 0x20, 0x14, row == 5 ? 0x181 : 0x23 + row * 0x46, 170, row == 5 ? 30 : 60)) {
                if (opera->xCC != row)
                    func_0010FBB0(0x3F);
                opera->xCC = row;
                on = 1;
            }
        }
        on = desktop_lit(on);
        if (menu_lit != on) {
            menu_lit = on;
            opera->xD0 = -1;        /* draw them again */
        }
#endif
        if (func_battle_01F3E770(0x2C) != 0) {
            func_0010FBB0(0x3D);
            r = opera->xCC;
            break;
        }
        if (func_battle_01F3E770(0x43) != 0) {
            func_0010FBB0(0x3E);
        }
        switch (func_battle_01F3E938(0x5000)) {
        case 0x1000:
            opera->xCC--;
            if (opera->xCC < 0) {
                opera->xCC = 5;
            } else if (opera->xCC >= opera->x0) {
                opera->xCC = opera->x0 - 1;
            }
            func_0010FBB0(0x3F);
            break;
        case 0x4000:
            opera->xCC++;
            if (opera->xCC >= 6) {
                opera->xCC = 0;
            } else if (opera->xCC >= opera->x0) {
                opera->xCC = 5;
            }
            func_0010FBB0(0x3F);
            break;
        }
    }
    func_battle_01F3E960();
    return r;
}

enum Mo { MO_0, MO_1 };
typedef struct { int x0; int t[4]; } Opt;
struct Ops { char pad[0x84]; struct { int y[18]; } s; enum Mo xCC; enum Mo xD0; enum Mo xD4; int xD8; int xDC; int xE0; };
#define O ((struct Ops *) arg0)
#define T ((Opt *) arg0)
static inline void go(void *s, int n)
{
    func_battle_01F02268(s, n); func_battle_01F01C78(s, 1);
}
void func_battle_01F028D8(BtOpera *arg0)
{
    if (O->xD0 != O->xCC) {
        O->xD0 = O->xCC;
        O->xE0 = 0;
        func_battle_01F02C40(arg0);
    }
    if ((int) O->xCC != 5 && O->xD4 != O->xCC) {
        O->xD4 = O->xCC;
        func_battle_01F02268((void *) &O->s, T->t[(int) O->xCC]);
        func_battle_01F01C78((void *) &O->s, 1);

    }
    O->xE0++;
#ifdef EVA2_DESKTOP
    if (!menu_lit)
        return;
#endif
    if (O->xE0 == 0x1E) {
        func_battle_01F02CD8(arg0, 0);
    } else if (O->xE0 == 0x3C) {
        func_battle_01F02CD8(arg0, 1);
        O->xE0 = 0;
    }
}

void func_battle_01F029A8(BtOpera1Info3 *self)
{
    struct Op { int n; int id[5]; char k[12]; int o[20][4]; } *p = (struct Op *) self;
    int i;
    self->xD0 = -1;
    self->xCC = 0;
    self->xD4 = 0;
    for (i = 0; i < p->n; i++) {
        func_battle_01F01698((BtOpera1Info *) p->o[i], p->id[i]);
        func_battle_01F01890((BtOpera1Info *) p->o[i], 0, p->k[i]);
    }
    func_battle_01F017D8((BtOpera1Info *) &self->x74);
    func_battle_01F01A00(&self->x84, self->x4);
    self->xD8 = func_0014B898(D_battle_01F64140, 0, 0, 0x34);
    PLACE(BAR);
    self->xDC = func_0014B898("rslt_bg.hpt", 0, 0, 0x3E);
    PLACE(MIDDLE);
    func_0016A3D8(self->xD8, 1, 2, self->xDC, 0x34);
    func_battle_01F58B18();
    func_0016A9D8();
    func_battle_01F02AD0(self, 0x1E);
}

void func_battle_01F02AD0(BtOpera1Info3 *self, int b)
{
    int n;
    int n2;
    int n3;

    n3 = 0;
    if (b >= 0) {
        do {
            hhTaskTrans();
            n2 = func_0014FAF8(-0xEC, 0x14, n3, b);
            n = n3;
            func_battle_01F02B68(self, n2, func_0014FAF8(0x1CF, 0xCF, n, b));
            n3 += 1;
        } while (b >= n3);
    }
}

void func_battle_01F02B68(BtOpera1Info3 *self, int b, int c)
{
    int i;
    int y = 0x23;
    BtOpera1Info *w;
    for (i = 0; i < self->x0; i++, y += 0x46) {
        w = &((BtOpera1Info *) &self->x24)[i];
        func_battle_01F019B8(w, b, y);
        func_battle_01F01878(w, 1);
    }
    w = (BtOpera1Info *) &self->x74;
    func_battle_01F019B8(w, b, 0x181);
    func_battle_01F01878(w, 1);
    w = (BtOpera1Info *) &self->x84;
    func_battle_01F01C90((void *) w, c, 0x53);
    func_battle_01F01C78((void *) w, 1);
}

void func_battle_01F02C40(BtOpera *opera)
{
    BtOpera1Info *info;
    BtOpera1Info *info2;
    int n;
    int n2;
    char *ptr;
    char n3;

    n2 = 0;
    if (opera->x0 > 0) {
        ptr = &opera->x18;
        info2 = &opera->x24;
        do {
            info = info2;
            n3 = *ptr;
            ptr += 1;
            n = opera->xCC ^ n2;
            n2 += 1;
            info2 += 1;
            func_battle_01F01890(info, n == 0 && menu_lit, (int) n3);
        } while (n2 < opera->x0);
    }
    func_battle_01F01948((HHObject *) &*(int *) ((char *) opera + 0x74), opera->xCC == 5 && menu_lit);
}

void func_battle_01F02CD8(BtOpera *opera, int b)
{
    int t = opera->xCC;
    if (t != 5) {
        func_battle_01F01890((BtOpera *) &((BtPos *) ((char *) opera + 0x24))[t], b, *(char *) (t + (int) opera + 0x18));
    } else {
        func_battle_01F01948((HHObject *) ((char *) opera + 0x74), b);
    }
}

struct Os { int a[4]; };
struct Ow { int n; char p[0x20]; struct Os s[5]; struct Os t; struct Os v[4]; char q[0x14]; int xD8, xDC; };
void func_battle_01F02D28(BtOpera1Info4 *arg0)
{
    struct Ow *w = (struct Ow *) arg0;
    int i;
    func_battle_01F02DC0((void *) arg0, 0x1E);
    func_0016AA48();
    func_0016A4C8();
    func_0014B988(w->xD8);
    func_0014B988(w->xDC);
    for (i = 0; i < w->n; i++) {
        func_battle_01F01860((void *) (w->s + i));
    }
    func_battle_01F01860((void *) &w->t);
    func_battle_01F01C60((void *) &w->v);
}

void func_battle_01F02DC0(BtOpera1Info4 *self, int b)
{
    int i;
    int a;
    for (i = 0; i <= b; i++) {
        hhTaskTrans();
        a = func_0014FAA0(0x80, 0, i, b);
        func_battle_01F02E50(self, a | (a << 8) | (a << 16) | (a << 24));
    }
}

void func_battle_01F02E50(BtOpera1Info4 *self, int b)
{
    int *ptr;
    int *ptr2;
    int n;

    n = 0;
    if (self->x0 > 0) {
        ptr2 = &*(int *) ((char *) self + 0x24);
        ptr = ptr2;
        do {
            n += 1;
            func_battle_01F019E8((BtOpera1Info2 *) ptr, b);
            ptr2 += 4;
            ptr = ptr2;
        } while (n < self->x0);
    }
    func_battle_01F019E8((BtOpera1Info2 *) &*(int *) ((char *) self + 0x74), b);
    func_battle_01F025D0(&*(int *) ((char *) self + 0x84), b);
}

struct Ids { int n; int id[5]; };
void func_battle_01F02ED8(struct Ids *arg0)
{
    int i, id, n;
    arg0->n = 0;
    for (i = 0; i < 5; i++) {
        id = D_battle_01F5AA70[i];
        switch (func_battle_01F04F68(id)) {
        case 0:
        case 4:
        case 7:
        case 8:
            break;
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
        default:
            n = arg0->n;
            arg0->n = n + 1;
            arg0->id[n] = id;
            break;
        }
    }
}

int func_battle_01F02F90(BtOpera1Info5 *self)
{
    BtImInfo *info;
    BtOpera1Info5 *info2;
    int n;
    int n2;
    int n3;
    char n4;

    n = self->x0;
    n3 = 0;
    if (n > 0) {
        info2 = self + 6;
        n2 = n;
        do {
            n4 = info2->x0;
            info2 = (BtOpera1Info5 *) ((char *) info2 + 1);
            n2 -= 1;
            if ((n4 != 0)) {
                n3 += 1;
            }
        } while (n2 != 0);
    }
    if (n3 == 0) {
        func_0010FBB0(0x3E);
        func_00138528(0x67, 0x7F);
        info = (BtImInfo *) D_battle_01F62E78;
        func_battle_01F582C8(0, info);
        func_00138838(0x67);
        return 1;
    }
    if (n3 < 4) {
        return 0;
    }
    func_00138528(0x67, 0x7F);
    info = D_battle_01F62D58;
    func_battle_01F582C8(0, info);
    func_00138838(0x67);
    return 1;
}

int func_battle_01F03038(int a, int b)
{
    struct Op { int n; int id[5]; char sel[5]; } *s = (struct Op *) a;
    int r, k;
    char *w;
    if (s->sel[b] != 0) {
        return 0;
    }
    b = s->id[b];
    w = func_0015CD38(b);
    k = func_battle_01F04F68(b);
    if (k == 4) {
        func_00138528(0x67, 0x7F);
        func_battle_01F582C8(0, D_battle_01F62EE8);
        func_00138838(0x67);
        return 1;
    } else if (k == 5) {
        func_00138528(0x67, 0x7F);
        func_00161830(0);
        func_00161CE0();
        func_00161B00(D_battle_01F62F18, func_battle_01F566B0(w));
        func_00161B80();
        func_00161928();
        func_00138838(0x67);
        return 1;
    } else if (k == 6) {
        func_00138528(0x67, 0x7F);
        func_00161830(0);
        func_00161CE0();
        func_00161B00(D_battle_01F62EA8, func_battle_01F566B0(w));
        func_00161B80();
        func_00161928();
        func_00138838(0x67);
        return 1;
    } else if (k == 3) {
        func_00138528(0x67, 0x7F);
        func_00161830(0);
        func_00161CE0();
        func_00161B00(D_battle_01F62D80, func_001697A8(b));
        func_00161B80();
        func_00161BD0();
        func_00161B00(D_battle_01F62DB0);
        r = func_00162458(0, -1);
        func_00161928();
        func_00138838(0x67);
        return r != 0;
    }
    return 0;
}

int func_battle_01F031E8(BtWork *work)
{
    func_battle_01F065F0();
    func_battle_01F03238(D_battle_01F63440, work);
    func_battle_01F06670();
    return (int) D_battle_01F63440->x1;
}

void func_battle_01F03238(BtEnv *env, BtWork *work)
{
    func_battle_01F0C5A8(env, 4);
    func_battle_01F0C600(env, work);
    func_battle_01F066F0(env, work);
    func_battle_01F0E118(env);
    func_battle_01F0E338(env);
    func_battle_01F04A40(env);
    func_battle_01F0C8B0(env, 1);
    func_battle_01F58B38();
    func_battle_01F58A90(0x3C);
    func_battle_01F1FF10(work);
    do {
        hhTaskTrans();
        func_battle_01F04A40(env);
        func_battle_01F038A8(&env->x11C, env);
    } while (env->x1 == 0);
    func_battle_01F58AD0(0x3C);
    func_battle_01F0E468(env);
    func_battle_01F0C800(env);
    hhTaskSleep(8U);
}

struct GridPt { short x, z; };
struct Op {
    int x0;
    short n;
    int kind[3];
    int id[3];
    int out[3];
    struct GridPt pos[3];
    short dir[3];
    char p3E[0x9E];
    BtCity *xDC;
    char pE0[0x50];
    int on[5];
    int r[5];
    struct GridPt p[5];
    short d[5];
};
void func_battle_01F03318(BtWork *arg0)
{
    struct Op *w = (struct Op *) arg0;
    BtCity *c = w->xDC;
    struct GridPt cell;
    short e[3];
    struct GridPt *p;
    int i, j, k, idx, d, r;
    int x = func_battle_01F4E370(arg0) / 0.1f;
    if (w->n & 1) {
        if (x < *(short *) &c->xC / 2) {
            e[0] = x - 0x50;
            if (e[0] < 0) {
                e[0] = 0;
            }
            e[1] = e[0] + 0x50;
            e[2] = e[1] + 0x50;
        } else {
            e[0] = x + 0x50;
            if (e[0] >= *(short *) &c->xC) {
                e[0] = *(short *) &c->xC - 1;
            }
            e[1] = e[0] - 0x50;
            e[2] = e[1] - 0x50;
        }
    } else {
        if (x < *(short *) &c->xC / 2) {
            e[0] = x - 0x28;
            if (e[0] < 0) {
                e[0] = 0;
            }
            e[1] = e[0] + 0x50;
            e[2] = e[1] + 0x50;
        } else {
            e[0] = x + 0x28;
            if (e[0] >= *(short *) &c->xC) {
                e[0] = *(short *) &c->xC - 1;
            }
            e[1] = e[0] - 0x50;
            e[2] = e[1] - 0x50;
        }
    }
    cell.z = *(short *) &c->xE;
    k = 0;
    for (i = 0; i < w->n; i++) {
        p = &w->pos[i];
        idx = func_battle_01F053B8(w->id[i]);
        if (w->on[idx] != 0) {
            *p = w->p[idx];
            d = w->d[idx];
            if (d == -1) {
                w->dir[i] = d;
                continue;
            }
            for (j = 0; j < i; j++) {
                if (w->dir[j] == d) {
                    goto retry;
                }
            }
            w->dir[i] = d;
            continue;
        }
retry:
        if (k >= 3) {
            func_001051D0("btopera2.c", 0xC3, "j<btENTRY_SIZE");
        }
        cell.x = e[k++];
        d = func_battle_01F438C8(c, (void *) &cell, -1);
        for (j = 0; j < i; j++) {
            if (w->dir[j] == d) {
                goto retry;
            }
        }
        func_battle_01F43A58(c, d, 4, (void *) p);
        if (func_battle_01F439E8(c, p->x, p->z)) {
            func_battle_01F43A58(c, d, 0, (void *) p);
            if (func_battle_01F439E8(c, p->x, p->z)) {
                func_battle_01F43A58(c, d, 6, (void *) p);
                if (func_battle_01F439E8(c, p->x, p->z)) {
                    func_battle_01F43A58(c, d, 2, (void *) p);
                    if (func_battle_01F439E8(c, p->x, p->z)) {
                        func_001051D0("btopera2.c", 0xD4, "0");
                    }
                }
            }
        }
store:
        w->dir[i] = d;
    }
    for (i = 0; i < w->n; i++) {
        if (w->kind[i] == 2 && func_00164CA0(0xA25)) {
            r = 0;
        } else {
            idx = func_battle_01F053B8(w->id[i]);
            if (w->on[idx] != 0) {
                r = w->r[idx];
                if (func_battle_01F41680(r)) {
                    for (j = 0; j < i; j++) {
                        if (w->out[j] == r) {
                            goto four;
                        }
                    }
                }
            } else if (func_battle_01F44CA0() && i < 2) {
                r = ((int *) D_battle_01F5AA88)[i];
            } else {
four:
                r = 4;
            }
        }
        w->out[i] = r;
    }
}

void func_battle_01F03790(BtWork *work)
{
    char *m = (void *) work->xDC;
    int x = func_battle_01F4E370(work) / 0.1f;
    int n = work->x88;
    int w = *(short *) (m + 0xC);
    int odd = 0;
    int i, y;
    if (!(n & 1)) {
        odd = 8;
    }
    if (x < w / 2) {
        y = x - odd - n / 2 * 16;
        if (y < 5) {
            y = 5;
        }
    } else {
        y = x + odd + n / 2 * 16;
        if (y >= w - 5) {
            y = w - 6;
        }
        y -= n * 16;
    }
    {
        BtCell *c = (BtCell *) &work->x8C;
        for (i = 0; i < n; i++) {
            c[i].x0 = y + i * 16;
            c[i].x2 = *(short *) (m + 0xE) - 5;
        }
    }
}

void func_battle_01F038A8(BtResWork *rw, BtEnv *env)
{
    int a;
    float f;
#ifdef EVA2_DESKTOP
    BtUnit *to = desktop_map_unit(env, 0x1F);

    if (to != NULL) {
        func_battle_01F55F28(rw->x4, 0);
        func_battle_01F0B0D8((BtUnitWork *) rw, env, to, -1);
        func_battle_01F55F28(rw->x4, 1);
        if (rw->x2C == to)
            func_battle_01F03A20(rw, env);
        return;
    }
#endif
    if (func_battle_01F3E770(0x202C) != 0) {
        func_battle_01F03A20(rw, env);
        return;
    }
    if (func_battle_01F3E770(0x4043) != 0) {
        func_battle_01F039A8(rw, (BtOpera1Info6 *) env);
        return;
    }
    if (func_battle_01F3E770(0x8080) != 0) {
        func_battle_01F0B010(rw, env, 1);
        return;
    }
    if (func_battle_01F3E770(0x1010) != 0) {
        func_battle_01F0B010(rw, env, 2);
        return;
    }
    if (MAP_STICK(env, env->xA0, &a, &f) != 0) {
        func_battle_01F38118(env->xA0, (int) env, a, f);
        func_battle_01F0AB98(rw, env);
    }
}

void func_battle_01F039A8(BtResWork *rw, BtOpera1Info6 *self)
{
    func_battle_01F0ADD0(rw, 0);
    if (func_battle_01F200A0((void *) self->x208) == 0) {
        func_battle_01F04448((int) rw, self);
        if (self->x1 != 0) {
            return;
        }
    }
    func_battle_01F0ADD0(rw, 1);
}

void func_battle_01F03A20(BtResWork *rw, BtEnv *env)
{
    int r;
    switch (func_battle_01F04500(rw->x2C)) {
    default:
        func_001051D0("btopera2.c", 0x1A0, "0");
    case 1:
        func_0010FBB0(0x3D);
        func_battle_01F1FF60(env->x208);
    retry:
        r = func_battle_01F043B8(env);
        break;
    case 2:
        func_0010FBB0(0x3D);
        r = 1;
        break;
    case 3:
        func_0010FBB0(0x3D);
        func_battle_01F0AFC8((void *) rw->x2C);
        func_battle_01F04548(rw, env);
        return;
    case 0:
    case 4:
        func_0010FBB0(0x3E);
        return;
    }
    switch (r) {
    case 0:
        break;
    case 2:
        if (func_battle_01F03B90((void *) rw->x2C) != 0) {
            goto retry;
        }
        func_battle_01F04A78(env, rw->x2C->x4);
        break;
    case 4:
        func_battle_01F0AF80((void *) rw->x2C);
        func_battle_01F04548(rw, env);
        break;
    case 1:
        func_battle_01F03BD0(rw, env);
        break;
    }
}

int func_battle_01F03B90(BtOpera1Info7 *self)
{
    if (btFlagGet(&self->x15, 4)) {
        func_battle_01F582C8(0, D_battle_01F63040);
        return 1;
    }
    return 0;
}

void func_battle_01F03BD0(BtResWork *rw, BtEnv *env)
{
#ifdef EVA2_DESKTOP
    BtUnit saved;                   /* on the PS2, p is its second part, right behind buf */
    char *buf = (char *) &saved;
    BtPos *p = &saved.x60;
#else
    char buf[96];
    BtPos p[5];
#endif
    int a;
    float f;
    int r;
    BtUnit *t = rw->x2C;
    BtUnit *cur = env->xA0;
    if (t == NULL) {
        func_001051D0("btopera2.c", 0x1F0, "target!=NULL");
    }
    if (btFlagGet(t->flag, 3) && func_battle_01F3BF18(t) != 0) {
        func_battle_01F3BE98(t);
    }
    func_battle_01F03EB8(t, buf, 0);
    func_battle_01F03EB8(t, buf, 1);
    btFlagOn(t->flag, 16);
    btFlagOff(&rw->x0, 3);
    func_battle_01F0CF70(env, 0);
    func_battle_01F0CC58(env, t);
    func_battle_01F0AC78(rw, (int) env);
    for (;;) {
        hhTaskTrans();
        func_battle_01F04A40(env);
        if (func_battle_01F3E770(0x202C) != 0 || MAP_ARRIVED()) {
            func_0010FBB0(0x3D);
            func_battle_01F0ADD0(rw, 0);
            func_battle_01F03EB8(t, buf, 2);
            r = func_battle_01F03FB0(t, env);
            func_battle_01F03EB8(t, buf, 1);
            func_battle_01F0ADD0(rw, 1);
            if (r != 0) {
                break;
            }
        }
        if (func_battle_01F3E770(0x4043) != 0) {
            func_0010FBB0(0x4F);
            func_battle_01F36ED8(t, p);
            func_battle_01F36ED8(cur, p);
            break;
        }
        if (func_battle_01F3E770(0x8080) != 0) {
            func_battle_01F0B010(rw, env, 1);
            func_battle_01F36ED8(cur, &t->x60);
        } else if (func_battle_01F3E770(0x1010) != 0) {
            func_battle_01F0B010(rw, env, 2);
            func_battle_01F36ED8(cur, &t->x60);
        }
#ifdef EVA2_DESKTOP
        desktop_map_unit(env, 0);
#endif
        if (MAP_STICK(env, t, &a, &f) != 0) {
            func_battle_01F38118(t, (int) env, a, f);
            func_battle_01F0AB98(rw, env);
            func_battle_01F36ED8(cur, &t->x60);
        }
    }
    func_battle_01F03EB8(t, buf, 2);
    btFlagOff(t->flag, 16);
    btFlagOff(&rw->x0, 3);
    if (btFlagGet(t->flag, 3)) {
        func_battle_01F06B58(t, env, env->x208, (int) t->x2F);
        func_001433A8("btEvaIsPowerConnect():%d\n", func_battle_01F3BF18(t));
    }
    func_battle_01F0CC58(env, cur);
    func_battle_01F0CF70(env, 1);
    func_battle_01F0AC78(rw, (int) env);
}

void func_battle_01F03EB8(BtUnit *unit, BtUnit *unit2, int c2)
{
    switch (c2) {
    default:
        func_001051D0("btopera2.c", 0x24D, "0");
    case 0:
        func_0010CF78(unit2, unit, 0xB0);
        break;
    case 1:
        unit->x2E = 0;
        *(int *) &unit->x50 = 0;
        *(int *) &unit->x88 = 0x10000;
        *(int *) &unit->x4C = 0;
        *(float *) &unit->x48 = 0.064999994f;
        *(float *) &unit->x44 = 0.064999994f;
        break;
    case 2:
        unit->x2E = unit2->x2E;
        *(int *) &unit->x88 = *(int *) &unit2->x88;
        *(float *) &unit->x48 = *(float *) &unit2->x48;
        *(int *) &unit->x50 = *(int *) &unit2->x50;
        *(float *) &unit->x44 = *(float *) &unit2->x44;
        *(int *) &unit->x4C = *(int *) &unit2->x4C;
        break;
    }
}

struct Wx { char pad[0x8C]; BtCell c[3]; };
int func_battle_01F03FB0(BtUnit *arg0, BtEnv *arg1)
{
    BtOpera1Info8 p;
    BtPos v;
    BtOpera1Info8 q;
    int a[4];
    int n = arg0->x2F;
    BtWork *w = arg1->x208;
    int i, best = -1, id;
    int c, j;
    p.x0 = (arg0->x60.x + 0.05f) / 0.1f;
    p.x2 = (arg0->x60.z + 0.05f) / 0.1f;
    for (i = 0; i < 9; i++) {
        q.x0 = p.x0 + D_battle_01F5AA90[i].x0;
        q.x2 = p.x2 + D_battle_01F5AA90[i].x2;
        switch (func_battle_01F04328((BtCity *) w->xDC, &q, arg0)) {
        default:
            func_001051D0("btopera2.c", 0x287, "0");
        case 2:
            best = i;
            goto found;
        case 1:
            best = i;
            break;
        case 0:
            break;
        }
    }
    if (best < 0) {
        func_battle_01F582C8(0, (BtImInfo *) D_battle_01F62F80);
        return 0;
    }
found:
    p.x0 += D_battle_01F5AA90[best].x0;
    p.x2 += D_battle_01F5AA90[best].x2;
    if (btFlagGet(arg0->flag, 3)) {
        if (btFlagGet(arg0->flag, 11)) {
            id = -1;
        } else {
            c = func_battle_01F43B00((BtCity *) w->xDC, &p, a, 2);
            if (c == 0) {
                func_battle_01F582F0(0, (char *) D_battle_01F62FA0, func_001527C8(func_battle_01F41CC8()));
                if (func_001615B0((char **) D_battle_01F5AAB8)) {
                    return 0;
                }
                id = -1;
            } else {
                for (j = 0; j < c; j++) {
                    id = a[j];
                    if (func_battle_01F042D8(w, n, id) == 0) {
                        goto ok;
                    }
                }
                func_battle_01F582C8(0, D_battle_01F62FE8);
                return 0;
            }
        }
ok:
        w->x2C[n].x0 = p.x0;
        w->x2C[n].x2 = p.x2;
        (&w->x38)[n] = id;
    } else {
        ((struct Wx *) w)->c[n].x0 = p.x0;
        ((struct Wx *) w)->c[n].x2 = p.x2;
    }
    v.x = p.x0 * 0.1f;
    v.z = p.x2 * 0.1f;
    func_battle_01F36ED8(arg0, &v);
    return 1;
}

int func_battle_01F042D8(BtWork *work, int b, int c)
{
    int i;
    for (i = 0; i < work->x4; i++) {
        if (i != b && (&work->x38)[i] == c) {
            return 1;
        }
    }
    return 0;
}

int func_battle_01F04328(BtCity *city, BtOpera1Info8 *self, BtUnit *unit)
{
    int buf[4];
    int n2;

    n2 = 0;
    if (!(func_battle_01F439E8(city, (int) self->x0, (int) self->x2) & unit->x2E)) {
        if (btFlagGet(unit->flag, 3) && (func_battle_01F43B00(city, self, buf, 2) == 0)) {
            return 1;
        }
        n2 = 2;
        return n2;
    }
    return n2;
}

int func_battle_01F043B8(BtEnv *env)
{
    int n;

    n = func_battle_01F04650();
    switch (n) {
    default:
        return 0;
    case 0:
        func_battle_01F1FFB0(env->x208);
        return 1;
    case 1:
        func_battle_01F20000(env->x208);
        return 2;
    case 2:
        func_battle_01F20050(env->x208);
        return 4;
    }
}

void func_battle_01F04448(int a, BtOpera1Info6 *self)
{
    int n;

    if (func_battle_01F44B80() != 0) {
        D_battle_01F5AAC8->x8 = 0;
    } else {
        D_battle_01F5AAC8->x8 = (int) D_battle_01F62B60;
    }
    n = func_001615B0(&D_battle_01F5AAC8->x0);
    switch (n) {
    case 0:
        func_battle_01F0CD40((BtEnv *) self, 1);
        return;
    case 2:
        func_battle_01F0CD40((BtEnv *) self, 2);
        return;
    case 1:
        return;
    }
}

int func_battle_01F04500(BtUnit *unit)
{
    if (unit != NULL) {
        if (btFlagGet(unit->flag, 3)) {
            return 1;
        }
        if (unit->x4 == 0x11) {
            return 2;
        }
        if (unit->x4 == 0x16) {
            return 3;
        }
        return 4;
    }
    return 0;
}

void func_battle_01F04548(BtResWork *rw, BtEnv *env)
{
    char *ptr;
    char *ptr2;
    unsigned int n;

    if (env->xA0 != env->x98) {
        ptr2 = "\026\001移動終了 \026\002キャンセル";
    } else {
        n = func_battle_01F04500(rw->x2C);
        switch (n) {
        default:
            func_001051D0("btopera2.c", 0x374, "0");
        case 1:
            ptr2 = "\026\001メニュー　\026\002終了";
            break;
        case 2:
            ptr2 = "\026\001移動　\026\002終了";
            break;
        case 3:
            ptr2 = "\026\001情報　\026\002終了";
            break;
        case 0:
        case 4:
            ptr2 = "\026\002終了";
            break;
        }
    }
    if (env->xE4 != 0) {
        ptr = "\026\003エヴァへ \026\004国連軍へ";
    } else {
        ptr = "\026\003エヴァへ";
    }
    func_0014C760(rw->x4);
    func_0014C6B0(rw->x4, "%s %s", ptr2, ptr);
}

int func_battle_01F04650(void)
{
    BtOpera1Info10 s;
    int r, k;
    func_battle_01F04768(&s);
    s.xC = 0;
    s.x10 = -1;
#ifdef EVA2_DESKTOP
    menu_lit = desktop_menu_opens();
#endif
    func_battle_01F3E948();
    while (1) {
        func_battle_01F048F0(&s);
        hhTaskTrans();
#ifdef EVA2_DESKTOP
        for (k = 0, r = 0; k < 3; k++) {
            if (desktop_hot(HOT_ITEM, 0x20, 160, 224 + 32 * k, 72, 30)) {
                if (s.xC != k)
                    func_0010FBB0(0x3F);
                s.xC = k;
                r = 1;
            }
        }
        r = desktop_lit(r);
        if (menu_lit != r) {
            menu_lit = r;
            s.x10 = -1;             /* draw them again */
        }
#endif
        if (func_battle_01F3E918() != 0) {
            func_0010FBB0(0x3D);
            r = s.xC;
            break;
        }
        if (func_battle_01F3E848() != 0) {
            r = -1;
            func_0010FBB0(0x4F);
            break;
        }
        k = func_battle_01F3E938(0x5000);
        switch (k) {
        case 0x1000:
            s.xC--;
            if (s.xC < 0) {
                s.xC = 2;
            }
            func_0010FBB0(0x3F);
            break;
        case 0x4000:
            s.xC++;
            if (s.xC >= 3) {
                s.xC = 0;
            }
            func_0010FBB0(0x3F);
            break;
        }
    }
    func_battle_01F3E960();
    func_battle_01F048A8((HHObject *) &s);
    return r;
}

void func_battle_01F04768(BtOpera1Info9 *self)
{
    HHObject **p = (HHObject **) self;
    int i;
    for (i = 0; i < 3; i++) {
        p[i] = func_battle_01F04958(NULL, 0, i);
        btObjPosSet(p[i], 160.0f, 224.0f);
        func_001213D8(p[i], 1);
    }
    for (i = 0; i < 9; i++) {
        hhTaskTrans();
        btObjPosSet(p[1], 160.0f, func_0014FAA0(0xE0, 0x100, i, 8));
        btObjPosSet(p[2], 160.0f, func_0014FAA0(0xE0, 0x120, i, 8));
    }
}

void func_battle_01F048A8(HHObject **obj)
{
    int i;
    for (i = 0; i < 3; i++) {
        hhObjectDestroy(obj[i]);
    }
}

void func_battle_01F048F0(BtOpera1Info10 *self)
{
    int i;
    if (self->x10 != self->xC) {
        self->x10 = self->xC;
        for (i = 0; i < 3; i++) {
            func_battle_01F04958(self->x0[i], self->xC == i && menu_lit, i);
        }
    }
}

HHObject *func_battle_01F04958(HHObject *obj, int b, int c)
{
    short buf[8];
    HHObject *n2;
    int n;

    n2 = obj;
    if (n2 == NULL) {
        n2 = func_battle_01F573A0(0x3E, (int) "command.hpt", 0);
    }
    n = b != 0;
    func_0012B458(n2);
    func_0012B7A0(n2);
    buf[1] = 0;
    buf[0] = 0;
    func_battle_01F57558(n2, n, buf, 0x80808080U);
    switch (c) {
    case 0:
        n = 2;
        break;
    case 2:
        n = 4;
        break;
    case 1:
        n = 3;
        break;
    }
    func_battle_01F57558(n2, n, buf, 0x80808080U);
    func_0012B4A8(n2);
    return n2;
}

void func_battle_01F04A40(BtEnv *env)
{
    func_battle_01F0CC70(env);
    func_battle_01F0FA20(env);
    func_battle_01F0FE48(env);
    func_battle_01F0DA80(env);
}

void func_battle_01F04A78(BtEnv *env, int b)
{
    int l[20];
    BtInfoInfo info;
    BtWork *w = env->x208;
    info.x4 = func_battle_01F45298(w, b);
    info.x0 = (BtRefInfo *) w;
    info.x8 = env;
    func_battle_01F04CF0((BtUlist *) l);
    func_battle_01F106E8(env, "%1i決定　%2iキャンセル");
    func_battle_01F2F1D8((BtInfoInfo8 *) l, w->x20[info.x4], &info);
    func_battle_01F04548(&env->x11C, env);
}

struct Rl { int x0; short n; int a[6]; int b[6]; };
int func_battle_01F04AF8(int arg0, BtInfoInfo *arg1)
{
    struct Rl *r = (struct Rl *) arg1->x0;
    void *l = (void *) arg1->x8;
    int sel = (int) arg1->x4;
    int i;
    if (func_battle_01F41680(arg0) != 0) {
        for (i = 0; i < r->n; i++) {
            if (i == sel) {
                continue;
            }
            if (r->b[i] != arg0) {
                continue;
            }
            if (func_battle_01F04C40(arg0, r->a[i], r->a[sel]) != 0) {
                func_battle_01F04BD0(l, i, 0);
                break;
            }
            return 1;
        }
    }
    func_battle_01F04BD0(l, sel, arg0);
    return 0;
}

void func_battle_01F04BD0(BtEnv *env, int b, int c2)
{
    BtWork *w = env->x208;
    BtUnit *eva;
    w->x20[b] = c2;
    eva = func_battle_01F0DE78(env, w->x8[b]);
    if (eva == NULL) {
        func_001051D0("btopera3.c", 0x7A, "eva!=NULL");
    }
    func_battle_01F3C008(eva, c2);
}

int func_battle_01F04C40(int a, int b, int c)
{
    int n2;
    void *ptr;

    func_00161830(0);
    func_00161CE0();
    ptr = func_battle_01F41710(a);
    func_00161B00("%sは\n%sが装備しています。", ptr, func_battle_01F566B0(b));
    func_00161B80();
    func_00161BD0();
    func_00161B00("外して,%sに装備しますか？", func_battle_01F566B0(c));
    n2 = func_00162458(1, -1);
    func_00161928();
    return n2 == 0;
}

void func_battle_01F04CF0(BtUlist *list)
{
    list->x0 = 0;
    if (func_battle_01F44B80() != 0) {
        func_battle_01F04E18(list);
        return;
    }
    func_battle_01F04E18(list);
    if (func_00164CA0(0xA28) != 0) {
        btUlistAdd(list, 9);
        btUlistAdd(list, 0xA);
    }
    if (func_00164CA0(0xA0C) != 0) {
        btUlistAdd(list, 0xC);
        btUlistAdd(list, 0xD);
        btUlistAdd(list, 0xB);
    }
}

void func_battle_01F04E18(BtUlist *list)
{
    int i;

    for (i = 0; i < 4; i++) {
        btUlistAdd(list, D_battle_01F5AAD8[i]);
    }
}

void func_battle_01F04E68(BtWork *work)
{
    int n;
    int n2;

    func_battle_01F05298((int) work);
    func_battle_01F57110();
    func_battle_01F589D0();
    n2 = hhFileArchiveLoad("btl/operat.har");
    func_battle_01F1FE48(work);
    if (btFlagGet(&work->x0, 3)) {
        goto block_3;
    }
    work->x0 |= 8;
    func_battle_01F03790(work);
    if (func_battle_01F44B80() != 0) {
        goto block_5;
    }
    func_battle_01F44EF8(work);
block_3:
    if (func_battle_01F44B80() != 0) {
        goto block_5;
    }
    func_battle_01F025E8(work);
block_5:
    func_battle_01F03318(work);
    func_battle_01F450A0(work);
    n = func_battle_01F031E8(work);
    func_battle_01F05428(work);
    if (n == 1) {
        goto block_8;
    }
    if (n == 2) {
        goto block_3;
    }
    func_001051D0("btoperat.c", 0x48, "0");
block_8:
    func_00114F88(n2);
    return;
}

int func_battle_01F04F68(int a2)
{
    int n, a, r;
    switch (a2) {
    case 0xD:
        if (func_battle_01F449A0() == 0xB) {
            r = 0;
            break;
        }
        if (func_00164CA0(0xA09)) {
            goto ok;
        }
        r = 0;
        break;
    case 0xF:
        if (!func_00164CA0(0xA0A)) {
            r = 0;
            break;
        }
    case 1:
    case 2:
    case 3:
ok:
        n = func_00166B80(a2);
        switch (n) {
        case 4:
            return 4;
        case 1:
        case 2:
        default:
            a = func_0015CD38(a2);
            if (func_0015CFC8(a)) {
                return 5;
            }
            if (func_battle_01F59180(a)) {
                return 6;
            }
            if (n == 2) {
                return 2;
            }
            return func_00152BC8(a2) < 30 ? 3 : 1;
        case 0:
        case 3:
            r = 0;
            break;
        }
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

void func_battle_01F050B0(void)
{
    int n;

    func_battle_01F05130();
    n = func_00159D20();
    func_00159D30(4, "btOperationTest");
    func_battle_01F44D08(D_battle_01F632C0);
    func_battle_01F4E110(D_battle_01F632C0);
    func_battle_01F04E68(D_battle_01F632C0);
    func_battle_01F44EC8(D_battle_01F632C0);
    func_00159D30(n, "btOperationTest");
}

void func_battle_01F05130(void)
{
    int c = 0, i;
    char *a;
    void *w = func_0014DAB0(0x4000, 0x4000, 0xA, 5, -1);
retry:
    func_0014E3C0(w);
        for (i = 0; i < 5; i++) {
            a = func_battle_01F560E0(((int *) D_battle_01F5AAE8)[i]);
            func_0014DD50(w, "%s:%s", a, func_battle_01F56D10(((int *) D_battle_01F5AB00)[i]));
        }
        c = func_0014DDF8(w, c);
        if (c >= 0) {
        ((int *) D_battle_01F5AB00)[c]++;
        if (((int *) D_battle_01F5AB00)[c] >= 9) {
            ((int *) D_battle_01F5AB00)[c] = 0;
        }
        goto retry;
    }
    for (i = 0; i < 5; i++) {
        func_battle_01F42E98(((int *) D_battle_01F5AAE8)[i], ((int *) D_battle_01F5AB00)[i]);
    }
    func_0014DC50(w);
}

struct Nb { unsigned char a, b; };
static inline void btNibLo(unsigned char *p)
{
    *p &= 0xF;
}
static inline void btNibHi(unsigned char *p)
{
    *p &= 0xF0;
}
void func_battle_01F05298(int arg0)
{
    struct Nb *p = (struct Nb *) &D_battle_01F632C0->x0;
    int w;
    if (D_001DC368 < 0) {
        if (func_00164CA0(0xA1D) != 0) {
            ((void (*)(char *)) func_battle_01F41F58)("作戦設定");
        } else {
        w = func_0014C5D0(0x4000, 0x4000, 0xA, 3, 1);
        func_0014C6B0(w, "作戦設定\nチュートリアルする？");
        if (func_0014C9F8(w, 1, 1) == 0) {
            D_001DC368 |= 0x40000000;
            func_00164C18(0xA1D, 0);
            btNibLo(&p->a);
            btNibHi(&p->b);
        } else {
            func_00164C18(0xA1D, 1);
        }
        func_0014C610(w);
        }
    }
}

int func_battle_01F053B8(int a)
{
    int i;
    for (i = 0; i < 5; i++) {
        if (D_battle_01F5AB18[i] == a) {
            return i;
        }
    }
    func_001051D0("btoperat.c", 0x10C, "0");
}

struct W5 { char pad[0x130]; int on[5]; int v[5]; char w[5][4]; short s[4]; };
struct Pt { short x, y; };
struct Ps { short a, b; };
struct W7 { char pad[0x130]; int on[5]; int v[5]; struct Ps w[5]; short s[4]; };
struct W8 { char pad[0x14]; int id[3]; int v[3]; struct Ps w[3]; short s[3]; };
void func_battle_01F05428(BtWork *arg0)
{
    int n = arg0->x4;
    int i, k;
    if (func_battle_01F44B80() != 0) {
        n = 1;
    }
    for (i = 0; i < n; i++) {
        k = func_battle_01F053B8(arg0->x14[i]);
        ((struct W7 *) arg0)->on[k] = 1;
        ((struct W7 *) arg0)->w[k] = ((struct W8 *) arg0)->w[i];
        ((struct W7 *) arg0)->v[k] = ((struct W8 *) arg0)->v[i];
        ((struct W7 *) arg0)->s[k] = ((struct W8 *) arg0)->s[i];
    }
}
