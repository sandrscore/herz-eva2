#include "common.h"
#include "battle.h"
#include "desktop_pointer.h"

void func_battle_01F11788(void)
{
    func_battle_01F58A10();
    func_battle_01F117D0();
    if (D_battle_01F5AE78 == 2) {
        func_battle_01F58A30();
        func_battle_01F11998();
    }
    func_00110848();
}

void func_battle_01F117D0(void)
{
    func_battle_01F13108();
    func_battle_01F131C8();
    func_battle_01F131F8();
    func_battle_01F13418();
    func_battle_01F13460();
    hhTaskSleep(0xC8);
    func_battle_01F13470();
    func_battle_01F13428();
    func_battle_01F1D458();
    func_battle_01F13418();
    func_battle_01F13460();
    func_battle_01F133B0();
    while (func_battle_01F133D0() != 0 || func_battle_01F13438() != 0 || func_battle_01F13480() != 0) {
        hhTaskTrans();
    }
    while (D_battle_01F5AE70->x8 == 1) {
        func_battle_01F11A70();
        func_battle_01F11AE8();
        hhTaskTrans();
    }
    func_battle_01F37A30(D_battle_01F5AE70->x18);
    func_battle_01F37A30(D_battle_01F5AE70->x1C);
    if (D_battle_01F5AE70->x8 == 2) {
        func_battle_01F1D338();
        func_battle_01F134A8();
        hhTaskSleep(0x3C);
        func_battle_01F133F8();
        hhTaskSleep(0x96);
    }
    if (D_battle_01F5AE70->x8 == 5) {
        func_battle_01F1D5F0();
    }
    func_battle_01F13298();
    func_battle_01F131E0();
    func_battle_01F13408();
    func_battle_01F134B8();
    func_battle_01F13160();
    if (D_battle_01F5AE70->x8 == 5) {
        func_001382D8();
        func_battle_01F1DB98();
    }
}

void func_battle_01F11998(void)
{
    func_battle_01F131B0();
    func_001382D8();
    func_battle_01F2B5D0(D_battle_01F5AE70->x28);
    func_battle_01F11F10();
    func_battle_01F131C8();
    func_battle_01F13338();
    if (D_battle_01F5AE70->x8 == 2) {
        do {
            func_battle_01F11DE8();
            hhTaskTrans();
        } while (D_battle_01F5AE70->x8 == 2);
    }
    func_battle_01F13390();
    func_battle_01F131E0();
    func_battle_01F11F80();
    func_battle_01F131C0();
}

void func_battle_01F11A40(BtUnit *unit)
{
    int n;
    int n2;

    n = unit->x30;
    n2 = unit->x38 + unit->x34;
    unit->x38 = n2;
    if (n < n2) {
        unit->x38 = n;
    }
}

void func_battle_01F11A70(void)
{
    BtUnit *u = D_battle_01F5AE88;
    if (func_battle_01F11B78() != 0) {
        func_battle_01F11BC0();
    }
    if (++u->x92 >= u->x90) {
        func_battle_01F37A30(u);
    } else {
        func_battle_01F37318(u);
    }
    func_battle_01F11A40(u);
}

void func_battle_01F11AE8(void)
{
    BtUnit *u = D_battle_01F5AE8C;
    int n;
    if (++u->x92 >= u->x90) {
        func_battle_01F37A30(u);
        switch (func_0010CC00(2)) {
        case 1:
            n = 0x23;
            break;
        case 0:
        default:
            n = 0x24;
            break;
        }
        func_battle_01F12128(n);
    } else {
        func_battle_01F37318(u);
    }
    func_battle_01F11A40(u);
}

int func_battle_01F11B78(void)
{
    BtMenu *p = (BtMenu *) D_battle_01F5AE88;
    if (func_battle_01F3E650() != 0) {
        if (*(short *) ((char *) p + 0x90) == 0) {
            return 1;
        }
        func_0010FBB0(0x3E);
    }
    return 0;
}

void func_battle_01F11BC0(void)
{
    int k, r;
    func_00161070();
    func_00161198(1, 0, func_battle_01F40B80(0));
    DESKTOP_BACK(1);
    r = 0;
    switch (D_battle_01F5AE70->x30) {
    case 0:
        if (D_battle_01F5AE70->x1C->x20 < D_battle_01F5AE70->x1C->x1E * 80 / 100) {
            r = 1;
        }
        break;
    case 1:
        if (D_battle_01F5AE70->x1C->x20 < D_battle_01F5AE70->x1C->x1E / 2) {
            r = 1;
        }
        break;
    case 2:
        if (D_battle_01F5AE70->x1C->x20 < D_battle_01F5AE70->x1C->x1E / 5) {
            r = 1;
        }
        break;
    }
    if (r) {
        func_00161198(0, 0x6A, func_battle_01F40B80(0x6A));
    }
    if (D_battle_01F5AE70->x18->x92 >= D_battle_01F5AE70->x18->x90) {
        func_00161198(3, 4, func_battle_01F40B80(4));
        if (D_battle_01F5AE70->x18->x92 >= D_battle_01F5AE70->x18->x90) {
            func_00161198(2, 5, func_battle_01F40B80(5));
        }
    }
    k = func_00161348();
    func_001614C8();
    switch (k) {
    case 0:
        break;
    case 0x6A:
        func_battle_01F13298();
        func_battle_01F11E60();
        func_battle_01F13338();
        func_battle_01F11DE8();
        hhTaskSleep(0x5A);
        func_battle_01F13390();
        func_battle_01F11ED0();
        func_battle_01F131F8();
        break;
    case 4:
    case 5:
        do { func_battle_01F11FC0(k); } while (0);
        break;
    }
}

void func_battle_01F11DE8(void)
{
    D_battle_01F5AE70->x2C = func_battle_01F2B690(D_battle_01F5AE70->x28);
    D_battle_01F5AE70->x30++;
    switch (D_battle_01F5AE70->x2C) {
    case 0:
        break;
    case 2:
        D_battle_01F5AE70->x8 = 3;
        break;
    case 1:
        D_battle_01F5AE70->x8 = 4;
        break;
    }
}

void func_battle_01F11E60(void)
{
    int buf[16];

    func_battle_01F58AD0(8);
    func_001382D8();
    buf[0] = 0x2B;
    buf[3] = 2;
    buf[4] = 3;
    buf[5] = 0x1D;
    buf[1] = 0;
    buf[2] = 1;
    buf[9] = 1;
    buf[6] = 0;
    buf[7] = 0;
    buf[8] = 0;
    buf[10] = 0;
    func_battle_01F28A78((int) buf);
}

void func_battle_01F11ED0(void)
{
    if (func_battle_01F28358() != 0) {
        func_battle_01F28A40();
        func_battle_01F259B8();
    }
    func_battle_01F13568();
    func_battle_01F58A90(8);
}

void func_battle_01F11F10(void)
{
    int arg[16];
    func_battle_01F58AD0(8);
    func_001382D8();
    arg[0] = 0x36;
    arg[1] = 0;
    arg[2] = 2;
    arg[3] = 2;
    arg[4] = 3;
    arg[5] = 0x1D;
    arg[6] = 0;
    arg[7] = 0;
    arg[8] = 0;
    arg[9] = 1;
    arg[10] = 0;
    func_battle_01F28A78((int) arg);
}

void func_battle_01F11F80(void)
{
    if (func_battle_01F28358() != 0) {
        func_battle_01F28A40();
        func_battle_01F259B8();
    }
    func_battle_01F13568();
    func_battle_01F58A90(8);
}

void func_battle_01F11FC0(int a)
{
    int l[16];
    struct Dd { int x0, x4, x8, xC; short x10; } *d = (struct Dd *) func_battle_01F40A50(a);
    int r = func_battle_01F40F18(D_battle_01F5AE70->x18, D_battle_01F5AE70->x1C, a, 0);
    BtEff *e;
    while ((e = D_battle_01F5AE70->x0->x88) != NULL) {
        while (func_battle_01F52108(e) != 0) {
            hhTaskTrans();
        }
        func_battle_01F0EE38(D_battle_01F5AE70->x0, e);
        func_battle_01F51EB8(e);
    }
    if (r == 0) {
        switch (a) {
        case 4:
            l[0] = 0x2C;
            break;
        case 5:
            l[0] = 0x2E;
            break;
        }
        l[1] = 0;
        l[2] = 2;
        l[3] = 2;
        l[4] = 3;
        l[5] = 0x1D;
        l[6] = 0;
        l[7] = 0;
        l[8] = 0;
        l[9] = 1;
        l[10] = 0;
        func_battle_01F134C8(l);
        func_battle_01F135A0(D_battle_01F5AE70->x18, D_battle_01F5AE70->x1C, d->x4);
    }
    func_battle_01F41220(D_battle_01F5AE70->x18, D_battle_01F5AE70->x1C);
    func_battle_01F372C8(D_battle_01F5AE70->x18, (int) d->x10);
    func_battle_01F37318(D_battle_01F5AE70->x18);
}

void func_battle_01F12128(int a)
{
    int l[16];
    struct Dd { int x0, x4, x8, xC; short x10; } *d = (struct Dd *) func_battle_01F40A50(a);
    int r = func_battle_01F40F18(D_battle_01F5AE70->x1C, D_battle_01F5AE70->x18, a, 0);
    BtEff *e;
    while ((e = D_battle_01F5AE70->x0->x88) != NULL) {
        while (func_battle_01F52108(e) != 0) {
            hhTaskTrans();
        }
        func_battle_01F0EE38(D_battle_01F5AE70->x0, e);
        func_battle_01F51EB8(e);
    }
    if (r == 0) {
        l[0] = func_battle_01F40AF0(a);
        l[1] = 0;
        l[2] = 2;
        l[3] = 2;
        l[4] = 3;
        l[5] = 0x1D;
        l[6] = 0;
        l[7] = 0;
        l[8] = 0;
        l[9] = 1;
        l[10] = 0;
        func_battle_01F134C8(l);
        func_battle_01F135A0(D_battle_01F5AE70->x1C, D_battle_01F5AE70->x18, d->x4);
    }
    func_battle_01F41220(D_battle_01F5AE70->x1C, D_battle_01F5AE70->x18);
    func_battle_01F372C8(D_battle_01F5AE70->x1C, (int) d->x10);
    func_battle_01F37318(D_battle_01F5AE70->x1C);
}

int func_battle_01F12280(BtUnit *unit)
{
    short n;
    int n2;

    n = unit->x22;
    if (n != 0) {
        n2 = (int) (func_001B51E8(((float) unit->x24 * 1.5707963f) / (float) n) * 160.0f);
        return (n2 >= 0x81) ? 0x80 : n2;
    }
    return 0;
}

static inline void btVecStep(BtPos *d, BtPos *a, BtPos *b, float n)
{
    d->x = (a->x - b->x) / n;
    d->y = (a->y - b->y) / n;
    d->z = (a->z - b->z) / n;
}
static inline void btVecAdd(BtPos *d, BtPos *a)
{
    d->x += a->x;
    d->y += a->y;
    d->z += a->z;
    d->w += a->w;
}
static inline void btVecSub(BtPos *d, BtPos *a, BtPos *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}
static inline float btVecDist(BtPos *a, BtPos *b)
{
    BtPos d;
    btVecSub(&d, a, b);
    return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
}
void func_battle_01F122F8(void)
{
    BtPos p, d;
    BtUnit *u = D_battle_01F5AE70->x18;
    switch (D_battle_01F5AE70->xC) {
    case 0:
        break;
    case 1:
        p = u->x60;
        btVecStep(&d, (BtPos *) D_battle_01F5ADF0, (BtPos *) D_battle_01F5ADC0, 100.0f);
        btVecAdd(&p, &d);
        if (btVecDist(&p, (BtPos *) D_battle_01F5ADF0) <= 0.00390625f) {
            func_battle_01F36ED8(u, (BtPos *) D_battle_01F5ADF0);
            D_battle_01F5AE70->xC = 2;
        } else {
            func_battle_01F36ED8(u, &p);
        }
        break;
    case 2:
        func_battle_01F37288(u, 0);
        if (u->x70 == 0) {
            D_battle_01F5AE70->xC = 0;
        }
        break;
    case 3:
        func_battle_01F37288(u, 0xC000);
        if (u->x70 == 0xC000) {
            D_battle_01F5AE70->xC = 4;
        }
        break;
    case 4:
        p = u->x60;
        p.z -= u->x48;
        func_battle_01F36ED8(u, &p);
        break;
    }
    func_battle_01F3C770(u);
    func_battle_01F48D78((BtUobj *) &u->x80->x30, u->x70);
}

void func_battle_01F12548(void)
{
    struct Tb { char pad[0x10]; TabSt x10; int x14, x18; BtUnit *u; } *t = (struct Tb *) D_battle_01F5AE70;
    BtUnit *u = t->u;
    switch (t->x10) {
    case 0:
        break;
    case 1: {
        BtPos p;
        BtPos d;
        p = u->x60;
        d.x = (((BtPos *) D_battle_01F5AE00)->x - ((BtPos *) D_battle_01F5ADD0)->x) / 300.0f;
        d.y = (((BtPos *) D_battle_01F5AE00)->y - ((BtPos *) D_battle_01F5ADD0)->y) / 300.0f;
        d.z = (((BtPos *) D_battle_01F5AE00)->z - ((BtPos *) D_battle_01F5ADD0)->z) / 300.0f;
        btVecAdd(&p, &d);
        if (btVecDist(&p, (BtPos *) D_battle_01F5AE00) <= 0.00390625f) {
            func_battle_01F36ED8(u, (BtPos *) D_battle_01F5AE00);
            t->x10 = 2;
        } else {
            func_battle_01F36ED8(u, &p);
        }
        break;
    }
    case 2:
        func_battle_01F37288(u, 0x8000);
        switch (u->x70) {
        case 0x8000:
            t->x10 = 0;
            break;
        }
        break;
    }
    func_battle_01F48D78((BtUobj *) &u->x80->x30, u->x70);
}

struct Tb { char pad[0x10]; TabSt x10; TabSt x14; };
void func_battle_01F12728(void)
{
    BtPos p, d;
    BtUnit *u = D_battle_01F5AE70->x20;
    switch (D_battle_01F5AE70->x14) {
    case 0:
        break;
    case 1:
        p = u->x60;
        btVecStep(&d, (BtPos *) D_battle_01F5AE10, (BtPos *) D_battle_01F5ADE0, 300.0f);
        btVecAdd(&p, &d);
        if (btVecDist(&p, (BtPos *) D_battle_01F5AE10) <= 0.00390625f) {
            func_battle_01F36ED8(u, (BtPos *) D_battle_01F5AE10);
            ((struct Tb *) D_battle_01F5AE70)->x14 = 2;
        } else {
            func_battle_01F36ED8(u, &p);
        }
        break;
    case 2:
        func_battle_01F37288(u, 0x4000);
        if (u->x70 == 0x4000) {
            ((struct Tb *) D_battle_01F5AE70)->x14 = 0;
        }
        break;
    case 3:
        func_battle_01F37288(u, 0xC000);
        if (u->x70 == 0xC000) {
            ((struct Tb *) D_battle_01F5AE70)->x14 = 4;
        }
        break;
    case 4:
        p = u->x60;
        p.z -= u->x48;
        func_battle_01F36ED8(u, &p);
        break;
    }
    func_battle_01F48D78((BtUobj *) &u->x80->x30, u->x70);
}

void func_battle_01F12980(void)
{
    BtUobj *uobj;
    BtUobj *uobj2;
    BtUobj *uobj3;

    uobj = D_battle_01F5AE70->x18->x98;
    ((void (*)(BtUobj *, BtEnv *)) uobj->x40)(uobj, D_battle_01F5AE70->x0);
    uobj2 = D_battle_01F5AE70->x1C->x98;
    ((void (*)(BtUobj *, BtEnv *)) uobj2->x40)(uobj2, D_battle_01F5AE70->x0);
    uobj3 = D_battle_01F5AE70->x20->x98;
    ((void (*)(BtUobj *, BtEnv *)) uobj3->x40)(uobj3, D_battle_01F5AE70->x0);
    if (D_battle_01F5AE70->x44 != 0) {
        func_001811F0(1, func_00152BC8(1));
        func_001811F0(0xF, 0x64 - func_battle_01F2BC10(D_battle_01F5AE70->x28));
    }
}

typedef union { long l[2]; float f[4]; } Qwb;
static inline void objPosAdd(HHObject *o, BtPos *d)
{
    o->pos[0] += d->x;
    o->pos[1] += d->y;
    o->pos[2] += d->z;
    o->flags |= 0x440000;
}
static inline void objPosSet3(HHObject *o, BtPos *p)
{
    *(BtPos *) o->pos = *p;
    o->flags |= 0x440000;
}
void func_battle_01F12A28(void)
{
    HHObject *o = (HHObject *) D_battle_01F5AEB8;
    Qwb p;
    objPosAdd(o, (BtPos *) D_battle_01F5AE30);
    p = *(Qwb *) o->pos;
    if (p.f[2] >= 0.0f) {
        objPosSet3(o, (BtPos *) D_battle_01F5AE20);
    }
}

static inline void unitHpInit(BtUnit *u, BtUnit *v)
{
    *(short *) &u->x24 = *(unsigned short *) &u->x22 - *(unsigned short *) &v->x22;
    if (*(short *) &u->x24 < 0) {
        *(short *) &u->x24 = 0;
    }
}
static inline void btCamSet(HHCamera *c)
{
    func_00139158(func_00139138(), (void *) c);
}
void func_battle_01F12AD8(BtEnv *arg0, BtWork *arg1)
{
    BtUnit *eva, *enemy, *angel;
    int h;
    func_battle_01F0C5A8(arg0, 6);
    D_battle_01F5AE70->x4 = arg1;
    D_battle_01F5AE70->x0 = arg0;
    D_battle_01F5AE70->x8 = 0;
    D_battle_01F5AE70->xC = 0;
    D_battle_01F5AE70->x10 = 0;
    D_battle_01F5AE70->x14 = 0;
    eva = func_battle_01F36558(2, 0);
    if (eva == NULL) {
        func_001051D0("bttabenv.c", 0x15D, "eva!=NULL");
    }
    func_battle_01F3E350(eva);
    func_battle_01F375E0(eva, func_battle_01F40ED0(2));
    func_battle_01F36ED8(eva, D_battle_01F5ADC0);
    func_battle_01F36F28(eva, 0xC000);
    btFlagOn(eva->flag, 4);
    *(BtEnv **) &eva->xAC = D_battle_01F5AE70->x0;
    eva->x2F = 0;
    D_battle_01F5AE70->x18 = eva;
    enemy = func_battle_01F36558(0xE, 0);
    if (enemy == NULL) {
        func_001051D0("bttabenv.c", 0x16D, "enemy!=NULL");
    }
    func_battle_01F375E0(enemy, func_battle_01F40ED0(0xE));
    func_battle_01F36ED8(enemy, D_battle_01F5ADD0);
    func_battle_01F36F28(enemy, 0xC000);
    *(BtEnv **) &enemy->xAC = D_battle_01F5AE70->x0;
    enemy->x2F = 0;
    D_battle_01F5AE70->x1C = enemy;
    angel = func_battle_01F36558(0x1D, 0);
    if (angel == NULL) {
        func_001051D0("bttabenv.c", 0x17B, "angel!=NULL");
    }
    func_battle_01F36ED8(angel, D_battle_01F5ADE0);
    func_battle_01F36F28(angel, 0xC000);
    *(BtEnv **) &angel->xAC = D_battle_01F5AE70->x0;
    angel->x2F = 0;
    D_battle_01F5AE70->x20 = angel;
    unitHpInit(eva, enemy);
    func_battle_01F47898((void *) eva->x80, func_battle_01F12280(eva));
    unitHpInit(enemy, eva);
    func_battle_01F47898((void *) enemy->x80, func_battle_01F12280(enemy));
    *(short *) &angel->x24 = 0;
    func_battle_01F47898((void *) angel->x80, func_battle_01F12280(angel));
    func_battle_01F372C8(D_battle_01F5AE70->x1C, 0x3C);
    *(int *) &eva->x50 = *(int *) &eva->x50 * 1.5f;
    *(int *) &enemy->x50 = *(int *) &enemy->x50 * 1.5f;
    *(int *) &angel->x50 = *(int *) &angel->x50 * 1.5f;
    D_battle_01F5AE70->x28 = func_battle_01F2B508();
    if (D_battle_01F5AE70->x28 == NULL) {
        func_001051D0("bttabenv.c", 0x1AF, "tabenv->btkaworu!=NULL");
    }
    D_battle_01F5AE70->x2C = 0;
    D_battle_01F5AE70->x30 = 0;
    D_battle_01F5AE70->x34 = func_001171F8((void *) func_battle_01F122F8, NULL, NULL);
    D_battle_01F5AE70->x38 = func_001171F8((void *) func_battle_01F12548, NULL, NULL);
    D_battle_01F5AE70->x3C = func_001171F8((void *) func_battle_01F12728, NULL, NULL);
    D_battle_01F5AE70->x40 = func_001171F8((void *) func_battle_01F12980, NULL, NULL);
    h = hhFileArchiveLoad("btl/b_shaft.har");
    if (h == -1) {
        func_001051D0("bttabenv.c", 0x1C7, "handle!=-1");
    }
    D_battle_01F5AE70->x48 = hhObjectGetByID(0x90B000);
    if (D_battle_01F5AE70->x48 == NULL) {
        func_001051D0("bttabenv.c", 0x1C9, "tabenv->map!=NULL");
    }
    func_00114F88(h);
    btObjPosVec(D_battle_01F5AE70->x48, (BtPos *) D_battle_01F5AE40);
    D_battle_01F5AE70->x4C = func_00117E70();
    hhLightColorSet(D_battle_01F5AE70->x4C, (float *) D_battle_01F5AE60);
    func_0011E130((HHModel *) D_battle_01F5AE70->x48, 3, D_battle_01F5AE70->x4C);
    func_0011E130((HHModel *) D_battle_01F5AE70->x48, 0, NULL);
    func_0011E130((HHModel *) D_battle_01F5AE70->x48, 1, NULL);
    func_0011E130((HHModel *) D_battle_01F5AE70->x48, 2, NULL);
    D_battle_01F5AE70->x50 = func_00112B20();
    func_00112CB8(D_battle_01F5AE70->x50, 0x2000);
    btObjPosVec((HHObject *) D_battle_01F5AE70->x50, (BtPos *) D_battle_01F5AE50);
    hhObjectEulerSet((HHObject *) D_battle_01F5AE70->x50, 0x4000, 0, 0);
    btCamSet(D_battle_01F5AE70->x50);
    D_battle_01F5AE70->x54 = func_001171F8((void *) func_battle_01F12A28, NULL, NULL);
    D_battle_01F5AE70->x58 = hhFileArchiveLoad("btl/tabris.har");
    if (D_battle_01F5AE70->x58 == -1) {
        func_001051D0("bttabenv.c", 0x1EC, "tabenv->harchive!=-1");
    }
}

void func_battle_01F12FB8(void)
{
    if (D_battle_01F5AE70->x58 != -1) {
        func_00114F88(D_battle_01F5AE70->x58);
    }
    if (D_battle_01F5AE70->x54 != NULL) {
        func_001172A0(D_battle_01F5AE70->x54);
    }
    if (D_battle_01F5AE70->x50 != NULL) {
        hhObjectDestroy((HHObject *) D_battle_01F5AE70->x50);
    }
    if (D_battle_01F5AE70->x4C != NULL) {
        hhObjectDestroy((HHObject *) D_battle_01F5AE70->x4C);
    }
    if (D_battle_01F5AE70->x48 != NULL) {
        hhObjectDestroy(D_battle_01F5AE70->x48);
    }
    if (D_battle_01F5AE70->x40 != NULL) {
        func_001172A0(D_battle_01F5AE70->x40);
    }
    if (D_battle_01F5AE70->x3C != NULL) {
        func_001172A0(D_battle_01F5AE70->x3C);
    }
    if (D_battle_01F5AE70->x38 != NULL) {
        func_001172A0(D_battle_01F5AE70->x38);
    }
    if (D_battle_01F5AE70->x34 != NULL) {
        func_001172A0(D_battle_01F5AE70->x34);
    }
    if (D_battle_01F5AE70->x28 != NULL) {
        func_battle_01F2B538((int) D_battle_01F5AE70->x28);
    }
    if (D_battle_01F5AE70->x20 != NULL) {
        D_battle_01F5AE70->x20->xAC = NULL;
        func_battle_01F36B70(D_battle_01F5AE70->x20);
    }
    if (D_battle_01F5AE70->x1C != NULL) {
        D_battle_01F5AE70->x1C->xAC = NULL;
        func_battle_01F36B70(D_battle_01F5AE70->x1C);
    }
    if (D_battle_01F5AE70->x18 != NULL) {
        D_battle_01F5AE70->x18->xAC = D_battle_01F5AE70->x0;
        D_battle_01F5AE70->x0->x208 = D_battle_01F5AE70->x4;
        func_battle_01F36B70(D_battle_01F5AE70->x18);
    }
    func_battle_01F0C5A8(D_battle_01F5AE70->x0, 0);
    hhTaskSleep(2U);
}

void func_battle_01F13108(void)
{
    D_battle_01F5AE70->x8 = 1;
    func_001213D8(D_battle_01F5AE70->x48, 1);
    func_battle_01F36CF0(D_battle_01F5AE70->x18, 1);
    func_battle_01F36CF0(D_battle_01F5AE70->x1C, 1);
    func_battle_01F36CF0(D_battle_01F5AE70->x20, 1);
}

void func_battle_01F13160(void)
{
    func_battle_01F36CF0(D_battle_01F5AE70->x20, 0);
    func_battle_01F36CF0(D_battle_01F5AE70->x1C, 0);
    func_battle_01F36CF0(D_battle_01F5AE70->x18, 0);
    func_001213D8(D_battle_01F5AE70->x48, 0);
}

void func_battle_01F131B0(void)
{
    D_battle_01F5AE78 = 2;
}

void func_battle_01F131C0(void)
{

}

void func_battle_01F131C8(void)
{
    func_battle_01F58A90(0x3C);
}

void func_battle_01F131E0(void)
{
    func_battle_01F58AD0(0x3C);
}

void func_battle_01F131F8(void)
{
    func_battle_01F49CD0(D_battle_01F5AE70->x18->x98, 1);
    func_battle_01F49CD0(D_battle_01F5AE70->x1C->x98, 1);
    func_battle_01F49DC0(D_battle_01F5AE70->x18->x98);
    func_battle_01F49DC0(D_battle_01F5AE70->x1C->x98);
    while (1) {
        if (func_battle_01F49DD0(D_battle_01F5AE70->x18->x98) != 0) {
            break;
        }
        if (func_battle_01F49DD0(D_battle_01F5AE70->x1C->x98) != 0) {
            break;
        }
        hhTaskTrans();
    }
}

void func_battle_01F13298(void)
{
    func_battle_01F49DE0(D_battle_01F5AE70->x18->x98);
    func_battle_01F49DE0(D_battle_01F5AE70->x1C->x98);
    while (func_battle_01F49DF0(D_battle_01F5AE70->x18->x98) == 0 && func_battle_01F49DF0(D_battle_01F5AE70->x1C->x98) == 0) {
        hhTaskTrans();
    }
    func_battle_01F49CD0(D_battle_01F5AE70->x1C->x98, 0);
    func_battle_01F49CD0(D_battle_01F5AE70->x18->x98, 0);
}

void func_battle_01F13338(void)
{
    int n;

    n = func_00152BC8(1);
    func_001816F0(n, 0x64 - func_battle_01F2BC10(D_battle_01F5AE70->x28));
    D_battle_01F5AE70->x44 = 1;
}

void func_battle_01F13390(void)
{
    D_battle_01F5AEB4 = 0;
    func_00181828();
}

void func_battle_01F133B0(void)
{
    D_battle_01F5AE7C = 1;
}

void func_battle_01F133C0(void)
{
    D_battle_01F5AE7C = 0;
}

int func_battle_01F133D0(void)
{
    if (D_battle_01F5AE7C >= 0 && D_battle_01F5AE7C < 3) {
        if (D_battle_01F5AE7C != 0) {
            return 1;
        }
    }
    return 0;
}

void func_battle_01F133F8(void)
{
    D_battle_01F5AE7C = 3;
}

void func_battle_01F13408(void)
{
    D_battle_01F5AE7C = 0;
}

void func_battle_01F13418(void)
{
    D_battle_01F5AE80 = 1;
}

void func_battle_01F13428(void)
{
    D_battle_01F5AE80 = 0;
}

int func_battle_01F13438(void)
{
    if (D_battle_01F5AE80 >= 0 && D_battle_01F5AE80 < 3) {
        if (D_battle_01F5AE80 != 0) {
            return 1;
        }
    }
    return 0;
}

void func_battle_01F13460(void)
{
    D_battle_01F5AE84 = 1;
}

void func_battle_01F13470(void)
{
    D_battle_01F5AE84 = 0;
}

int func_battle_01F13480(void)
{
    if (D_battle_01F5AE84 >= 0 && D_battle_01F5AE84 < 3) {
        if (D_battle_01F5AE84 != 0) {
            return 1;
        }
    }
    return 0;
}

void func_battle_01F134A8(void)
{
    D_battle_01F5AE84 = 3;
}

void func_battle_01F134B8(void)
{
    D_battle_01F5AE84 = 0;
}

void func_battle_01F134C8(BtDemotInfo *self)
{
    func_battle_01F13298();
    func_battle_01F58AD0(8);
    func_001382D8();
    func_battle_01F4FF60(2, self->x1C, self->x20);
    self->x2C = 0;
    func_battle_01F26C30(self);
loop_1:
    if (func_battle_01F28358() != 0) {
        hhTaskTrans();
        if (func_battle_01F3E848() != 0) {
            func_battle_01F28A40();
        } else {
            goto loop_1;
        }
    }
    func_battle_01F259B8();
    func_battle_01F4FFB0();
    func_battle_01F13568();
    func_battle_01F58A90(8);
    func_battle_01F131F8();
}

void func_battle_01F13568(void)
{
    int n;

    n = D_battle_01F5AEC0;
    func_00139158(func_00139138(), (void *) n);
}

int func_battle_01F135A0(BtUnit *unit, BtUnit *unit2, int c)
{
    int r = func_battle_01F382B8(unit, unit2, c);
    if (r != 0) {
    func_battle_01F29708(unit, unit2, r);
    D_battle_01F5AE70->x24 = func_battle_01F51DA0(0, &unit2->x60);
    func_battle_01F51FA8(D_battle_01F5AE70->x24, 1);
    func_0010FBB0(0x104B);
    if (btFlagGet(unit2->flag, 3)) {
        if (unit2->x20 == 0) {
            func_battle_01F29858(unit, unit2);
            func_battle_01F29B38(unit2);
            func_battle_01F1D520(unit2);
            D_battle_01F5AE70->x8 = 5;
        } else if (unit2->x1C < 0x1E) {
            D_battle_01F5AE70->x8 = 2;
        }
    } else if (unit2->x20 == 0) {
        func_battle_01F29858(unit, unit2);
        D_battle_01F5AE70->x8 = 2;
    }
    while (func_battle_01F52108(D_battle_01F5AE70->x24) != 0) {
        hhTaskTrans();
    }
    func_battle_01F51EB8(D_battle_01F5AE70->x24);
    }
    return r;
}

BtUnit *func_battle_01F136D0(void)
{
    return D_battle_01F5AE88;
}
