#include "common.h"
#include "battle.h"

void *func_battle_01F30790(void)
{
    int n;

    n = func_battle_01F449A0();
    switch (n) {
    default:
        func_001051D0("btangel2.c", 0x29, "0");
    case 6:
        return func_battle_01F30878;
    case 7:
        return func_battle_01F308F0;
    case 9:
        return func_battle_01F30990;
    case 8:
        return func_battle_01F30940;
    case 10:
        return func_battle_01F309E0;
    case 11:
        return func_battle_01F30A18;
    case 12:
        return func_battle_01F30A68;
    case 13:
        return func_battle_01F30AB0;
    case 15:
        return func_battle_01F30AF8;
    }
}

void func_battle_01F30878(BtAngel *angel, int b, int c)
{
    BtUnit *u = (BtUnit *) angel->x0;
    if (btFlagGet(u->flag, 25)) {
        angel->xAC = 0;
    } else if (b == 0) {
        ((void (*)(BtAngel *)) func_battle_01F30B50)(angel);
        func_battle_01F30C50(angel, 1);
        func_battle_01F30C80(angel, 6);
        func_battle_01F30CB0(angel, 8);
    }
    GM_NO_SIBCALL(angel);
}

int func_battle_01F308F0(BtAngel *angel, int b, int c)
{
    if (b != 0) {
    } else {
        func_battle_01F30B50(angel, b, c);
        func_battle_01F30B88(angel, 1);
        func_battle_01F30C50(angel, 6);
        func_battle_01F30C80(angel, 8);
    }
}

void func_battle_01F30940(BtAngel *angel, int b, int c)
{
    if (b == 0) {
        ((void (*)(BtAngel *)) func_battle_01F30B50)(angel);
        func_battle_01F30C80(angel, 1);
    } else {
        func_battle_01F30EE8(angel, 0xE, (BtAngel2Info *) b);
    }
}

int func_battle_01F30990(BtAngel *angel, int b, int c)
{
    if (b != 0) {
    } else {
        func_battle_01F30B50(angel, b, c);
        func_battle_01F30C50(angel, 1);
        func_battle_01F30C80(angel, 6);
        func_battle_01F30CB0(angel, 8);
    }
}

void func_battle_01F309E0(BtAngel *angel, int b, int c)
{
    if (b == 0) {
        ((void (*)(BtAngel *)) func_battle_01F30B50)(angel);
    } else {
        func_battle_01F30EE8(angel, 0xF, (BtAngel2Info *) b);
    }
}

int func_battle_01F30A18(BtAngel *angel, int b, int c)
{
    if (b != 0) {
    } else {
        func_battle_01F30B50(angel, b, c);
        func_battle_01F30C50(angel, 1);
        func_battle_01F30C80(angel, 6);
        func_battle_01F30CB0(angel, 8);
    }
}

int func_battle_01F30A68(BtAngel *angel, int b, int c)
{
    if (b != 0) {
    } else {
        func_battle_01F30B50(angel, b, c);
        func_battle_01F30C50(angel, 7);
        func_battle_01F30CB0(angel, 8);
    }
}

int func_battle_01F30AB0(BtAngel *angel, int b, int c)
{
    if (b != 0) {
    } else {
        func_battle_01F30B50(angel, b, c);
        func_battle_01F30C50(angel, 1);
        func_battle_01F30C80(angel, 0xE);
    }
}

void func_battle_01F30AF8(BtAngel *angel, int b)
{
    if (b == 0) {
        func_battle_01F30C80(angel, 0x21);
        func_battle_01F30CB0(angel, 8);
        return;
    }
    func_battle_01F30EE8(angel, 6, (BtAngel2Info *) b);
}

void func_battle_01F30B50(BtAngel *angel, int b, int c)
{
    if (((BtUnit *) angel->x0)->xAC->xA4 != 0) {
        func_battle_01F30CE0(angel, 0x10, 6);
    }
}

void func_battle_01F30B88(BtAngel *angel, int b)
{
    BtUnit *u;
    if (angel->xA8 < 5) {
        u = angel->x0;
        if (u->x1E == 0) {
            func_001051D0("btangel2.c", 0xF1, "agl->stamina!=0");
        }
        if (u->x20 * 100 / u->x1E >= 50) {
            ((void (*)(BtAngel *, int, int)) func_battle_01F30CE0)(angel, b, 5);
        }
    }
}

void func_battle_01F30C50(BtAngel *angel, int b)
{
    if (angel->xA8 < 4) {
        func_battle_01F30CE0(angel, b, 4);
    }
}

void func_battle_01F30C80(BtAngel *angel, int b)
{
    if (angel->xA8 < 3) {
        func_battle_01F30CE0(angel, b, 3);
    }
}

void func_battle_01F30CB0(BtAngel *angel, int b)
{
    if (angel->xA8 < 2) {
        func_battle_01F30CE0(angel, b, 2);
    }
}

void func_battle_01F30CE0(BtAngel *angel, int b, int c)
{
    BtUnit *u = (BtUnit *) angel->x0;
    BtEnv *env = u->xAC;
    BtUnit *p;
    int i;
    func_battle_01F31F48(angel, b, c);
    if (b & 0x10) {
        func_battle_01F31F60(angel, env->xA4);
        if (angel->xC0 != 0) {
            goto found;
        }
    }
    if ((b & 0x20) && env->xA8 != NULL && (((char *) u)[0x2F] & 1)) {
        func_battle_01F31F60(angel, env->xA8);
        if (angel->xC0 != 0) {
            goto found;
        }
    }
    if (b & 1) {
        for (i = 0; i < (int) env->xAC; i++) {
            func_battle_01F31F60(angel, (&env->xB0)[i]);
        }
        if (angel->xC0 != 0) {
            goto found;
        }
    }
    if ((b & 0x20) && env->xA8 != NULL && !(((char *) u)[0x2F] & 1)) {
        func_battle_01F31F60(angel, env->xA8);
        if (angel->xC0 != 0) {
            goto found;
        }
    }
    if (b & 2) {
        for (p = (BtUnit *) env->x80; p != NULL; p = p->x0) {
            if (p->x4 == 17) {
                func_battle_01F31F60(angel, p);
            }
        }
        if (angel->xC0 != 0) {
            goto found;
        }
    }
    if (b & 0xC) {
        func_battle_01F3AE58(env->x118, angel);
    }
    if (angel->xC0 != 0) {
found:
        angel->xAC = angel->xC0;
        angel->xA8 = angel->xC4;
        func_001433A8("target scan find:%s(%d)\n", func_battle_01F566B0(((BtUnit *) angel->xC0)->x4), angel->xA8);
    }
}

static inline int btIsKaworu(BtUnit *u)
{
    return u->x4 == 0x11;
}
void func_battle_01F30EE8(BtAngel2Info *arg0, int arg1, BtUnit *arg2)
{
    if (arg0->xA8 >= 2) {
        return;
    }
    if ((arg1 & 1) && btFlagGet(arg2->flag, 3) && (arg0->xA8 <= 0 || !btFlagGet(((BtUnit **) arg0)[43]->flag, 3))) {
        goto find;
    }
    if (arg0->xA8 == 1) {
        return;
    }
    if ((arg1 & 2) && btIsKaworu(arg2)) {
        goto find;
    }
    if ((arg1 & 4) && arg2->x4 == 0x13) {
find:
        ((BtUnit **) arg0)[43] = arg2;
        arg0->xA8 = 1;
        func_001433A8("target_scan5 find:%s(%d)\n", func_battle_01F566B0(arg2->x4), arg0->xA8);
    }
}

void func_battle_01F30FB0(BtAngel *angel, int b)
{
    ((void (*)(BtAngel *, int)) ((int *) angel)[0x34])(angel, 0);
}
