#include "common.h"
#include "battle.h"

void func_battle_01F49488(void)
{
    HHTex *t;
    D_battle_01FDE338 = func_00130BF8("btl02.hpt", 0);
    t = func_00130BF8("gauge00", 0);
    func_00130FC0(t, (HHTexCell *) D_battle_01FDE340, 0);
    func_00130FC0(t, (HHTexCell *) D_battle_01FDE348, 1);
    func_00130FC0(t, (HHTexCell *) D_battle_01FDE350, 2);
    ((void (*)(HHTex *)) func_00130728)(t);
    D_battle_01FDE4AC = 0;
}

void func_battle_01F49520(void)
{
    func_00130728((HHTex *) D_battle_01FDE338);
}

struct Gau { int x[5]; };
HHObject *func_battle_01F49540(int arg0, int arg1)
{
    struct Gau *s;
    if (D_battle_01FDE4AC >= 0x11) {
        func_001051D0("btgauge.c", 0x46, "bt_gauge_num<btGAUGE_SIZE");
    }
    s = &((struct Gau *) D_battle_01FDE358)[D_battle_01FDE4AC++];
    func_battle_01F495F8((void *) s, arg0, arg1);
    return (HHObject *) s;
}

void func_battle_01F495E0(int a)
{
    func_battle_01F498D8((void *) a);
}

void func_battle_01F495F8(BtGaugeInfo *self, int b, int c)
{
    BtRefInfo50 *info;
    BtRefInfo50 *info2;
    char *ptr;

    self->x0 = c;
    self->x8 = func_battle_01F496B8(0x6C, "gauge00", c);
    if (b == 0) {
        ptr = "gauge01";
    } else {
        ptr = "gauge02";
    }
    info2 = func_battle_01F496B8(0x6B, ptr, c);
    self->xC = info2;
    hhObjectGroupMasterSet((HHObject *) info2, (HHObject *) self->x8);
    info = self->xC;
    self->x10 = info->xD0;
    func_00122820((HHObject *) info, (void (*)(HHObject *, void *)) func_battle_01F497B8);
    self->xC->xE8 = self;
    func_battle_01F499A8(self, 0.0f);
    func_battle_01F49978(self, 0);
}

HHObject *func_battle_01F496B8(int a, char *buf, int c)
{
    unsigned short r[4];
    HHObject *o = hhPrimCreate(a);
    func_001229B8(o, 2, 2);
    func_001340A8(*(void **) o->work, buf, 0);
    func_0012B7A0(o);
    r[0] = 0;
    r[1] = 0;
    r[2] = D_battle_01FDE340->x4;
    r[3] = D_battle_01FDE340->x6;
    hhPrimAddTRect(o, 0, (void *) r, 0x80808080U);
    r[0] = r[2];
    r[2] = c - D_battle_01FDE354;
    hhPrimAddTRect(o, 1, (void *) r, 0x80808080U);
    r[0] = r[2];
    r[2] = c;
    hhPrimAddTRect(o, 2, (void *) r, 0x80808080U);
    func_0012B4A8(o);
    return o;
}

struct Gg { int w; float s; int x8, xC; void (*fn)(int, int); };
static inline void btObjGetPosAdd(HHObject *o, float *v)
{
    v[0] += o->pos[0];
    v[1] += o->pos[1];
}
void func_battle_01F497B8(int arg0, int arg1)
{
    float v[4];
    struct Gg *g = *(struct Gg **) (arg0 + 0xE8);
    int x0, x1, y0, y1;
    float x, y;
    func_00123AB8(func_001234C8((HHObject *) arg0), v);
    btObjGetPosAdd((HHObject *) arg0, v);
    x0 = v[0];
    if (x0 < 0x200) {
        if (x0 < 0) {
            x0 = 0;
        }
        x1 = v[0] + g->w * g->s;
        if (x1 > 0) {
            if (x1 > 0x200) {
                x1 = 0x200;
            }
            y0 = v[1];
            if (y0 < 0x1C0) {
                if (y0 < 0) {
                    y0 = 0;
                }
                y1 = v[1] + *(short *) &D_battle_01FDE346;
                if (y1 > 0) {
                    if (y1 > 0x1C0) {
                        y1 = 0x1C0;
                    }
                    func_0013FE40(&D_00333870, x0, x1, y0, y1);
                    func_0013F500();
                    g->fn(arg0, arg1);
                    func_0013F578();
                }
            }
        }
    }
}

void func_battle_01F498D8(BtGaugeInfo2 *self)
{
    hhObjectDestroy((HHObject *) self->x8);
}

void func_battle_01F498F0(BtGaugeInfo3 *self, HHObject *obj)
{
    func_001214E0((HHObject *) self->x8, obj);
    func_001214E0((HHObject *) self->xC, obj);
}

void func_battle_01F49930(BtGaugeInfo4 *self, int b, int c)
{
    HHObject *obj;
    HHObject *obj2;
    float val;
    float val2;

    obj2 = self->x8;
    val = (float) b;
    obj = self->xC;
    val2 = (float) c;
    obj2->flags |= 0x440000;
    obj2->pos[0] = val;
    obj2->pos[1] = val2;
    obj->pos[0] = val;
    obj->pos[1] = val2;
    obj->flags |= 0x440000;
}

void func_battle_01F49978(BtGaugeInfo *self, int b)
{
    func_001213D8((HHObject *) self->x8, b);
}

void func_battle_01F49990(BtGaugeInfo5 *self, int b)
{
    func_00123280((HHObject *) self->x8, b);
}

void func_battle_01F499A8(HHObject *obj, float f)
{
    obj->world[0][1] = f;
}

void func_battle_01F499B0(BtGaugeInfo6 *self, HHObject *obj)
{
    func_00134038(*(void **) self->x8->work, (unsigned int) obj);
    func_00134038(*(void **) self->xC->work, (unsigned int) obj);
}
