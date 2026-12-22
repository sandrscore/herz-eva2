#include "common.h"
#include "battle.h"

void func_battle_01F41740(void)
{
    func_0017B148((EvCamera *) D_battle_01F625A0);
}

void func_battle_01F41760(void)
{

}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdata", D_battle_01F73868);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdata", D_battle_01F73878);

BtDataInfo *func_battle_01F41768(int a)
{
    switch (a) {
    default:
        func_001051D0("btdata.c", 0xB8, "0");
    case 0:
        return (BtDataInfo *) D_battle_01F625E0;
    case 1:
        return (BtDataInfo *) D_battle_01F62610;
    }
}

int func_battle_01F417B8(int a, int b, int c2)
{
    int v[4];
    int lv, ret;
    v[0] = a;
    func_battle_01F42E58(b);
    lv = func_battle_01F41B40(v, c2);
    ret = func_0015CDC8(v[0])->x0;
    if (ret <= 0) {
        return 0;
    }
    if (lv != 0) {
        return ret;
    }
    ret = (int) ((float) ret + (float) (b - 1) * D_battle_01F625A0->x0 + D_battle_01F625A0->x4);
    if (ret <= 0) {
        func_001051D0("btdata.c", 0xDB, "ret>0");
    }
    return ret;
}

char *func_battle_01F41880(char *buf)
{
    func_001BE248(buf, "元値＋使徒番号×%g＋%g", D_battle_01F625A0->x0, D_battle_01F625A0->x4);
    return buf;
}

float func_battle_01F418F8(int a, int b, int c)
{
    int buf[4];

    buf[0] = a;
    func_battle_01F42E58(b);
    return (func_battle_01F41B40(buf, c) == 0) ? (D_battle_01F625A0->xC / 100.0f) + ((float) (b - 1) * (D_battle_01F625A0->x8 / 100.0f)) : func_0015CDC8(buf[0])->x8;
}

char *func_battle_01F41998(char *buf)
{
    func_001BE248(buf, "%g＋使徒番号×%g", D_battle_01F625A0->xC / 100.0f, D_battle_01F625A0->x8 / 100.0f);
    return buf;
}

int func_battle_01F41A38(int a, int b, int c)
{
    int uid = a;
    int r;
    int n;
    func_battle_01F42E58(b);
    r = func_battle_01F41B40(&uid, c);
    n = func_0015CDC8(uid)->x14;
    if (r == 0) {
        n += (b - 1) * D_battle_01F625A0->x10 + D_battle_01F625A0->x14;
    }
    return n;
}

char *func_battle_01F41AC8(char *buf)
{
    func_001BE248(buf, "元値＋使徒番号×%g－%g", D_battle_01F625A0->x10, -D_battle_01F625A0->x14);
    return buf;
}

int func_battle_01F41B40(int *p, int b)
{
    if (*p == 6) {
        if (b == 3) {
            *p = 0x26;
            return 1;
        }
        if (b == 5) {
            *p = 0x27;
            return 1;
        }
        if (b == 8) {
            *p = 0x29;
            return 1;
        }
    }
    if (*p == 7) {
        if (b == 6) {
            *p = 0x28;
            return 1;
        }
    }
    return *p == 0xF;
}

int func_battle_01F41BB8(void)
{
    int n;
    int m;
    int r = func_00165A38(0xA, 2);
    if (r < 0x22) {
        n = 1;
    } else if (r < 0x44) {
        n = 3;
    } else {
        n = 5;
    }
    m = n + func_0010CC00(3) - 1;
    if (m <= 0) {
        m = 1;
    }
    return m;
}

int func_battle_01F41C20(void)
{
    int n;
    int n3;

    n = func_00165A38(9, 2);
    n3 = 0x3C0;
    if (n >= 0x19) {
        n3 = 0x348;
        if (n >= 0x23) {
            n3 = 0x2D0;
            if (n >= 0x2D) {
                n3 = 0x258;
                if (n >= 0x37) {
                    n3 = 0x1E0;
                    if (n >= 0x41) {
                        n3 = (n < 0x4C) ? 0x168 : 0xF0;
                    }
                }
            }
        }
    }
    return n3;
}

int func_battle_01F41C98(void)
{
    return (func_00164CA0(0xA21) == 0) ? 0x5DC : 0xBB8;
}

int func_battle_01F41CC8(void)
{
    return (int) ((float) ((int) (((float) func_battle_01F41C98() * 300.0f) / 1500.0f) / 60) + 0.5f);
}

int func_battle_01F41D48(int a, int b)
{
    int r = (int) (b * D_battle_01F625A0->x18 + D_battle_01F625A0->x1C);
    switch (a) {
    case 0x17:
        r = (int) (D_battle_01F625A0->x18 + D_battle_01F625A0->x1C);
        r = r / 3;
        break;
    case 0x18:
    case 0x1D:
        r = r / 3;
        break;
    case 9:
        r = r * 2 / 3;
        break;
    case 0xF:
        r = (int) (D_battle_01F625A0->x18 * 13.0f + D_battle_01F625A0->x1C);
        break;
    }
    return r;
}

char *func_battle_01F41E38(char *buf)
{
    func_001BE248(buf, "使徒番号×%g＋%g", D_battle_01F625A0->x18, D_battle_01F625A0->x1C);
    return buf;
}
