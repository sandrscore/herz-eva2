#include "common.h"
#include "battle.h"

int func_battle_01F46FF0(int *p, int b)
{
    int i;
    for (i = 0; i < p[0]; i++) {
        if (p[i + 1] == b) {
            return i;
        }
    }
    return -1;
}

struct Unt { short next; short x2; int x[18]; };
static inline void untFree(struct Unt *p)
{
    p->next = D_battle_01FDE320;
    D_battle_01FDE320 = p - (struct Unt *) D_battle_01FD9720;
}
static inline struct Unt *untNew(void)
{
    struct Unt *p;
    if (D_battle_01FDE320 == -1) {
        func_001051D0("btuobj.c", 0xA0, "free!=FREE_TERM");
    }
    p = &((struct Unt *) D_battle_01FD9720)[D_battle_01FDE320];
    D_battle_01FDE320 = p->next;
    return p;
}
void func_battle_01F47038(void)
{
    int i;
    int h = func_00130BF8("units.hpt", 0);
    D_battle_01FD9718 = h;
    D_battle_01FDE320 = -1;
    for (i = 0; i < 0x100; i++) {
        untFree(&((struct Unt *) D_battle_01FD9720)[i]);
    }
}

void func_battle_01F470B8(void)
{
    func_00130728((HHTex *) D_battle_01FD9718);
}

BtUobj *func_battle_01F470D8(int arg0, int arg1)
{
    struct Unt *p = untNew();
    func_battle_01F471E0((BtUobj *) p, arg0, arg1);
    return (BtUobj *) p;
}

void func_battle_01F47188(BtCable *cable)
{
    func_battle_01F47418(cable);
    *(unsigned short *) cable = (unsigned short) D_battle_01FDE320;
    D_battle_01FDE320 = (((char *) cable - (char *) D_battle_01FD9720) >> 2) * 0x286BCA1B;
}

void func_battle_01F471E0(BtUobj *uobj, int b, int c)
{
    struct Uo { int x0, x4; unsigned short x8, xA; } *d;
    d = (struct Uo *) func_battle_01F3FD58(b, D_battle_01F63738, 0x174, 0xC);

uobj->x10 = NULL;
uobj->x14 = NULL;
uobj->x18 = NULL;
*(int *) &uobj->x8 = 0x80808080;
uobj->x1C = 0;
*(int *) &uobj->x28 = 0x80808080;
((unsigned short *) uobj)[1] = d->xA + 1;
*(char *) &uobj->x2C = 0x80;
uobj->x20 = 0;
uobj->x24 = 0;
    uobj->xC = hhObjectCreate();
    hhObjectEulerSet(uobj->xC, 0x4000, 0, 0);
    switch (((unsigned short *) uobj)[1] & 0x700) {
    case 0x200:
        func_battle_01F47B90((HHObject *) uobj, d);
        break;
    case 0x100:
        func_battle_01F47A80(uobj, d);
        break;
    case 0x300:
        func_battle_01F47A40(uobj, d);
        break;
    case 0x400:
        func_battle_01F48198((HHObject *) uobj, d);
        break;
    case 0x500:
        func_battle_01F47DA0(uobj, d);
        break;
    case 0x600:
        func_battle_01F47C20((HHObject *) uobj, d);
        break;
    }
    if (uobj->x10 != NULL) {
        func_001214E0(uobj->x10, uobj->xC);
    }
    if (uobj->x14 != NULL) {
        func_001214E0((HHObject *) uobj->x14, uobj->xC);
    }
    if (d->xA & 0x10) {
        func_battle_01F48060(uobj);
        func_00122880(uobj->xC, (void (*)(HHObject *, void *)) func_battle_01F48398);
        uobj->xC->userparam = uobj;
    }
    if (((unsigned short *) uobj)[1] & 4) {
        func_battle_01F48A40((BtUobj *) &uobj->x30, b, c);
        func_battle_01F48CD8((BtUobj *) &uobj->x30, uobj->xC);
    } else {
        func_battle_01F48A20((BtUobj *) &uobj->x30);
    }
    func_battle_01F48290(uobj, (int) uobj->x4);
}

void func_battle_01F47418(int *p)
{
    if (((unsigned short *) p)[1] & 4) {
        func_battle_01F48C78((Bt104Info *) &p[12]);
    }
    if (p[8] != 0) {
        func_battle_01F4C0D0(p[8]);
    }
    if (p[9] != 0) {
        func_battle_01F4C0D0(p[9]);
    }
    if (p[6] != 0) {
        hhObjectDestroy((HHObject *) p[6]);
    }
    if (p[7] != 0) {
        hhObjectDestroy((HHObject *) p[7]);
    }
    if (p[4] != 0) {
        hhObjectDestroy((HHObject *) p[4]);
    }
    if (p[5] != 0) {
        hhObjectDestroy((HHObject *) p[5]);
    }
    hhObjectDestroy((HHObject *) p[3]);
}

void func_battle_01F474D0(BtUobj *uobj, BtUnitInfo2 *self)
{
    int n;
    int n2;

    n = uobj->x20;
    if (n != 0) {
        func_battle_01F4C0D0(n);
        uobj->x20 = 0;
    }
    if (self != NULL) {
        n2 = func_battle_01F4C050(0x74, self->x0, 0x40808080, self->x4);
        uobj->x20 = n2;
        func_battle_01F4C448((BtMapInfo12 *) n2, uobj->xC);
        func_battle_01F4C3F0((BtMapInfo11 *) uobj->x20, *(unsigned short *) ((char *) uobj + 0x2) & 1);
        func_battle_01F4C368((BtMapInfo9 *) uobj->x20, *(unsigned short *) ((char *) uobj + 0x2) & 2);
    }
}

void func_battle_01F47578(BtUobj *uobj, BtUnitInfo3 *self)
{
    int n;
    int n2;

    n = uobj->x24;
    if (n != 0) {
        func_battle_01F4C0D0(n);
        uobj->x24 = 0;
    }
    if (self != NULL) {
        n2 = func_battle_01F4C050(0x74, self->x0, 0x40808080, self->x4);
        uobj->x24 = n2;
        func_battle_01F4C448((BtMapInfo12 *) n2, uobj->xC);
        func_battle_01F4C3F0((BtMapInfo11 *) uobj->x24, *(unsigned short *) ((char *) uobj + 0x2) & 1);
        func_battle_01F4C368((BtMapInfo9 *) uobj->x24, *(unsigned short *) ((char *) uobj + 0x2) & 2);
    }
}

typedef union { long l[2]; float f[4]; } Qwa;
static inline void posGet(HHObject *o, Qwa *q)
{
    *q = *(Qwa *) o->pos;
}
void func_battle_01F47620(BtUobjInfo *arg0, BtUobjInfo2 *arg1)
{
    posGet((HHObject *) arg0->xC, (Qwa *) arg1);
}

void func_battle_01F47638(BtUobj *uobj, int b)
{
    HHObject *o = uobj->xC;
    *(BtPos *) ((char *) o + 0x80) = *(BtPos *) b;
    o->flags |= 0x440000;
}

void func_battle_01F47670(BtUobj *uobj, int b)
{
    if (*(unsigned short *) ((char *) uobj + 0x2) & 0x40) {
        hhObjectEulerSet(uobj->xC, 0x4000, -b, 0);
    }
}

void func_battle_01F476B0(BtUobj *uobj, int b)
{
    BtGaugeInfo3 *info;
    HHObject *obj;
    int n;
    int n2;
    unsigned short n3;

    if (b != 0) {
        *(short *) ((char *) uobj + 0x2) = *(unsigned short *) ((char *) uobj + 0x2) | 2;
    } else {
        *(short *) ((char *) uobj + 0x2) = *(unsigned short *) ((char *) uobj + 0x2) & 0xFFFD;
    }
    obj = uobj->x10;
    if (obj != NULL) {
        func_001213D8(obj, b);
    }
    if (uobj->x14 != NULL) {
        func_battle_01F47928(uobj);
    }
    info = uobj->x18;
    if (info != NULL) {
        func_001213D8((HHObject *) info, b);
    }
    if (uobj->x1C != 0) {
        func_battle_01F47900(uobj);
    }
    n = uobj->x20;
    if (n != 0) {
        func_battle_01F4C368((BtMapInfo9 *) n, b);
    }
    n2 = uobj->x24;
    if (n2 != 0) {
        func_battle_01F4C368((BtMapInfo9 *) n2, b);
    }
    if (*(unsigned short *) ((char *) uobj + 0x2) & 4) {
        func_battle_01F49090((BtUobj *) &uobj->x30, b);
    }
}

void func_battle_01F477A0(BtUobj *uobj, HHObject *obj)
{
    uobj->x8 = obj;
    if (uobj->x10 != NULL) {
        if (uobj->x10->objtype == 0x5250) {
            func_battle_01F47F80(uobj->x10, obj);
        } else if (uobj->x10->objtype == 0x5053) {
            func_00134038(*(void **) uobj->x10->work, (unsigned int) obj);
        }
    }
    if (uobj->x14 != NULL) {
        func_battle_01F47F80((HHObject *) uobj->x14, obj);
    }
    if (uobj->x18 != NULL) {
        func_battle_01F478A0(uobj);
    }
    if (uobj->x20 != 0) {
        func_battle_01F4C478((BtMapInfo14 *) uobj->x20, obj);
    }
    if (uobj->x24 != 0) {
        func_battle_01F4C478((BtMapInfo14 *) uobj->x24, obj);
    }
    if (((unsigned short *) uobj)[1] & 4) {
        func_battle_01F49168((BtUobj *) &uobj->x30, obj);
    }
}

HHObject *func_battle_01F47890(BtUobj *uobj)
{
    return uobj->x8;
}

void func_battle_01F47898(BtUobj *uobj, int b)
{
    uobj->x2C = (unsigned char) b;
}

void func_battle_01F478A0(BtUobj *uobj)
{
    HHObject *obj;

    obj = func_battle_01F57E80(func_battle_01F57E80((HHObject *)0x40808080, uobj->x28), uobj->x8);
    func_battle_01F47F80((HHObject *) uobj->x18, obj);
    func_battle_01F47F80((HHObject *) uobj->x1C, obj);
}

void func_battle_01F47900(BtUobj *uobj)
{
    func_001213D8((HHObject *) uobj->x1C, (*(unsigned short *) ((char *) uobj + 0x2) & 3) == 3);
}

void func_battle_01F47928(BtUobj *uobj)
{
    func_001213D8((HHObject *) uobj->x14, (*(unsigned short *) ((char *) uobj + 0x2) & 3) == 3);
}

void func_battle_01F47950(BtUobj *uobj, int b)
{
    BtGaugeInfo3 *info;
    HHObject *obj;
    int n;
    int n2;
    unsigned short n3;

    if (b != 0) {
        *(short *) ((char *) uobj + 0x2) = *(unsigned short *) ((char *) uobj + 0x2) | 1;
    } else {
        *(short *) ((char *) uobj + 0x2) = *(unsigned short *) ((char *) uobj + 0x2) & 0xFFFE;
    }
    obj = uobj->x10;
    if (obj != NULL) {
        func_00123280(obj, b);
    }
    if (uobj->x14 != NULL) {
        func_battle_01F47928(uobj);
    }
    info = uobj->x18;
    if (info != NULL) {
        func_00123280((HHObject *) info, b);
    }
    if (uobj->x1C != 0) {
        func_battle_01F47900(uobj);
    }
    n = uobj->x20;
    if (n != 0) {
        func_battle_01F4C3F0((BtMapInfo11 *) n, b);
    }
    n2 = uobj->x24;
    if (n2 != 0) {
        func_battle_01F4C3F0((BtMapInfo11 *) n2, b);
    }
    if (*(unsigned short *) ((char *) uobj + 0x2) & 4) {
        func_battle_01F491F8((BtUobj *) &uobj->x30, b);
    }
}

void func_battle_01F47A40(BtUobj *uobj, BtUnitData *data)
{
    uobj->x4 = 0x6E;
    uobj->x10 = func_battle_01F47EA0(0x73, (char *) data->x4, (int) (short) data->x8);
}

void func_battle_01F47A80(BtUobj *uobj, BtUnitData *data)
{
    HHObject *obj;

    uobj->x4 = 0x71;
    obj = func_0012FB68(0x71);
    func_001229B8(obj, 2, 2);
    func_00122A40(obj, 0);
    func_0012FBE8(obj, data->x4, 0);
    func_0012FBB8(obj, 3);
    func_0012FA80(obj, 0x10, 0x14);
    obj->scale[2] = 0.00625f;
    obj->scale[1] = 0.00625f;
    obj->scale[0] = 0.00625f;
    obj->flags = ((obj->flags | 0x440000) & 0xFFDFFFFF) | 0x200000;
    hhObjectRotVecSet(obj, (float *) D_battle_01F638B0);
    func_00127560(obj, "eunit.hmn");
    func_00127648(obj);
    uobj->x10 = obj;
    uobj->x14 = func_battle_01F47EA0(0x71, (char *) data->x4, (int) (short) data->x8);
}

struct U5 { int x0; int x4; int x8, xC; HHObject *o[2]; };
struct D5 { int x0; char *x4; short x8; };
static inline HHObject *mk(int id, struct D5 *d, int k)
{
    return func_battle_01F47EA0(id, d->x4, d->x8 + k);
}
void func_battle_01F47B90(int *arg0, BtUnitData *arg1)
{
    struct U5 *w = (struct U5 *) arg0;
    struct D5 *d = (struct D5 *) arg1;
    HHObject *o;
    w->x4 = 0x6F;
    w->o[0] = mk(0x6F, d, 0);
    o = mk(0x6F, d, 1);
    hhObjectRotVecSet(o, (float *) D_battle_01F638C0);
    func_00127560(o, "aunit.hmn");
    func_00127648(o);
    w->o[1] = o;
}

void func_battle_01F47C20(BtUobj *uobj, BtUnitData *data)
{
    struct Uo { int x0, x4, x8, xC; HHObject *x10, *x14; } *s = (struct Uo *) uobj;
    HHObject *o, *p;
    s->x4 = 0x74;
    o = func_0012FB68(0x74);
    func_001229B8(o, 2, 2);
    func_00122A40(o, 0);
    func_0012FBE8(o, data->x4, 0);
    func_0012FBB8(o, (short) data->x8);
    func_0012FA80(o, 0x10, 0x1E);
    btObjScaleSet(o, 0.0125f, 0.0125f, 0.0125f);
    hhObjectRotVecSet(o, (float *) D_battle_01F638D0);
    func_00127560(o, "unit2.hmn");
    func_00127648(o);
    s->x10 = o;
    p = func_battle_01F47EA0(0x74, D_battle_01F63728, (short) data->x8);
    btObjScaleSet(p, 0.0125f, 0.0125f, 0.0125f);
    p->pos[1] = -0.23749999f;
    p->flags |= 0x440000;
    hhObjectRotVecSet(p, (float *) D_battle_01F638D0);
    s->x14 = p;
}

void func_battle_01F47DA0(BtUobj *uobj, BtUnitData *data)
{
    HHObject *obj;

    uobj->x4 = (BtPos *)0x70;
    obj = func_0012FB68(0x73);
    func_001229B8(obj, 2, 2);
    func_00122A40(obj, 0);
    func_0012FBE8(obj, data->x4, 0);
    func_0012FBB8(obj, 0xE);
    func_0012FA80(obj, 0x10, 0x14);
    obj->scale[2] = 0.00625f;
    obj->scale[1] = 0.00625f;
    obj->scale[0] = 0.00625f;
    obj->flags = ((obj->flags | 0x440000) & 0xFFDFFFFF) | 0x200000;
    hhObjectRotVecSet(obj, (float *) D_battle_01F638E0);
    func_00127560(obj, "junit.hmn");
    func_00127648(obj);
    uobj->x10 = obj;
    uobj->x14 = NULL;
}

HHObject *func_battle_01F47EA0(int a, char *buf, int c)
{
    HHObject *n;

    n = hhPrimCreate(a);
    func_001229B8(n, 2, 2);
    func_001340A8(*(void **) n->work, buf, 0);
    func_00133F68(*(void **) n->work, c);
    func_battle_01F47F80(n, (HHObject *)0x80808080);
    hhObjectRotVecSet(n, (float *) D_battle_01F638F0);
    func_00122A40(n, 0);
    n->scale[2] = 0.00625f;
    n->flags = ((n->flags | 0x440000) & 0xFFDFFFFF) | 0x200000;
    n->scale[1] = 0.00625f;
    n->scale[0] = 0.00625f;
    return n;
}

void func_battle_01F47F80(HHObject *obj, HHObject *obj2)
{
    short v[4];
    short r[4];
    void *w = *(void **) obj->work;
    int s = ((int *) w)[79];
    func_00134048(w, r);
    v[0] = -(r[2] / 2);
    v[1] = -(r[3] / 2);
    v[2] = (r[2] + 1) / 2;
    v[3] = (r[3] + 1) / 2;
    func_0012B458(obj);
    func_0012B7A0(obj);
    func_0012D878(obj, s, v, (unsigned int) obj2);
    func_0012B4A8(obj);
}

void func_battle_01F48060(BtUobj *uobj)
{
    int n;
    int n2;

    n = func_battle_01F480E0("u_atf_01", 0x72);
    uobj->x18 = n;
    func_001214E0((HHObject *) n, uobj->xC);
    n2 = func_battle_01F480E0("u_atf_01", 0x72);
    uobj->x1C = n2;
    func_001214E0((HHObject *) n2, uobj->xC);
    func_00127560((HHObject *) uobj->x1C, "atf.hmn");
    func_00127648((HHObject *) uobj->x1C);
}

HHObject *func_battle_01F480E0(char *buf, int b)
{
    HHObject *n;

    n = hhPrimCreate(b);
    func_001229B8(n, 2, 2);
    func_001340A8(*(void **) n->work, buf, 0);
    func_00122A40(n, 0);
    n->scale[2] = 0.0125f;
    n->flags = ((n->flags | 0x440000) & 0xFFDFFFFF) | 0x200000;
    n->scale[1] = 0.0125f;
    n->scale[0] = 0.0125f;
    func_battle_01F47F80(n, (HHObject *)0x40808080);
    return n;
}

void func_battle_01F48198(HHObject *obj, BtUnitData *data)
{
    int *a = (int *) obj;
    HHObject *o;
    a[1] = 0x67;
    o = (HHObject *) func_0012FB68(0x74);
    func_001229B8(o, 2, 2);
    func_00122A40(o, 0);
    func_0012FBE8(o, (int) data->x4, 0);
    func_0012FBB8(o, (short) data->x8);
    func_0012FA80(o, 0, 0);
    btObjScaleSet(o, 0.0125f, 0.0125f, 0.0125f);
    func_001214E0(o, ((HHObject **) obj)[3]);
    func_00127560(o, "cursor.hmn");
    func_00127648(o);
    a[4] = (int) o;
}

void func_battle_01F48290(BtUobj *uobj, int b)
{
    BtGaugeInfo3 *info;
    BtGaugeInfo3 *info2;
    HHObject *obj;
    int n;
    int n2;
    int n3;
    int n4;
    int n5;
    int n6;

    if (b == 0x78) {
        n4 = 0x76;
        n5 = 0x77;
        n6 = 0x78;
    } else {
        n6 = uobj->x4;
        n4 = 0x73;
        n5 = 0x72;
    }
    if (*(unsigned short *) ((char *) uobj + 0x2) & 4) {
        func_battle_01F49268((int) &uobj->x30, 0x6C);
    }
    n = uobj->x20;
    if (n != 0) {
        func_battle_01F4C460((BtMapInfo13 *) n, n4);
    }
    n2 = uobj->x24;
    if (n2 != 0) {
        func_battle_01F4C460((BtMapInfo13 *) n2, n4);
    }
    info = uobj->x18;
    if (info != NULL) {
        hhObjectDrawPrioSet((HHObject *) info, n5);
    }
    n3 = uobj->x1C;
    if (n3 != 0) {
        hhObjectDrawPrioSet((HHObject *) n3, n5);
    }
    obj = uobj->x10;
    if (obj != NULL) {
        hhObjectDrawPrioSet(obj, n6);
    }
    info2 = uobj->x14;
    if (info2 != NULL) {
        hhObjectDrawPrioSet((HHObject *) info2, n6);
    }
}

void func_battle_01F48398(int a, BtUobj *uobj)
{
    unsigned char c = (int) uobj->x28;
    if (c != uobj->x2C) {
        if (c < uobj->x2C) {
            c++;
        }
        if (c > uobj->x2C) {
            c--;
        }
        *(int *) &uobj->x28 = c | (c << 8) | (c << 16) | (c << 24);
        func_battle_01F478A0(uobj);
    }
}

void func_battle_01F48418(BtUobj *uobj, int b)
{
    HHMaterial *mat;
    HHObject *obj;
    int n;
    unsigned int n2;

    if (b != 0) {
        n = 2;
        n2 = -1U;
    } else {
        n = 0;
        n2 = 0x80808080;
    }
    obj = uobj->x10;
    if (obj->objtype == 0x5053) {
        mat = *(void **) obj->work;
        func_00133E08(mat, n);
        func_00134038(mat, n2);
    }
}

void func_battle_01F48498(BtUobj *uobj, int b)
{
    int n;

    n = uobj->x20;
    if (n != 0) {
        func_battle_01F4C368((void *) n, b);
    }
}

void func_battle_01F484C8(BtUobj *uobj, int b)
{
    int n;

    n = uobj->x24;
    if (n != 0) {
        func_battle_01F4C368((void *) n, b);
    }
}

void func_battle_01F484F8(BtUobj *uobj, int b)
{
    BtGaugeInfo3 *info;
    HHObject *obj;
    int n;
    int n2;
    int n3;
    int n4;

    if (b != 0) {
        n4 = 0;
        obj = (HHObject *)0x80404040;
        *(short *) ((char *) uobj + 0x2) |= 0x80;
        func_00127710((HHObject *) uobj->x14);
        func_battle_01F47898(uobj, 0);
    } else {
        n4 = 1;
        obj = (HHObject *)0x80808080;
        *(short *) ((char *) uobj + 0x2) &= 0xFF7F;
        func_00127648((HHObject *) uobj->x14);
        func_battle_01F47898(uobj, 0x80);
    }
    info = uobj->x18;
    if (info != NULL) {
        func_001213D8((HHObject *) info, n4);
    }
    n = uobj->x1C;
    if (n != 0) {
        func_001213D8((HHObject *) n, n4);
    }
    n2 = uobj->x20;
    if (n2 != 0) {
        func_battle_01F4C368((BtMapInfo9 *) n2, n4);
    }
    n3 = uobj->x24;
    if (n3 != 0) {
        func_battle_01F4C368((BtMapInfo9 *) n3, n4);
    }
    if (*(unsigned short *) ((char *) uobj + 0x2) & 4) {
        func_battle_01F49090((BtUobj *) &uobj->x30, n4);
    }
    func_battle_01F477A0(uobj, obj);
}

void func_battle_01F48600(BtUobj *uobj)
{
    if (*(unsigned short *) ((char *) uobj + 0x2) & 4) {
        func_battle_01F49020((BtUobj *) &uobj->x30, 0);
    }
}

void func_battle_01F48638(void)
{
    int buf[4];
    func_battle_01F428C8();
loop:
    if (func_battle_01F426C8(D_battle_01F63900, buf, 0x4000, 0x4000) != 0) {
        func_battle_01F4BFF8();
        func_battle_01F49488();
        func_battle_01F48978();
        func_battle_01F47038();
        func_battle_01F486C8(buf[0]);
        func_battle_01F4C048();
        func_battle_01F470B8();
        func_battle_01F489F0();
        func_battle_01F49520();
        goto loop;
    }
}

static inline int btGray(int n)
{
    return n | (n << 8) | (n << 16) | (n << 24);
}
void func_battle_01F486C8(int arg0)
{
    BtUobj o;
    int c;
    float f;
    int fade = 0x80, atf = 0x80, disp = 1, r1 = 0, r2 = 0;
    int k;
    func_battle_01F471E0(&o, arg0, func_0010CC00(9));
    func_battle_01F476B0(&o, 1);
    while (1) {
        hhTaskTrans();
        func_001137C8(2, 2, "left stick:direction");
        func_001137C8(2, 3, "X   button:exit");
        func_001137C8(2, 4, "O   button:Disp   %s", disp == 0 ? "On" : "Off");
        func_001137C8(2, 5, "sq  button:RANGE1 %s", r1 == 0 ? "On" : "Off");
        func_001137C8(2, 6, "tr  button:RANGE2 %s", r2 == 0 ? "On" : "Off");
        func_001137C8(2, 7, "L1,R1     :Fade($%x) -,+", fade);
        func_001137C8(2, 8, "L2,R2     :ATF ($%x) -,+", atf);
        if (func_battle_01F3E670((BtMapView *) &c, (int) &f) != 0) {
            func_battle_01F47670(&o, c);
        }
        k = func_battle_01F3E770(0xF0);
        if (k & 0x40) {
            break;
        }
        if (k & 0x20) {
            disp ^= 1;
            func_battle_01F476B0(&o, disp);
        }
        if (k & 0x80) {
            r1 ^= 1;
            func_battle_01F474D0(&o, r1 ? (BtUnitInfo2 *) D_battle_01F63950 : NULL);
        }
        if (k & 0x10) {
            r2 ^= 1;
            func_battle_01F47578(&o, r2 ? (BtUnitInfo3 *) D_battle_01F63958 : NULL);
        }
        k = func_battle_01F3E7A0(0xF);
        if (k & 0xC) {
            if (k & 4) {
                if (--fade < 0) {
                    fade = 0;
                }
            } else {
                if (++fade > 0x80) {
                    fade = 0x80;
                }
            }
            func_battle_01F477A0(&o, (HHObject *) btGray(fade));
        }
        if (k & 3) {
            if (k & 1) {
                if (--atf < 0) {
                    atf = 0;
                }
            } else {
                if (++atf > 0x80) {
                    atf = 0x80;
                }
            }
            func_battle_01F47898(&o, atf);
        }
    }
    func_battle_01F47418((int *) &o);
}
