#include "common.h"
#include "battle.h"

int func_battle_01F55E88(int a, int b)
{
    int n2;

    n2 = func_0014C5F8(0, 0, a, b, 2, 0x18);
    func_0014C8C0(n2);
    return n2;
}

void func_battle_01F55ED0(int a)
{
    func_0014C610(a);
}

void func_battle_01F55EE8(int a, int b, int c, int d)
{
    func_0014C2F0(a, b, c);
    func_0014C918(a, d);
    func_0014C868(a);
}

void func_battle_01F55F28(int a, int b)
{
    if (b != 0) {
        func_0014C868(a);
        return;
    }
    func_0014C8C0(a);
}

void func_battle_01F55F50(void)
{
    D_battle_01FE5BC0 = func_00163940();
}

void func_battle_01F55F78(void)
{
    func_00163950(D_battle_01FE5BC0);
}

int func_battle_01F55F98(int a, int b, int c)
{
    int n2;

    n2 = func_00163098(a, b);
    func_00163688(n2, 0, c);
    func_00163488(n2);
    return n2;
}

void func_battle_01F55FE8(int a)
{
    func_001631F0(a);
}

void func_battle_01F56000(int a, int b, int c, int d)
{
    if (d == -1) {
        d = 0x48;
    }
    func_00163980(a, b, c);
    ((void (*)(int, int)) func_00163588)(a, d);
    func_00162E98(a);
    func_00162E38(a);
    func_00163448(a);
}

void func_battle_01F56060(int a, int b)
{
    func_00163278(a, b);
}

void func_battle_01F56078(int a)
{
    func_00163368(a);
}

void func_battle_01F56090(int a, int b)
{
    if (b != 0) {
        func_00163448(a);
        func_00162E38(a);
        return;
    }
    func_00163488(a);
    func_00162E68(a);
}

void *func_battle_01F560E0(int a)
{
    switch (a) {
    case 18:
        return "ダミさん";
    case 17:
        return "ダミくん";
    default:
        return func_001697A8(a);
    }
}

void *func_battle_01F56138(int a)
{
    switch (a) {
    default:
        return "EVA??";
    case 1:
        return "EVA00";
    case 2:
        return "EVA01";
    case 3:
        return "EVA02";
    case 4:
        return "EVA03";
    case 5:
        return "EVA04";
    }
}

void *func_battle_01F561B8(int a)
{
    switch (a) {
    default:
        func_001051D0("btname.c", 0x33, "0");
    case 0:
        return "損害なし";
    case 1:
        return "小破";
    case 2:
        return "中破";
    case 3:
        return "大破";
    case 4:
        return "ロスト";
    }
}

void *func_battle_01F56250(int a)
{
    int *ptr;

    switch (a) {
    default:
        func_001051D0("btname.c", 0x46, "0");
    case 0:
        return "負傷なし";
    case 1:
        return "軽傷";
    case 2:
        return "重傷";
    case 3:
        return "重体";
    }
}

void *func_battle_01F562D8(int a)
{
    switch (a) {
    default:
        func_001051D0("btname.c", 0x57, "0");
    case 1:
        return "碇シンジ";
    case 2:
        return "惣流アスカ・ラングレイ";
    case 3:
        return "綾波レイ";
    case 13:
        return "鈴原トウジ";
    case 15:
        return "渚カヲル";
    }
}

void *func_battle_01F56378(int a)
{
    switch (a) {
    default:
        func_001051D0("btname.c", 0x6A, "0");
    case 0:
        return "負傷なし";
    case 1:
        return "軽傷";
    case 2:
        return "重傷";
    case 3:
        return "意識不明の重体";
    case 4:
        return "死亡";
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77298);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F772B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F772C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F772E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F772F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77310);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77328);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77340);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77358);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77370);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77388);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F773A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F773B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F773D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F773E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77400);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77420);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77438);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77450);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77468);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77480);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77498);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F774B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F774C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F774E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F774F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77510);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77528);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77540);

void *func_battle_01F56410(int a)
{
    if ((unsigned int) (a - 1) >= 0x1CU) {
        return "????";
    }
    return (void *) (&D_battle_01F6437C)[a];
}

void *func_battle_01F56448(int a)
{
    if (a == 9) {
        return "ポジトロン・Ｓ";
    }
    return func_battle_01F41710(a);
}

void *func_battle_01F56480(int a)
{
    switch (a) {
    default:
        func_001051D0("btname.c", 0xB9, "0");
    case 0xc:
        return func_battle_01F41710(4);
    case 0xf:
        return func_battle_01F41710(7);
    case 0x10:
        return func_battle_01F41710(8);
    case 0x11:
        return func_battle_01F56448(9);
    case 0x2a:
        return func_battle_01F41710(0xC);
    case 0x30:
        return "インパクトボルト";
    case 0x2c:
        return "Νミサイル";
    }
}

char *func_battle_01F56540(int color)
{
    switch (color) {
    default:
        func_001051D0("btname.c", 0xD6, "0");
    case 0:
        return "BLUE";
    case 1:
        return "YELLOW";
    case 2:
        return "RED";
    }
}

void *func_battle_01F565B8(int a)
{
    char *s;
    switch (a) {
    default:
        s = "？？？";
        break;
    case 0:
        s = "ＡＬＬ";
        break;
    case 1:
        s = "ＡＵＴＯ";
        break;
    case 2:
        s = "ＯＦＦ";
        break;
    }
    return s;
}

__asm__(".align 3");

void *func_battle_01F56610(int a)
{
    switch (a) {
    default:
        func_001051D0("btname.c", 0xF8, "0");
    case 6:
        return "通常勝利";
    case 7:
        return "ロスト勝利";
    case 8:
        return "敗北";
    case 9:
        return "和解勝利";
    case 10:
        return "決裂勝利";
    }
}

char *func_battle_01F566B0(int a)
{
    switch (a) {
    case 0x0:
        return "？？？";
    case 0x101:
        return "零HERE";
    case 0x102:
        return "初HERE";
    case 0x103:
        return "弐HERE";
    case 0x104:
        return "参HERE";
    case 0x105:
        return "四HERE";
    case 0x122:
        return "両HERE";
    case 0xE:
        return "敵EVA";
    default:
        return func_0015D7F8(a);
    }
}

__asm__(".align 3");

void *func_battle_01F567B8(int a)
{
    switch (a) {
    case 0:
        return "モードなし";
    case 1:
        return "ラブコメ";
    case 2:
        return "ミステリアス";
    case 3:
        return "アダルト";
    case 4:
        return "学園";
    case 5:
        return "親子鷹";
    case 6:
        return "落ち込み";
    case 7:
        return "キャラ掘り起こし";
    case 8:
        return "盛り上げる";
    case 9:
        return "心理描写";
    case 10:
        return "強引終らせ";
    default:
        return "？？？";
    }
}

void *func_battle_01F56898(int a)
{
    if (a == 0x2C) {
        return "Νミサイル";
    }
    return func_battle_01F40A50(a)->x18;
}

void *func_battle_01F568D0(int a)
{
    switch (a) {
    case 0:
        return "Invalid";
    case 1:
        return "OutOfIntercept";
    case 2:
        return "IntoIntercept";
    case 3:
        return "IntoSight";
    case 4:
        return "IntoLongRange";
    case 5:
        return "IntoShortRange";
    default:
        return "???";
    }
}

void *func_battle_01F56960(int a)
{
    unsigned int n;

    n = a & 0xF;
    switch (n) {
    case 0:
        return "Invalid";
    case 1:
        return "Escape";
    case 2:
        return "Shoot";
    case 3:
        return "Fight";
    case 4:
        return "AwayShoot";
    case 5:
        return "Wait";
    case 6:
        return "Move";
    default:
        return "???";
    }
}

__asm__(".align 3");

void *func_battle_01F56A00(int a)
{
    switch (a) {
    case 0:
        return "Invalid";
    case 1:
        return "Power";
    case 3:
        return "Weapon";
    case 2:
        return "Attack";
    case 4:
        return "Wait";
    default:
        return "???";
    }
}

char *func_battle_01F56A80(int a)
{
    switch (a) {
    case 0:
        return "Invalid";
    case 1:
        return "First";
    case 2:
        return "Rewind";
    case 3:
        return "Search";
    }
    return "???";
}

char *func_battle_01F56AE8(int time)
{
    switch (time) {
    default:
        func_001051D0("btname.c", 0x199, "0");
    case 0:
        return "昼";
    case 1:
        return "夕";
    case 2:
        return "夜";
    }
}

void *func_battle_01F56B60(int a)
{
    switch (a) {
    case 0:
        return "FREE";
    case 1:
        return "DAY_OVER";
    case 2:
        return "BATTLE_BEGIN";
    case 3:
        return "BATTLE_RESUME";
    case 4:
        return "BATTLE_END";
    case 5:
        return "BATTLE_SCROLL";
    case 6:
        return "BATTLE_SIMULATION1";
    case 7:
        return "BATTLE_SIMULATION1_SC";
    case 8:
        return "BATTLE_LONGINUS_USED";
    case 9:
        return "BATTLE_LONGINUS_UNUSED";
    case 10:
        return "BATTLE_DUMMY_USED";
    case 11:
        return "BATTLE_DUMMY_UNUSED";
    case 12:
        return "EVENT";
    case 13:
        return "FLY_ME_TO_THE_MOON";
    case 14:
        return "DESTROY_YROUL";
    default:
        return "???";
    }
}

void *func_battle_01F56C80(int a)
{
    switch (a) {
    case 0:
    case 100:
    case 101:
    case 102:
    case 103:
    case 104:
    case 105:
    case 106:
    case 108:
    case 109:
    case 110:
    case 111:
    case 112:
    case 113:
    case 114:
    case 115:
    case 116:
    case 117:
    case 118:
    case 119:
    case 120:
        func_001BE248((char *) D_battle_01FE5BC8, func_battle_01F40B80(a), "○");
        return D_battle_01FE5BC8;
    default:
        return func_battle_01F40AD0(a);
    }
}

void *func_battle_01F56D10(int a)
{
    switch (a) {
    default:
        func_001051D0("btname.c", 0x1ED, "0");
    case 0:
        return "未登場";
    case 1:
        return "出撃可能";
    case 2:
        return "入院中";
    case 3:
        return "EVA起動不可";
    case 4:
        return "死亡";
    case 5:
        return "EVAロスト";
    case 6:
        return "EVA凍結中";
    case 7:
        return "家出中";
    case 8:
        return "辞職中";
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77B18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77B20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77B28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77B30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77B38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77B40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77B48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btname", D_battle_01F77B50);

void *func_battle_01F56DE8(int a)
{
    if ((unsigned int) a >= 8U) {
        return "？";
    }
    return (void *) (&D_battle_01F643F8)[a];
}

void *func_battle_01F56E20(int a)
{
    switch (a) {
    default:
        return "?????";
    case 0:
        return "Course";
    case 1:
        return "Battle5";
    case 2:
        return "Battle4";
    case 3:
        return "Battle3";
    case 4:
        return "Battle2";
    case 5:
        return "Battle1";
    case 6:
        return "battle0";
    }
}

char *func_battle_01F56EC0(int a)
{
    switch (a) {
    case 0:
        return "「○○日後」";
    case 1:
        return "「翌日」";
    case 2:
        return "「数日後」";
    default:
        return "？？？";
    }
}
