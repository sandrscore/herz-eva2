#include "common.h"
#include "battle.h"

void func_battle_01F0B158(BtResultInfo *self, int b)
{
    func_battle_01F55F28(self->x4, b);
}

void func_battle_01F0B170(BtResWork *rw, BtUnit *unit)
{
    if (rw->x2C == unit) {
        rw->x2C = NULL;
        rw->x0 &= ~0x10;
    }
}

void func_battle_01F0B198(BtEnv *env, int b)
{
    func_battle_01F51A98((BtEnv *) &env->flag[6], b);
}

void func_battle_01F0B1B0(BtEnv *env)
{
    if (func_battle_01F3E828() != 0) {
        func_battle_01F0FD40(env);
        func_battle_01F0CAC0(env, 0);
        func_0017C2B8();
        func_battle_01F0CAC0(env, 1);
        hhTaskTrans();
    }
}

void func_battle_01F0B218(BtWork *work)
{
    func_battle_01F0B368((int) work);
    func_battle_01F0B560(work);
    func_battle_01F0B480(work);
    func_battle_01F0B3D0(work);
    func_battle_01F0B3A8();
    if (btFlagGet(&work->x2, 6)) {
        func_battle_01F0B348();
    }
}

void func_battle_01F0B278(void)
{
    HHObject *obj;
    float val;
    int n;
    unsigned int n2;
    unsigned int n3;

    obj = func_battle_01F573A0(0x6E, (int) "rslt_f06.hpt", 0);
    n2 = 0x200 - func_battle_01F57518(obj);
    n = n2 + (n2 >> 0x1F);
    n3 = 0x1C0 - func_battle_01F57538(obj);
    val = (float) ((int) (n3 + (n3 >> 0x1F)) >> 1);
    obj->pos[0] = (float) (n >> 1);
    obj->flags |= 0x440000;
    obj->pos[1] = val;
    func_001213D8(obj, 1);
    func_battle_01F58B38();
    func_battle_01F58A90(0x3C);
    func_battle_01F59200(0x3C);
    func_battle_01F58AD0(0x3C);
    hhObjectDestroy(obj);
}

void func_battle_01F0B348(void)
{
    func_battle_01F58B18();
    func_battle_01F1DC90();
}

void func_battle_01F0B368(int a)
{
    D_battle_01F78F20 = hhFileArchiveLoad("btl/result.har");
    func_battle_01F589A0();
    func_battle_01F0B278();
    func_battle_01F54070(0x6F);
    func_battle_01F589B8();
}

void func_battle_01F0B3A8(void)
{
    func_battle_01F540B8();
    func_00114F88(D_battle_01F78F20);
    func_00110848();
}

void func_battle_01F0B3D0(BtWork *work)
{
    struct { int x[12]; } info;
    int n;
    int hit;
    if (func_battle_01F084A0() == 0) {
        func_battle_01F58AD0(0x3C);
        return;
    }
    n = hit = 0;
    func_battle_01F440E8((BtWork *) &work->xE0, &n, &hit);
    func_battle_01F440E8((BtWork *) &work->x104, &n, &hit);
    func_0015D568(hit * 100 / n);
    info.x[4] = func_0015D530();
    func_battle_01F0BAE8((BtResultInfo3 *) &info);
}

struct Rs { int a[6]; int n; int id[5]; };
void func_battle_01F0B480(BtWork *arg0)
{
    struct Rs s;
    int i, id;
    s.n = 0;
    for (i = 0; i < arg0->x4; i++) {
        id = arg0->x14[i];
        if (func_battle_01F57298(id) != 0 || (func_001681F8(id) == 0 && func_00166DF0(id) != 0)) {
            int *p = &s.n;
            int n = *p;
            *p = n + 1;
            s.id[n] = id;
        }
    }
    if (s.n != 0) {
        func_battle_01F0BD28((void *) &s);
    }
}

struct RsUnit { int x0, x4, x8, xC, x10, x14, x18, x1C, x20, x24; };
struct Rw { int x0; short n, x6; int a[3]; int b[39]; int c[3]; int d[3]; };
void func_battle_01F0B560(BtWork *arg0)
{
    struct RsUnit s;
    struct Rw *w = (struct Rw *) arg0;
    int i, r;
    s.x14 = 1;
    for (i = 0; i < w->n; i++) {
        s.x0 = w->a[i];
        s.x4 = func_battle_01F0B670(s.x0, w->c[i]);
        s.x8 = w->b[i];
        if (s.x8 == 3) {
            r = func_battle_01F58F28(s.x8, func_00166DF0(s.x8));
            if (r >= 5) {
                goto no;
            }
            if (r < 3) {
                goto no;
            }
            s.xC = 3;
        } else {
no:
            s.xC = func_battle_01F58F28(s.x8, w->d[i]);
        }
        func_battle_01F0B6C0((void *) &s);
        s.x14 = 0;
    }
}

int func_battle_01F0B670(int a, int b)
{
    int n2;

    n2 = func_battle_01F58EC0(a, b);
    if (n2 != 4) {
        n2 = (func_0015D170(a) == 0) ? 3 : n2;
    }
    return n2;
}

static inline void btObjPosXyzN(HHObject *o, float x, float y)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->flags |= 0x440000;
}
static inline void btObjPosY(HHObject *o, float y)
{
    o->pos[1] = y;
    o->flags |= 0x440000;
}
static inline int grey(int n)
{
    return n | n << 8 | n << 16 | n << 24;
}
void func_battle_01F0B6C0(BtResultInfo2 *arg0)
{
    HHObject *g = hhObjectCreate();
    HHObject *a, *b, *c, *d, *e, *f;
    int x, y, i, n, col;
    a = (HHObject *) func_battle_01F573A0(0x6E, (int) D_battle_01F641B0, 0);
    btObjPosXyzN(a, 16.0f, 50.0f);
    b = (HHObject *) func_battle_01F573A0(0x6E, (int) D_battle_01F641B0, func_battle_01F54660(arg0->x0));
    func_001214E0(b, a);
    btObjPosXyzN(b, 140.0f, 0.0f);
    c = (HHObject *) func_battle_01F573A0(0x6E, (int) D_battle_01F641C0, func_battle_01F546D8(arg0->x4));
    btObjPosXyzN(c, 0x1F0 - func_battle_01F57518(c), 168.0f);
    d = (HHObject *) func_battle_01F573A0(0x6E, (int) D_battle_01F641D0, 0);
    btObjPosXyzN(d, 16.0f, 300.0f);
    e = (HHObject *) func_battle_01F573A0(0x6E, (int) D_battle_01F641D0, func_battle_01F54578(arg0->x8));
    func_001214E0(e, d);
    btObjPosXyzN(e, 0.0f, 50.0f);
    f = (HHObject *) func_battle_01F573A0(0x6E, (int) D_battle_01F641E0, func_battle_01F545F0(arg0->xC));
    func_001214E0(f, e);
    x = func_battle_01F57518(e);
    y = 0x1F0 - func_battle_01F57518(f);
    if (y > x + 0x10) {
        btObjPosXyzN(f, x, 0.0f);
    } else {
        btObjPosXyzN(f, y, 50.0f);
        btObjPosY(c, 152.0f);
        btObjPosY(d, 284.0f);
    }
    hhObjectGroupMasterSet(a, g);
    hhObjectGroupMasterSet(b, g);
    hhObjectGroupMasterSet(c, g);
    hhObjectGroupMasterSet(d, g);
    hhObjectGroupMasterSet(e, g);
    hhObjectGroupMasterSet(f, g);
    if (arg0->x14 != 0) {
        func_battle_01F58A90(0x3C);
    }
    func_battle_01F59200(0x28);
    func_001213D8(a, 1);
    func_001213D8(b, 1);
    func_battle_01F59200(0x28);
    func_001213D8(c, 1);
    func_battle_01F59200(0x50);
    func_001213D8(d, 1);
    func_001213D8(e, 1);
    func_battle_01F59200(0x28);
    func_001213D8(f, 1);
    func_battle_01F3E7E8();
    for (i = 0; i <= 0x3C; i++) {
        hhTaskTrans();
        if (func_battle_01F42DD8()) {
            i = 0x3C;
        }
        col = grey(func_0014FAA0(0x80, 0, i, 0x3C));
        func_00134038(*(void **) a->work, col);
        func_00134038(*(void **) b->work, col);
        func_00134038(*(void **) c->work, col);
        func_00134038(*(void **) d->work, col);
        func_00134038(*(void **) e->work, col);
        func_00134038(*(void **) f->work, col);
    }
    func_battle_01F59200(8);
    hhObjectDestroy(g);
}

static inline int btGray(int n)
{
    return n | (n << 8) | (n << 16) | (n << 24);
}
void func_battle_01F0BAE8(BtResultInfo3 *arg0)
{
    struct Rw { int x0, x4; } *r = (struct Rw *) func_battle_01F547B8(arg0->x10);
    HHObject *g, *a, *b;
    int n, c, x, y;
    g = hhObjectCreate();
    a = (HHObject *) func_battle_01F573A0(0x6E, (int) D_battle_01F64200, r->x0);
    btObjPosSet(a, 32.0f, 32.0f);
    b = (HHObject *) func_battle_01F573A0(0x6E, (int) D_battle_01F64200, r->x4);
    x = 0x1E0 - func_battle_01F57518(b);
    y = 0x1A0 - func_battle_01F57538(b);
    btObjPosSet(b, x, y);
    hhObjectGroupMasterSet(a, g);
    hhObjectGroupMasterSet(b, g);
    func_battle_01F59200(0x28);
    func_001213D8(a, 1);
    func_battle_01F59200(0x28);
    func_001213D8(b, 1);
    func_battle_01F3E7E8();
    for (n = 0; n <= 60; n++) {
        hhTaskTrans();
        if (func_battle_01F42DD8() != 0) {
            n = 60;
        }
        c = btGray(func_0014FAA0(0x80, 0, n, 60));
        func_00134038(*(void **) a->work, c);
        func_00134038(*(void **) b->work, c);
        func_00138528(2, func_0014FAA0(0, 0xFF, n, 60));
    }
    func_battle_01F58B38();
    hhObjectDestroy(g);
}

void func_battle_01F0BCD0(int a)
{
    func_0015D058(a);
}

int func_battle_01F0BCE8(int a)
{
    if (func_001681F8(a) != 0) {
        return 4;
    }
    return func_00166E88(a);
}

static inline void btObjPosI(HHObject *o, int x, int y)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->flags |= 0x440000;
}
void func_battle_01F0BD28(BtResultInfo4 *arg0)
{
    struct Rs { char pad[0x18]; int n; int id[4]; } *r = (struct Rs *) arg0;
    HHObject *o[4];
    HHObject *g, *a, *b;
    int i, y, c, t, h;
    g = hhObjectCreate();
    h = 0x15C - r->n * 0x32;
    y = h >> 1;
    for (i = 0; i < r->n; i++) {
        o[i] = func_battle_01F573A0(0x6E, (int) D_battle_01F641D0, func_battle_01F54578(r->id[i]));
        hhObjectGroupMasterSet(o[i], g);
        btObjPosI(o[i], 16.0f, y);
        y += 0x32;
    }
    y += 0x32;
    a = func_battle_01F573A0(0x6E, (int) D_battle_01F641F0, 0);
    hhObjectGroupMasterSet(a, g);
    btObjPosI(a, 16.0f, y);
    b = func_battle_01F573A0(0x6E, (int) D_battle_01F641F0, func_battle_01F54748(r->n));
    btObjPosI(b, 90.0f, 0.0f);
    func_001214E0(b, a);
    hhObjectGroupMasterSet(b, g);
    for (i = 0; i < r->n; i++) {
        func_battle_01F59200(0x28);
        func_001213D8(o[i], 1);
    }
    func_battle_01F59200(0x28);
    func_001213D8(a, 1);
    func_001213D8(b, 1);
    func_battle_01F3E7E8();
    t = 0;
    do {
        int j;
        hhTaskTrans();
        if (func_battle_01F42DD8() != 0) {
            t = 0x3C;
        }
        c = btGray(func_0014FAA0(0x80, 0, t, 0x3C));
        for (j = 0; j < r->n; j++) {
            func_00134038(*(void **) o[j]->work, c);
        }
        func_00134038(*(void **) a->work, c);
        func_00134038(*(void **) b->work, c);
    } while (++t <= 0x3C);
    hhObjectDestroy(g);
}

struct Rsz { int eva; int pilot; int cid; int xC; int x10; int x14; int n; int hosp[3]; };
static inline void inc3(int *n, int x) { if (x != 0) { (*n)++; } }
void func_battle_01F0C008(void)
{
    struct Rsz r;
    char buf[128];
    int a = 0, b = 0, c = 0, d = 0;
    int sel = 0, h = 0;
    int m, i, n;
    int x;
loop:
    {
        m = func_0014DAB0(0x4000, 0x4000, 0x10, 6, -1);
        func_0014DD50(m, "○エヴァ%s、", func_battle_01F566B0(D_battle_01F5ACE8[a]));
        func_0014DD50(m, "○%s", func_battle_01F561B8(D_battle_01F5AD28[b]));
        func_0014DD50(m, "○%s", func_battle_01F56378(D_battle_01F5AD40[c]));
        func_0014DD50(m, "○入院:%s", func_battle_01F0C3A0(((int (*)[3]) D_battle_01F5AD00)[h], buf));
        func_0014DD50(m, "○%s", func_001697E0(D_battle_01F5AD58[d]));
        func_0014DD50(m, "●画面を見る");
        sel = func_0014DDF8(m, sel);
        func_0014DC50(m);
        switch (sel) {
        case 0:
            if (++a >= 5) {
                a = 0;
            }
            goto loop;
        case 1:
            if (++b >= 5) {
                b = 0;
            }
            goto loop;
        case 2:
            if (++c >= 5) {
                c = 0;
            }
            goto loop;
        case 3:
            if (++h >= 3) {
                h = 0;
            }
            goto loop;
        case 4:
            if (++d >= 4) {
                d = 0;
            }
            goto loop;
        case 5:
            r.n = 0;
            for (i = 0, n = 0; i < 3; i++) {
r.hosp[i] = ((int (*)[3]) D_battle_01F5AD00)[h][i];
inc3(&n, r.hosp[i]);
}
            r.eva = D_battle_01F5ACE8[a];
            r.pilot = D_battle_01F5AD28[b];
            r.n = n;
            r.cid = func_0015CCC0(r.eva);
            r.xC = D_battle_01F5AD40[c];
            r.x10 = D_battle_01F5AD58[d];
            r.x14 = 1;
            ((void (*)(void)) func_battle_01F0B368)();
            func_battle_01F0B6C0((void *) &r);
            func_battle_01F0BD28((void *) &r);
            func_battle_01F0BAE8((void *) &r);
            func_battle_01F0B3A8();
            func_battle_01F0B348();
            func_001382D8();
            goto loop;
        default:
            return;
        }
    }
}

void *func_battle_01F0C3A0(int *p, char *buf)
{
    int *ptr;
    int n;
    int n2;
    char *ptr2;

    ptr2 = buf;
    ptr = p;
    n2 = 2;
    *buf = 0;
    do {
        n = *ptr;
        ptr += 1;
        if (n != 0) {
            ptr2 = &ptr2[func_001BE248(ptr2, "%s ", func_battle_01F560E0(n))];
        }
        n2 -= 1;
    } while (n2 >= 0);
    return buf;
}
