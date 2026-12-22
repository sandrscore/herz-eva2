#include "common.h"
#include "battle.h"

void func_battle_01F24EF8(void)
{
    if (D_battle_01F79CC0 == 0) {
        do {
            hhTaskTrans();
        } while (D_battle_01F79CC0 == 0);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F24F38);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F25A28);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F25B90);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F25F10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2D8);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F26C30);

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
