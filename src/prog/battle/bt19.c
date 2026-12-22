#include "common.h"
#include "battle.h"

void func_battle_01F0F470(BtEnv *env, int b)
{
    BtUobj *uobj;

    uobj = env->x27C;
    if (uobj != NULL) {
        func_battle_01F53C48(uobj, b);
    }
}

void func_battle_01F0F4A0(BtEnv *env, int b)
{
    btFlagSet(env->flag, 6, b);
    func_battle_01F0F548(env);
}

void func_battle_01F0F4D8(BtEnv *env, BtPos *pos)
{
    BtUobj *uobj;

    uobj = env->x27C;
    if (uobj != NULL) {
        if (pos != NULL) {
            btFlagOn(env->flag, 7);
            func_battle_01F53C20(uobj, pos);
        } else {
            btFlagOff(env->flag, 7);
        }
        func_battle_01F0F548(env);
    }
}

void func_battle_01F0F548(BtEnv *env)
{
    BtUobj *uobj;
    int n;
    char n2;

    uobj = env->x27C;
    if (uobj != NULL) {
        n2 = env->flag[0];
        n = (n2 & 0x40) && (n2 & 0x80);
        func_battle_01F53C30(uobj, n);
    }
}

void func_battle_01F0F598(int a, int b, int c, int d, int e)
{
    BtPos pos;

    pos = *(BtPos *) ((char *) b + 0x60);
    func_battle_01F0F5D8((BtEnv *) a, &pos, c, (void *) d, e);
}

void func_battle_01F0F5D8(BtEnv *env, BtPos *pos, int c, void (*arg3)(int, BtEnv *), int e)
{
    BtUnit *v = (void *) env->xA0;
    BtPos p = v->x60;
    BtPos q;
    int ang;
    float d;
    int i;
    if (c == -1) {
        d = func_battle_01F40318(pos, &p);
        c = d / (0.1f * 1.3);
        if (c < 10) {
            c = 10;
        }
        if (c > 120) {
            c = 120;
        }
    }
    for (i = 0; i <= c; i++) {
        hhTaskTrans();
        func_battle_01F40518(&v->x60, pos, (void *) &ang, &d);
        if (d < 0.009999999f) {
            break;
        }
        q.x = func_battle_01F40830(p.x, pos->x, i, c);
        q.z = func_battle_01F40830(p.z, pos->z, i, c);
        func_battle_01F36ED8(v, &q);
        if (arg3 != NULL) {
            arg3(e, env);
        }
        func_battle_01F0CC70(env);
        func_battle_01F0FE48(env);
    }
    if (arg3 != NULL) {
        arg3(e, env);
    }
}
