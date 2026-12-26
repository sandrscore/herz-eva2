#include "common.h"
#include "desktop_place.h"
#include "battle.h"

int func_battle_01F549D0(int a)
{
    int n;
    int n2;

    n2 = a - 1;
    n = (n2 < 0) ? 0 : n2;
    n = (n >= 0xF) ? 0xE : n;
    return (int) (&D_battle_01F64358)[n];
}

int func_battle_01F54A00(int a)
{
    int n;

    n = (a < 0) ? 0 : a;
    n = (n >= 0xA) ? 9 : n;
    return (int) (&D_battle_01F64368)[n];
}

BtSmap *func_battle_01F54A28(BtCity *city)
{
    func_battle_01F54A78(D_battle_01FE5AD0, city);
    return D_battle_01FE5AD0;
}

void func_battle_01F54A60(int a)
{
    func_battle_01F54BF0((BtSmapInfo *) a);
}

struct Sm { unsigned char a : 1, b : 1; int id[20]; int x54, x58; float x5C, x60; int x64; };
void func_battle_01F54A78(BtSmap *arg0, BtCity *arg1)
{
    struct Sm *s = (struct Sm *) arg0;
    int i;
    s->x5C = arg1->xC * 0.1f;
    s->x60 = arg1->xE * 0.1f;
    func_battle_01F555B8(arg0);
    func_battle_01F55620(arg0);
    func_battle_01F55678(arg0);
    for (i = 0; i < 3; i++) {
        s->id[8 + i] = func_battle_01F54BA0(0x66, 1, s->id[0]);
    }
    {
        int *q = &s->id[6];
        *q = func_battle_01F54BA0(0x65, 3, s->id[0]);
    }
    for (i = 0; i < 8; i++) {
        s->id[12 + i] = func_battle_01F54BA0(0x64, 2, s->id[0]);
    }
    s->x64 = 5;
    s->id[7] = 0;
    s->id[11] = 0;
    arg0->x0 |= 1;
    arg0->x0 &= ~2;
    s->x54 = 0;
    s->x58 = 0;
    func_battle_01F54D38(arg0, 8);
    func_battle_01F553D0(arg0, 0);
}

HHObject *func_battle_01F54BA0(int a, int b, HHObject *obj)
{
    HHObject *n;

    n = func_battle_01F57458(a, (int) D_battle_01F64210, b);
    func_001214E0(n, obj);
    return n;
}

void func_battle_01F54BF0(int *p)
{
    int i;
    int *t = p + 1;
    hhObjectDestroy((HHObject *) p[7]);
    for (i = 0; i < 3; i++) {
        hhObjectDestroy((HHObject *) (p + 9)[i]);
    }
    for (i = 0; i < 8; i++) {
        hhObjectDestroy((HHObject *) (t + 12)[i]);
    }
    hhObjectDestroy((HHObject *) p[5]);
    hhObjectDestroy((HHObject *) p[1]);
    hhObjectDestroy((HHObject *) p[4]);
    if (p[22] != 0) {
        hhObjectDestroy((HHObject *) p[22]);
        p[22] = 0;
    }
}

void func_battle_01F54CA8(BtSmap *smap, int b)
{
    char n;

    if (b != 0) {
        smap->x0 |= 2;
    } else {
        smap->x0 &= ~0x2;
    }
    func_battle_01F552A0(smap);
}

void func_battle_01F54CD8(BtSmap *smap, int b)
{
    char n;

    if (b != 0) {
        smap->x0 |= 1;
    } else {
        smap->x0 &= ~0x1;
    }
    func_battle_01F552A0(smap);
}

void func_battle_01F54D08(BtSmapInfo2 *self, int b, int c)
{
    HHObject *obj;

    obj = self->x4;
    obj->pos[0] = (float) b;
    obj->pos[1] = (float) c;
    obj->flags |= 0x440000;
}

void func_battle_01F54D38(BtSmap *smap, int b)
{
    HHObject *obj;

    obj = smap->x4;
    obj->pos[0] = (float) b;
    obj->flags |= 0x440000;
}

void func_battle_01F54D60(BtSmap *smap, BtEnv *env)
{
    func_battle_01F55968(smap, env->x118);
    func_battle_01F54DB8(smap, env);
    func_battle_01F550C8(smap, env);
    func_battle_01F552A0(smap);
    func_battle_01F554A8(smap);
}

static inline int btIsId(BtUnit *u, int id)
{
    return u->x4 == id;
}
void func_battle_01F54DB8(BtSmap *arg0, BtEnv *arg1)
{
    struct Sm { char pad[0x1C]; HHObject *agl[1]; int aglcnt; HHObject *eva[3]; int evacnt; HHObject *unf[8]; int unfcnt; } *m = (struct Sm *) arg0;
    BtUnit *u;
    int aglcnt = 0, evacnt = 0, unfcnt = 0;
    for (u = arg1->x80; u != NULL; u = u->x0) {
        if (btFlagGet(u->flag, 1)) {
            if (!(aglcnt < 1)) {
                func_001051D0("btsmap.c", 0x106, "aglcnt<btSMAP_AGL_SIZE");
            }
            func_battle_01F54FF0(arg0, m->agl[aglcnt], (int) u);
            func_00134038(*(void **) m->agl[aglcnt]->work, func_battle_01F36DC0(u));
            aglcnt++;
        } else if (btFlagGet(u->flag, 3)) {
            if (!(evacnt < 3)) {
                func_001051D0("btsmap.c", 0x10D, "evacnt<btSMAP_EVA_SIZE");
            }
            func_battle_01F54FF0(arg0, m->eva[evacnt], (int) u);
            evacnt++;
        } else if (btIsId(u, 0x11)) {
            if (!(unfcnt < 8)) {
                func_001051D0("btsmap.c", 0x112, "unfcnt<btSMAP_UNF_SIZE");
            }
            func_battle_01F54FF0(arg0, m->unf[unfcnt], (int) u);
            unfcnt++;
        }
    }
    m->aglcnt = aglcnt;
    m->evacnt = evacnt;
    m->unfcnt = unfcnt;
    for (; aglcnt < 1; aglcnt++) {
        func_00123280(m->agl[aglcnt], 0);
    }
    for (; evacnt < 3; evacnt++) {
        func_00123280(m->eva[evacnt], 0);
    }
    for (; unfcnt < 8; unfcnt++) {
        func_00123280(m->unf[unfcnt], 0);
    }
}

void func_battle_01F54FF0(BtSmap *smap, HHObject *obj, int c)
{
    BtPos p = *(BtPos *) (c + 0x60);
    btObjPosSet(obj, (int) (p.x * 109.0f / smap->x5C + 6.0f), (int) (p.z * 177.0f / smap->x60 + 10.0f));
    func_00123280(obj, 1);
}

static inline float btTan(int a)
{
    float r = (((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
    return sinf(r) / cosf(r);
}
void func_battle_01F550C8(BtSmap *arg0, BtEnv *arg1)
{
    BtPos p;
    char *e;
    float f;
    p = arg1->x10.x20;
    e = (char *) &arg1->x10;
    btObjPosSet(arg0->x14, (int) (p.x * 109.0f / arg0->x5C + 6.0f), (int) (p.z * 177.0f / arg0->x60 + 10.0f));
    f = *(float *) (e + 0x14) * btTan(*(int *) (e + 0x30)) * 109.0f / arg0->x5C * 0.03125f;
    btObjScaleSet(arg0->x14, f, f, f);
}

void func_battle_01F552A0(BtSmap *smap)
{
    HHObject *obj;
    HHObject *obj2;
    HHObject *obj3;
    int n;
    int n2;
    int i;
    int j;
    int k;
    int n3;
    char n4;

    n4 = smap->x0;
    n3 = (n4 & 1) && (n4 & 2);
    func_001213D8(smap->x4, n3);
    func_001213D8((HHObject *) smap->x10, n3);
    func_001213D8(smap->x14, n3);
    for (i = 0; i < smap->x30; i++) {
        obj = (&smap->x24)[i];
        func_001213D8(obj, n3);
    }
    for (j = 0; j < smap->x54; j++) {
        obj3 = (&smap->x34)[j];
        func_001213D8(obj3, n3);
    }
    n = smap->x58;
    n2 = n3;
    if (n != 0) {
        n3 = 0;
        func_001213D8((HHObject *) n, n2);
    }
    for (k = 0; k < smap->x20; k++) {
        obj2 = (&smap->x1C)[k];
        func_001213D8(obj2, n3);
    }
}

void func_battle_01F553D0(BtSmap *smap, int b)
{
    HHObject *obj;
    int n;

    n = 0x3C;
    if (b != 0) {
        n = smap->x6C;
    }
    obj = smap->x4;
    obj->pos[1] = (float) n;
    obj->flags |= 0x440000;
}

void func_battle_01F55400(BtSmap *smap)
{
    int n;

    n = smap->x64;
    switch (n) {
    case 3:
    case 5:
        smap->x64 = 0;
        return;
    case 4:
        smap->x64 = 1;
    default:
    case 0:
    case 1:
    case 2:
        return;
    }
}

int func_battle_01F55440(BtSmap *smap)
{
    return smap->x64 == 2;
}

void func_battle_01F55450(BtSmap *smap)
{
    int n;

    n = smap->x64;
    switch (n) {
    case 0:
    case 2:
        smap->x64 = 3;
        return;
    case 1:
        smap->x64 = 4;
    default:
    case 3:
    case 4:
    case 5:
        return;
    }
}

int func_battle_01F55498(BtSmap *smap)
{
    return smap->x64 == 5;
}

int func_battle_01F554A8(BtSmap *smap)
{
    switch (smap->x64) {
    default:
        func_001051D0("btsmap.c", 0x20C, "0");
    case 0:
        func_battle_01F54CA8(smap, 1);
        smap->x64 = 1;
        smap->x68 = 0;
    case 1:
        func_battle_01F54D38(smap, func_0014FAF8(-0x8D, 8, smap->x68, 0x1E));
        smap->x68++;
        if (smap->x68 > 0x1E) {
            smap->x64 = 2;
        }
        break;
    case 2:
        break;
    case 3:
        smap->x64 = 4;
        smap->x68 = 0x1E;
    case 4:
        func_battle_01F54D38(smap, func_0014FAF8(-0x8D, 8, smap->x68, 0x1E));
        smap->x68--;
        if (smap->x68 < 0) {
            smap->x64 = 5;
            func_battle_01F54CA8(smap, 0);
        }
        break;
    case 5:
        break;
    }
}

void func_battle_01F555B8(BtSmap *smap)
{
    HHObject *obj;
    int n;

    PLACE(HUD_LEFT);
    obj = func_battle_01F573A0(0x67, (int) D_battle_01F64210, 0);
    PLACE(MIDDLE);
    smap->x4 = obj;
    smap->x8 = func_battle_01F57518(obj);
    n = func_battle_01F57538(obj);
    smap->xC = n;
    smap->x6C = 0x17C - n;
}

void func_battle_01F55620(BtSmap *smap)
{
    HHObject *obj;

    obj = hhPrimCreate(0x66);
    func_001229B8(obj, 2, 2);
    func_001214E0(obj, smap->x4);
    smap->x10 = (int) obj;
}

void func_battle_01F55678(BtSmap *smap)
{
    HHObject *obj;

    obj = hhPrimCreate(0x64);
    func_0012B7A0(obj);
    func_0012B9B0(obj, (short *) D_battle_01F64378, 0x8000C000);
    func_0012B4A8(obj);
    func_001214E0(obj, smap->x4);
    smap->x18 = (int) obj->draw_func;
    func_00122820(obj, (void (*)(HHObject *, void *)) func_battle_01F55700);
    obj->userparam = smap;
    smap->x14 = obj;
}

void func_battle_01F55700(BtSmapInfo3 *self, int b)
{
    BtRefInfo66 *info;
    HHObject *obj;
    int n;
    int n2;

    info = self->xE8;
    obj = info->x4;
    n = (int) obj->pos[0];
    n2 = (int) obj->pos[1];
    func_0013FE40(&D_00333870, n, n + info->x8, n2, n2 + info->xC);
    func_0013F500();
    ((void (*)(BtSmapInfo3 *, int)) info->x18)(self, b);
    func_0013F578();
}

typedef union { long l[2]; float f[4]; } Sc16;
static inline void btObjScaleVec(HHObject *o, BtPos *p)
{
    *(BtPos *) o->scale = *p;
    o->flags |= 0x440000;
    o->flags = (o->flags & ~0x200000) | ((o->scale[0] != 1.0f || o->scale[1] != 1.0f || o->scale[2] != 1.0f) << 21);
}
void func_battle_01F55788(BtSmap *arg0, BtWork *arg1)
{
    BtPos sc;
    HHObject *o;
    int x, y;
    o = (HHObject *) func_battle_01F4E5E8(0x66);
    *(Sc16 *) &sc = *(Sc16 *) o->scale;
    sc.x *= 109.0f / arg0->x5C;
    sc.y *= 177.0f / arg0->x60;
    btObjScaleVec(o, &sc);
    x = func_battle_01F4E370(arg1) * 109.0f / arg0->x5C + 6.0f;
    y = func_battle_01F4E3A0(arg1) * 177.0f / arg0->x60 + 10.0f;
    btObjPosSet(o, x, y);
    func_00122820(o, (void *) func_battle_01F55700);
    o->userparam = (void *) arg0;
    func_001214E0(o, (void *) arg0->x4);
    arg0->x58 = (int) o;
}

static inline float btSin(int a)
{
    return func_001B51E8((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
void func_battle_01F55968(BtSmap *arg0, BtBuild *arg1)
{
    struct { short x, y, x2, y2; } r;
    HHObject *o;
    int i, x, y, c;
    BtUnit *u;
    c = ((int) (btSin((D_001D3A38 % 60U << 16) / 60U) * 16.0f + 239.0f)) | 0x801E1E00;
    o = (HHObject *) arg0->x10;
    func_0012B458(o);
    func_0012B7A0(o);
    func_battle_01F3A890(arg1);
    for (i = 0; i < arg1->x28; i++) {
        u = arg1->x2C[i];
        x = u->x60.x * 109.0f / arg0->x5C + 6.0f;
        y = u->x60.z * 177.0f / arg0->x60 + 10.0f;
        r.x = x - 1;
        r.y = y - 1;
        r.x2 = x + 1;
        r.y2 = y + 2;
        hhPrimAddFRect(o, (short *) &r, c);
    }
    func_0012B4A8(o);
}
