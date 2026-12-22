#include "common.h"
#include "battle.h"

static inline void btWordOn(int *p, int m)
{
    *p |= m;
}
int func_battle_01F00058(BtWork *arg0)
{
    arg0->xD8 = 2;
    if (D_001D3914 == 1) {
        btWordOn((int *) &D_001DC368, 0x80000000);
    }
    if ((int) D_001DC368 < 0) {
        func_battle_01F00408(0);
    }
    func_battle_01F58B38();
    func_battle_01F007D8(arg0);
    func_battle_01F58B18();
    if (func_battle_01F44C28() != 0) {
        if (arg0->xD4 == 3) {
            func_0017FF00();
        }
        func_battle_01F00110();
        return 4;
    }
    return arg0->xD8;
}

void func_battle_01F00110(void)
{
    int n;
    int i;

    for (i = 0; i < 4; i++) {
        n = D_battle_01F5A900[i];
        if (func_00166C40(n) != 0) {
            func_00166BA0(n, 1);
        }
    }
}

void func_battle_01F00180(void)
{
    func_0017ABA0();
    func_00110600(0xE);
    func_battle_01F58770();
    func_00159448(D_battle_01F5A910);
    func_battle_01F55F50();
    func_battle_01F4D030();
    switch (func_battle_01F449A0()) {
    case 29:
        break;
    case 15:
        func_battle_01F4CF38(1);
        break;
    default:
        func_battle_01F4CF38(0);
        break;
    }
    D_battle_01F78F00 = hhFileArchiveLoad("btl/btl2d.har");
    D_battle_01F78F04 = hhFileArchiveLoad("btl/bevent.har");
    func_battle_01F52610();
    func_battle_01F521E8();
    func_battle_01F52940();
    func_battle_01F19F00();
    func_0017AC88();
    func_battle_01F57110();
    func_battle_01F571F8();
    func_battle_01F58A50();
    func_battle_01F3E620();
    func_battle_01F50740();
    func_battle_01F54028();
    func_battle_01F3FCD0();
    func_battle_01F41740();
    func_battle_01F0C5A8(D_battle_01F63440, 0);
}

void func_battle_01F002A8(void)
{
    func_00110848();
    func_00110708();
    func_0010F9E8();
    func_battle_01F57228();
    func_battle_01F19F58();
    func_battle_01F52948();
    func_battle_01F521F0();
    func_battle_01F52618();
    func_battle_01F4CFA8();
    func_00114F88(D_battle_01F78F00);
    func_00114F88(D_battle_01F78F04);
    func_battle_01F4D038();
    func_battle_01F55F78();
    func_001594C0();
    func_battle_01F58A78();
    func_battle_01F3E638();
    func_battle_01F50750();
    func_battle_01F54048();
    func_battle_01F3FCF8();
    func_battle_01F41760();
    func_0010FA30();
}

void func_battle_01F00368(void)
{
    int buf[8];

    func_battle_01F42CE8();
    func_battle_01F4CFA8();
    hhTaskSleep(2U);
    buf[1] = 2;
    buf[2] = 3;
    buf[3] = 1;
    buf[0] = 0;
    buf[4] = 0;
    func_battle_01F28368(buf);
    func_battle_01F287F0(2, buf[4]);
    func_battle_01F28910();
    func_battle_01F4CF38(0);
    func_battle_01F42D28();
}

void func_battle_01F003E0(void)
{
    func_00166BA0(4, 2);
    func_00166BE8(4, 2);
}

void func_battle_01F00408(int a)
{
    int i;
    void (*f)(void);

    i = 0;
    D_battle_01F632C0->x0 |= 1;
loop:
    i = func_0015B4F8((GmMenuItem *) D_battle_01F5A920, (a != 0) ? 4 : 0xC, 0x4000, 0x4000, i);
    if (i >= 0) {
        f = D_battle_01F5A920[i].x4;
        if (f != NULL) {
            f();
            goto loop;
        }
    }
}

void func_battle_01F004B0(void)
{
    int i = func_0015B4F8((GmMenuItem *) D_battle_01F5A980, 7, 0x4000, 0x4000, 0);
    if (i >= 0) {
        D_battle_01F5A980[i].x4();
    }
}

void func_battle_01F00508(void)
{
    int i = func_0015B4F8((GmMenuItem *) D_battle_01F5A9B8, 5, 0x4000, 0x4000, 0);
    if (i >= 0) {
        D_battle_01F5A9B8[i].x4();
    }
}

void func_battle_01F00560(void)
{
    int i = func_0015B4F8((GmMenuItem *) D_battle_01F5A9E0, 0xB, 0x4000, 0x4000, 0);
    if (i >= 0) {
        D_battle_01F5A9E0[i].x4();
    }
}

void func_battle_01F005B8(void)
{
    int i = func_0015B4F8((GmMenuItem *) D_battle_01F5AA38, 6, 0x4000, 0x4000, 0);
    if (i >= 0) {
        D_battle_01F5AA38[i].x4();
    }
}

void func_battle_01F00610(int a)
{
    func_battle_01F42CE8();
    func_battle_01F4CFA8();
    hhTaskSleep(2);
    func_battle_01F22F68();
    func_battle_01F4CF38(0);
    func_battle_01F42D28();
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F648B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F648C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F648E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F648F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64918);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64930);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64948);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64960);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64978);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64988);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64998);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F649B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F649C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F649D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F649F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64A08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64A20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64A38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64A50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64A68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64A80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64AA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64AB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64AD0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64AE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64B00);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64B10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64B20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64B30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64B48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64B58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64B68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64B78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64B90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64BA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64BC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64BD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64BF0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64C08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64C18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt2d", D_battle_01F64C30);

void func_battle_01F00650(void)
{
    int cur = 0, day = 1, k = 0;
    char *p;
    int m = func_0014DAB0(0x4000, 0x4000, 0xA, 3, -1);
loop:
        func_0014E3C0(m);
        func_0014DD50(m, "●テスト");
        p = (char *) D_battle_01F5AA68 + k;
        func_0014DD50(m, "○%s", func_battle_01F56EC0(*p));
        func_0014DD50(m, "○%s日", func_001527C8(day));
        cur = func_0014DDF8(m, cur);
        switch (cur) {
        case 0:
            func_0014E4A0(m);
            func_battle_01F42CE8();
            func_00183298(day, *p);
            func_battle_01F42D28();
            func_0014E438(m);
        case 1:
            k++;
            if (k >= 3) {
                k = 0;
            }
            goto loop;
        case 2:
            day++;
            if (day >= 100) {
                day = 1;
            }
            goto loop;
        }
    func_0014DC50(m);
}

void func_battle_01F007D8(BtWork *work)
{
    func_battle_01F44D08(work);
    func_battle_01F00828(work);
    func_battle_01F44EC8(work);
    if (btFlagGet(&work->x3, 1)) {
        func_battle_01F0C430();
    }
}
