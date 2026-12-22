#include "common.h"
#include "battle.h"

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F681B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F681C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F681D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F681F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68200);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68210);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68220);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68228);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68238);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68250);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsnap", func_battle_01F17E40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68298);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F682A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F682B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F682C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F682D8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsnap", func_battle_01F180B8);

void func_battle_01F181A0(void)
{
    BtUnit *unit;
    int n;

    unit = func_battle_01F425D8(0x4000, 0x4000, D_battle_01F63440);
    if (unit != NULL) {
        n = func_battle_01F18200(unit->x40);
        if (n >= 0) {
            func_battle_01F3C008(unit, n);
        }
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsnap", func_battle_01F18200);

void func_battle_01F182E8(BtEnv *env)
{
    int n;

    n = func_0015B628((char **) D_battle_01F5B108, 0x4000, 0x4000, env->xEC);
    if (n >= 0) {
        func_battle_01F0CD58(env, n);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsnap", func_battle_01F18340);

void func_battle_01F183C0(void)
{
    D_battle_01F63660 = 0x11;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsnap", func_battle_01F183D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68308);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68320);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68338);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68350);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68360);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68370);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68380);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68398);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F683A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F683B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F683C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F683D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F683E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F683F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68400);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68410);

void func_battle_01F18408(int a, int b, int c, int d, int e, int f, int g, int h)
{
    BtUnit *unit;

    unit = func_battle_01F18B08(D_battle_01F63440);
    func_battle_01F3E188(unit);
    func_battle_01F41F58("%sを暴走させました", func_battle_01F566B0(unit->x4));
}

void func_battle_01F18460(int a, int b, int c, int d, int e, int f, int g, int h)
{
    BtUnit *unit;

    unit = func_battle_01F425D8(0x4000, 0x4000, D_battle_01F63440);
    if (unit != NULL) {
        func_battle_01F3CA38(unit);
        func_battle_01F41F58("%sにダミープラグを使いました", func_battle_01F566B0(unit->x4));
    }
}

void func_battle_01F184D8(void)
{
    BtUnit *unit;

    unit = func_battle_01F425D8(0x4000, 0x4000, D_battle_01F63440);
    if ((unit != NULL) && (func_battle_01F3BF18(unit) != 0)) {
        func_battle_01F1B1A8(unit, 1);
    }
}

void func_battle_01F18538(void)
{
    BtUnit *unit;
    int n;
    int n2;

    unit = func_battle_01F425D8(0x4000, 0x4000, D_battle_01F63440);
    if (unit != NULL) {
        n = func_0014F398(0x4000, 0x4000);
        func_0014F5E8(n, 0);
        func_0014F610(n, (int) unit->x1E);
        func_0014F638(n, (int) unit->x20);
        n2 = func_0014F758(n);
        if (n2 >= 0) {
            unit->x20 = (short) n2;
        }
        func_0014F500(n);
    }
}

void func_battle_01F185E0(void)
{
    BtUnit *unit;

    unit = func_battle_01F425D8(0x4000, 0x4000, D_battle_01F63440);
    if (unit != NULL) {
        func_battle_01F1C1C8(unit, D_battle_01F63440);
        func_battle_01F0DAD0(D_battle_01F63440, unit);
    }
}

void func_battle_01F18658(void)
{
    func_battle_01F1C370(D_battle_01F63440->xB0, D_battle_01F63440->xC0, D_battle_01F63440);
}

void func_battle_01F18680(void)
{
    D_battle_01F63500->x68 = D_battle_01F63500->xA8->x78 - 0.49999999f;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsnap", func_battle_01F186A8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsnap", func_battle_01F18708);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsnap", func_battle_01F187D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68468);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68480);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68498);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F684B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F684C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F684D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F684F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68508);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68520);

void func_battle_01F18838(int a, int b, int c, int d, int e, int f, int g, int h)
{
    BtUnit *unit;
    BtUnit *unit2;

    unit = D_battle_01F63440->xC0;
    if (func_battle_01F44C78() == 0) {
        func_battle_01F41F58("バルディエル戦でない", 2);
        return;
    }
    unit2 = func_battle_01F0DE78(D_battle_01F63440, 2);
    if (unit2 == NULL) {
        func_battle_01F41F58("初号機がいません");
    } else {
        func_battle_01F30408((int) D_battle_01F63440, unit, unit2);
    }
}

void func_battle_01F188C8(int a, int b, int c, int d, int e, int f, int g, int h)
{
    BtUnit *unit;

    unit = func_battle_01F18C00(D_battle_01F63440);
    if (unit == NULL) {
        func_battle_01F41F58("NPCエヴァが居ません");
        return;
    }
    func_battle_01F304F0(D_battle_01F63440, (BtAngelInfo *) D_battle_01F63440->xC0, unit);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsnap", func_battle_01F18920);

void func_battle_01F18968(int a, int b, int c, int d, int e, int f, int g, int h)
{
    BtUnit *unit;

    unit = func_battle_01F0DE78(D_battle_01F63440, 1);
    if (unit == NULL) {
        func_battle_01F41F58("レイ(零号機)が居ません");
        return;
    }
    func_battle_01F304F0(D_battle_01F63440, (BtAngelInfo *) D_battle_01F63440->xC0, unit);
}

void func_battle_01F189C8(void)
{
    func_battle_01F39050(D_battle_01F63440);
}

void func_battle_01F189E8(int a, int b, int c, int d, int e, int f, int g, int h)
{
    BtUnit *unit;

    unit = func_battle_01F0DE78(D_battle_01F63440, 2);
    if (unit == NULL) {
        func_battle_01F41F58("初号機がいません");
        return;
    }
    func_battle_01F3E138(unit);
}

void func_battle_01F18A28(int a, int b, int c, int d, int e, int f, int g, int h)
{
    BtUnit *unit;

    unit = func_battle_01F0DE78(D_battle_01F63440, 2);
    if (unit == NULL) {
        func_battle_01F41F58("初号機がいません");
        return;
    }
    func_battle_01F3E2C8(unit);
}

void func_battle_01F18A68(int a, int b, int c, int d, int e, int f, int g, int h)
{
    if (func_battle_01F0DE78(D_battle_01F63440, 1) == NULL) {
        func_battle_01F41F58("零号機が無いので出来ません");
        return;
    }
    func_battle_01F139C0(D_battle_01F63440);
}

void func_battle_01F18AC0(void)
{
    func_battle_01F13A88(func_battle_01F425D8(0x4000, 0x4000, D_battle_01F63440));
}

int func_battle_01F18AF0(BtEnv *env)
{
    BtUnit *unit;

    unit = env->x9C;
    if (unit == NULL) {
        unit = env->xB0;
    }
    return (int) unit;
}

int func_battle_01F18B08(BtEnv *env)
{
    BtUnit *unit;

    unit = func_battle_01F0DE78(env, 2);
    if (unit == NULL) {
        unit = func_battle_01F18AF0(env);
    }
    return (int) unit;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsnap", func_battle_01F18B40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F685C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F685D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F685E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68600);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsnap", func_battle_01F18BC0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsnap", func_battle_01F18C00);

void func_battle_01F18C48(void)
{
    func_battle_01F1CBA0(D_battle_01F63440);
}
