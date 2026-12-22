#include "common.h"
#include "battle.h"

BtKaworu *func_battle_01F2B508(void)
{
    func_battle_01F2B550(D_battle_01F79FA8);
    return D_battle_01F79FA8;
}

void func_battle_01F2B538(int a)
{
    func_battle_01F2B5B0((int *) a);
}

void func_battle_01F2B550(BtKaworu *kaworu)
{
    int *ptr;
    int n;
    int n2;

    ptr = D_battle_01F60E00;
    kaworu->x8 = 0;
    n2 = 0x2C;
    do {
        n2 -= 1;
        *(short *) ((char *) ptr + 0xA) = (unsigned short) ptr[2];
        ptr += 5;
    } while (n2 >= 0);
    n = func_00153A88(1);
    kaworu->x0 = n;
    kaworu->x4 = 0x64;
}

void func_battle_01F2B5B0(int *p)
{
    func_00153BA0(1, *p);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F0E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F108);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F118);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F128);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F148);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F160);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F178);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F198);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F1B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F1C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F1E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F1F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F210);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F230);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F240);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F250);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F270);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F290);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F2B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F2C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F2E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F2F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F308);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F320);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F330);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F350);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F368);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F380);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F398);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F3B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F3C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F3E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F3F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F408);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F410);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F428);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F440);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F450);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F470);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F498);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F4B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F4C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F4E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F500);

void func_battle_01F2B5D0(BtKaworu *kaworu2)
{
    int n;

    if (btFlagGet(&kaworu2->x8, 0)) {
        func_001051D0("btkaworu.c", 0xB6, "!btFlagChk(kaworu->flag,KF_TERMINAL_DOGUMA)");
    }
    kaworu2->x8 |= 1;
    n = func_00152BC8(1);
    func_battle_01F2BB20(kaworu2, 0x32);
    if (n < 0x14) {
        kaworu2->x8 |= 0x40;
    }
    if (n < 0x32) {
        kaworu2->x8 |= 0x20;
    }
    if (n < 0x50) {
        kaworu2->x8 |= 0x10;
    }
}

int func_battle_01F2B690(BtKaworu *kaworu)
{
    int r, n;
    kaworu->x14 = 0;
    kaworu->x10++;
    r = func_battle_01F2B8F8(kaworu);
    switch (r) {
    default:
        func_001051D0("btkaworu.c", 0xD6, "0");
    case 1:
        func_00161070();
        func_00161198(0, 0, "握り潰す");
        func_00161348();
        func_001614C8();
        func_battle_01F2BB20(kaworu, 0x39);
        break;
    case 2:
        func_battle_01F2BB20(kaworu, 0x31);
        break;
    case 0:
        if (kaworu->x4 < 20) {
            if (!btFlagGet(&kaworu->x8, 3)) {
                btFlagOn(&kaworu->x8, 3);
                func_battle_01F2BB20(kaworu, btFlagGet(&kaworu->x8, 0) ? 0x35 : 0x30);
            }
        } else if (kaworu->x4 < 50) {
            if (!btFlagGet(&kaworu->x8, 2)) {
                btFlagOn(&kaworu->x8, 2);
                func_battle_01F2BB20(kaworu, btFlagGet(&kaworu->x8, 0) ? 0x34 : 0x2F);
            }
        } else if (kaworu->x4 < 80) {
            if (!btFlagGet(&kaworu->x8, 1)) {
                btFlagOn(&kaworu->x8, 1);
                func_battle_01F2BB20(kaworu, btFlagGet(&kaworu->x8, 0) ? 0x33 : 0x2E);
            }
        }
        if (btFlagGet(&kaworu->x8, 0)) {
            n = func_00152BC8(1);
            if (n < 20) {
                if (!btFlagGet(&kaworu->x8, 6)) {
                    btFlagOn(&kaworu->x8, 6);
                    func_battle_01F2BB20(kaworu, 0x38);
                }
            } else if (n < 50) {
                if (!btFlagGet(&kaworu->x8, 5)) {
                    btFlagOn(&kaworu->x8, 5);
                    func_battle_01F2BB20(kaworu, 0x37);
                }
            } else if (n < 80) {
                if (!btFlagGet(&kaworu->x8, 4)) {
                    btFlagOn(&kaworu->x8, 4);
                    func_battle_01F2BB20(kaworu, 0x36);
                }
            }
        }
        break;
    }
    return r;
}

struct Kq { short x0, x2, x4, x6, x8, xA; };
int func_battle_01F2B8F8(BtKaworu *arg0)
{
    short *p = (short *) D_battle_01F60DF8;
    struct Kq *q;
    int k, n, r;
    while (1) {
        arg0->x14++;
        k = func_battle_01F2BA28(p);
        switch (k) {
        case -2:
            return 1;
        case -1:
            return 0;
        }
        func_battle_01F2BB20(arg0, k);
        q = (struct Kq *) func_battle_01F2BB90(k);
        if (q->xA > 0) {
            q->xA--;
        }
        n = q->x4;
        if (!btFlagGet((char *) &arg0->x8, 0)) {
            n = (n + 3) / 4;
        }
        func_00153C10(1, n);
        n = q->x6 * 3 / 2;
        arg0->x4 -= n;
        func_00152ED8(1);
        if (arg0->x4 <= 0) {
            return 2;
        }
if (func_00152BC8(1) < 0xF && btFlagGet((char *) &arg0->x8, 0)) {
return 1;
}
p = (short *) (q + 1);
    }
    return 1;
}

int func_battle_01F2BA28(short *p)
{
    BtKaworuInfo *info;
    HHScene *ptr;
    short *ptr2;
    short n;
    int *ptr3;
    int n2;
    int i;
    int n6;
    int n4;
    int n5;

    ptr2 = p;
    n4 = 1;
    n5 = 0;
    func_00161070();
    ptr3 = D_battle_01F61188;
    for (i = 0; i < 4; i += 1) {
        n = *ptr2;
        if (n != 0) {
            n4 = 0;
            info = func_battle_01F2BB90((int) n);
            if (info->xA != 0) {
                n5 = 1;
                func_00161198(*ptr3, (int) *ptr2, (char *) info->x0);
            }
        }
        ptr3 += 1;
        ptr2 += 1;
    }
    n6 = -1;
    if (n4 == 0) {
        n6 = -2;
        if (n5 != 0) {
            n6 = func_00161348();
        }
    }
    func_001614C8();
    ptr = func_00139138();
    n2 = ptr->x14;
    func_00139178(ptr, 0);
    hhTaskSleep(8U);
    func_00139178(ptr, n2);
    return n6;
}

void func_battle_01F2BB20(BtKaworu *kaworu, int b)
{
    Event ev;
    int out[8];
    int arg[20];
    kaworu->xC = b;
    func_001BD148(&ev, 0, 0x74);
    func_001BD148(arg, 0, 0x4C);
    ev.x0 = 4;
    ev.x4 = b;
    *(int **) &ev.xC = arg;
    func_battle_01F58F68(&ev, out);
}

struct Kw { int x[5]; };
BtKaworuInfo *func_battle_01F2BB90(int arg0)
{
    if (arg0 <= 0) {
        func_001051D0("btkaworu.c", 0x1BB, "idx>=1");
    }
    if (arg0 >= 0x2E) {
        func_001051D0("btkaworu.c", 0x1BC, "idx<=Arraysize(imtbl)");
    }
    return (BtKaworuInfo *) &((struct Kw *) D_battle_01F60E00)[arg0 - 1];
}

int func_battle_01F2BC10(BtKaworu *kaworu)
{
    return kaworu->x4;
}

void func_battle_01F2BC18(void)
{
    int n;

    n = 0;
loop1:
    n = func_0015B628((char **) D_battle_01F61198, 0x4000, 0x4000, n);
    switch (n) {
    case 0:
        func_battle_01F2BC88();
        goto loop1;
    case 1:
        func_battle_01F2BE40();
        goto loop1;
    default:
        return;
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F588);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkaworu", D_battle_01F6F598);

void func_battle_01F2BC88(void)
{
    int *m = (int *) func_battle_01F2B508();
    void *t = hhTaskMake(func_battle_01F2BD68, 0xA);
    while (1) {
        if (m[4] == 3) {
            func_battle_01F2B5D0((void *) m);
        }
        switch (func_battle_01F2B690((void *) m)) {
        case 0:
            break;
        case 1:
            func_battle_01F41F58("首チョンパ");
            goto end;
        case 2:
            func_battle_01F41F58("和解しました");
            goto end;
        }
    }
end:
    hhTaskKill(t);
    func_battle_01F2B538((int) m);
}

struct Tab { int x0, x4; char flag[4]; int xC, x10, x14; };
void func_battle_01F2BD68(void)
{
    int a;
    struct Tab *t = (struct Tab *) D_battle_01F79FA8;
    while (1) {
        hhTaskTrans();
        func_001137C8(2, 2, "COUNT:%d-%d IM:%d", t->x10, t->x14, t->xC);
        func_001137C8(2, 3, btFlagGet(t->flag, 0) ? "TERMINAL DOGUMA" : "CENTRAL DOGUMA");
        a = func_00152BC8(1);
        func_001137C8(2, 4, "Shinji AT:%d,DIV:%d", a, func_00153A88(1));
        func_001137C8(2, 5, "Kaworu WILL:%d", t->x4);
    }
}

void func_battle_01F2BE40(void)
{
    BtKaworu kaworu[1];
    int n;
    int n2;
    int i;
    int n3;

    n3 = 0;
    n = func_0014DAB0(0x4000, 0x4000, 3, 8, -1);
    for (i = 1; i < 0x3A; i += 1) {
        func_0014DD50(n, "%s", func_001527C8(i));
    }
loop_2:
    n3 = func_0014DDF8(n, n3);
    if (n3 >= 0) {
        func_0014E4A0(n);
        func_battle_01F2BB20(kaworu, n3 + 1);
        func_0014E438(n);
        goto loop_2;
    }
    func_0014DC50(n);
}
