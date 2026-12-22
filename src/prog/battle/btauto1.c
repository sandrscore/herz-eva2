#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F085C8);

void func_battle_01F08900(BtWork *work, int b)
{
    int i, id;
    for (i = 0; i < D_battle_01F78F1C; i++) {
        id = ((int *) &D_battle_01F78F08)[i];
        if (func_00152BC8(id) >= 30 && func_00166E88(id) <= b) {
            func_battle_01F44F58(work, id);
        }
    }
}

void func_battle_01F089B8(BtWork *work, int b)
{
    int i;
    int id;
    for (i = 0; i < D_battle_01F78F1C; i++) {
        id = ((int *) &D_battle_01F78F08)[i];
        if (func_00166E88(id) >= b) {
            func_battle_01F44F58(work, id);
        }
    }
}

void func_battle_01F08A60(BtAuto1Info *self)
{
    int i;
    for (i = 0; i < D_battle_01F78F1C; i++) {
        if (func_0010CC00(2) == 0) {
            func_battle_01F44FC8(self, ((int *) D_battle_01F78F08)[i]);
        }
    }
}

int func_battle_01F08AE0(BtWork *work)
{
    char buf[32];
    return func_battle_01F08B08(D_battle_01F5AC40, (int *) ((work != NULL) ? work : buf));
}

int func_battle_01F08B08(int *p, int *p2)
{
    int i;
    int n = 0;
    for (i = 0; p[i] != 0; i++) {
        if (func_battle_01F59020(p[i]) != 0) {
            p2[n++] = p[i];
        }
    }
    func_00158AF8(1, p2, n, 4);
    func_001433A8("btAutoPilotList():%d\n", n);
    for (i = 0; i < n; i++) {
        func_001433A8("%s(AT:%d)\n", func_battle_01F560E0(p2[i]), func_00152BC8(p2[i]));
    }
    return n;
}

float func_battle_01F08C08(BtWork *work, int b)
{
    int old;
    if (!btFlagGet(&work->x0, 2)) {
        old = btFlagGet(&work->x0, 1);
        btFlagOn(&work->x0, 1);
        func_battle_01F085C8(work);
        btFlagSet(&work->x0, 1, old);
        btFlagOff(&work->x0, 2);
    }
    return func_battle_01F07EF0(work);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F08C80);

int func_battle_01F08D90(BtWork *work)
{
    int n2;

    n2 = (func_00164CA0(0xA28) == 0) ? 7 : 0x1F;
    if (func_00164CA0(0xA0C) != 0) {
        n2 = ((n2 & 8) + 0xE0);
        if ((btFlagGet(&work->x2, 5))) {
            n2 = 0xE0;
        }
    }
    return n2;
}

void func_battle_01F08DF8(BtWork *work, int b, int *p)
{
    int n;

    if ((work->x8[b] != 2) || (func_00164CA0(0xA25) == 0)) {
        if (!btFlagGet(&work->x2, 5) && (work->x14[b] != func_00159D20()) && (func_0010CC00(5) < 2)) {
            work->x20[b] = func_battle_01F08F48();
        } else {
            do {
                n = func_0010CC00(8);
            } while (!(((int) *p >> n) & 1));
            work->x20[b] = (&D_battle_01F5AC80)[n];
            if (n >= 3) {
                *p &= ~(1 << n);
            }
        }
    }
}

int func_battle_01F08F00(int a)
{
    if (!((func_00164CA0(0xA25) == 0) || (a != 2))) {
        return 0;
    }
    return func_battle_01F08F48();
}

int func_battle_01F08F48(void)
{
    return D_battle_01F5AC70[func_0010CC00(3)];
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F08F80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btauto1", D_battle_01F65910);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F090A8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F091F0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F09258);

void func_battle_01F093F0(BtAuto *self)
{
    if (self->x20 == 0) {
        func_battle_01F09710(self, 0);
        func_battle_01F09710(self, 1);
        func_battle_01F09710(self, 2);
        return;
    }
    func_battle_01F09BE0(self->x28);
    func_battle_01F09500(self, 0);
    func_battle_01F09800(self, 1, self->x20);
    func_battle_01F09578(self, 2, 1);
}

void func_battle_01F09478(BtAuto *self)
{
    if (self->x20 == 0) {
        func_battle_01F09800(self, 0, 2);
        func_battle_01F09578(self, 1, 0);
        return;
    }
    func_battle_01F09500(self, 0);
    func_battle_01F09578(self, 1, 0);
}

void func_battle_01F094E8(int a)
{
    func_battle_01F09500((BtAuto *) a, 0);
}

void func_battle_01F09500(BtAuto *self, int b)
{
    int n2;

    func_001433A8("position_front_of_zero(num:%d)\n");
    n2 = self->x1C;
    if (func_battle_01F098F0(self, b, n2 - 0x3C, n2) == 0) {
        func_battle_01F09710(self, b);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F09578);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F09710);

struct Az { int z[10]; };
int func_battle_01F09800(BtAuto *arg0, int arg1, int arg2)
{
    int r;
    func_001433A8("position_random_in_zone(num:%d,zone:%d)\n", arg1, arg2);
    if ((r = func_battle_01F098F0(arg0, arg1, ((struct Az *) arg0)->z[arg2], ((struct Az *) arg0)->z[arg2 + 1])) != 0) {
        return r;
    }
    if (arg2 < 2) {
        if ((r = func_battle_01F098F0(arg0, arg1, ((struct Az *) arg0)->z[arg2], (((struct Az *) arg0)->z[arg2 + 1] + ((struct Az *) arg0)->z[arg2 + 2]) / 2)) != 0) {
            return r;
        }
    }
    return ((int (*)(BtAuto *, int)) func_battle_01F09710)(arg0, arg1);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F098F0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F09A48);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F09B88);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F09BE0);

int func_battle_01F09CE8(BtWork *work, int b, int c)
{
    int i;
    for (i = 0; i < b; i++) {
        if ((&work->x38)[i] == c) {
            return 1;
        }
    }
    return 0;
}

void func_battle_01F09D28(BtAuto *self, int b, int c, int d2)
{
    BtCell *info;
    BtCity *city;
    BtWork *work;

    work = self->x28;
    city = work->xDC;
    func_001433A8("freepos_random_in_z(num:%d,z0:%d,z1:%d)\n");
    *(short *) ((char *) ((BtWork *) ((char *) work + (b * 2))) + 0x38) = -1;
    info = &work->x2C[b];
loop1:
    info->x0 = (unsigned short) self->x24 + func_0010CC00(self->x26 - self->x24);
    info->x2 = c + func_0010CC00(d2 - c);
    if (func_battle_01F09F10(city, (BtAuto1Info5 *) info) != 0) {
        goto loop1;
    }
    if (func_battle_01F09FD0(city, (BtAuto1Info6 *) info) == 0) {
        goto loop1;
    }
    return;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F09E00);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F09F10);

int func_battle_01F09FD0(BtCity *city, BtAuto1Info6 *self)
{
    BtCityInfo4 *info;
    int n;
    int n2;

    info = func_battle_01F439D0(city, func_battle_01F438C8(city, self, -1));
    n = self->x0 - info->x2;
    n2 = self->x2 - info->x4;
    return ((n * n) + (n2 * n2)) >= 0x10;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F0A040);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F0A2D0);

void func_battle_01F0A3E8(BtAuto *self, BtWork *work)
{
    int n2;

    func_001433A8("geofron_position()\n");
    n2 = 0;
    if (work->x4 > 0) {
        do {
            func_battle_01F09710(self, n2);
            n2 += 1;
        } while (n2 < work->x4);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F0A458);

int func_battle_01F0A590(BtWork *work, int b)
{
    int i;
    for (i = 0; i < work->x4; i++) {
        if (func_battle_01F403D0((int) &work->x2C[i], b) < 0.99999997f) {
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btauto1", func_battle_01F0A628);

void func_battle_01F0A6E8(BtWork *work)
{
    if (D_001D3914 == 1) {
        func_battle_01F41F58("自動作戦設定", 1);
    }
    func_battle_01F085C8(work);
    func_battle_01F08C80(work);
    func_battle_01F090A8(work);
    func_battle_01F0A458(work);
    func_battle_01F113C8(work);
}

void func_battle_01F0A748(BtWork *work)
{
    char n;

    if (func_battle_01F44B30() != 0) {
        return;
    }
    if (func_battle_01F44B58() != 0) {
        return;
    }
    if (func_battle_01F44C50() != 0) {
        return;
    }
    n = work->x1;
    if (n & 0x40) {
        return;
    }
    if (n & 0x80) {
        return;
    }
    if (btFlagGet(&work->x2, 0)) {
        return;
    }
    func_001382D8();
    func_battle_01F0A7D8();
}

void func_battle_01F0A7D8(void)
{
    func_battle_01F1DC68(func_00159D20());
}

void func_battle_01F0A7F8(BtAuto1Info4 *self)
{
    int i;
    for (i = 0; i < self->x4; i++) {
        self->x14[i] = func_0015CCC0(self->x8[i]);
    }
}

int func_battle_01F0A868(BtWork *work, int b)
{
    if (!(work->xDC != &work->x104)) {
        return 1;
    }
    return func_battle_01F4E678(work, (BtEnemyInfo4 *) b);
}

void func_battle_01F0A8A0(BtWork *work)
{
    int i;
    func_001433A8("--------------entry[%d]\n", work->x4);
    for (i = 0; i < work->x4; i++) {
        func_001433A8("%d:%s(%s)\n", i, func_0015BD80(work->x8[i]), func_0015B9A8(work->x14[i]));
    }
}

void func_battle_01F0A960(void)
{
    func_battle_01F0A7D8();
}
