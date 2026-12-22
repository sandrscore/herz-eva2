#include "common.h"
#include "battle.h"

BtCmapInfo *func_battle_01F46180(int a, int b)
{
    if ((unsigned int) ((a * b * 4) + 0x8C) > 0x1A9D8U) {
        func_001051D0("btc2work.c", 0x36, "sizeofBTC2WORK(wid,hei)<=btC2WORK_SIZE");
    }
    D_battle_01FBED40->x0 = a;
    D_battle_01FBED40->x2 = b;
    return D_battle_01FBED40;
}

void func_battle_01F461F8(int a)
{

}

struct Cw { short x0, x2; int x4; short x8, xA, xC, xE; float m[4][4]; float v[4]; float a[4]; float b[4]; char buf[4]; };
static inline float angOf(float x, float z)
{
    return atan2f(z, x);
}
static inline float angOf4(int x0, int z0, int x1, int z1)
{
    return atan2f(z1 - z0, x1 - x0);
}
void func_battle_01F46200(int arg0, int arg1)
{
    struct Cw *c = (struct Cw *) arg0;
    int x0, z0, x1, z1;
    float r;
    c->x8 &= ~1;
    c->xA &= ~1;
    c->xC &= ~1;
    c->xE &= ~1;
    {
        float dx = c->xC - c->x8;
        r = atan2f(c->xE - c->xA, dx);
    }
    sceVu0UnitMatrix(c->m);
    sceVu0RotMatrixY(c->m, c->m, r);
    c->v[1] = 0;
    c->v[0] = c->xC - c->x8;
    c->v[2] = c->xE - c->xA;
    c->v[3] = 1.0f;
    c->a[0] = -10.0f;
    c->a[2] = -10.0f;
    sceVu0ApplyMatrix(c->v, c->m, c->v);
    c->b[0] = c->v[0] + 10.0f;
    c->b[2] = c->v[2] + 10.0f;
    func_001BD148(c->buf, 0x7F, c->x0 * c->x2 * 2);
    func_battle_01F46810(arg0, c->x8, c->xA, 0);
    func_battle_01F46390((void *) arg0, (void *) arg1);
}

struct Pt2 { short x, y; };
struct WkMap2 { short w, h; char pad4[8]; short dx, dz; char pad10[0x70]; short t[1]; };
static inline short cellAt2(struct WkMap2 *w, int x, int z)
{
    x >>= 1;
    z >>= 1;
    if (x < 0 || x >= w->w || z < 0 || z >= w->h) {
        return -1;
    }
    return w->t[z * w->w + x];
}
void func_battle_01F46390(BtC2workInfo *arg0, BtPoslistInfo *arg1)
{
    struct Pt2 p;
    struct Pt2 *d;
    int n, i, dir;
    char *ofs;
    n = func_battle_01F46578(arg0, (BtC2workInfo2 *) &p);
    arg1->x2 = n + 1 < arg1->x0 ? n + 1 : arg1->x0;
    while (1) {
        D_battle_01F63700->x = (p.x + 1) * 0.1f;
        D_battle_01F63700->z = (p.y + 1) * 0.1f;
        func_battle_01F46028(arg1, n, (int) D_battle_01F63700);
        n--;
        if (n < 0) {
            break;
        }
        dir = (func_battle_01F404A0((BtMiscInfo5 *) &arg0->xC, (BtMiscInfo4 *) &p) + 0x1000) / 0x2000;
        for (i = 0, ofs = (char *) D_battle_01F63710; i < 8; i++) {
            d = &((struct Pt2 *) D_battle_01F636E0)[(dir + *(char *) (i + (int) ofs)) & 7];
            if (cellAt2((struct WkMap2 *) arg0, p.x + d->x, p.y + d->y) == n) {
                goto found;
            }
        }
        func_001051D0("btc2work.c", 0xCB, "0");
found:
        p.x += d->x;
        p.y += d->y;
    }
}

static inline short c2CellGet(BtC2workInfo *w, int x, int z)
{
    if (x < 0 || x >= w->x0 || z < 0 || z >= w->x2) {
        return -1;
    }
    return ((short *) ((char *) w + 0x80))[z * w->x0 + x];
}
int func_battle_01F46578(BtC2workInfo *arg0, BtC2workInfo2 *arg1)
{
    int r, dx, dz, sx, sz, e;
    arg1->x0 = arg0->xC;
    arg1->x2 = arg0->xE;
    r = c2CellGet(arg0, arg1->x0 >> 1, arg1->x2 >> 1);
    if (r < 16) {
        goto end;
    }
    dx = arg0->x8 - arg0->xC;
    sx = 2;
    if (dx < 0) {
        sx = -2;
        dx = -dx;
    }
    dz = arg0->xA - arg0->xE;
    sz = 2;
    if (dz < 0) {
        sz = -2;
        dz = -dz;
    }
    if (dx >= dz) {
        e = dx / 2;
        while (arg1->x0 != arg0->x8) {
            arg1->x0 += sx;
            e += dz;
            if (e >= dx) {
                e -= dx;
                arg1->x2 += sz;
            }
            r = c2CellGet(arg0, arg1->x0 >> 1, arg1->x2 >> 1);
            if (r < 16) {
                goto end;
            }
        }
    } else {
        e = dz / 2;
        while (arg1->x2 != arg0->xA) {
            arg1->x2 += sz;
            e += dx;
            if (e >= dz) {
                e -= dz;
                arg1->x0 += sx;
            }
            r = c2CellGet(arg0, arg1->x0 >> 1, arg1->x2 >> 1);
            if (r < 16) {
                goto end;
            }
        }
    }
    arg1->x0 = arg0->x8;
    arg1->x2 = arg0->xA;
    r = 0;
end:
    return r;
}

struct Gr { int w; int h; char *d; };
struct Wk { short w; short x2; struct Gr *g; short x, z; int xC; float m[4][4]; float v[4]; float v2[4]; float lim[4]; short t[1]; };
static inline int inBox(struct Wk *w, int x, int z)
{
    float p[4];
    w->v[0] = x - w->x;
    w->v[2] = z - w->z;
    sceVu0ApplyMatrix(p, w->m, w->v);
    if (p[0] < -10.0f || p[0] >= w->lim[0]) {
        return 0;
    }
    return !(p[2] < -10.0f || p[2] >= w->lim[2]);
}
static inline int bitOf(char v, int n)
{
    return (v >> n) & 1;
}
static inline int cellOf(struct Gr *g, int x, int z)
{
    return bitOf(g->d[z * g->w + x], 0);
}

void func_battle_01F46810(int arg0, int arg1, int arg2, int arg3)
{
    struct Wk *w = (struct Wk *) arg0;
    char f[8];
    struct Gr *g;
    short *t = &w->t[(arg2 >> 1) * w->w + (arg1 >> 1)];
    if (arg3 >= *t) {
        return;
    }
    *t = arg3;
    if (!inBox(w, arg1, arg2)) {
        return;
    }
    arg3++;
    if (arg3 >= 16) {
        return;
    }
    g = w->g;
    func_001BD148(f, 0xFF, 8);
    if ((arg1 + 2) < g->w) {
        f[0] = cellOf(g, (arg1 + 2), arg2);
        if ((arg2 + 2) < g->h) {
            f[1] = cellOf(g, (arg1 + 2), (arg2 + 2));
        }
        if ((arg2 - 2) >= 0) {
            f[7] = cellOf(g, (arg1 + 2), (arg2 - 2));
        }
    }
    if ((arg2 + 2) < g->h) {
        f[2] = cellOf(g, arg1, (arg2 + 2));
    }
    if ((arg2 - 2) >= 0) {
        f[6] = cellOf(g, arg1, (arg2 - 2));
    }
    if ((arg1 - 2) >= 0) {
        f[4] = cellOf(g, (arg1 - 2), arg2);
        if ((arg2 + 2) < g->h) {
            f[3] = cellOf(g, (arg1 - 2), (arg2 + 2));
        }
        if ((arg2 - 2) >= 0) {
            f[5] = cellOf(g, (arg1 - 2), (arg2 - 2));
        }
    }
    if (f[0] == 0) {
        func_battle_01F46810(arg0, (arg1 + 2), arg2, arg3);
    }
    if (f[1] == 0 && f[0] == 0 && f[2] == 0) {
        func_battle_01F46810(arg0, (arg1 + 2), (arg2 + 2), arg3);
    }
    if (f[2] == 0) {
        func_battle_01F46810(arg0, arg1, (arg2 + 2), arg3);
    }
    if (f[3] == 0 && f[2] == 0 && f[4] == 0) {
        func_battle_01F46810(arg0, (arg1 - 2), (arg2 + 2), arg3);
    }
    if (f[4] == 0) {
        func_battle_01F46810(arg0, (arg1 - 2), arg2, arg3);
    }
    if (f[5] == 0 && f[4] == 0 && f[6] == 0) {
        func_battle_01F46810(arg0, (arg1 - 2), (arg2 - 2), arg3);
    }
    if (f[6] == 0) {
        func_battle_01F46810(arg0, arg1, (arg2 - 2), arg3);
    }
    if (f[7] == 0 && f[6] == 0 && f[0] == 0) {
        func_battle_01F46810(arg0, (arg1 + 2), (arg2 - 2), arg3);
    }
}

struct WkMap { short w; short h; struct Gr *g; short x, z; short dx, dz; float m[4][4]; float v[4]; float v2[4]; float lim[4]; short t[1]; };
struct Sp { short x, z; };
static inline int inMap(struct WkMap *w, int x, int z)
{
    float p[4];
    w->v[0] = x - w->x;
    w->v[2] = z - w->z;
    sceVu0ApplyMatrix(p, w->m, w->v);
    if (p[0] < -10.0f || p[0] >= w->lim[0]) {
        return 0;
    }
    return !(p[2] < -10.0f || p[2] >= w->lim[2]);
}
static inline short cellAt(struct WkMap *w, int x, int z)
{
    x >>= 1;
    z >>= 1;
    if (x < 0 || x >= w->w || z < 0 || z >= w->h) {
        return -1;
    }
    return w->t[z * w->w + x];
}
int func_battle_01F46C10(int arg0)
{
    struct WkMap *w = (struct WkMap *) arg0;
    struct Sp a;
    struct Sp b;
    int x, z, c, n;
    if (w->x < w->dx) {
        a.x = w->x;
        b.x = w->dx;
    } else {
        a.x = w->dx;
        b.x = w->x;
    }
    a.x -= 10;
    if (a.x < 0) {
        a.x = 0;
    }
    b.x += 10;
    if (b.x > w->w * 2) {
        b.x = w->w * 2;
    }
    if (w->z < w->dz) {
        a.z = w->z;
        b.z = w->dz;
    } else {
        b.z = w->z;
        a.z = w->dz;
    }
    a.z -= 10;
    if (a.z < 0) {
        a.z = 0;
    }
    b.z += 10;
    if (b.z > w->h * 2) {
        b.x = w->h * 2;
    }
    func_001433A8("----------src(%d,%d)-dst(%d,%d)\n", w->x, w->z, w->dx, w->dz);
    for (z = a.z; z < b.z; z += 2) {
        for (x = a.x; x < b.x; x += 2) {
            n = cellAt(w, x, z);
            c = ' ';
            if (x == w->x && z == w->z) {
                c = '+';
            }
            if (x == w->dx && z == w->dz) {
                c = '*';
            }
            if (inMap(w, x, z)) {
                if (n >= 100) {
                    func_001433A8("XX%c", c);
                } else {
                    func_001433A8("%2d%c", n, c);
                }
            } else {
                func_001433A8("..%c", c);
            }
        }
        func_001433A8("\n");
    }
}
