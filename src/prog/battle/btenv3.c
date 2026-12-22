#include "common.h"
#include "battle.h"

void func_battle_01F0E118(BtEnv *env)
{
    BtUnit *u;
    int r;
    if (!btFlagGet(env->flag, 11)) {
        if (env->x9C != NULL) {
            func_battle_01F0CC58(env, env->x9C);
        } else {
            func_battle_01F0CF70(env, 1);
            func_battle_01F0CC58(env, env->x98);
        }
    }
    func_battle_01F0DCA0(env);
    func_battle_01F10460(env);
    for (u = env->x80; u != NULL; u = u->x0) {
        func_battle_01F37458(u, env);
    }
    func_battle_01F0CAC0(env, 1);
    func_battle_01F0FE48(env);
    switch (env->x0) {
    default:
        func_001051D0("btenv3.c", 0x49, "0");
    case 2:
        if (!btFlagGet(env->flag, 11)) {
            func_battle_01F10190(env);
        }
        r = 0;
        goto run;
    case 1:
        r = func_battle_01F41600(env->x9C->x40);
    run:
        func_battle_01F0CD58(env, r);
        func_battle_01F1B8A0(env);
        func_battle_01F1CF68(env);
        func_battle_01F1E318(env);
        func_battle_01F0C8B0(env, 1);
        func_battle_01F0FE98(env, 0);
        func_battle_01F0D398(env, 0);
        func_battle_01F58A90(0x3C);
        func_battle_01F0E768(env, 0xF);
        break;
    case 3:
    case 4:
    case 5:
        do {
            func_battle_01F0CD58(env, 0);
        } while (0);
        break;
    }
}

void func_battle_01F0E2C8(BtEnv *env)
{
    func_battle_01F58AD0(0x78);
    func_battle_01F101D8(env);
}

void func_battle_01F0E2F8(BtEnv *env)
{
    btFlagOn(env->flag, 11);
    func_battle_01F0E118(env);
    btFlagOff(env->flag, 11);
}

void func_battle_01F0E338(BtEnv *env)
{
    BtUnitWork *uw;
    char n;

    uw = &env->x11C;
    if (btFlagGet(env->flag, 2)) {
        func_battle_01F0E5F8(env, 1);
    }
    func_battle_01F0CA28(env, 0);
    func_battle_01F0A978(uw, env);
    if (btFlagGet(env->flag, 2)) {
        func_battle_01F0E910(env, 2, 0x1E);
        func_battle_01F0CD58(env, 0);
    } else {
        func_battle_01F0CD58(env, 0);
    }
    n = env->x0;
    if (n > 0) {
        if (n >= 3) {
            if (n >= 6) {
                goto block_10;
            }
        } else {
            goto block_11;
        }
    } else {
block_10:
        func_001051D0("btenv3.c", 0xA0, "0");
block_11:
        func_battle_01F0CD58(env, 0);
        func_battle_01F36ED8(env->x98, &env->x9C->x60);
        func_battle_01F0ADD0(uw, 1);
    }
    func_battle_01F0CF70(env, 1);
    func_battle_01F0CC58(env, env->x98);
    btFlagOn(env->flag, 3);
    func_battle_01F0AC78(uw, (int) env);
}

void func_battle_01F0E468(BtEnv *env)
{
    BtResWork *v = (BtResWork *) &env->x11C;
    btFlagOff(env->flag, 3);
    if (env->x0 == 1) {
        func_battle_01F0B0D8(v, env, env->x9C, 0x24);
        func_battle_01F0CC58(env, env->x9C);
    }
    func_battle_01F0CF70(env, 0);
    func_battle_01F0AA30((void *) v);
    if (btFlagGet(env->flag, 2)) {
        func_battle_01F0E910(env, 3, 0x1E);
        func_battle_01F0CD58(env, ((int *) v)[10]);
    } else {
        func_battle_01F0CD58(env, ((int *) v)[10]);
    }
    func_battle_01F0CA28(env, 1);
    if (btFlagGet(env->flag, 2)) {
        func_battle_01F0E768(env, 1);
    }
}

void func_battle_01F0E560(BtEnv *env)
{
    if (btFlagGet(env->flag, 3)) {
        func_battle_01F0E468(env);
    }
}

void func_battle_01F0E588(BtEnv *env)
{
    if (env->x0 > 0) {
        if (env->x0 < 3) {
            goto ok;
        }
    }
    func_001051D0("btenv3.c", 0x102, "0");
ok:
    if (btFlagGet(env->flag, 3)) {
        func_battle_01F0E468(env);
    }
}

void func_battle_01F0E5F8(BtEnv *env, int b)
{
    BtBattery *battery;
    BtSmap *smap;
    BtUobj *uobj;
    BtUobj *uobj2;
    int n;

    if (b & 8) {
        func_battle_01F0FC00(env, 0);
    }
    battery = NULL;
    if (b & 2) {
        battery = env->x210;
    }
    n = b & 1;
    uobj = NULL;
    if (n != 0) {
        uobj = env->x90;
    }
    uobj2 = NULL;
    if (n != 0) {
        uobj2 = env->x94;
    }
    smap = NULL;
    if (b & 4) {
        smap = env->x214;
    }
    if (battery == NULL) {
        if ((uobj != NULL) || (uobj2 != NULL) || (smap != NULL)) {
            if (battery != NULL) {
                goto block_15;
            }
            goto block_16;
        }
    } else {
block_15:
        func_battle_01F4FB80(battery);
block_16:
        if (uobj != NULL) {
            func_battle_01F49DE0(uobj);
        }
        if (uobj2 != NULL) {
            func_battle_01F49DE0(uobj2);
        }
        if (smap != NULL) {
            func_battle_01F55450(smap);
        }
loop_22:
        hhTaskTrans();
        func_battle_01F10460(env);
        func_battle_01F10688(env);
        func_battle_01F0FE48(env);
        if (battery != NULL) {
            if (func_battle_01F4FB90(battery) == 0) {
                goto loop_22;
            }
        }
        if ((uobj != NULL) && (func_battle_01F49DF0(uobj) == 0)) {
            goto loop_22;
        }
        if ((uobj2 != NULL) && (func_battle_01F49DF0(uobj2) == 0)) {
            goto loop_22;
        }
        if ((smap != NULL) && (func_battle_01F55498(smap) == 0)) {
            goto loop_22;
        }
    }
}

void func_battle_01F0E768(BtEnv *env, int b2)
{
    BtBattery *a = b2 & 2 ? env->x210 : NULL;
    BtUobj *b = b2 & 1 ? env->x90 : NULL;
    BtUobj *c = b2 & 1 ? env->x94 : NULL;
    BtSmap *d = b2 & 4 ? env->x214 : NULL;
    if (a != NULL || b != NULL || c != NULL || d != NULL) {
        if (a != NULL) {
            func_battle_01F4FB60(a);
        }
        if (b != NULL) {
            func_battle_01F49DC0(b);
        }
        if (c != NULL) {
            func_battle_01F49DC0(c);
        }
        if (d != NULL) {
            func_battle_01F55400(d);
        }
    wait:
            hhTaskTrans();
            func_battle_01F0D398(env, 1);
            func_battle_01F10460(env);
            func_battle_01F10688(env);
            func_battle_01F0FE48(env);
        if (a != NULL && func_battle_01F4FB70(a) == 0) {
            goto wait;
        }
        if (b != NULL && func_battle_01F49DD0(b) == 0) {
            goto wait;
        }
        if (c != NULL && func_battle_01F49DD0(c) == 0) {
            goto wait;
        }
        if (d != NULL && func_battle_01F55440(d) == 0) {
            goto wait;
        }
    }
    if (b2 & 8) {
        func_battle_01F0FC00(env, 1);
    }
}

struct Cs { float y; int c; float z; unsigned char a; };
static inline void envDay(BtEnv *e, int k, int t)
{
    struct Cs f;
    f.a = 0x70;
    f.y = func_battle_01F4D8D0((void *) &e->x10, ((int *) &D_battle_01F5AD74)[k * 4]);
    f.c = 0x3C6E;
    f.z = 0.8f;
    func_battle_01F0EA80(e, (void *) &f, t);
    func_battle_01F0CA28(e, 1);
    func_battle_01F10248(e, 1);
}
void func_battle_01F0E910(BtEnv *arg0, int arg1, int arg2)
{
    struct Cs f;
    switch (arg1) {
    {
        int k;
    case 3:
        k = *(int *) ((char *) arg0 + 0x144);
        goto day;
    case 0:
        k = *(int *) &arg0->xEC;
    day:
        f.a = 0x70;
        f.y = func_battle_01F4D8D0((void *) &arg0->x10, ((int *) &D_battle_01F5AD74)[k * 4]);
        f.c = 0x3C6E;
        f.z = 0.8f;
        func_battle_01F0EA80(arg0, (void *) &f, arg2);
        func_battle_01F0CA28(arg0, 1);
        func_battle_01F10248(arg0, 1);
        break;
    }
    case 1:
        func_battle_01F0CA28(arg0, 0);
        func_battle_01F10248(arg0, 0);
        f.a = 0;
        f.y = func_battle_01F4D8D0((void *) &arg0->x10, 0);
        f.c = 0x31C4;
        f.z = 0.3f;
        func_battle_01F0EA80(arg0, (void *) &f, arg2);
        break;
    case 2:
        f.a = 0;
        f.y = func_battle_01F4D8D0((void *) &arg0->x10, D_battle_01F5AD74);
        f.c = 0x3C6E;
        f.z = 0.8f;
        func_battle_01F0EA80(arg0, (void *) &f, arg2);
        break;
    }
}

struct Cm { char pad[0x14]; float y; char pad2[0x1C]; int c; };
static inline float mvY(BtMapView *m)
{
    return ((struct Cm *) m)->y;
}
static inline int mvC(BtMapView *m)
{
    return ((struct Cm *) m)->c;
}
static inline void csGet(struct Cs *f, BtEnv *e, BtMapView *m)
{
    f->a = func_battle_01F0D0F0(e);
    f->c = mvC(m);
    f->y = mvY(m);
    f->z = func_battle_01F4D3B0(m);
}
static inline void csGet2(struct Cs *f, BtEnv *e)
{
    f->a = func_battle_01F0D0F0(e);
    f->y = mvY((BtMapView *) &e->x10);
    f->c = mvC((BtMapView *) &e->x10);
    f->z = func_battle_01F4D3B0((BtMapView *) &e->x10);
}
static inline void csSet(struct Cs *c, BtEnv *e, BtMapView *m)
{
    func_battle_01F0D0B8(e, c->a);
    func_battle_01F4D418(m, c->c);
    func_battle_01F4D450(m, c->y);
    func_battle_01F4D378(m, c->z);
}
static inline void csSet2(struct Cs *c, BtEnv *e)
{
    func_battle_01F0D0B8(e, c->a);
    func_battle_01F4D418((BtMapView *) &e->x10, c->c);
    func_battle_01F4D450((BtMapView *) &e->x10, c->y);
    func_battle_01F4D378((BtMapView *) &e->x10, c->z);
}
static inline void csMix(struct Cs *c, struct Cs *f, struct Cs *t, int i, int n)
{
    c->a = func_0014FAA0(f->a, t->a, i, n);
    c->c = func_0014FAA0(f->c, t->c, i, n);
    c->y = func_battle_01F40888(f->y, t->y, i, n);
    c->z = func_battle_01F40888(f->z, t->z, i, n);
}
void func_battle_01F0EA80(BtEnv *arg0, struct Cs *arg1, int arg2)
{
    struct Cs f, c;
    int i;

#define M ((BtMapView *) &arg0->x10)
    f.a = func_battle_01F0D0F0(arg0);
    f.c = mvC(M);
    f.y = mvY(M);
    f.z = func_battle_01F4D3B0(M);

    for (i = 0; i <= arg2; i++) {
        hhTaskTrans();
        func_battle_01F0FCE8(arg0);
        csMix(&c, &f, arg1, i, arg2);

        csSet(&c, arg0, M);

    }
}

void func_battle_01F0EBA8(BtEnv *env2, int b, int c)
{
    BtEnv3Info local;
    int n2;
    int i;

    func_001433A8("btEnvSightChange(env:%p,sight_mode:%d,int vspan:%d)\n", env2, b, c);
    if (env2->xEC != b) {
        c = (int) (c + ((unsigned int) c >> 0x1F)) >> 1;
        *(char *) &local.xC = 0;
        local.x0 = func_battle_01F4D8D0(&env2->x10, (&D_battle_01F5AD74)[b * 4]);
        local.x4 = 0x3C6E;
        local.x8 = 0.8f;
        func_battle_01F0EA80(env2, &local, c);
        func_battle_01F0CD58(env2, b);
        for (i = 0; c >= i; i++) {
            hhTaskTrans();
            func_battle_01F0FCE8(env2);
            n2 = i;
            func_battle_01F0D0B8(env2, func_0014FAA0(0, 0x70, n2, c));
        }
    }
}

void func_battle_01F0ECB8(BtEnv *env)
{
    btFlagOn(env->flag, 36);
    func_battle_01F10460(env);
    func_battle_01F0E560(env);
    func_battle_01F0E5F8(env, 0xE);
    if (env->x0 == 2) {
        func_battle_01F0CF70(env, 0);
    }
}

void func_battle_01F0ED28(BtEnv *env)
{
    func_battle_01F0E768(env, (env->x218 != 0) ? 0xA : 0xE);
    if (env->x0 == 2) {
        func_battle_01F0CF70(env, 1);
    }
    btFlagOff(env->flag, 36);
}
