#include "common.h"
#include "battle.h"

void func_battle_01F4BBA8(HHObject **obj, int b2, float f)
{
    struct Sg { HHObject *a, *b, *c; void *fa, *fb, *fc; } *s = (struct Sg *) obj;
    s->a = hhPrimCreate(b2);
    func_001229B8(s->a, 2, 2);
    func_00122A40(s->a, 0);
    func_0012B7A0(s->a);
    func_battle_01F57990(s->a, 0x64, 0x80808080);
    func_0012B4A8(s->a);
    f /= 100.0f;
    btObjScaleSet(s->a, f, f, f);
    s->b = hhPrimCreate(b2);
    func_0012B7A0(s->b);
    hhPrimAddFRect(s->b, (short *) D_battle_01F63E78, 0x80808080);
    func_0012B4A8(s->b);
    func_00133E08(*(HHMaterial **) s->b->work, 3);
    s->c = hhPrimCreate(b2);
    func_001229B8(s->c, 2, 2);
    func_00122A40(s->c, 0);
    func_0012B7A0(s->c);
    func_battle_01F57818(s->c, 0x64, 0x80808080, 0x5A, 0);
    func_0012B4A8(s->c);
    func_00133E08(*(HHMaterial **) s->c->work, 3);
    func_001214E0(s->c, s->a);
    s->fa = s->a->draw_func;
    func_00122820(s->a, (void (*)(HHObject *, void *)) func_battle_01F4BDE0);
    s->a->userparam = s;
    s->fb = s->b->draw_func;
    func_00122820(s->b, NULL);
    s->fc = s->c->draw_func;
    func_00122820(s->c, NULL);
    func_battle_01F4BF48(obj, 0x70);
}

void func_battle_01F4BDA8(BtEnv *env)
{
    hhObjectDestroy(*(int *) &env->x0);
    hhObjectDestroy(*(int *) &env->flag[2]);
    hhObjectDestroy(*(int *) &env->flag[6]);
}

struct GsC { long mask; int x8; int fb; long f[7]; long test; };
static inline void gsMask(struct GsC *g, long a)
{
    g->mask |= a;
}
static inline void gsTest(struct GsC *g, long a, long b)
{
    g->mask |= 0x100; g->test |= a; g->test |= b;
}
void func_battle_01F4BDE0(BtSightInfo *arg0, int arg1)
{
    struct { int o; HHObject *a; HHObject *b; void (*f)(int, int); void (*g)(HHObject *, void *); void (*h)(HHObject *, void *); } *s = (void *) arg0->xE8;
    struct GsC *g = (struct GsC *) &D_00333870;
    g->fb = -1;
    g->mask |= 1;
    func_0013F500();
    s->f(s->o, arg1);
    g->test |= 0x10000;
    g->mask |= 0x100;
    g->test |= 0x60000;
    g->fb = 0;
    g->mask |= 1;
    func_0013F500();
    s->g(s->a, s->a->work);
    func_0013F578();
    s->h(s->b, s->b->work);
}

void func_battle_01F4BEB0(BtEnv *env, HHObject *obj)
{
    func_001214E0(*(int *) env, obj);
}

void func_battle_01F4BEC8(BtEnv *env, int b)
{
    func_001213D8(*(int *) &env->x0, b);
    func_001213D8(*(int *) &env->flag[2], b);
}

void func_battle_01F4BF08(BtEnv *env, int b)
{
    func_00123280(*(int *) &env->x0, b);
    func_00123280(*(int *) &env->flag[2], b);
}

void func_battle_01F4BF48(HHObject **obj, int b)
{
    int col;
    if (b < 0) {
        func_001051D0("btsight.c", 0xBC, "fade>=0");
    }
    if (b > 0xFF) {
        func_001051D0("btsight.c", 0xBD, "fade<=255");
    }
    *(char *) &obj[6] = b;
    col = (b << 24) | 0x808080;
    func_00134038(*(HHMaterial **) obj[1]->work, col);
    func_00134038(*(HHMaterial **) obj[2]->work, col);
}
