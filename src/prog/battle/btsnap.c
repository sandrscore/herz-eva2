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

void func_battle_01F17E40(BtEnv *env)
{
    int cur;
    if (D_001DC368 >= 0 || !(func_0012A358(0) & 0x100)) {
        return;
    }
    func_battle_01F0FBD0(env);
    cur = 0;
loop:
    cur = func_0015B628((const char **) D_battle_01F5B098, 0x4000, 0x4000, cur);
    hhTaskTrans();
    switch (cur) {
    case 0:
        func_battle_01F180B8(env);
        break;
    case 1:
        func_battle_01F42338();
        goto loop;
    case 2:
        func_battle_01F181A0();
        goto loop;
    case 3:
        func_battle_01F4D9B0(&env->x10);
        goto loop;
    case 4:
        func_battle_01F182E8(env);
        goto loop;
    case 5:
        func_battle_01F18340();
        goto loop;
    case 6:
        func_battle_01F18B40();
        goto loop;
    case 7:
        func_battle_01F0E5F8(env, 0xF);
        func_battle_01F0CAC0(env, 0);
        hhTaskSleep(4);
        if (btFlagGet(env->flag, 0)) {
            func_battle_01F23B80(2, func_battle_01F449A0(), 2, env->x208->x12C);
        } else {
            func_battle_01F23B80(2, func_battle_01F449A0(), 0, env->x208->x12C);
            func_battle_01F23B80(2, func_battle_01F449A0(), 1, env->x208->x12C);
        }
        func_battle_01F0CAC0(env, 1);
        func_battle_01F0E768(env, 0xF);
        goto loop;
    case 8:
        func_battle_01F187D8();
        break;
    case 9:
        if (btFlagGet(env->flag, 3)) {
            func_battle_01F0ADD0(&env->x11C, 0);
        }
        func_battle_01F3A1C0(env->x118, 0);
        func_battle_01F0DE30(env, 0);
        func_battle_01F0CF70(env, 0);
        func_battle_01F0FE98(env, 0);
        func_battle_01F3E7E8();
        if (btFlagGet(env->flag, 3)) {
            func_battle_01F0ADD0(&env->x11C, 1);
        }
        func_battle_01F3A1C0(env->x118, 1);
        func_battle_01F0DE30(env, 1);
        func_battle_01F0CF70(env, 1);
        func_battle_01F0FE98(env, 1);
        break;
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68298);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F682A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F682B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F682C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F682D8);

void func_battle_01F180B8(void *p)
{
    BtEnv *e = (BtEnv *) p;
    switch (func_0015B610((char **) D_battle_01F5B0C8, 0x4000, 0x4000)) {
    case 0:
        func_battle_01F0CD40(e, 6);
        return;
    case 1:
        func_battle_01F1BBF8(((int *) p)[48], e);
        func_battle_01F0CD40(e, 1);
        return;
    case 2:
        func_battle_01F1C370(((int *) p)[44], ((int *) p)[48], e);
        return;
    case 3:
        if (((int *) p)[39] != 0) {
            func_battle_01F1C1C8(((int *) p)[39], e);
        }
        return;
    case 4:
        func_battle_01F18C48();
    default:
        break;
    }
}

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

int func_battle_01F18200(int a)
{
    int i;
    int def = 0;
    int m = func_0014DAB0(0x4000, 0x4000, 0xA, 8, -1);
    func_0014E3C0(m);
    for (i = 0; i < 10; i++) {
        if (((int *) D_battle_01F5B0E0)[i] == a) {
            def = i;
        }
        func_0014DD50(m, func_battle_01F41710(((int *) D_battle_01F5B0E0)[i]));
    }
    def = func_0014DDF8(m, def);
    func_0014DC50(m);
    if (def < 0) {
        return -1;
    }
    return ((int *) D_battle_01F5B0E0)[def];
}

void func_battle_01F182E8(BtEnv *env)
{
    int n;

    n = func_0015B628((char **) D_battle_01F5B108, 0x4000, 0x4000, env->xEC);
    if (n >= 0) {
        func_battle_01F0CD58(env, n);
    }
}

void func_battle_01F18340(void)
{
    int i = 0;
loop:
    i = func_0015B4F8((GmMenuItem *) D_battle_01F5B120, 0xC, 0x4000, 0x4000, i);
    if (i >= 0 && D_battle_01F5B120[i].x4 != NULL) {
        D_battle_01F5B120[i].x4();
        goto loop;
    }
}

void func_battle_01F183C0(void)
{
    D_battle_01F63660 = 0x11;
}

static inline BtWork *bw(BtUnitWork *w)
{
    return (BtWork *) ((char *) w + 0xE0);
}
void func_battle_01F183D0(void)
{
    int buf[2];
    buf[0] = 0;
    buf[1] = 0;
    func_battle_01F440E8(bw(D_battle_01F632C0), &buf[0], &buf[1]);
}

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

void func_battle_01F186A8(void)
{
    BtPos pos;
    BtEnv *e = D_battle_01F63440;
    if (btFlagGet(e->flag, 3)) {
        pos = e->x98->x60;
        func_battle_01F36ED8(e->x9C, &pos);
    }
}

void func_battle_01F18708(void)
{
    short *t = (short *) func_battle_01F425D8(0x4000, 0x4000, D_battle_01F63440);
    int m;
    if (t == NULL) {
        return;
    }
    m = func_0014DAB0(0x4000, 0x4000, 0xA, 1, 1);
start:
    func_0014E3C0(m);
    func_0014DD50(m, "残弾:%d", t[22]);
    if (func_0014DDF8(m, 0) >= 0) {
        t[22]++;
        if (t[22] >= 10) {
            t[22] = 0;
        }
        goto start;
    }
    func_0014DC50(m);
}

void func_battle_01F187D8(void)
{
    int i = func_0015B4F8((GmMenuItem *) D_battle_01F5B180, 0xA, 0x4000, 0x4000, 0);
    if (i >= 0) {
        if (D_battle_01F5B180[i].x4 != NULL) {
            D_battle_01F5B180[i].x4();
        }
    }
}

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

void func_battle_01F18920(int a, int b, int c, int d, int e, int f, int g, int h)
{
    if (D_battle_01F63440->x9C == NULL) {
        func_battle_01F41F58("PCエヴァが居ません");
        return;
    }
    func_battle_01F304F0(D_battle_01F63440, (BtAngelInfo *) D_battle_01F63440->xC0, D_battle_01F63440->x9C);
}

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

void func_battle_01F18B40(void)
{
    int i = 0;
loop:
    i = func_0015B4F8((GmMenuItem *) D_battle_01F5B1D0, 4, 0x4000, 0x4000, i);
    if (i >= 0 && D_battle_01F5B1D0[i].x4 != NULL) {
        D_battle_01F5B1D0[i].x4();
        goto loop;
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F685C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F685D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F685E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btsnap", D_battle_01F68600);

void func_battle_01F18BC0(int a, int b, int c, int d, int e, int f, int g, int h)
{
    if (D_battle_01F63440->x9C == NULL) {
        func_battle_01F41F58("PCエヴァがありません");
        return;
    }
    func_battle_01F1C1C8(D_battle_01F63440->x9C, D_battle_01F63440);
}

void *func_battle_01F18C00(BtEnv *env)
{
    int i;
    for (i = 0; i < *(int *) &env->xAC; i++) {
        if (!btFlagGet(((BtUnit **) &env->xB0)[i]->flag, 4)) {
            return ((BtUnit **) &env->xB0)[i];
        }
    }
    return NULL;
}

void func_battle_01F18C48(void)
{
    func_battle_01F1CBA0(D_battle_01F63440);
}
