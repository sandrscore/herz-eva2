#include "common.h"
#include "battle.h"
#include "desktop_light.h"

void func_battle_01F24EF8(void)
{
    if (D_battle_01F79CC0 == 0) {
        do {
            hhTaskTrans();
        } while (D_battle_01F79CC0 == 0);
    }
}

typedef void (*EvF)(void);
void func_battle_01F24F38(void)
{
    int out[8];
    Event ev;
    D_battle_01F79CC8 = 0;
    D_battle_01F79CC0 = 0;
    func_00182E78((GmEventArg *) D_battle_01F79110, 0);
    ev.x4 = D_battle_01F79CC4->x0;
ev.x5C = D_battle_01F79CC4->x4 + 1;
ev.x0 = 9;
ev.x14 = D_battle_01F79CD0;
*(int *) &ev.x4C = (int) func_battle_01F24EF8;
*(int **) &ev.xC = D_battle_01F79110;
ev.x60 = 0;

    func_battle_01F58F68(&ev, out);
    D_battle_01F79CC8 = 1;
    hhTaskSleep(0xFFFF);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E228);

void func_battle_01F24FE8(BtDemotInfo *self)
{
    char b[256];
    int i;
    if (self->x30 != 0) {
        D_battle_01F79CC8 = 1;
        D_battle_01F603DC = -1;
        return;
    }
    if ((int) self->x14 == 0x21 || (int) self->x14 == 9) {
        return;
    }
    D_battle_01F79CC4 = self;
    D_battle_01F79CD0 = -1;
    for (i = 0; i < 6; i++) {
        if (((int *) D_battle_01F603E0)[i] == D_battle_01F79CC4->xC) {
            D_battle_01F79CD0 = ((int *) &D_battle_01F603F8)[i];
            break;
        }
    }
    if (D_battle_01F79CD0 == -1) {
        return;
    }
    if (D_battle_01F79CD0 != D_battle_01F79CD4) {
        if (D_battle_01F79CCC != -1) {
            func_00114F88(D_battle_01F79CCC);
        }
        func_001BE248(b, "btface/p%02d.har", D_battle_01F79CD0);
        D_battle_01F79CCC = hhFileArchiveLoad(b);
        D_battle_01F79CD4 = D_battle_01F79CD0;
    }
    D_battle_01F79CC8 = 0;
    i = hhTaskMake(func_battle_01F24F38, 0xA);
    D_battle_01F603DC = i;
}

void func_battle_01F25150(void)
{
    if (D_battle_01F603DC != -1) {
        func_0016FDD0();
    }
}

struct Ln { BtPos a, b; };
struct Trail { union { struct Ln p[20]; float f[40][4]; }; void *n0, *n1; };
typedef struct { char b[16]; } P16;
struct Ln2 { P16 a, b; };
static inline void cpV(float *d, float *s)
{
    sceVu0CopyVector(d, s);
}
void func_battle_01F25188(int arg0, int arg1)
{
    BtPos m[4];
    struct Trail *t = (struct Trail *) arg1;
    BtPos *v;
    int i, n = 40;
    func_0013D438((HHObject *) arg0);
    for (i = 19; i > 0; i--) {
        ((struct Ln2 *) t->p)[i].a = ((struct Ln2 *) t->p)[i - 1].a;
        ((struct Ln2 *) t->p)[i].b = ((struct Ln2 *) t->p)[i - 1].b;
    }
    func_001239C0(t->n0, (void *) m);
    cpV((float *) &t->p[0].a, (float *) &m[3]);
    func_001239C0(t->n1, (void *) m);
    cpV((float *) &t->p[0].b, (float *) &m[3]);
    {
        int *k0 = &D_battle_01F60308;
        int *k1 = &D_battle_01F60308 + 1;
        int *k2 = &D_battle_01F60308 + 2;
        int *k3 = &D_battle_01F60308 + 3;
        for (i = 0; i < 12; i++) {
            if (k0[i * 4] == D_battle_01F79CC4->x0 && (k1[i * 4] == -1 || k1[i * 4] == D_battle_01F79CC4->x8)
            && (k3[i * 4] == -1 || k3[i * 4] == D_battle_01F79CC4->x14)
            && k2[i * 4] == func_001272F0((HHObject *) D_battle_01F79708) / 0x10000) {
                func_001213D8((HHObject *) arg0, 1);
                for (i = 1; i < 20; i++) {
                    ((struct Ln2 *) t->p)[i].a = ((struct Ln2 *) t->p)[0].a;
                    ((struct Ln2 *) t->p)[i].b = ((struct Ln2 *) t->p)[0].b;
                }
                break;
            }
        }
    }
    v = *(BtPos **) (*(int *) ((char *) arg0 + 0xE4) + D_00215828 * 4 + 0x10);
    for (i = 0; i < 40; i++) {
        float *px = (float *) t;
        float *py = (float *) t + 1;
        float *pz = (float *) t + 2;
        {
            int o = i * 16;
            BtPos *d = (BtPos *) ((char *) v + o);
            d->x = *(float *) ((char *) px + o);
            d->y = *(float *) ((char *) py + o);
            d->z = *(float *) ((char *) pz + o);
        }
    }
    func_0013D4D0((HHObject *) arg0);
}

void func_battle_01F25408(int a2, HHObject *obj, HHObject *obj2)
{
    struct Ln { BtPos p[20][2]; HHObject *a, *b; int pad[2]; } *w;
    struct Vx { float x, y, z, r, g, b, a, u, v; } *v;
    float a[4][4];
    float b[4][4];
    float t;
    int i;
    func_001239C0(obj, a);
    func_001239C0(obj2, b);
    w = (struct Ln *) D_battle_01F797A0 + a2;
    w->a = obj;
    w->b = obj2;
    v = (struct Vx *) D_battle_01F79160;
    for (i = 0; i < 20; i++) {
        w->p[i][0].x = a[3][0];
        w->p[i][0].y = a[3][1];
        w->p[i][0].z = a[3][2];
        w->p[i][1].x = b[3][0];
        w->p[i][1].y = b[3][1];
        w->p[i][1].z = b[3][2];
        t = i / 20.0f;
        v[i * 2].x = t;
        v[i * 2].y = 1.0f;
        v[i * 2].z = 0.0f;
        v[i * 2 + 1].x = t;
        v[i * 2 + 1].y = 0.0f;
        v[i * 2 + 1].z = 0.0f;
        v[i * 2].r = 1.0f;
        v[i * 2].g = 1.0f;
        v[i * 2].b = 1.0f;
        v[i * 2].a = 1.0f;
        v[i * 2 + 1].r = 1.0f;
        v[i * 2 + 1].g = 1.0f;
        v[i * 2 + 1].b = 1.0f;
        v[i * 2 + 1].a = 1.0f;
        v[i * 2].u = t;
        v[i * 2].v = 0.0f;
        v[i * 2 + 1].u = t;
        v[i * 2 + 1].v = 1.0f;
    }
    ((HHObject **) D_battle_01F79790)[a2] = func_0013D2B8();
    func_0013D538(((HHObject **) D_battle_01F79790)[a2], 0xB02D00);
    func_0013D3C0(((HHObject **) D_battle_01F79790)[a2], (HHP3Vertex *) D_battle_01F79160, 0x28);
    func_00122880(((HHObject **) D_battle_01F79790)[a2], (void (*)(HHObject *, void *)) func_battle_01F25188);
    hhObjectUpdatePrioSet(((HHObject **) D_battle_01F79790)[a2], 0xC0);
    (((HHObject **) D_battle_01F79790)[a2])->userparam = w;
    hhObjectDrawPrioSet(((HHObject **) D_battle_01F79790)[a2], 0x7D);
    func_00133E08(*(HHMaterial **) (((HHObject **) D_battle_01F79790)[a2])->work, 2);
}

void func_battle_01F255E8(int a, HHObject *obj)
{
    HHLight *l[2];
    float v[4], w[4];
    float c;
    l[0] = (HHLight *) hhObjectNodeFindByName(obj, "LI00");
    l[1] = (HHLight *) hhObjectNodeFindByName(obj, "LI01");
    v[0] = cosf((unsigned int) D_001D3A38 * PI * 2.0f / 10.0f);
    v[1] = func_001B51E8((unsigned int) D_001D3A38 * PI * 2.0f / 10.0f);
    v[2] = 0.0f;
    hhLightDirectionSet(l[0], v);
    w[0] = -cosf((unsigned int) D_001D3A38 * PI * 2.0f / 10.0f);
    w[1] = func_001B51E8((unsigned int) D_001D3A38 * PI * 2.0f / 10.0f);
    w[2] = 0.0f;
    hhLightDirectionSet(l[1], w);
    c = v[0];
    if (c < 0.0f) {
        c = 0.0f;
    }
    hhLightColorRGBSet(l[0], c, c, c);
    hhLightColorRGBSet(l[1], c, c, c);
}

void func_battle_01F25838(void)
{
    if (D_battle_01F79740 == 7) {
        if (D_battle_01F603D4 == 0x1D0) {
            func_battle_01F258A8(1);
        }
        if (D_battle_01F603D4 == 0x1EF) {
            func_battle_01F258A8(0);
        }
        D_battle_01F603D4++;
    }
}

void func_battle_01F258A8(int a)
{
    HHObject *obj;

    obj = D_battle_01F79708;
    do {
        if (obj->objtype == 0x4C4D) {
            func_00135C80(obj, a);
        } else {
            obj->flags = (obj->flags & ~0x1000) | ((a & 1) << 0xC);
        }
        obj = func_00122A38(obj);
    } while (obj != D_battle_01F79708);
}

void func_battle_01F25950(HHObject *obj, int *p)
{
    int n;

    n = *p - 1;
    *p = n;
    if (n <= 0) {
        func_0012A5B0(0, 0, 0);
        func_0012A5B0(0, 1, 0);
        hhObjectDestroy(obj);
        D_battle_01F7973C = NULL;
    }
}

void func_battle_01F259B8(void)
{
    if (D_battle_01F79CC8 == 0) {
        do {
            hhTaskTrans();
        } while (D_battle_01F79CC8 == 0);
    }
    if (D_battle_01F603DC != -1) {
        hhTaskKill((HHTask *) D_battle_01F603DC);
        D_battle_01F603DC = -1;
    }
}

extern void func_001101D0(int n);
void func_battle_01F25A28(void)
{
    int i;
#ifdef EVA2_DESKTOP
    desktop_light_attack = 0;
#endif
    func_001101D0(-1);
    for (i = 0; i < 8; i++) {
        D_battle_01F79748[i] = -1;
        D_battle_01F79768[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        if (((HHObject **) &D_battle_01F79708)[i] != NULL) {
            func_001213D8(((HHObject **) &D_battle_01F79708)[i], 0);
            if (*(int *) &D_battle_01F79740 == 7) {
                func_battle_01F258A8(0);
            }
            hhObjectDestroy(((HHObject **) &D_battle_01F79708)[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        if (((HHObject **) &D_battle_01F79790)[i] != NULL) {
            hhObjectDestroy(((HHObject **) &D_battle_01F79790)[i]);
        }
    }
    func_001172A0((HHObject *) D_battle_01F79734);
    if (D_battle_01F79738 != NULL) {
        func_001172A0((HHObject *) D_battle_01F79738);
    }
    func_00139178(func_00139138(), 0);
    func_001382D8();
    func_0012A5B0(0, 0, 0);
    func_0012A5B0(0, 1, 0);
    D_battle_01F79CC0 = 1;
    func_battle_01F25150();
}

struct Se { int se; int p[5]; };
#define SE ((struct Se *) D_battle_01F5EE38)
struct SeT { struct Se e[1]; };
struct Se3 { int se; int a, b, c, d, e; };
struct Se3T { struct Se3 e[1]; };
#define ST ((struct SeT *) D_battle_01F5EE38)
#define S3 ((struct Se3T *) D_battle_01F5EE38)
static inline int parT(int no, int k)
{
    return ST->e[no].p[k];
}
static inline int seOf(int no)
{
    return ST->e[no].se;
}
static inline int par(int no, int k)
{
    return SE[no].p[k];
}
static inline int *parP(int no, int k)
{
    return &SE[no].p[k];
}
static inline int fl(int no, int k)
{
    return D_battle_01F5EE38[no * 6 + k];
}
static inline int fl2(int no, int k)
{
    return ((int (*)[6]) D_battle_01F5EE38)[no][k];
}
union Fl { unsigned long q; struct { int lo; int flags; } w; };
static inline int isMot(HHObject *o)
{
    return (((union Fl *) ((char *) o + 0x100))->q & 0x3000000000UL) == 0x1000000000UL;
}
static inline int findS(int no)
{
    int j, k = 0;
    for (j = 0; j < 8; j++) {
        if (D_battle_01F79748[j] == no || D_battle_01F79768[j] == -1) {
            k = j;
            break;
        }
    }
    return k;
}
static inline int findS2(int no)
{
    int k = 0;
    int j;
    for (j = 0; j < 8; j++) {
        if (D_battle_01F79748[j] == no || D_battle_01F79768[j] == -1) {
            k = j;
            break;
        }
    }
    return k;
}
static inline int evl(int no)
{
    struct Se3 *s = &S3->e[no];
    return s->e;
}
static inline void setS(int k, int h)
{
    D_battle_01F79768[k] = h;
}
static inline void setN(int k, int h)
{
    D_battle_01F79748[k] = h;
}
void func_battle_01F25B90(BtDemoInfo *arg0, int arg1, int arg2)
{
    int i, j, k, no, h;
    if (arg2 != 8) {
        return;
    }
    for (i = 0; i < hhObjectNoteCurrentCountGet((HHObject *) arg0); i++) {
        if (*(unsigned short *) hhObjectNoteCurrentDataGet((HHObject *) arg0, i) == 0x108 && isMot((HHObject *) arg0)) {
            no = ((unsigned short *) hhObjectNoteCurrentDataGet((HHObject *) arg0, i))[1];
            if (D_battle_01F79788 != 0 && (no == 0x16 || no == 0x17 || no == 0x65)) {
                continue;
            }
            if (func_0017C548(2) == 0) {
                if (S3->e[no].c != 0) {
                    if (D_battle_01F7973C == NULL) {
                        D_battle_01F7973C = func_001171F8((void *) func_battle_01F25950, NULL, D_battle_01F79730);
                    }
                    ((void (*)(int, int, int)) func_0012A5B0)(0, 0, ST->e[no].p[0]);
                    ((void (*)(int, int, int)) func_0012A5B0)(0, 1, S3->e[no].b);
                    *D_battle_01F79730 = S3->e[no].c;
                }
            }
            k = 0;
if (S3->e[no].e != 0) {
for (j = 0; j < 8; j++) {

                    if (D_battle_01F79748[j] == no || D_battle_01F79768[j] == -1) {
                        k = j;
                        break;
                    }
                }
                if (D_battle_01F79768[j] == -1) {

                    h = func_0010FBB0(seOf(no) | 0x8000);
                    func_001433A8("SePlay %d %d\n", no, h);
                    D_battle_01F79768[k] = h;

                }
                D_battle_01F79748[k] = no;

            } else {
                func_0010FBB0(SE[no].se);
                func_001433A8("SePlay %d \n", no);
            }
        } else if (*(unsigned short *) hhObjectNoteCurrentDataGet((HHObject *) arg0, i) == 0x109) {
            no = ((unsigned short *) hhObjectNoteCurrentDataGet((HHObject *) arg0, i))[1];
            for (j = 0; j < 8; j++) {
                if (D_battle_01F79748[j] == no) {
                    func_001433A8("SeStop %d \n", D_battle_01F79768[j]);
                    func_0010FEE0(D_battle_01F79768[j]);
                    D_battle_01F79768[j] = -1;
                    D_battle_01F79748[j] = -1;
                }
            }
        } else if (*(unsigned short *) hhObjectNoteCurrentDataGet((HHObject *) arg0, i) == 0x300) {
            func_001433A8("EventStart\n");
            D_battle_01F79CC0 = 1;
        }
    }
}

extern void func_001101D0(int n);
static inline void mlDel(int n)
{
    hhObjectDestroy(((HHObject **) &D_battle_01F79708)[n]);
    ((HHObject **) &D_battle_01F79708)[n] = NULL;
}
static inline void mlDel2(int n)
{
    int k = n - 1;
    HHObject **p = (HHObject **) &D_battle_01F79708;
    hhObjectDestroy(p[k]);
    p[k] = NULL;
}
void func_battle_01F25F10(BtDemoInfo2 *arg0)
{
    int n = arg0->xE8;
    HHObject *c;
    int i, k;
    HHObject **ml, **mb;
    if (n == 0) {
        if (D_battle_01F603D8 != 0) {
            return;
        }
        func_battle_01F25A28();
        D_battle_01F79714 = 0;
        return;
    }
    func_001213D8((HHObject *) arg0, 0);
    func_00127710((HHObject *) arg0);
    c = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[n], "CAME");
    if (c == NULL) {
        func_001051D0("btdemo.c", 0x309, "mlcam != NULL");
    }
    c = hhObjectNodeFindByName(*(HHObject **) c->work, "CAM1");
    if (c == NULL) {
        func_001051D0("btdemo.c", 0x30B, "cam != NULL");
    }
    func_00139158(func_00139138(), c);
    func_001213D8(((HHObject **) &D_battle_01F79708)[n], 1);
    func_00127648(((HHObject **) &D_battle_01F79708)[n]);
    func_001101D0(-1);
    for (i = 0; i < 8; i++) {
        D_battle_01F79748[i] = -1;
        D_battle_01F79768[i] = -1;
    }
    k = (n - 1) * 4;
    func_00139178(func_00139138(), 0);
    func_001382D8();
    ml = (HHObject **) ((int) &D_battle_01F79708 + k);
    func_0012A5B0(0, 0, 0);
    func_0012A5B0(0, 1, 0);
    hhObjectDestroy(*ml);
    *ml = NULL;
    if (D_battle_01F79738 != NULL) {
        func_001172A0(D_battle_01F79738);
        D_battle_01F79738 = NULL;
    }
    if (n == 1 && D_battle_01F79740 == 0x14) {
        D_battle_01F79738 = func_001171F8((void *) func_battle_01F255E8, NULL, ((HHObject **) &D_battle_01F79708)[1]);
        func_0013C838(0xFFFFFF);
        func_0013C858(200.0f, 5000.0f);
    }
    if (n == 2 && D_battle_01F79740 == 0x14) {
        switch (D_battle_01F79CC4->x2C) {
        case 0:
            func_0013C838(0xFEFEFE);
            func_0013C858(200.0f, 7000.0f);
            return;
        case 1:
            func_0013C838(0x5AB4E6);
            func_0013C858(200.0f, 12000.0f);
            return;
        case 2:
            func_0013C838(0x1E1E1E);
            func_0013C858(1000.0f, 5000.0f);
            break;
        }
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E300);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E308);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E310);

union ObjFlags { unsigned long q; struct { int lo; int flags; } w; };
#define FL(o) ((union ObjFlags *) ((char *) (o) + 0x100))
typedef struct { char *n[6]; } PartNames;
void func_battle_01F26248(int arg0)
{
    float m[4][4];
    PartNames nm = { { D_battle_01F6E2E8, D_battle_01F6E2F0, D_battle_01F6E2F8, D_battle_01F6E300, D_battle_01F6E308, D_battle_01F6E310 } };
    BtPos lo, hi;
    float m2[4][4];
    float m3[4][4];
    HHObject *o = *(HHObject **) ((HHObject *) arg0)->work;
    HHObject *master, *s;
    float y, sx, sz;
    int i, a;
    master = func_001234C8(o);
    func_001214E0(o, NULL);
    s = (HHObject *) o->userparam;
    func_001239C0(hhObjectNodeFindByName(o, "BIP1"), m);
    y = m[3][1];
    y -= (float) *(int *) &s->userparam / 100.0f;
    m[3][1] = 0.01f;
    s->flags |= 0x440000;
    *(BtPos *) s->pos = *(BtPos *) m[3];
    func_001213D8(s, (FL(o)->q & 0x3000000000UL) == 0x1000000000UL);
    y = 11.0f - y;
    y /= 10.0f;
    y *= 128.0f;
    a = y;
    if (a < 0) {
        a = 0;
    }
    if (a > 0x80) {
        a = 0x80;
    }
    hhModelAlphaSet((HHModel *) s, -1, a);
    func_001239C0(o, m3);
    for (i = 0; i < 6; i++) {
        func_001239C0(hhObjectNodeFindByName(o, nm.n[i]), m2);
        m2[3][0] -= m3[3][0];
        m2[3][2] -= m3[3][2];
        if (i == 0 || lo.x > m2[3][0]) {
            lo.x = m2[3][0];
        }
        if (i == 0 || lo.z > m2[3][2]) {
            lo.z = m2[3][2];
        }
        if (i == 0 || hi.x < m2[3][0]) {
            hi.x = m2[3][0];
        }
        if (i == 0 || hi.z < m2[3][2]) {
            hi.z = m2[3][2];
        }
    }
    s->flags |= 0x440000;
    s->pos[0] = (hi.x + lo.x) * 0.5f;
    s->pos[1] = 0.01f - master->pos[1];
    s->pos[2] = (hi.z + lo.z) * 0.5f;
    sx = (hi.x - lo.x) * 4.0f;
    sz = (hi.z - lo.z) * 4.0f;
    if (sx < 15.0f) {
        sx = 15.0f;
    }
    if (sz < 15.0f) {
        sz = 15.0f;
    }
    s->scale[0] = sx;
    s->scale[1] = 1.0f;
    s->scale[2] = sz;
    s->flags |= 0x440000;
    s->flags = (s->flags & ~0x200000) | ((sx != 1.0f || 1.0f != 1.0f || sz != 1.0f) << 21);
    func_001214E0(o, master);
}

void func_battle_01F265D0(int arg0)
{
    float m[4][4];
    PartNames nm = { { D_battle_01F6E2E8, D_battle_01F6E2F0, D_battle_01F6E2F8, D_battle_01F6E300, D_battle_01F6E308, D_battle_01F6E310 } };
    BtPos lo, hi;
    float m2[4][4];
    float m3[4][4];
    HHObject *o = *(HHObject **) ((HHObject *) arg0)->work;
    HHObject *master, *s;
    float y, sx, sz;
    int i, a;
    master = func_001234C8(o);
    func_001214E0(o, NULL);
    s = (HHObject *) o->userparam;
    func_001239C0(hhObjectNodeFindByName(o, "BIP1"), m);
    y = m[3][1];
    y -= (float) *(int *) &s->userparam / 100.0f;
    m[3][1] = 0.01f;
    s->flags |= 0x440000;
    *(BtPos *) s->pos = *(BtPos *) m[3];
    func_001213D8(s, (FL(o)->q & 0x3000000000UL) == 0x1000000000UL);
    y = 11.0f - y;
    y /= 10.0f;
    y *= 128.0f;
    a = y;
    if (a < 0) {
        a = 0;
    }
    if (a > 0x80) {
        a = 0x80;
    }
    hhModelAlphaSet((HHModel *) s, -1, a);
    func_001239C0(o, m3);
    for (i = 0; i < 6; i++) {
        func_001239C0(hhObjectNodeFindByName(o, nm.n[i]), m2);
        m2[3][0] -= m3[3][0];
        m2[3][2] -= m3[3][2];
        if (i == 0 || lo.x > m2[3][0]) {
            lo.x = m2[3][0];
        }
        if (i == 0 || lo.z > m2[3][2]) {
            lo.z = m2[3][2];
        }
        if (i == 0 || hi.x < m2[3][0]) {
            hi.x = m2[3][0];
        }
        if (i == 0 || hi.z < m2[3][2]) {
            hi.z = m2[3][2];
        }
    }
    s->flags |= 0x440000;
    s->pos[0] = (hi.x + lo.x) * 0.5f;
    s->pos[1] = 0.01f - master->pos[1];
    s->pos[2] = (hi.z + lo.z) * 0.5f;
    sx = (hi.x - lo.x) * 4.0f;
    sz = (hi.z - lo.z) * 4.0f;
    if (sx < 50.0f) {
        sx = 50.0f;
    }
    if (sz < 50.0f) {
        sz = 50.0f;
    }
    s->scale[0] = sx;
    s->scale[1] = 1.0f;
    s->scale[2] = sz;
    s->flags |= 0x440000;
    s->flags = (s->flags & ~0x200000) | ((sx != 1.0f || 1.0f != 1.0f || sz != 1.0f) << 21);
    func_001214E0(o, master);
}

static inline void btNoteSet(HHObject *o, void (*f)(HHObject *, void *, int, int))
{
    if (o->note_func != NULL) {
        func_001433A8("[警告] イベント処理コールバックを上書きします。\n");
    }
    o->note_func = f;
    o->notemask |= 8;
}
void func_battle_01F26958(HHObject *arg0)
{
    HHObject *o;
    HHObject *p;
    for (o = func_00122A38(arg0); o != arg0; o = func_00122A38(o)) {
        if (o->objtype == 0x4C4D) {
            p = *(HHObject **) o->work;
        } else {
            p = o;
        }
        btNoteSet(p, (void (*)(HHObject *, void *, int, int)) func_battle_01F25B90);
    }
}

static inline void scl1(HHObject *o, float x, float y, float z)
{
    o->scale[2] = z;
    o->scale[1] = y;
    o->scale[0] = x;
    o->flags |= 0x440000;
    o->flags = (o->flags & ~0x200000) | ((o->scale[0] != 1.0f || o->scale[1] != 1.0f || o->scale[2] != 1.0f) << 21);
}
void func_battle_01F26A10(int arg0, int arg1)
{
    HHObject *o, *s;
    HHObject *n;
    float m[4][4];
    int i;
    o = (HHObject *) arg0;
    i = 0;
    do {
        if (*(unsigned short *) ((char *) o + 0xF4) == 0x4C4D) {
            n = hhObjectNodeFindByName(**(HHObject ***) ((char *) o + 0xE4), "BIP1");
            if (n != NULL) {
                s = hhObjectGetByID(0xFFF);
                func_0011E130(s, 0, NULL);
                func_0011E130(s, 1, NULL);
                func_0011E130(s, 2, NULL);
                func_0011E130(s, 3, NULL);
                if (*(int *) (arg1 + 0x14) == 0xA && *(int *) ((char *) o + 0xEC) == 0x30474E41) {
                    scl1(s, 50.0f, 50.0f, 50.0f);
                    (**(HHObject ***) ((char *) o + 0xE4))->userparam = s;
                    func_00122880(o, (void (*)(HHObject *, void *)) func_battle_01F265D0);
                } else {
                    scl1(s, 15.0f, 15.0f, 15.0f);
                    (**(HHObject ***) ((char *) o + 0xE4))->userparam = s;
                    func_00122880(o, (void (*)(HHObject *, void *)) func_battle_01F26248);
                }
                func_001239C0(n, m);
                *(int *) ((char *) s + 0xE8) = m[3][1] * 100.0f;
                hhObjectGroupMasterSet(s, (HHObject *) arg0);
                *(int *) ((char *) o + 0xE8) = i;
                hhModelZWriteEnableSet(s, 0);
                func_001214E0(s, (HHObject *) **(HHObject ***) ((char *) o + 0xE4));
            }
        }
        i++;
        o = func_00122A38(o);
    } while (o != (HHObject *) arg0);
}

struct Dent { int id; int base; int xx8; char name[3][0x20]; };
struct DentT { struct Dent e[12]; };
struct Dseq { int id; int x4, x8, xC; };
struct DseqT { struct Dseq e[12]; };
static inline void btNoteSet1(HHObject *o, void (*f)(HHObject *, void *, int, int))
{
    if (o->note_func != NULL) {
        func_001433A8("[警告] イベント処理コールバックを上書きします。\n");
    }
    o->note_func = f;
}
static inline void lightsOff(HHObject *o)
{
    func_0011E130(*(HHModel **) o->work, 0, NULL);
    func_0011E130(*(HHModel **) o->work, 1, NULL);
    func_0011E130(*(HHModel **) o->work, 2, NULL);
    func_0011E130(*(HHModel **) o->work, 3, NULL);
}
struct Two { int a, b; };
void func_battle_01F26C30(BtDemotInfo *arg0)
{
    int unused[4];  /* never used; enlarges the frame as in the original. See notes/MATCH_AUDIT.md. */
    int id;
    HHObject *ewe0, *evab, *evd0, *ewe1, *muz0, *muz1;
    HHObject *o, *st, *ed, *eva0, *eva1, *efp, *p, *ang;
    int i, j, r;
    D_001D8140 = 1;
    D_001D7DA8 = 1;
    D_battle_01F79788 = arg0->x28;
    D_battle_01F79CC8 = 1;
    D_battle_01F79CC4 = arg0;
    for (i = 0; i < 8; i++) {
        D_battle_01F79748[i] = -1;
        D_battle_01F79768[i] = -1;
    }
    id = 0;
    ((struct Two *) D_battle_01F79790)->a = ((struct Two *) D_battle_01F79790)->b = 0;
    hhLightColorRGBSet(*(HHLight **) ((char *) func_00139138() + 0x10), 0.16999999f, 0.16999999f, 0.13999999f);
    for (i = 0; i < 12; i++) {
        if (((struct DentT *) D_battle_01F5FB70)->e[i].id == *(int *) &arg0->x14) {
            D_battle_01F7972C = ((struct DentT *) D_battle_01F5FB70)->e[i].xx8;
            id = ((struct DentT *) D_battle_01F5FB70)->e[i].base;
            break;
        }
    }
    if (*(int *) &arg0->x14 == 0xF && arg0->xC == 0x10) {
        id = 0xE01000;
    }
    if (*(int *) &arg0->x14 != 0 && arg0->xC == 0x24) {
        if (func_00114AF0(((arg0->x0 * 16 + 0xE1A000) & 0xFFFFFF) | 0x11000000) > 0) {
            id = 0xE1A000;
        }
    }
    if (arg0->x0 == 0x14 && arg0->xC == 0x24) {
        id = 0xE1A000;
    }
    if (arg0->x0 == 0x48 && arg0->x18 == 2) {
        arg0->x0 = 0x55;
    }
    if (arg0->x0 == 0x41 && arg0->x18 == 1) {
        arg0->x0 = 0x56;
    }
    func_0013C838(0xFFFFFF);
    func_0013C858(200.0f, 5000.0f);
    func_001433A8("scene %d %d %d \n", arg0->x0, arg0->x4, arg0->x8);
    id += (arg0->x0 * 2 + arg0->x4) * 8;
    if (arg0->x8 == -1) {
        r = func_0010CC00(3);
    } else {
        r = arg0->x8;
    }
    if (arg0->x0 == 0x28) {
        if (arg0->x18 != 0) {
            id += 0x2C0;
        }
        if (arg0->x18 == 0 && *(int *) &arg0->x14 == 0xF) {
            id += 0x2C0;
        }
    }
    if (func_00114AF0(((id + r) & 0xFFFFFF) | 0x11000000) == -1) {
        r = 0;
    }
    id += r;
    if (func_00114AF0((id & 0xFFFFFF) | 0x11000000) == -1) {
        id -= 8;
    }
    for (i = 2; i >= 0; i--) {
        ((HHObject **) &D_battle_01F79708)[i] = NULL;
    }
    if (arg0->x0 == 0x14 && arg0->x8 == 0) {
        for (i = 2; i >= 0; i--) {
            if (arg0->x18 == 0) {
                o = hhObjectGetByID(id + i);
                ((HHObject **) &D_battle_01F79708)[i] = o;
                o->userparam = (void *) ((i + 1) % 3);
                btNoteSet1(o, (void (*)(HHObject *, void *, int, int)) func_battle_01F25F10);
                ((HHObject **) &D_battle_01F79708)[i]->notemask |= 1;
            } else if (i < 2) {
                o = hhObjectGetByID(id + i);
                ((HHObject **) &D_battle_01F79708)[i] = o;
                o->userparam = (void *) ((i + 1) % 2);
                btNoteSet1(o, (void (*)(HHObject *, void *, int, int)) func_battle_01F25F10);
                ((HHObject **) &D_battle_01F79708)[i]->notemask |= 1;
            }
        }
    } else if (arg0->x0 == 0x31) {
        for (i = 1; i >= 0; i--) {
            o = hhObjectGetByID(id + i);
            ((HHObject **) &D_battle_01F79708)[i] = o;
            o->userparam = (void *) ((i + 1) % 2);
            btNoteSet1(o, (void (*)(HHObject *, void *, int, int)) func_battle_01F25F10);
            ((HHObject **) &D_battle_01F79708)[i]->notemask |= 1;
        }
    } else {
        o = hhObjectGetByID(id);
        D_battle_01F79708 = o;
        btNoteSet1(o, (void (*)(HHObject *, void *, int, int)) func_battle_01F25F10);
        D_battle_01F79708->notemask |= 1;
    }
    if (arg0->x0 == 0x28 && arg0->x18 != 0) {
        o = hhObjectNodeFindByName(D_battle_01F79708, "MAP2");
        if (o != NULL) {
            if (arg0->x18 == 1) {
                func_00135B10(o, 0x908000);
            } else if (arg0->x18 == 2) {
                func_00135B10(o, 0x909000);
            } else {
                D_00215848 = "FALSE";
                D_00215844 = "btDemoPlay";
                D_0021583C = "btdemo.c";
                D_00215840 = 0x56A;
                func_00134B58("無効なマップID(%d)を指定しました。");
            }
            lightsOff(o);
            func_0011F1A0((HHModel *) (*(HHObject **) o->work), 1);
        }
    }
    for (i = 0; i < 3; i++) {
        if (((HHObject **) &D_battle_01F79708)[i] == NULL) {
            continue;
        }
        ewe0 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EWE0");
        eva0 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EVA0");
        evab = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EVAB");
        evd0 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EVD0");
        ewe1 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EWE1");
        eva1 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EVA1");
        muz0 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "MUZ0");
        muz1 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "MUZ1");
        efp = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EFP0");
        if (arg0->x0 == 0x46) {
            st = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "ANG0");
            o = (*(HHObject **) st->work);
            do {
                if (o->objtype == 0x4F4D) {
                    hhModelZWriteEnableSet((HHModel *) o, 0);
                }
                o = func_00122A38(o);
            } while (o != (*(HHObject **) st->work));
        }
        if (arg0->x28 != 0 && evab != NULL) {
            eva0 = evab;
            evab = NULL;
        }
        if (efp != NULL) {
            o = (*(HHObject **) efp->work);
            do {
                hhObjectDrawPrioSet(o, 0x7D);
                o = func_00122A38(o);
            } while (o != (*(HHObject **) efp->work));
        }
        if (arg0->x0 == 0x3E) {
            ed = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EFP1");
            if (ed != NULL) {
                o = (*(HHObject **) ed->work);
                do {
                    hhObjectDrawPrioSet(o, 0x7D);
                    if (o->objtype == 0x4F4D) {
                        hhModelZTestEnableSet((HHModel *) o, 0);
                    }
                    o = func_00122A38(o);
                } while (o != (*(HHObject **) ed->work));
            }
        }
        if (eva0 != NULL && arg0->x0 != 0x30) {
            if (arg0->xC == 1) {
                func_00135B10(eva0, 0x801000);
                (*(HHObject **) eva0->work)->i100 = 0x800000;
            } else if (arg0->xC == 2) {
                func_00135B10(eva0, 0x802000);
                (*(HHObject **) eva0->work)->i100 = 0x800000;
            } else if (arg0->xC == 3) {
                func_00135B10(eva0, 0x804000);
                (*(HHObject **) eva0->work)->i100 = 0x800000;
                if (arg0->x0 == 8  ||  arg0->x0 == 9) {
                    if (ewe0 != NULL) {
                        func_00135B10(ewe0, 0xA01000);
                    }
                }
            } else if (arg0->xC == 4) {
                func_00135B10(eva0, 0x806000);
                (*(HHObject **) eva0->work)->i100 = 0x800000;
            } else if (arg0->xC == 5) {
                func_00135B10(eva0, 0x808000);
                (*(HHObject **) eva0->work)->i100 = 0x800000;
            } else if (arg0->xC == 36) {
                func_00135B10(eva0, 0x81A000);
                (*(HHObject **) eva0->work)->i100 = 0x800000;
            }
        }
        if (eva1 != NULL) {
            if (arg0->x10 == 1) {
                func_00135B10(eva1, 0x801000);
                (*(HHObject **) eva1->work)->i100 = 0x800000;
                if (arg0->x0 == 8  ||  arg0->x0 == 9) {
                    if (ewe1 != NULL) {
                        func_00135B10(ewe1, 0xA00000);
                    }
                }
            } else if (arg0->x10 == 2) {
                func_00135B10(eva1, 0x802000);
                (*(HHObject **) eva1->work)->i100 = 0x800000;
                if (arg0->x0 == 8  ||  arg0->x0 == 9) {
                    if (ewe1 != NULL) {
                        func_00135B10(ewe1, 0xA00000);
                    }
                }
            } else if (arg0->x10 == 3) {
                func_00135B10(eva1, 0x804000);
                (*(HHObject **) eva1->work)->i100 = 0x800000;
            } else if (arg0->x10 == 4) {
                func_00135B10(eva1, 0x806000);
                (*(HHObject **) eva1->work)->i100 = 0x800000;
                if (arg0->x0 == 8  ||  arg0->x0 == 9) {
                    if (ewe1 != NULL) {
                        func_00135B10(ewe1, 0xA00000);
                    }
                }
            } else if (arg0->x10 == 5) {
                func_00135B10(eva1, 0x808000);
                (*(HHObject **) eva1->work)->i100 = 0x800000;
                if (arg0->x0 == 8  ||  arg0->x0 == 9) {
                    if (ewe1 != NULL) {
                        func_00135B10(ewe1, 0xA00000);
                    }
                }
            }
        }
        if (evab != NULL) {
            (*(HHObject **) evab->work)->i100 = 0x800000;
        }
        if (evd0 != NULL) {
            eva0 = evd0;
            if (arg0->xC == 1) {
                func_00135B10(eva0, 0xA14000);
            } else if (arg0->xC == 2) {
                func_00135B10(eva0, 0xA13000);
            } else if (arg0->xC == 3) {
                func_00135B10(eva0, 0xA15000);
            } else if (arg0->xC == 4) {
                func_00135B10(eva0, 0xA1C000);
            } else if (arg0->xC == 5) {
                func_00135B10(eva0, 0xA1D000);
            } else if (arg0->xC == 36) {
                func_00135B10(eva0, 0xA1E000);
            }
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "MAP0");
        if (o != NULL) {
            if (arg0->x18 == 0) {
                func_00135B10(o, 0x906000 + (arg0->x2C << 16));
            } else if (arg0->x18 == 1) {
                func_00135B10(o, 0x904000 + (arg0->x2C << 16));
            } else if (arg0->x18 == 2) {
                func_00135B10(o, 0x90A000 + (arg0->x2C << 16));
            } else {
                D_00215848 = "FALSE";
                D_00215844 = "btDemoPlay";
                D_0021583C = "btdemo.c";
                D_00215840 = 0x619;
                func_00134B58("無効なマップID(%d)を指定しました。");
            }
            lightsOff(o);
            func_0011F1A0((HHModel *) (*(HHObject **) o->work), 1);
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "MAP1");
        if (o != NULL) {
            if (arg0->x18 == 2) {
                func_00135B10(o, 0x90C000 + (arg0->x2C << 16));
            } else {
                func_00135B10(o, 0x902000 + (arg0->x2C << 16));
            }
            lightsOff(o);
            func_0011F1A0((HHModel *) (*(HHObject **) o->work), 0);
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "MAP2");
        if (o != NULL) {
            func_00135B10(o, 0x903000 + (arg0->x2C << 16));
            lightsOff(o);
            func_0011F1A0((HHModel *) (*(HHObject **) o->work), 1);
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "MAP3");
        if (o != NULL) {
            func_00135B10(o, 0x908000 + (arg0->x2C << 16));
            lightsOff(o);
            func_0011F1A0((HHModel *) (*(HHObject **) o->work), 1);
        }
        if (arg0->x0 == 0x36) {
            func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF004);
            func_0013C838(0x649696);
            func_0013C858(200.0f, 10000.0f);
        } else if (*(int *) &arg0->x14 == 0x1D) {
            func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF002);
            func_0013C838(0);
            func_0013C858(200.0f, 80000.0f);
        } else if (arg0->x0 == 0x14 && ((arg0->x8 == 0 && i == 1)  ||  arg0->x8 == 1)) {
            func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF006);
            func_0013C838(0xFFFFFF);
            func_0013C858(200.0f, 5000.0f);
        } else if (arg0->x0 == 0x14 && ((arg0->x8 == 0 && i == 0)  ||  (arg0->x8 != 2 && arg0->x8 != 0))) {
            func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF003);
            func_0013C838(0xFFFFFF);
            func_0013C858(200.0f, 5000.0f);
        } else {
            switch (arg0->x2C) {
            case 0:
                func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF000);
                func_0013C838(0xFEFEFE);
                func_0013C858(200.0f, 7000.0f);
                break;
            case 1:
                func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF001);
                func_0013C838(0x5AB4E6);
                func_0013C858(200.0f, 12000.0f);
                break;
            case 2:
                func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF005);
                func_0013C838(0x1E1E1E);
                func_0013C858(1000.0f, 5000.0f);
                break;
            }
        }
        for (j = 0; j < 12; j++) {
            if (arg0->x0 == ((struct DseqT *) &D_battle_01F60308)->e[j].id) {
                st = NULL;
                ed = NULL;
                o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EWE0");
                if (o != NULL) {
                    st = hhObjectNodeFindByName((*(HHObject **) o->work), "ZST0");
                    ed = hhObjectNodeFindByName((*(HHObject **) o->work), "ZED0");
                }
                if (st == NULL  ||  ed == NULL) {
                    o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "AWE1");
                    if (o != NULL) {
                        st = hhObjectNodeFindByName((*(HHObject **) o->work), "ZST0");
                        ed = hhObjectNodeFindByName((*(HHObject **) o->work), "ZED0");
                    }
                }
                if (st == NULL  ||  ed == NULL) {
                    o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "AWE0");
                    if (o != NULL) {
                        st = hhObjectNodeFindByName((*(HHObject **) o->work), "ZST0");
                        ed = hhObjectNodeFindByName((*(HHObject **) o->work), "ZED0");
                    }
                }
                if (st != NULL && ed != NULL) {
                    func_battle_01F25408(0, (int) st, (int) ed);
                }
                st = NULL;
                ed = NULL;
                o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EWE1");
                if (o != NULL) {
                    st = hhObjectNodeFindByName((*(HHObject **) o->work), "ZST0");
                    ed = hhObjectNodeFindByName((*(HHObject **) o->work), "ZED0");
                }
                if (st != NULL && ed != NULL) {
                    func_battle_01F25408(1, (int) st, (int) ed);
                }
                break;
            }
        }
        func_00127490(((HHObject **) &D_battle_01F79708)[i], id + i);
        if (eva0 == NULL) {
            eva0 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EVAC");
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "LI00");
        if (o != NULL) {
            if (eva0 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva0->work), 0, o);
            }
            if (eva1 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva1->work), 0, o);
            }
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "LI01");
        if (o != NULL) {
            if (eva0 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva0->work), 1, o);
            }
            if (eva1 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva1->work), 1, o);
            }
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "LI02");
        if (o != NULL) {
            if (eva0 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva0->work), 2, o);
            }
            if (eva1 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva1->work), 2, o);
            }
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "LI03");
        if (o != NULL) {
            if (eva0 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva0->work), 3, o);
            }
            if (eva1 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva1->work), 3, o);
            }
        }
        if (eva0 != NULL && ewe0 != NULL && (*(HHObject **) ewe0->work) != NULL && arg0->x0 != 0x2F) {
            p = func_001214A8((*(HHObject **) eva0->work), (*(HHObject **) ewe0->work)->id);
            if (p != NULL) {
                func_001214E0((*(HHObject **) ewe0->work), p);
            }
            if (muz0 != NULL && (*(HHObject **) muz0->work) != NULL) {
                p = func_001214A8((*(HHObject **) ewe0->work), 0x65);
                if (p != NULL) {
                    func_001214E0((*(HHObject **) muz0->work), p);
                }
            }
        }
        if (eva1 != NULL && ewe1 != NULL && (*(HHObject **) ewe1->work) != NULL && arg0->x0 != 0x2F) {
            p = func_001214A8((*(HHObject **) eva1->work), (*(HHObject **) ewe1->work)->id);
            if (p != NULL) {
                func_001214E0((*(HHObject **) ewe1->work), p);
            }
            if (muz1 != NULL && (*(HHObject **) muz1->work) != NULL) {
                p = func_001214A8((*(HHObject **) ewe1->work), 0x65);
                if (p != NULL) {
                    func_001214E0((*(HHObject **) muz1->work), p);
                }
            }
        }
        if (arg0->x24 == 0) {
            {
                HHObject *c = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "CAB0");
                if (c != NULL) {
                    hhObjectDestroy(c);
                }
            }
            {
                HHObject *c = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "CAB1");
                if (c != NULL) {
                    hhObjectDestroy(c);
                }
            }
        }
        func_battle_01F26A10((int) ((HHObject **) &D_battle_01F79708)[i], (int) arg0);
        func_battle_01F26958(((HHObject **) &D_battle_01F79708)[i]);
    }
    if (arg0->x0 == 0x14 && arg0->x8 == 0) {
        func_0013C838(0xFFFFFF);
        func_0013C858(200.0f, 5000.0f);
    }
    for (i = 0; i < 3; i++) {
        if (((HHObject **) &D_battle_01F79708)[i] != NULL) {
            func_00127710(((HHObject **) &D_battle_01F79708)[i]);
        }
    }
    func_00127648(D_battle_01F79708);
    D_battle_01F79740 = arg0->x0;
    {
        HHObject *c = func_001171F8((void (*)(HHObject *, void *)) func_battle_01F25838, NULL, NULL);
        D_battle_01F79734 = (int) c;
        hhObjectUpdatePrioSet(c, 0xC0);
    }
    D_battle_01F603D4 = -1;
    func_001213D8(D_battle_01F79708, 1);
    if (arg0->x0 == 0x14 && arg0->x8 == 1) {
        D_battle_01F79738 = func_001171F8((void (*)(HHObject *, void *)) func_battle_01F255E8, NULL, D_battle_01F79708);
    } else {
        D_battle_01F79738 = NULL;
    }
    D_battle_01F79714 = 1;
#ifdef EVA2_DESKTOP
    desktop_light_attack = 1;
#endif
    D_battle_01F603D8 = 0;
}

int func_battle_01F28358(void)
{
    return D_battle_01F79714;
}

struct Dm2 { int x0; int id[3]; };
struct Ent1 { int id; char pad4[8]; char name[3][0x20]; };
struct EntT { struct Ent1 e[12]; };
void func_battle_01F28368(int *arg0)
{
    char buf[256];
    int i, j, k, n;
    D_001D8144 = 0;
    for (i = 0; D_battle_01F603C8[i] != 0; i++) {
        D_battle_01F79700[i] = hhFileArchiveLoad((char *) D_battle_01F603C8[i]);
    }
    if (*arg0 == 0) {
        D_battle_01F79718 = hhFileArchiveLoad("btldemo/angel.har");
        D_battle_01F7971C = 0;
        ((int *) D_battle_01F79720)[0] = hhFileArchiveLoad("btldemo/eva.har");
        ((int *) D_battle_01F79720)[1] = 0;
        ((int *) D_battle_01F79720)[2] = 0;
        D_battle_01F603D0 = hhFileArchiveLoad("btldemo/bmap.har");
    } else {
        for (j = 0; j < 12; j++) {
            if (((struct EntT *) D_battle_01F5FB70)->e[j].id == *arg0) {
                if (((struct EntT *) D_battle_01F5FB70)->e[j].name[0][0]) {
                    D_battle_01F79718 = hhFileArchiveLoad(((struct EntT *) D_battle_01F5FB70)->e[j].name[0]);
                } else {
                    D_battle_01F79718 = 0;
                }
                if (((struct EntT *) D_battle_01F5FB70)->e[j].name[1][0]) {
                    D_battle_01F7971C = hhFileArchiveLoad(((struct EntT *) D_battle_01F5FB70)->e[j].name[1]);
                    break;
                }
                D_battle_01F7971C = 0;
                break;
            }
        }
        for (i = 0; i < 3; i++) {
            if (((struct Dm2 *) arg0)->id[i] != 0) {
                for (j = 0; j < 6; j++) {
                    if ((*(struct Ent1 (*)[6]) D_battle_01F60080)[j].id == ((struct Dm2 *) arg0)->id[i]) {
                        ((int *) D_battle_01F79720)[i] = hhFileArchiveLoad((*(struct Ent1 (*)[6]) D_battle_01F60080)[j].name[0]);
                        break;
                    }
                }
            } else {
                ((int *) D_battle_01F79720)[i] = 0;
            }
        }
        D_battle_01F603D0 = 0;
    }
    D_battle_01F7973C = NULL;
    n = func_00159D20();
    if (func_001680F8(n)) {
        func_001BE248(buf, "btface/p%02d.har", n);
        D_battle_01F79CCC = hhFileArchiveLoad(buf);
        D_battle_01F79CD4 = n;
    } else {
        D_battle_01F79CD4 = -1;
        D_battle_01F79CCC = -1;
    }
}

struct Dm { int x0; int id[3]; };
struct DemoEnt { int id; char pad4[0x28]; char name[0x40]; };
void func_battle_01F285F8(BtDemoInfo3 *arg0)
{
    int i, j;
    int *id = (int *) ((char *) arg0 + 4);
    D_001D8144 = 0;
    D_battle_01F79718 = 0;
    D_battle_01F7971C = 0;
    for (j = 0; D_battle_01F603C8[j] != 0; j++) {
        if (j == 0) {
            D_battle_01F79700[j] = hhFileArchiveLoad((char *) D_battle_01F603C8[j]);
        } else {
            D_battle_01F79700[j] = -1;
        }
    }
    for (i = 0; i < 3; i++) {
        if (i == 0 && ((struct Dm *) arg0)->id[i] != 0) {
            for (j = 0; j < 6; j++) {
                if (((struct DemoEnt *) D_battle_01F60080)[j].id == ((struct Dm *) arg0)->id[i]) {
                    ((int *) D_battle_01F79720)[i] = hhFileArchiveLoad(((struct DemoEnt *) D_battle_01F60080)[j].name);
                    break;
                }
            }
        } else {
            ((int *) D_battle_01F79720)[i] = 0;
        }
    }
    switch (arg0->x10) {
    case 0:
        D_battle_01F603D0 = hhFileArchiveLoad("btldemo/days.har");
        break;
    case 1:
        D_battle_01F603D0 = hhFileArchiveLoad("btldemo/evenings.har");
        break;
    case 2:
        D_battle_01F603D0 = hhFileArchiveLoad("btldemo/nights.har");
        break;
    }
    D_battle_01F79CD4 = -1;
    D_battle_01F79CCC = -1;
}

void func_battle_01F287F0(int a, int b)
{
    char *ptr;

    if (D_battle_01F603D0 != 0) {
        func_00114F88(D_battle_01F603D0);
    }
    if (a == 2) {
        switch (b) {
        case 0:
            ptr = "btldemo/dayg.har";
            D_battle_01F603D0 = hhFileArchiveLoad(ptr);
            return;
        case 1:
            ptr = "btldemo/eveningg.har";
            D_battle_01F603D0 = hhFileArchiveLoad(ptr);
            return;
        case 2:
            ptr = "btldemo/nightg.har";
            D_battle_01F603D0 = hhFileArchiveLoad(ptr);
            return;
        }
    } else {
        switch (b) {
        case 0:
            ptr = "btldemo/dayn.har";
            D_battle_01F603D0 = hhFileArchiveLoad(ptr);
            return;
        case 1:
            ptr = "btldemo/eveningn.har";
            D_battle_01F603D0 = hhFileArchiveLoad(ptr);
            return;
        case 2:
            ptr = "btldemo/nightn.har";
            D_battle_01F603D0 = hhFileArchiveLoad(ptr);
            return;
        }
    }
}

void func_battle_01F28910(void)
{
    int i;
    for (i = 0; ((int *) D_battle_01F603C8)[i] != 0; i++) {
        if (((int *) D_battle_01F79700)[i] != -1) {
            func_00114F88(((int *) D_battle_01F79700)[i]);
        }
    }
    if (D_battle_01F79718 != 0) {
        func_00114F88(D_battle_01F79718);
    }
    if (D_battle_01F7971C != 0) {
        func_00114F88(D_battle_01F7971C);
    }
    if (D_battle_01F603D0 != 0) {
        func_00114F88(D_battle_01F603D0);
        D_battle_01F603D0 = 0;
    }
    for (i = 0; i < 3; i++) {
        if (((int *) D_battle_01F79720)[i] != 0) {
            func_00114F88(((int *) D_battle_01F79720)[i]);
        }
    }
    if (D_battle_01F79CCC != -1) {
        func_00114F88(D_battle_01F79CCC);
    }
    D_001D8144 = 1;
}

void func_battle_01F28A40(void)
{
    int i;
    func_battle_01F25150();
    func_battle_01F25A28();
    D_battle_01F79714 = 0;
    func_001433A8("Demo Abort\n");
    GM_NO_SIBCALL(i);
}

void func_battle_01F28A78(int a)
{
    func_battle_01F26C30((BtDemotInfo *) a);
    D_battle_01F603D8 = 1;
}
