#include "common.h"
#include "battle.h"
#include "desktop_pointer.h"

void func_battle_01F0C5A8(BtEnv *env, int b)
{
    int n;
    int n2;

    n2 = b;
    if (n2 == 1) {
        n = func_00159D20();
        if (n < 6) {
            n2 = (n >= 4) ? 2 : n2;
        }
    }
    env->x0 = (char) n2;
}

void func_battle_01F0C600(BtEnv *env, BtWork *work)
{
    BtCity *c = work->xDC;
    func_001BD148(env->flag, 0, 8);
    if (work->xDC == &work->x104) {
        btFlagOn(env->flag, 0);
    }
    env->x1 = 0;
    env->x208 = work;
    env->x7C = NULL;
    env->x80 = NULL;
    env->x84 = NULL;
    env->x88 = NULL;
    env->x8C = NULL;
    env->x9C = NULL;
    env->xA0 = NULL;
    env->xA4 = NULL;
    env->x90 = NULL;
    env->x94 = NULL;
    env->x278 = NULL;
    env->x214 = NULL;
    env->x27C = NULL;
    env->x204 = NULL;
    env->xEC = 0;
    env->x21C = 0;
    env->xBC = 0;
    env->xAC = NULL;
    func_battle_01F4D040(&env->x10, c->x8);
    func_battle_01F3F8F0(&env->x60, c);
    func_battle_01F0FF30(env);
    env->x58 = env;
    env->x60.x14 = env;
    env->xE8 = func_battle_01F50538(0x68);
    env->x118 = func_battle_01F39878(c, env);
    env->x98 = func_battle_01F36558(0x20, 0);
    func_battle_01F378B0(env->x98, 0x67);
    func_battle_01F0FAB8(env);
    func_battle_01F0FD70(env, c);
    func_battle_01F0F970(env, work);
    func_battle_01F10788(&env->x224, env);
    func_battle_01F20268(&env->x22C, env);
    btFlagOn(env->flag, 1);
    btFlagOff(env->flag, 2);
    btFlagOff(env->flag, 3);
    btFlagOff(env->flag, 4);
    env->x220 = 0;
    if (func_battle_01F44BA8() != 0) {
        goto nine;
    }
    switch (func_battle_01F449A0()) {
    case 15:
        btFlagOn(env->flag, 23);
        goto ten;
    case 9:
    case 11:
    case 29:
nine:
        btFlagOn(env->flag, 9);
ten:
        btFlagOn(env->flag, 10);
        break;
    }
    func_battle_01F07A10(env, work->xDC);
}

void func_battle_01F0C800(BtEnv *env)
{
    func_battle_01F0FE10(env);
    func_battle_01F0F9E8(env);
    func_battle_01F0F3F8(env);
    func_battle_01F20280((int) &env->x22C);
    func_battle_01F107C0((int) &env->x224);
    func_battle_01F0FB30(env);
    func_battle_01F36B70(env->x98);
    func_battle_01F36520(env->x80);
    func_battle_01F36520(env->x84);
    func_battle_01F0EFA8(env);
    func_battle_01F100B0(env);
    func_battle_01F399C0((int) env->x118);
    func_battle_01F0CF20(env);
    hhObjectDestroy((HHObject *) env->xE8);
    env->xE8 = 0;
    func_battle_01F0FF88(env);
    func_battle_01F4D1D0(&env->x10);
    func_battle_01F3F958(&env->x60);
    env->x0 = 0;
}

void func_battle_01F0C8B0(BtEnv *env, int b)
{
    int on;
    btFlagSet(env->flag, 2, b);
    on = btFlagGet(env->flag, 3);
    func_battle_01F0DE30(env, b);
    if (on && !btFlagGet(env->flag, 0)) {
        func_battle_01F0D2A8(env, 0);
    }
    if (btFlagGet(env->flag, 11)) {
        func_battle_01F0D2A8(env, 0);
        func_battle_01F0D320(env, 0);
    }
    func_battle_01F0EF60(env, b);
    func_battle_01F4D210(&env->x10, b);
    func_battle_01F0D398(env, b);
    func_battle_01F10628(env, b);
    func_001213D8((HHObject *) env->xE8, b);
    func_battle_01F0D080(env, b);
    func_battle_01F0CA28(env, b);
    if (on) {
        func_battle_01F0ADD0(&env->x11C, b);
    }
    func_battle_01F0FC30(env, b);
    func_battle_01F0CFA8(env);
    func_battle_01F0F4A0(env, b);
    func_battle_01F10248(env, b);
    func_battle_01F0FA88(env, b);
    func_battle_01F0FE98(env, b);
    func_battle_01F10100(env, b);
}

void func_battle_01F0CA28(BtEnv *env, int b)
{
    int on = 0;
    if (btFlagGet(env->flag, 2)) {
        on = b;
    }
    if (btFlagGet(env->flag, 3)) {
        on = 0;
    }
    switch (env->xEC) {
    case 1:
    case 2:
        break;
    default:
        func_001051D0("btenv.c", 0x120, "0");
        break;
    case 0:
    case 3:
        on = 0;
        break;
    }
    func_battle_01F3A1C0(env->x118, on);
}

void func_battle_01F0CAC0(BtEnv *env, int b)
{
    if ((btFlagGet(env->flag, 1) != 0) == (b != 0)) {
        return;
    }
    btFlagSet(env->flag, 1, b);
    func_battle_01F0DDE8(env, b);
    func_battle_01F0DF48(env, b);
    func_battle_01F0EF18(env, b);
    if (!b) {
        func_battle_01F0FF88(env);
        func_battle_01F4D2B8(&env->x10, 0);
    } else {
        func_battle_01F4D2B8(&env->x10, 1);
        func_battle_01F0FF30(env);
    }
    func_battle_01F103F8(env, b);
    func_battle_01F10658(env, b);
    func_00123280((HHObject *) env->xE8, b);
    if (btFlagGet(env->flag, 5)) {
        func_battle_01F4BF08((BtEnv *) &env->xF4, b);
    }
    func_battle_01F3A1F8(env->x118, b);
    if (btFlagGet(env->flag, 3)) {
        func_battle_01F0AE00(&env->x11C, b);
    }
    if (env->x20C != NULL) {
        func_battle_01F4EBD0(env->x20C, b);
    }
    func_battle_01F0CFA8(env);
    if (b) {
        func_battle_01F06D50();
    }
    func_battle_01F0F470(env, b);
    func_battle_01F10278(env, b);
    func_battle_01F0FA58(env, b);
    func_battle_01F0FEC8(env, b);
    func_battle_01F10148(env, b);
}

void func_battle_01F0CC58(BtEnv *env, BtUnit *unit)
{
    env->xA0 = unit;
    func_battle_01F0CC70(env);
}

void func_battle_01F0CC70(BtEnv *env)
{
    BtPos pos;
    BtUnit *unit;

    unit = env->xA0;
    if (unit != NULL) {
        pos = unit->x60;
        MAP_VIEW(env, &pos);
        func_battle_01F4D468(&env->x10, (int) &pos);
    }
}

void func_battle_01F0CCC0(BtEnv *env)
{
    func_battle_01F0CC70(env);
    func_battle_01F0EFD8(env);
    func_battle_01F0D810(env);
    func_battle_01F10460(env);
    func_battle_01F10688(env);
    func_battle_01F39DE8(env->x118, env);
    env->x21C = func_battle_01F0D418(env);
    func_battle_01F0FCE8(env);
    func_battle_01F0FE48(env);
    func_battle_01F0EEA8(env);
    func_battle_01F10210(env);
    func_battle_01F10040(env);
}

void func_battle_01F0CD40(BtEnv *env, int b)
{
    if (env->x1 == 0) {
        env->x1 = b;
    }
}

void func_battle_01F0CD58(BtEnv *env, int b)
{
    float *t;
    if (!(b >= 0 && b <= 3)) {
        func_001051D0("btenv.c", 0x1CA, "sight_mode >=btENV_SIGHT_M && sight_mode<=btENV_SIGHT_C");
    }
    t = (float *) &D_battle_01F5AD68[b * 4];
    switch (b) {
    default:
        func_001051D0("btenv.c", 0x1D1, "0");
    case 1:
    case 2:
    case 3:
        func_battle_01F0CF20(env);
        env->xF0 = *t;
        if (!btFlagGet(env->flag, 0)) {
            func_battle_01F4BBA8((BtEnv *) &env->xF4, 0x78, env->xF0);
            btFlagOn(env->flag, 5);
            func_battle_01F4BF08((BtEnv *) &env->xF4, btFlagGet(env->flag, 1));
            func_battle_01F4BEC8((BtEnv *) &env->xF4, btFlagGet(env->flag, 2));
            if (env->x9C != NULL) {
                func_battle_01F4BEB0((BtEnv *) &env->xF4, env->x9C->x80->xC);
            }
        }
        ((void (*)(BtEnv *, float)) func_battle_01F0F430)(env, env->xF0);
        break;
    case 0:
        func_battle_01F0D080(env, 0);
        break;
    }
    func_battle_01F0CEA8(env, b);
    env->xEC = b;
    func_battle_01F0CA28(env, 1);
}

void func_battle_01F0CEA8(BtEnv *env, int b)
{
    void *ptr;

    if ((unsigned int) b >= 4U) {
        func_001051D0("btenv.c", 0x1F9, "sight_mode >=btENV_SIGHT_M && sight_mode<=btENV_SIGHT_C");
    }
    ptr = &D_battle_01F5AD68[b * 4];
    func_battle_01F4D4B8(&env->x10, *(int *) ((char *) ptr + 0xC));
    env->x110 = *(float *) ((char *) ptr + 0x4);
    env->x114 = *(float *) ((char *) ptr + 0x8);
}

void func_battle_01F0CF20(BtEnv *env)
{
    if (btFlagGet(env->flag, 5)) {
        btFlagOff(env->flag, 5);
        func_battle_01F4BDA8((BtEnv *) &env->xF4);
    }
    env->xF0 = 0.0f;
    env->xEC = 0;
}

void func_battle_01F0CF70(BtEnv *env, int b)
{
    btFlagSet(env->flag, 4, b);
    func_battle_01F0CFA8(env);
}

void func_battle_01F0CFA8(BtEnv *env)
{
    int n;
    char n2;

    n = 0;
    n2 = env->flag[0];
    if ((btBit(n2, 0x10)) && (n2 & 2)) {
        n = (btBit(n2, 4)) != 0;
    }
    func_battle_01F36CF0(env->x98, n);
}

float func_battle_01F0CFE0(int a)
{
    if ((unsigned int) a >= 4U) {
        func_001051D0("btenv.c", 0x235, "mode>=0 && mode<Arraysize(sightparam)");
    }
    return D_battle_01F5AD68[a * 4];
}

void func_battle_01F0D030(BtEnv *env, int b)
{
    BtUnit *unit;

    unit = env->xA0;
    if (unit == NULL) {
        func_battle_01F4D468(&env->x10, b);
        return;
    }
    func_battle_01F36ED8(unit, (BtPos *) b);
    func_battle_01F0CC70(env);
}

void func_battle_01F0D080(BtEnv *env, int b)
{
    if (btFlagGet(env->flag, 5)) {
        func_battle_01F4BEC8((BtEnv *) &env->xF4, b);
    }
}

void func_battle_01F0D0B8(BtEnv *env, int b)
{
    if (btFlagGet(env->flag, 5)) {
        func_battle_01F4BF48((BtEnv *) &env->xF4, b);
    }
}

int func_battle_01F0D0F0(BtEnv *env)
{
    if (btFlagGet(env->flag, 5)) {
        return func_battle_01F4BFF0((BtEnv *) &env->xF4);
    }
    return 0;
}

void func_battle_01F0D128(BtEnv *env, int b, int c)
{
    BtPos p;
    BtUnit *u;
    int x1, z1, f, g;
    int x, z;
    b &= ~1;
    c &= ~1;
    x1 = b + 1;
    z1 = c + 1;
    f = func_battle_01F3FC50(&env->x60, b, c);
    if (f & 4) {
        return;
    }
    f = (f | 4) & ~1;
    func_battle_01F3F970(&env->x60, b, c, f);
    func_battle_01F3F970(&env->x60, b + 1, c, f);
    func_battle_01F3F970(&env->x60, b, c + 1, f);
    func_battle_01F3F970(&env->x60, b + 1, c + 1, f);
    func_battle_01F3F570(env->x7C, b, c);
    p.x = (b + 1) * 0.1f;
    p.z = (c + 1) * 0.1f;
    u = func_battle_01F3A580(env->x118, &p);
    if (u != NULL) {
        func_battle_01F0DAD0(env, u);
    }
    D_battle_01F5ADA8 += 0.1f;
    if (D_battle_01F5ADA8 >= 1.0f) {
        D_battle_01F5ADA8 -= 1.0f;
        func_0015C8C0(1);
    }
}

void func_battle_01F0D2A8(BtEnv *env, int b)
{
    BtUnit *unit;
    int i;

    for (i = 0; i < env->xBC; i++) {
        unit = (&env->xC0)[i];
        func_battle_01F36CF0(unit, b);
    }
}

void func_battle_01F0D320(BtEnv *env, int b)
{
    BtUnit *unit;
    int i;

    for (i = 0; i < (int) env->xAC; i++) {
        unit = (&env->xB0)[i];
        func_battle_01F36CF0(unit, b);
    }
}
