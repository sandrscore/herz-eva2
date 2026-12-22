#include "common.h"
#include "battle.h"

struct Cid { int a, b, c, d, e; };
void func_battle_01F085C8(BtWork *arg0)
{
    if (btFlagGet((char *) arg0, 2)) {
        return;
    }
    btFlagOn((char *) arg0, 2);
    func_battle_01F44EF8(arg0);
    D_battle_01F78F1C = func_battle_01F08AE0(D_battle_01F78F08);
    switch (func_battle_01F449A0()) {
    case 9:
        if (D_battle_01F78F1C < 2) {
            func_001051D0("btauto1.c", 0x3E, "sort_cid_num>=2");
        }
        if (((struct Cid *) D_battle_01F78F08)->b == func_00159D20()) {
            func_battle_01F44F58(arg0, ((struct Cid *) D_battle_01F78F08)->b);
            func_battle_01F44F58(arg0, ((struct Cid *) D_battle_01F78F08)->a);
        } else {
            func_battle_01F44F58(arg0, ((struct Cid *) D_battle_01F78F08)->a);
            func_battle_01F44F58(arg0, ((struct Cid *) D_battle_01F78F08)->b);
        }
        func_battle_01F29E10(((struct Cid *) D_battle_01F78F08)->a);
        func_battle_01F29E10(((struct Cid *) D_battle_01F78F08)->b);
        return;
    case 23:
    case 24:
        func_battle_01F44F58(arg0, 2);
        return;
    case 29:
        func_battle_01F44F58(arg0, 1);
        return;
    case 27:
        func_battle_01F44F58(arg0, 1);
        break;
    case 28:
        func_battle_01F44F58(arg0, 3);
        break;
    case 15:
        D_battle_01F78F1C = func_battle_01F08B08(D_battle_01F5AC58, (int *) D_battle_01F78F08);
        if (func_battle_01F59020(func_00159D20())) {
            func_battle_01F44F58(arg0, func_00159D20());
        } else if (func_battle_01F59020(func_battle_01F449B0(0))) {
            func_battle_01F44F58(arg0, func_battle_01F449B0(0));
        }
        break;
    }
    if (func_battle_01F424A8(arg0)) {
        return;
    }
    if (btFlagGet((char *) arg0, 0) && func_001680F8(func_00159D20())) {
        func_battle_01F44F58(arg0, func_00159D20());
    }
    func_battle_01F08900(arg0, 0);
    func_battle_01F08900(arg0, 1);
    if (arg0->x4 < 3 && func_battle_01F07EF0(arg0) >= 1.3f) {
        func_battle_01F089B8(arg0, 2);
    }
    while (arg0->x4 == 0) {
        if (D_battle_01F78F1C == 0) {
            func_001051D0("btauto1.c", 0x9E, "0 && \"No pilot\"");
            func_battle_01F44FC8((BtAuto1Info *) arg0, 1);
        } else {
            func_battle_01F08A60((BtAuto1Info *) arg0);
        }
    }
    func_battle_01F0A8A0(arg0);
}

void func_battle_01F08900(BtWork *work, int b)
{
    int i, id;
    for (i = 0; i < D_battle_01F78F1C; i++) {
        id = ((int *) &D_battle_01F78F08)[i];
        if (func_00152BC8(id) >= 30 && func_00166E88(id) <= b) {
            func_battle_01F44F58(work, id);
        }
    }
}

void func_battle_01F089B8(BtWork *work, int b)
{
    int i;
    int id;
    for (i = 0; i < D_battle_01F78F1C; i++) {
        id = ((int *) &D_battle_01F78F08)[i];
        if (func_00166E88(id) >= b) {
            func_battle_01F44F58(work, id);
        }
    }
}

void func_battle_01F08A60(BtAuto1Info *self)
{
    int i;
    for (i = 0; i < D_battle_01F78F1C; i++) {
        if (func_0010CC00(2) == 0) {
            func_battle_01F44FC8(self, ((int *) D_battle_01F78F08)[i]);
        }
    }
}

int func_battle_01F08AE0(BtWork *work)
{
    char buf[32];
    return func_battle_01F08B08(D_battle_01F5AC40, (int *) ((work != NULL) ? work : buf));
}

int func_battle_01F08B08(int *p, int *p2)
{
    int i;
    int n = 0;
    for (i = 0; p[i] != 0; i++) {
        if (func_battle_01F59020(p[i]) != 0) {
            p2[n++] = p[i];
        }
    }
    func_00158AF8(1, p2, n, 4);
    func_001433A8("btAutoPilotList():%d\n", n);
    for (i = 0; i < n; i++) {
        func_001433A8("%s(AT:%d)\n", func_battle_01F560E0(p2[i]), func_00152BC8(p2[i]));
    }
    return n;
}

float func_battle_01F08C08(BtWork *work, int b)
{
    int old;
    if (!btFlagGet(&work->x0, 2)) {
        old = btFlagGet(&work->x0, 1);
        btFlagOn(&work->x0, 1);
        func_battle_01F085C8(work);
        btFlagSet(&work->x0, 1, old);
        btFlagOff(&work->x0, 2);
    }
    return func_battle_01F07EF0(work);
}

void func_battle_01F08C80(BtWork *work)
{
    int f[4];
    int i, k;
    for (i = 0; i < 3; i++) {
        work->x20[i] = 0;
    }
    switch (func_battle_01F449A0()) {
    case 29:
        break;
    case 9:
        k = func_battle_01F08F00(work->x8[0]);
        work->x20[0] = k;
        work->x20[1] = k;
        break;
    case 8:
        func_battle_01F08F80(work);
        break;
    default:
        if (func_battle_01F42530(work) != 0) {
            break;
        }
        f[0] = func_battle_01F08D90(work);
        for (i = 0; i < work->x4; i++) {
            func_battle_01F08DF8(work, i, f);
        }
        break;
    }
}

int func_battle_01F08D90(BtWork *work)
{
    int n2;

    n2 = (func_00164CA0(0xA28) == 0) ? 7 : 0x1F;
    if (func_00164CA0(0xA0C) != 0) {
        n2 = ((n2 & 8) + 0xE0);
        if ((btFlagGet(&work->x2, 5))) {
            n2 = 0xE0;
        }
    }
    return n2;
}

void func_battle_01F08DF8(BtWork *work, int b, int *p)
{
    int n;

    if ((work->x8[b] != 2) || (func_00164CA0(0xA25) == 0)) {
        if (!btFlagGet(&work->x2, 5) && (work->x14[b] != func_00159D20()) && (func_0010CC00(5) < 2)) {
            work->x20[b] = func_battle_01F08F48();
        } else {
            do {
                n = func_0010CC00(8);
            } while (!(((int) *p >> n) & 1));
            work->x20[b] = (&D_battle_01F5AC80)[n];
            if (n >= 3) {
                *p &= ~(1 << n);
            }
        }
    }
}

int func_battle_01F08F00(int a)
{
    if (!((func_00164CA0(0xA25) == 0) || (a != 2))) {
        return 0;
    }
    return func_battle_01F08F48();
}

int func_battle_01F08F48(void)
{
    return D_battle_01F5AC70[func_0010CC00(3)];
}

void func_battle_01F08F80(BtWork *work)
{
    int i, n = 0;
    int k;
    int v;
    for (i = 0; i < work->x4; i++) {
        if (work->x8[i] == 2 && func_00164CA0(0xA25) != 0) {
            k = 0;
        } else {
            switch (n++) {
            case 0:
                k = 9;
                break;
            case 1:
                if (func_00164CA0(0xA0C) != 0) {
                    k = 0xB;
                } else {
                    k = 0xA;
                }
                break;
            case 2:
            default:
                v = func_battle_01F08D90(work);
                v &= ~0x98;
                func_battle_01F08DF8(work, i, &v);
                k = work->x20[i];
                break;
            }
        }
        work->x20[i] = k;
    }
}

void func_battle_01F090A8(BtWork *work)
{
    BtAuto a;
    int c;
    func_battle_01F091F0(&a, work);
    if (work->xDC == &work->x104) {
        func_battle_01F0A3E8(&a, work);
        return;
    }
    c = 0x80;
    if (func_battle_01F44BA8() != 0 || func_battle_01F44AB0() != 0) {
        c = 0x20;
    }
    func_battle_01F09258((BtAuto1Info3 *) &a, c);
    if (func_battle_01F44BA8() != 0) {
        if (func_battle_01F098F0(&a, 0, a.x1C - 0x78, a.x1C - 0x3C) == 0) {
            func_001051D0("btauto3.c", 0x6B, "ret!=0");
        }
        return;
    }
    switch (work->x4) {
    default:
        work->x4 = 1;
        work->x8[0] = 2;
    case 1:
        func_battle_01F094E8(&a);
        break;
    case 2:
        func_battle_01F09478(&a);
        break;
    case 3:
        func_battle_01F093F0(&a);
        break;
    }
}

struct Rng { int a; int b; int c; int d; };
struct Bt91 { struct Rng r[2]; int x20; short x24; short x26; BtWork *x28; };
struct Bt92 { int a[4]; int b[4]; int x20; short x24; short x26; BtWork *x28; };
void func_battle_01F091F0(BtAuto1Info2 *arg0, BtWork *arg1)
{
#define Q ((struct Bt92 *) arg0)
    BtCity *c = arg1->xDC;
    short n = c->xE;
    arg0->x28 = arg1;

    Q->a[0] = Q->b[0] = 0;
    Q->a[1] = Q->b[1] = n / 3;
    Q->a[2] = Q->b[2] = n * 2 / 3;
    Q->a[3] = Q->b[3] = n;
    arg0->x24 = 4;
    arg0->x26 = c->xC - 4;
}

struct Az { int x0, x4, x8, xC, x10, x14, x18, x1C, x20; short x24, x26; char *m; };
struct Cz { short x, z; };
void func_battle_01F09258(BtAuto1Info3 *arg0, int arg1)
{
    struct Az *a = (struct Az *) arg0;
    char *c = *(char **) (a->m + 0xDC);
    struct Cz *p = (struct Cz *) (a->m + 0x64);
    int k = (int) (func_battle_01F4E450((int) a->m) + 0.05f) / 0.1f;
    if (a->x0 < k) {
        a->x0 = k;
    }
    if (a->x4 < k) {
        a->x4 = k;
    }
    if (a->x8 < k) {
        a->x8 = k;
    }
    if (p->z < a->x14) {
        a->x20 = 0;
    } else if (p->z < a->x18) {
        a->x20 = 1;
    } else {
        a->x20 = 2;
    }
    if (p->x < *(short *) (c + 0xC) / 2) {
        a->x24 = p->x - arg1 / 2;
        if (a->x24 < 4) {
            a->x24 = 4;
        }
        a->x26 = a->x24 + arg1;
    } else {
        a->x26 = p->x + arg1 / 2;
        if (a->x26 > *(short *) (c + 0xC) - 4) {
            a->x26 = *(short *) (c + 0xC) - 4;
        }
        a->x24 = a->x26 - arg1;
    }
}

void func_battle_01F093F0(BtAuto *self)
{
    if (self->x20 == 0) {
        func_battle_01F09710(self, 0);
        func_battle_01F09710(self, 1);
        func_battle_01F09710(self, 2);
        return;
    }
    func_battle_01F09BE0(self->x28);
    func_battle_01F09500(self, 0);
    func_battle_01F09800(self, 1, self->x20);
    func_battle_01F09578(self, 2, 1);
}

void func_battle_01F09478(BtAuto *self)
{
    if (self->x20 == 0) {
        func_battle_01F09800(self, 0, 2);
        func_battle_01F09578(self, 1, 0);
        return;
    }
    func_battle_01F09500(self, 0);
    func_battle_01F09578(self, 1, 0);
}

void func_battle_01F094E8(int a)
{
    func_battle_01F09500((BtAuto *) a, 0);
}

void func_battle_01F09500(BtAuto *self, int b)
{
    int n2;

    func_001433A8("position_front_of_zero(num:%d)\n");
    n2 = self->x1C;
    if (func_battle_01F098F0(self, b, n2 - 0x3C, n2) == 0) {
        func_battle_01F09710(self, b);
    }
}

void func_battle_01F09578(BtAuto *self, int b, int c)
{
    struct Wk { int x0, x4; int id[6]; int x20[3]; int x2C[3]; short x38[3]; char p[0x9E]; BtCity *xDC; } *w = (struct Wk *) self->x28;
    struct Tm { int id[12]; short x30[3]; } *t = (struct Tm *) w->id;
    int n = 3, k;
    func_001433A8("powside_near_to_other(num:%d,other:%d)\n", b, c);
    if (func_battle_01F591B0(t->id[b]) != 0) {
        func_battle_01F09E00(self, b, c);
        return;
    }
    goto start;
retry:
    if (--n == 0) {
    fail:
        func_battle_01F09710(self, b);
        return;
    }
start:
    k = func_battle_01F438C8(w->xDC, (BtAuto1Info6 *) &w->x2C[c], t->x30[c]);
    if (k < 0) {
        goto fail;
    }
    if (func_battle_01F09CE8((BtWork *) w, b, k) != 0) {
        goto retry;
    }
    if (func_battle_01F09A48((BtWork *) w, k, (BtMiscInfo *) &w->x2C[b]) == 0) {
        goto retry;
    }
    if (func_battle_01F09B88((BtWork *) w, b) != 0) {
        goto retry;
    }
    t->x30[b] = k;
}

void func_battle_01F09710(BtAuto *self, int b2)
{
    int r, a, b;
    func_001433A8("position_random_in_all()\n");
    if (func_battle_01F098F0(self, b2, self->x0, self->xC) != 0) {
        return;
    }
    if (func_battle_01F098F0(self, b2, self->x10, self->x1C) != 0) {
        return;
    }
    a = self->x24;
    b = self->x26;
    self->x24 = 4;
    self->x26 = self->x28->xDC->xC - 4;
    r = func_battle_01F098F0(self, b2, self->x0, self->xC);
    if (r == 0) {
        r = func_battle_01F098F0(self, b2, self->x10, self->x1C);
    }
    self->x24 = a;
    self->x26 = b;
    if (r == 0) {
        func_001051D0("btauto3.c", 0x15E, "ret");
    }
}

struct Azz { int z[10]; };
int func_battle_01F09800(BtAuto *arg0, int arg1, int arg2)
{
    int r;
    func_001433A8("position_random_in_zone(num:%d,zone:%d)\n", arg1, arg2);
    if ((r = func_battle_01F098F0(arg0, arg1, ((struct Azz *) arg0)->z[arg2], ((struct Azz *) arg0)->z[arg2 + 1])) != 0) {
        return r;
    }
    if (arg2 < 2) {
        if ((r = func_battle_01F098F0(arg0, arg1, ((struct Azz *) arg0)->z[arg2], (((struct Azz *) arg0)->z[arg2 + 1] + ((struct Azz *) arg0)->z[arg2 + 2]) / 2)) != 0) {
            return r;
        }
    }
    return ((int (*)(BtAuto *, int)) func_battle_01F09710)(arg0, arg1);
}

struct Am { int x0, x4; int id[9]; int c[3]; short k[4]; };
int func_battle_01F098F0(BtAuto *arg0, int arg1, int arg2, int arg3)
{
    struct Am *m = (struct Am *) arg0->x28;
    struct { short a, b, c, d; } r;
    int buf[5];
    int i, n, k;
    if (arg2 >= arg3) {
        return 0;
    }
    if (func_battle_01F591B0(m->id[arg1]) != 0) {
        func_battle_01F09D28(arg0, arg1, arg2, arg3);
        return 1;
    }
    r.b = arg2;
    r.d = arg3;
    r.a = arg0->x24;
    r.c = arg0->x26;
    n = func_battle_01F441F0((void *) *(int *) ((char *) m + 0xDC), (int) &r, (int) buf, 5);
    for (i = 0; i < n; i++) {
        k = buf[i];
        if (func_battle_01F09CE8((void *) m, arg1, k) == 0 && func_battle_01F09A48((void *) m, k, (BtMiscInfo *) &m->c[arg1]) != 0) {
            m->k[arg1] = k;
            return 1;
        }
    }
    return 0;
}

static inline int btCellOk(BtWork *w, BtMiscInfo *p)
{
    return func_battle_01F439E8(w->xDC, p->x0, p->x2) == 0 && func_battle_01F0A868(w, p) != 0;
}
int func_battle_01F09A48(BtWork *arg0, int arg1, BtMiscInfo *arg2)
{
    int i;
    void *m = arg0->xDC;
    func_battle_01F400F0((BtMapInfo *) &D_battle_01F5ACA0, 4);
    for (i = 0; i < 4; i++) {
        func_battle_01F43A58(m, arg1, ((int *) &D_battle_01F5ACA0)[i], arg2);
        if (func_battle_01F439E8(m, arg2->x0, arg2->x2) == 0 && func_battle_01F0A868(arg0, arg2) != 0) {
            return 1;
        }
    }
    func_battle_01F400F0((BtMapInfo *) &D_battle_01F5ACB0, 4);
    for (i = 0; i < 4; i++) {
        func_battle_01F43A58(m, arg1, ((int *) &D_battle_01F5ACB0)[i], arg2);
        if (func_battle_01F439E8(m, arg2->x0, arg2->x2) == 0 && func_battle_01F0A868(arg0, arg2) != 0) {
            return 1;
        }
    }
    return 0;
}

struct Sq { short x0, x2; };
int func_battle_01F09B88(BtWork *arg0, int arg1)
{
    int i;
    struct Sq *q, *p;
    q = (struct Sq *) &arg0->x2C[arg1];
    p = (struct Sq *) arg0->x2C;
    for (i = 0; i < arg1; i++, p++) {
        if (p->x0 == q->x0 && p->x2 == q->x2) {
            return 1;
        }
    }
    return 0;
}

void func_battle_01F09BE0(BtAuto1Info4 *self)
{
    struct Au { int x0; short n; short pad; int id[1]; } *a = (void *) self;
    int i, j, m, k, t;
    for (i = 0; i < a->n - 1; i++) {
        m = func_battle_01F07F70(a->id[i]);
        for (j = i + 1; j < a->n; j++) {
            k = func_battle_01F07F70(a->id[j]);
            if (m < k) {
                m = k;
                t = a->id[i];
                a->id[i] = a->id[j];
                a->id[j] = t;
            }
        }
    }
    func_battle_01F0A7F8((void *) self);
}

int func_battle_01F09CE8(BtWork *work, int b, int c)
{
    int i;
    for (i = 0; i < b; i++) {
        if ((&work->x38)[i] == c) {
            return 1;
        }
    }
    return 0;
}

void func_battle_01F09D28(BtAuto *self, int b, int c, int d2)
{
    BtCell *info;
    BtCity *city;
    BtWork *work;

    work = self->x28;
    city = work->xDC;
    func_001433A8("freepos_random_in_z(num:%d,z0:%d,z1:%d)\n");
    *(short *) ((char *) ((BtWork *) ((char *) work + (b * 2))) + 0x38) = -1;
    info = &work->x2C[b];
loop1:
    info->x0 = (unsigned short) self->x24 + func_0010CC00(self->x26 - self->x24);
    info->x2 = c + func_0010CC00(d2 - c);
    if (func_battle_01F09F10(city, (BtAuto1Info5 *) info) != 0) {
        goto loop1;
    }
    if (func_battle_01F09FD0(city, (BtAuto1Info6 *) info) == 0) {
        goto loop1;
    }
    return;
}

struct Xy { short x, y; };
struct Au3 { int x0; short n; short pad; int id[3]; int r[3]; struct Xy pos[3]; struct Xy at[3]; short w[3]; };
void func_battle_01F09E00(BtAuto *arg0, int arg1, int arg2)
{
    struct Au3 *a = (struct Au3 *) arg0->x28;
    BtCity *c = arg0->x28->xDC;
    struct Xy *p;
    func_001433A8("freepos_near_to_other(num:%d,oth:%d)\n", arg1, arg2);
    a->w[arg1] = -1;
    p = &a->at[arg1];
again:
    p->x = a->at[arg2].x + func_0010CC00(0x14) - 10;
    p->y = a->at[arg2].y + func_0010CC00(0x14) - 10;
    if (func_battle_01F09F10(c, (BtAuto1Info5 *) p) != 0) {
        goto again;
    }
    if (func_battle_01F09FD0(c, (BtAuto1Info6 *) p) == 0) {
        goto again;
    }
    if (func_battle_01F09B88((void *) a, arg1) != 0) {
        goto again;
    }
}

struct Of { short x, z; };
int func_battle_01F09F10(BtCity *arg0, BtAuto1Info5 *arg1)
{
    struct Of *p = (struct Of *) arg1;
    int i, o;
    if (func_battle_01F439E8(arg0, p->x, p->z)) {
        return 1;
    }
    for (i = 0, o = 0; i < 4; i++, o += 4) {
        short *px = (short *) D_battle_01F5ACC0;
        short *pz = (short *) D_battle_01F5ACC0 + 1;
        if (!func_battle_01F439E8(arg0, p->x + *(short *) ((char *) px + o), p->z + *(short *) ((char *) pz + o))) {
            return 0;
        }
    }
    return 1;
}

int func_battle_01F09FD0(BtCity *city, BtAuto1Info6 *self)
{
    BtCityInfo4 *info;
    int n;
    int n2;

    info = func_battle_01F439D0(city, func_battle_01F438C8(city, self, -1));
    n = self->x0 - info->x2;
    n2 = self->x2 - info->x4;
    return ((n * n) + (n2 * n2)) >= 0x10;
}

void func_battle_01F0A040(void)
{
    BtWork wk;
    int save;
    int num = 3, cur = 0, zone = 0, s2 = 0;
    int w;
    BtCity *m;
    save = func_00164CA0(0xA02);
    func_battle_01F44D08(&wk);
    m = wk.xDC;
    w = func_0014DAB0(0x4000, 0x4000, 0x10, 4, -1);
loop:
    wk.x64 = m->xC / 2;
    wk.x66 = zone * m->xE / 3;
    func_battle_01F44EF8(&wk);
    if (s2) {
        func_battle_01F44F58(&wk, 1);
        func_00164C18(0xA02, 1);
    } else {
        func_00164C18(0xA02, 0);
    }
    while (wk.x4 < num) {
        func_battle_01F44F58(&wk, D_battle_01F5ACD0[func_0010CC00(5)]);
    }
    func_0014E3C0(w);
    func_0014DD50(w, "位置設定");
    func_0014DD50(w, "使徒の位置ゾーン:%s", func_battle_01F56540(zone));
    func_0014DD50(w, "エヴァの出撃数　:%s", func_001527C8(num));
    func_0014DD50(w, "S2機関初号機を　:%s", s2 ? "入れる" : "入れない");
    cur = func_0014DDF8(w, cur);
    switch (cur) {
    case 0:
        func_battle_01F090A8(&wk);
        func_battle_01F0A2D0((BtAuto1Info7 *) &wk);
        goto loop;
    case 1:
        if (++zone >= 3) {
            zone = 0;
        }
        goto loop;
    case 2:
        if (++num >= 4) {
            num = 1;
        }
        goto loop;
    case 3:
        s2 ^= 1;
        goto loop;
    }
    func_0014DC50(w);
    func_battle_01F44EC8(&wk);
    func_00164C18(0xA02, save);
}

void func_battle_01F0A2D0(BtAuto1Info7 *self)
{
    struct A { int x0; short n; int id[9]; short p[3][2]; short e[4]; } *s = (struct A *) self;
    int i;
    char *a;
    BtMiscInfo *m;
    func_001433A8("使徒%s\n", func_battle_01F42468(&self->x64));
    for (i = 0; i < s->n; i++) {
        a = func_battle_01F566B0(s->id[i]);
        func_001433A8("%s%s", a, func_battle_01F42468(s->p[i]));
        if (s->e[i] >= 0) {
            m = func_battle_01F439D0(self->xDC, s->e[i]);
            func_001433A8("電源(%d,%d)", ((short *) m)[1], ((short *) m)[2]);
        }
        func_001433A8("\n");
    }
}

void func_battle_01F0A3E8(BtAuto *self, BtWork *work)
{
    int n2;

    func_001433A8("geofron_position()\n");
    n2 = 0;
    if (work->x4 > 0) {
        do {
            func_battle_01F09710(self, n2);
            n2 += 1;
        } while (n2 < work->x4);
    }
}

void func_battle_01F0A458(BtWork *work)
{
    struct Pr { short a, b; } sp0;
    struct Aw { char pad[0x88]; int n; struct Pr p[8]; } *s = (struct Aw *) work;
    BtMapInfo *m = (BtMapInfo *) work->xDC;
    int i, j;
    for (i = 0; i < s->n; i++) {
retry:
        sp0.a = func_0010CC00(((short *) m)[6] - 8) + 4;
        sp0.b = func_0010CC00(((short *) m)[7] - 8) + 4;
        if (func_battle_01F0A868(work, &sp0) == 0) {
            goto retry;
        }
        if (func_battle_01F0A590(work, &sp0) != 0) {
            goto retry;
        }
        if (func_battle_01F0A628(work, &sp0) != 0) {
            goto retry;
        }
        for (j = 0; j < i; j++) {
            if (func_battle_01F403D0(&s->p[j], &sp0) < 0.99999997f) {
                goto retry;
            }
        }
        s->p[i] = sp0;
    }
}

int func_battle_01F0A590(BtWork *work, int b)
{
    int i;
    for (i = 0; i < work->x4; i++) {
        if (func_battle_01F403D0((int) &work->x2C[i], b) < 0.99999997f) {
            return 1;
        }
    }
    return 0;
}

struct Wk { char pad[6]; short n; char pad2[0x5C]; BtCell c[1]; };
int func_battle_01F0A628(BtWork *arg0, BtCell *arg1)
{
    int i;
    int r = 2;
    for (i = 0; i < ((struct Wk *) arg0)->n; i++) {
        if (func_battle_01F403D0((int) &((struct Wk *) arg0)->c[i], (int) arg1) < 0.99999997f) {
            return 1;
        }
        if (((struct Wk *) arg0)->c[i].x2 < arg1->x2) {
            r = 0;
        }
    }
    return r;
}

void func_battle_01F0A6E8(BtWork *work)
{
    if (D_001D3914 == 1) {
        func_battle_01F41F58("自動作戦設定", 1);
    }
    func_battle_01F085C8(work);
    func_battle_01F08C80(work);
    func_battle_01F090A8(work);
    func_battle_01F0A458(work);
    func_battle_01F113C8(work);
}

void func_battle_01F0A748(BtWork *work)
{
    char n;

    if (func_battle_01F44B30() != 0) {
        return;
    }
    if (func_battle_01F44B58() != 0) {
        return;
    }
    if (func_battle_01F44C50() != 0) {
        return;
    }
    n = work->x1;
    if (n & 0x40) {
        return;
    }
    if (n & 0x80) {
        return;
    }
    if (btFlagGet(&work->x2, 0)) {
        return;
    }
    func_001382D8();
    func_battle_01F0A7D8();
}

void func_battle_01F0A7D8(void)
{
    func_battle_01F1DC68(func_00159D20());
}

void func_battle_01F0A7F8(BtAuto1Info4 *self)
{
    int i;
    for (i = 0; i < self->x4; i++) {
        self->x14[i] = func_0015CCC0(self->x8[i]);
    }
}

int func_battle_01F0A868(BtWork *work, int b)
{
    if (!(work->xDC != &work->x104)) {
        return 1;
    }
    return func_battle_01F4E678(work, (BtEnemyInfo4 *) b);
}

void func_battle_01F0A8A0(BtWork *work)
{
    int i;
    func_001433A8("--------------entry[%d]\n", work->x4);
    for (i = 0; i < work->x4; i++) {
        func_001433A8("%d:%s(%s)\n", i, func_0015BD80(work->x8[i]), func_0015B9A8(work->x14[i]));
    }
}

void func_battle_01F0A960(void)
{
    func_battle_01F0A7D8();
}
