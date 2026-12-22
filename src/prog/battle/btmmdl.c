#include "common.h"
#include "battle.h"

void func_battle_01F3E638(void)
{
    func_001063F8(0);
}

int func_battle_01F3E650(void)
{
    return func_0012A358(0) & 0xF0FC;
}

int func_battle_01F3E670(BtMapView *view, int b)
{
    int r = ((int (*)(int, BtMapView *, int)) func_battle_01F3E6C8)(0, view, b);
    if (r == 0) {
        r = ((int (*)(int, BtMapView *, int)) func_battle_01F3E6C8)(1, view, b);
    }
    return r;
}

int func_battle_01F3E6C8(int a, int *p, float *p2)
{
    int m = func_0012A3C8(0, a);
    if (m < 50) {
        return 0;
    }
    if (m > 0x80) {
        m = 0x80;
    }
    *p = func_0012A3F8(0, a);
    *p2 = (m - 50) / 78.0f;
    return 1;
}

int func_battle_01F3E770(int a)
{
    return func_0012A358(0) & a;
}

int func_battle_01F3E7A0(int a)
{
    D_00215808 = func_0012A390(0);
    return D_00215808 & 0xFFFF & a;
}

void func_battle_01F3E7E8(void)
{
loop_1:
    hhTaskTrans();
    if (func_battle_01F42DD8() == 0) {
        if (func_battle_01F3E770(0xF0FF) == 0) {
            goto loop_1;
        }
    }
}

int func_battle_01F3E828(void)
{
    return func_0012A358(0) & 0x900;
}

int func_battle_01F3E848(void)
{
    return func_0012A358(0) & 0x44;
}

int func_battle_01F3E868(void)
{
    int n;
    int n2;

    n2 = D_001D3A38;
    if ((unsigned int) (n2 - D_battle_01F619AC) >= 3U) {
        D_battle_01F619A8 = 0;
    }
    D_battle_01F619AC = n2;
    n = func_0012A390(0);
    if (func_0012A358(0) & 0x44) {
        D_battle_01F619A8 = 1;
    } else if ((n & 0x44) && (D_battle_01F619A8 > 0)) {
        D_battle_01F619A8 += 1;
    } else {
        D_battle_01F619A8 = 0;
    }
    return D_battle_01F619A8 >= 4;
}

int func_battle_01F3E918(void)
{
    return func_0012A358(0) & 0x2C;
}

int func_battle_01F3E938(int a)
{
    return D_00215814 & a;
}

void func_battle_01F3E948(void)
{
    func_00106330(9);
}

void func_battle_01F3E960(void)
{
    func_00106330(0);
}

int func_battle_01F3E978(void)
{
    return func_0012A358(0) & 0x2020;
}

void func_battle_01F3E998(int a)
{
    if (func_0017C548(2) == 0) {
        func_0012A5B0(0, 0, a != 0);
    }
}

BtMmdlInfo *func_battle_01F3E9E0(BtMapView *view)
{
    struct Mm { int wid, hei; char pad[0x48]; int x50, x54; void *pv; unsigned short idx[2]; } ;
    int wid = view->x3C->x28, hei = view->x3C->x2A, n, i;
    struct Mm *mm;
    n = wid * hei;
    if (n * 2 + 0x5E > 0xD504) {
        func_001051D0("btmmdl.c", 0x59, "size<=(int)btMMDL_SIZE");
    }
    mm = (struct Mm *) D_battle_01F93710;
    mm->wid = wid;
    mm->hei = hei;
    for (i = 0; i < n; i++) {
        mm->idx[i] = 0;
    }
    mm->x50 = 0x7700;
    mm->pv = func_0014A420(0xB2800);
    if (mm->pv == NULL) {
        func_001051D0("btmmdl.c", 0x6C, "mm->pvbuf!=NULL");
    }
    mm->x54 = 1;
    func_battle_01F3EB60(mm, view, 0);
    func_battle_01F3EB60(mm, view, 1);
    func_001433A8("mm->pvbuf_num:%d($%x)\n", mm->x54, mm->x54);
    func_001433A8("sizeof(PVERT)(%d)*PVBUF_INIT_SIZE(%d)=%d\n", 0x18, 0x7700, 0xB2800);
    if (D_001D3914 == 1) {
        func_battle_01F3F8E0(mm);
    }
    return (BtMmdlInfo *) mm;
}

void func_battle_01F3EB48(BtMmdlInfo *self)
{
    func_0014A530((void *) self->x58);
}

typedef union { long l[2]; float f[4]; } Qw;
void func_battle_01F3EB60(BtMmdlInfo2 *arg0, BtMapView *arg1, int arg2)
{
    Qw p;
    HHObject *o;
    p = *(Qw *) ((HHObject *) arg1->x4)->pos;
    o = func_00122A38((HHObject *) arg1->x4);
    func_001433A8("map:%p,mo:%p\n", arg1->x4, o);
    do {
        if (o->objtype == 0x4F4D) {
            func_battle_01F3EC18((int) arg0, (int) o, arg2);
        }
        o = func_00122A38(o);
    } while (o != (HHObject *) arg1->x4);
}

struct PvLoad { short *v; unsigned short *c; short ix[4]; short fl[3]; };
struct Mp { int w; int h; int x8; int xC; float m[4][4]; char p50[0xC]; unsigned short id[1]; };
static inline void apply(float *d, float (*m)[4], float *s)
{
    sceVu0ApplyMatrix(d, m, s);
}
static inline void vecOf(float *a, short *v)
{
    a[0] = v[0];
    a[1] = v[1];
    a[2] = v[2];
}
void func_battle_01F3EC18(int arg0, int arg1, int arg2)
{
    struct Mp *mp = (struct Mp *) arg0;
    short *v;
    unsigned short *c;
    int n, x, z, index;
    struct PvLoad *pv, *q;
    float a[4];
    float b[4];
    func_battle_01F3EFE8((void *) arg1, (void *) mp->m);
    v = (short *) hhModelVerDataGet((HHModel *) arg1);
    c = (unsigned short *) hhModelColDataGet((HHModel *) arg1);
    n = hhModelVerCountGet((HHModel *) arg1);
    a[3] = 1.0f;
    for (; n != 0; n--, v += 4, c++) {
        vecOf(a, v);
        apply(b, mp->m, a);
        x = b[0] / 0.2f;
        if (x < 0 || x >= mp->w) {
            continue;
        }
        z = b[2] / 0.2f;
        if (z < 0 || z >= mp->h) {
            continue;
        }
        if (arg2 == 0) {
            if (b[1] >= 0.1f) {
                pv = (void *) func_battle_01F3F070(arg0, mp->id[z * mp->w + x], (int) b, (int) c);
                if (pv != NULL) {
                    index = (v - pv->v) / 4;
                    if (index != c - pv->c) {
                        func_001051D0("btmmdl.c", 0xFF, "index==cp-pv->col");
                    }
                    if (!(index >= -0x8000 && index <= 0x7FFF)) {
                        func_001051D0("btmmdl.c", 0x100, "index>=SHRT_MIN && index<=SHRT_MAX");
                    }
                    if (pv->ix[0] == 0) {
                        pv->ix[0] = index;
                    } else if (pv->ix[1] == 0) {
                        pv->ix[1] = index;
                    } else if (pv->ix[2] == 0) {
                        pv->ix[2] = index;
                    } else if (pv->ix[3] == 0) {
                        pv->ix[3] = index;
                    } else {
                        func_001433A8("same over\n");
                    }
                    continue;
                }
            } else {
                continue;
            }
        } else {
            if (!(b[1] >= -0.0003f) || !(b[1] < 0.1f)) {
                continue;
            }
            pv = (void *) func_battle_01F3F290(arg0, mp->id[z * mp->w + x], (int) b);
            if (pv != NULL) {
                index = (v - pv->v) / 4;
                if (index != c - pv->c) {
                    func_001051D0("btmmdl.c", 0x111, "index==cp-pv->col");
                }
                if (!(index >= -0x8000 && index <= 0x7FFF)) {
                    func_001051D0("btmmdl.c", 0x112, "index>=SHRT_MIN && index<=SHRT_MAX");
                }
                if (pv->fl[0] == 0) {
                    pv->fl[0] = index;
                } else if (pv->fl[1] == 0) {
                    pv->fl[1] = index;
                } else if (pv->fl[2] == 0) {
                    pv->fl[2] = index;
                } else {
                    func_001433A8("floor over\n");
                }
            }
            continue;
        }
        q = (void *) func_battle_01F3F470((void *) arg0, x, z);
        q->v = v;
        q->c = c;
        q->ix[0] = 0;
        q->ix[1] = 0;
        q->ix[2] = 0;
        q->ix[3] = 0;
        q->fl[0] = 0;
        q->fl[1] = 0;
        q->fl[2] = 0;
    }
}

void func_battle_01F3EFE8(int a, int b)
{
    float buf[20];
    float val;

    func_001239C0((HHObject *) a, (float (*)[4]) b);
    sceVu0UnitMatrix(buf);
    val = hhModelVerScaleGet((HHModel *) a);
    buf[0] = val;
    buf[5] = val;
    buf[10] = val;
    hhModelVerOffsetGet((HHModel *) a, &buf[16]);
    sceVu0TransMatrix(buf, buf, &buf[16]);
    sceVu0MulMatrix((float (*)[4]) b, (float (*)[4]) b, buf);
}

#define NEAR(a, b) ((b) >= (a) ? (b) - (a) < 0.0003f : (a) - (b) < 0.0003f)
static inline void app(BtPos *d, float (*m)[4], BtPos *s)
{
    sceVu0ApplyMatrix((float *) d, m, (float *) s);
}
static inline void vset(BtPos *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}
static inline void vget(BtPos *d, short *p)
{
    d->x = p[0];
    d->y = p[1];
    d->z = p[2];
}
static inline BtPos vmk(float x, float y, float z)
{
    BtPos p;
    p.x = x;
    p.y = y;
    p.z = z;
    return p;
}
BtMmdlInfo3 *func_battle_01F3F070(int arg0, unsigned short arg1, float *arg2, int *arg3)
{
    struct Vt { short *p; int *x4; short x8, xA, xC, xE, x10, x12, x14; unsigned short x16; } *e;
    BtPos a, b;
    int i;
    short *q;
    float x, y, z;
    float (*m)[4];
    a.w = 1.0f;
    for (i = arg1; i != 0; i = e->x16) {
        m = (float (*)[4]) (arg0 + 0x10);
        e = &(*(struct Vt **) (arg0 + 0x58))[i];
        a.x = e->p[0];
        a.y = e->p[1];
        a.z = e->p[2];
        app(&b, m, &a);
        if (NEAR(arg2[0], b.x) && NEAR(arg2[1], b.y) && NEAR(arg2[2], b.z) && *(unsigned short *) e->x4 == *(unsigned short *) arg3) {
            D_battle_01F619B4++;
            if (e->x8 == 0 || e->xA == 0 || e->xC == 0 || e->xE == 0) {
                return (BtMmdlInfo3 *) e;
            }
            D_battle_01F619B0++;
            if (!(D_battle_01F619B0 & 0xF)) {
                func_001433A8("samechk over count:%d/hit:%d\n", D_battle_01F619B0, D_battle_01F619B4);
            }
        }
    }
    return NULL;
}

BtMmdlInfo4 *func_battle_01F3F290(int arg0, unsigned short arg1, float *arg2)
{
    struct Vt { short *p; int *x4; short x8, xA, xC, xE, x10, x12, x14; unsigned short x16; } *e;
    BtPos a, b;
    int i;
    short *q;
    float x, y, z;
    float (*m)[4];
    a.w = 1.0f;
    for (i = arg1; i != 0; i = e->x16) {
        m = (float (*)[4]) (arg0 + 0x10);
        e = &(*(struct Vt **) (arg0 + 0x58))[i];
        a.x = e->p[0];
        a.y = e->p[1];
        a.z = e->p[2];
        app(&b, m, &a);
        if (b.y >= 0.1f && NEAR(b.x, arg2[0]) && NEAR(b.z, arg2[2])) {
            D_battle_01F619BC++;
            if (e->x10 == 0 || e->x12 == 0 || e->x14 == 0) {
                return (BtMmdlInfo4 *) e;
            }
            D_battle_01F619B8++;
            if (!(D_battle_01F619B8 & 0xF)) {
                func_001433A8("floorchk over count:%d/hit;%d\n", D_battle_01F619B8, D_battle_01F619BC);
            }
        }
    }
    return NULL;
}

struct Pv { char pad[0x16]; unsigned short next; };
struct Mm { int w; char pad[0x4C]; int size; int n; struct Pv *buf; unsigned short top[1]; };
struct Pv *func_battle_01F3F470(struct Mm *arg0, int arg1, int arg2)
{
    struct Pv *p;
    unsigned short *t;
    if (arg0->n >= arg0->size) {
        arg0->size += 0x100;
        if (!(arg0->size < 0x10000)) {
            func_001051D0("btmmdl.c", 0x1AA, "mm->pvbuf_size<PVBUF_SIZE_LIMIT");
        }
        arg0->buf = func_0014A6B8(arg0->buf, arg0->size * sizeof(struct Pv));
        if (arg0->buf == NULL) {
            func_001051D0("btmmdl.c", 0x1AC, "mm->pvbuf!=NULL");
        }
    }
    p = &arg0->buf[arg0->n];
    t = &arg0->top[arg2 * arg0->w + arg1];
    p->next = *t;
    *t = arg0->n;
    arg0->n++;
    return p;
}

void func_battle_01F3F570(BtMmdlInfo *self, int b2, int c2)
{
    struct Me { short *a; short *b; short v[7]; unsigned short next; } *e;
    struct Mm { int wid, hei; char pad[0x50]; struct Me *pv; unsigned short idx[2]; } *s = (struct Mm *) self;
    int bx = b2 >> 1, bz = c2 >> 1, n, i, k;
    if (!(bx >= 0 && bx < s->wid)) {
        func_001051D0("btmmdl.c", 0x1E6, "bx>=0 && bx<mm->wid");
    }
    if (!(bz >= 0 && bz < s->hei)) {
        func_001051D0("btmmdl.c", 0x1E7, "bz>=0 && bz<mm->hei");
    }
    n = s->idx[bz * s->wid + bx];
    while (n != 0) {
        e = &s->pv[n];
        e->a[1] = 0;
        e->b[0] = 0x9084;
        for (i = 0; i < 4 && e->v[i] != 0; i++) {
            k = e->v[i];
            e->a[k * 4 + 1] = 0;
            e->b[k] = 0x9084;
        }
        n = e->next;
    }
}

void func_battle_01F3F6B0(BtMmdlInfo *self, BtCmap *cmap)
{
    int x, z, k;
    int m = func_00164CA0(0xA24) != 0 ? 0 : 8;
    for (z = 0; z < cmap->x4; z += 2) {
        for (x = 0; x < cmap->x0; x += 2) {
            k = func_battle_01F3FC50(cmap, x, z);
            if (k & m) {
                func_battle_01F3F7A0(self, x, z);
            }
            if (k & 4) {
                func_battle_01F3F570(self, x, z);
            }
        }
    }
}

void func_battle_01F3F7A0(BtMmdlInfo *self, int b2, int c2)
{
    struct Me { short *a; short *b; short v[7]; unsigned short next; } *e;
    struct Mm { int wid, hei; char pad[0x50]; struct Me *pv; unsigned short idx[2]; } *s = (struct Mm *) self;
    int bx = b2 >> 1, bz = c2 >> 1, n, i, k;
    if (!(bx >= 0 && bx < s->wid)) {
        func_001051D0("btmmdl.c", 0x22E, "bx>=0 && bx<mm->wid");
    }
    if (!(bz >= 0 && bz < s->hei)) {
        func_001051D0("btmmdl.c", 0x22F, "bz>=0 && bz<mm->hei");
    }
    n = s->idx[bz * s->wid + bx];
    while (n != 0) {
        e = &s->pv[n];
        e->a[1] = 0;
        e->b[0] = 0;
        for (i = 0; i < 4 && e->v[i] != 0; i++) {
            k = e->v[i];
            e->a[k * 4 + 1] = 0;
            e->b[k] = 0;
        }
        n = e->next;
    }
}

void func_battle_01F3F8E0(int a)
{
    char buf[16];
    int fd;
    if (0) {
        fd = sceOpen("btl/map2.txt", 0x602);
        if (fd < 0) {
            func_001051D0("btmmdl.c", 0x24D, "fd>=0");
        }
        func_001433A8("output cell map to %s\n", "btl/map2.txt");
        func_001433A8("finish!\n");
    }
}
