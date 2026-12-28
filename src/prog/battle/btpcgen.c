#include "common.h"
#include "battle.h"
#include "desktop_pointer.h"

void func_battle_01F15CE8(int a, BtEnv *env, int c2)
{
    struct { int n; int id[16]; int x44[51]; } l;
    int r;
    l.n = 0;
    l.id[l.n++] = 0;
    if (func_battle_01F13728(env) != 0) {
        if (l.n < 0x10) {
            l.id[l.n++] = 0x75;
        }
    }
    if (func_battle_01F13810(env) != 0) {
        if (l.n < 0x10) {
            l.id[l.n++] = 0x76;
        }
    }
    if (l.n == 1) {
        func_0010FBB0(0x3E);
        return;
    }
    func_battle_01F0FC00(env, 0);
    r = func_battle_01F413D0(&l);
    func_battle_01F0FC00(env, 1);
    switch (r) {
    case 0:
        break;
    default:
        func_001051D0("btpcgen.c", 0x83, "0");
        break;
    case 0x75:
        func_battle_01F0FBD0(env);
        func_battle_01F0CF70(env, 0);
        func_battle_01F139C0(env);
        func_battle_01F0CF70(env, 1);
        break;
    case 0x76:
        func_battle_01F15E50(env);
        break;
    }
}

void func_battle_01F15E50(BtEnv *env)
{
    char b[32];
    int i, r;
    BtUnit *u;
    func_battle_01F0FC00(env, 0);
    func_00161070();
    func_battle_01F59578(0);
    DESKTOP_BACK(1);
    for (i = 0; i < (int) env->xAC; i++) {
        u = ((BtUnit **) &env->xB0)[i];
        if (func_battle_01F13888(u) != 0) {
            func_001BE248(b, (char *) D_battle_01F62BC8, func_battle_01F566B0(u->x4));
            func_battle_01F59510(-1, i + 0x76, b);
        }
    }
    r = func_00161348();
    func_001614C8();
    func_battle_01F0FC00(env, 1);
    if (r != 0) {
        i = r - 0x76;
        func_battle_01F0FBD0(env);
        func_battle_01F13A88((int) ((BtUnit **) &env->xB0)[i]);
    }
}
