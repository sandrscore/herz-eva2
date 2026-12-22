#include "common.h"
#include "battle.h"

void func_battle_01F2D820(void)
{
    D_battle_01F79FC0 = hhFileArchiveLoad("btl/operat.har");
}

void func_battle_01F2D848(void)
{
    func_00114F88(D_battle_01F79FC0);
}

void func_battle_01F2D868(int a)
{
    if (a != 0) {
        func_00138528(0x3F, 0x80);
        return;
    }
    func_00138838(0x3F);
}

void func_battle_01F2D898(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    func_battle_01F0FD40(env);
    func_battle_01F2D820();
    func_battle_01F2D868(1);
    func_battle_01F10750(env, 0);
    func_battle_01F106E8(env, "%1i攻撃リスト　%2i戻る");
    if (func_battle_01F2D938(unit) == 0) {
        func_battle_01F106E8(env, "%1i戻る　%2i戻る");
        func_battle_01F2DF00(unit);
    }
    func_battle_01F10750(env, 1);
    func_battle_01F2D868(0);
    func_battle_01F2D848();
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2D938);

int func_battle_01F2DAC8(BtUnit *unit)
{
    int n2;

    n2 = func_battle_01F2DEA0(3, 0x2E);
    func_battle_01F2DE18(D_battle_01F61360, n2);
    if (btFlagGet(unit->flag, 12)) {
        func_battle_01F53818((HHObject *) n2, "%s", "装備不可");
    } else {
        func_battle_01F53818((HHObject *) n2, "%s", func_battle_01F41710(unit->x40));
    }
    return n2;
}

int func_battle_01F2DB68(BtUnit *unit)
{
    int n2;

    n2 = func_battle_01F2DEA0(2, 0x30);
    func_battle_01F2DE18(D_battle_01F61370, n2);
    func_battle_01F53818((HHObject *) n2, "%s", func_001527C8((int) (((unit->x48 * 12.5f) / 0.1f) * 60.0f)));
    return n2;
}

int func_battle_01F2DC10(BtUnit *unit)
{
    int n3;

    n3 = func_battle_01F2DEA0(1, 0x32);
    func_battle_01F2DE18(D_battle_01F61380, n3);
    func_battle_01F2DE18(D_battle_01F61380 + 1, n3);
    func_battle_01F2DE18(D_battle_01F61380 + 2, n3);
    func_battle_01F2DE18(D_battle_01F61380 + 3, n3);
    func_battle_01F2DE18(D_battle_01F61380 + 4, n3);
    func_battle_01F53818((HHObject *) n3, "%s", func_001527C8((int) unit->x20));
    func_battle_01F53818((HHObject *) n3, "\n%s％", func_001527C8(func_battle_01F37AD0(unit)));
    func_battle_01F53818((HHObject *) n3, "\n%s％", func_001527C8((int) unit->x28));
    func_battle_01F53818((HHObject *) n3, "\n%s％", func_001527C8((int) unit->x24));
    return n3;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2DD10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btinfo", D_battle_01F6FAE8);

HHObject *func_battle_01F2DE18(BtInfoInfo2 *self, int b)
{
    HHObject *n;

    n = func_battle_01F573A0((int) self->x6, self->x0, (int) self->x4);
    n->pos[0] = (float) self->x8;
    n->flags |= 0x440000;
    n->pos[1] = (float) self->xA;
    func_battle_01F59368(n, (HHObject *) b);
    return n;
}

int func_battle_01F2DEA0(int a, int b)
{
    HHObject *obj;

    obj = func_battle_01F534B8((BtInfoInfo11 *) ((char *) D_battle_01F61288 + (a * 0x14)), b);
    func_battle_01F53888(obj, 1);
    func_battle_01F538B8(obj, -0x10, 0x1E);
    return (int) obj;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btinfo", jtbl_battle_01F6FAF0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btinfo", D_battle_01F6FB08);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2DF00);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2DFD0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2E000);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2E128);

int func_battle_01F2E1F8(int *p)
{
    int n3;
    int n2;

    n2 = *p * func_00147C90();
    D_battle_01F61288->x58 = n2 + 8;
    D_battle_01F61288->x56 = n2 + 0x1A;
    n3 = func_battle_01F2DEA0(4, 0x32);
    func_battle_01F2DE18(D_battle_01F61420, n3);
    return n3;
}

int func_battle_01F2E260(int a, int b)
{
    int n2;

    n2 = func_battle_01F2DEA0(5, 0x34);
    func_battle_01F2DE18(D_battle_01F61430, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 1, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 2, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 3, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 4, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 5, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 6, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 7, n2);
    func_battle_01F2E328(n2, a, b);
    return n2;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btinfo", D_battle_01F6FB28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btinfo", D_battle_01F6FB30);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2E328);

void *func_battle_01F2E458(int a, int b, int c)
{
    if (a == 0) {
        return "";
    }
    return func_battle_01F2E4B8(func_battle_01F41358(a), (unsigned char *) b, c);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2E4B8);

int func_battle_01F2E660(char *buf, int b)
{
    int n;
    char *ptr;

    n = b;
    ptr = buf;
    if (n > 0) {
        do {
            n -= 1;
            *ptr = -0x60;
            ptr += 1;
        } while (n > 0);
    }
    return (int) ptr;
}

int func_battle_01F2E698(int a)
{
    int n;
    int n3;

    n = a & 0xFF;
    n3 = 0;
    if (((unsigned int) (n - 0x81) < 0x1FU) || (n >= 0xE0)) {
        n3 = 1;
    }
    return n3;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btinfo", D_battle_01F6FB60);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2E6C8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2E7A8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2E8C0);

int func_battle_01F2E9B0(BtInfoInfo6 *self)
{
    int r;
    r = 0;
    if (self->x20 & 3) {
        r |= 1;
    }
    if (self->x20 & 0xC) {
        r |= 4;
    }
    if (self->x20 & 0x30) {
        r |= 0x10;
    }
    return r;
}

void *func_battle_01F2E9D8(int a, char *buf)
{
    if (a == 0) {
        return D_battle_01F6FB60;
    }
    func_001BE248(buf, "%s", func_001527C8(func_battle_01F40A50(a)->x4));
    return buf;
}

char *func_battle_01F2EA30(int a, char *buf, int c)
{
    int n;
    if (a == 0) {
none:
        return D_battle_01F6FB60;
    }
    n = func_battle_01F40A50(a)->x16;
    if (n <= 0) {
        goto none;
    }
    func_001BE248(buf, "%s", func_001527C8((c >= 0) ? c : n));
    return buf;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2EAA8);

void func_battle_01F2EB68(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    func_battle_01F0FD40(env);
    func_battle_01F2D820();
    func_battle_01F2D868(1);
    func_battle_01F10750(env, 0);
    func_battle_01F106E8(env, "%1i戻る %2i戻る");
    func_battle_01F2EBE8(unit->x40);
    func_battle_01F10750(env, 1);
    func_battle_01F2D868(0);
    func_battle_01F2D848();
}

int func_battle_01F2EBE8(int a)
{
    int buf[2];
    buf[0] = func_battle_01F2ED70(a);
    buf[1] = func_battle_01F2EDD8(a);
    func_battle_01F2EC80(buf);
    while (1) {
        hhTaskTrans();
        if (func_battle_01F3E848() != 0) {
            func_0010FBB0(0x4F);
            break;
        }
        if (func_battle_01F3E918() != 0) {
            func_0010FBB0(0x3D);
            break;
        }
    }
    func_battle_01F53528((HHObject *) buf[0]);
    func_battle_01F53528((HHObject *) buf[1]);
    return 1;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2EC80);

int func_battle_01F2ED70(int a)
{
    int n2;

    n2 = func_battle_01F2DEA0(6, 0x32);
    func_battle_01F2DE18(D_battle_01F61498, n2);
    func_battle_01F53818((HHObject *) n2, "%s", func_battle_01F41710(a));
    return n2;
}

int func_battle_01F2EDD8(int a)
{
    int n2;

    n2 = func_battle_01F2DEA0(7, 0x34);
    func_battle_01F2DE18(D_battle_01F614A8, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 1, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 2, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 3, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 4, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 5, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 6, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 7, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 8, n2);
    func_battle_01F2EEA0(n2, a);
    return n2;
}

void func_battle_01F2EEA0(int a, int b)
{
    char buf[128];
    int n2;

    n2 = func_battle_01F41628(b);
    func_battle_01F53818((HHObject *) a, D_battle_01F6FB28, func_battle_01F2E6C8(n2, buf));
    func_battle_01F53818((HHObject *) a, D_battle_01F6FB30, func_battle_01F2E7A8(n2, buf));
    func_battle_01F53818((HHObject *) a, D_battle_01F6FB30, func_battle_01F2E8C0(n2, (int) buf));
    func_battle_01F53818((HHObject *) a, D_battle_01F6FB30, func_battle_01F2E9D8(n2, buf));
    func_battle_01F53818((HHObject *) a, D_battle_01F6FB30, func_battle_01F2EA30(n2, buf, -1));
    func_battle_01F53818((HHObject *) a, D_battle_01F6FB30, func_battle_01F2EAA8(n2, buf));
    func_battle_01F53818((HHObject *) a, D_battle_01F6FB30, func_battle_01F2EFF0(b, buf));
    func_battle_01F53818((HHObject *) a, "\n");
    func_battle_01F53818((HHObject *) a, D_battle_01F6FB30, func_battle_01F2F088(b, (int) buf, 0x80));
}

void *func_battle_01F2EFF0(int a, char *buf)
{
    float val;
    char *n;

    if (a == 0) {
        return D_battle_01F6FB60;
    }
    val = func_battle_01F415A0(a)->x10;
    n = "影響無し";
    if (!(val >= 1.0f)) {
        func_001BE248(buf, "%s／５", func_001527C8((int) ((val + 0.1f) * 5.0f)));
        n = buf;
    }
    return n;
}

void *func_battle_01F2F088(int a, int b, int c)
{
    if (a == 0) {
        return "";
    }
    return func_battle_01F2E4B8(func_battle_01F41650(a), (unsigned char *) b, c);
}

void func_battle_01F2F0E8(void)
{
    int n;
    int n2;
    int i;
    int n3;

    n3 = 0;
    func_battle_01F2D820();
    n2 = func_0014DAB0(0x4000, 0x4000, 0xA, 8, -1);
    for (i = 0; i < 9; i += 1) {
        n = D_battle_01F61518[i];
        func_0014DD50(n2, "%s", func_battle_01F41710(n));
    }
loop_2:
    n3 = func_0014DDF8(n2, n3);
    if (n3 >= 0) {
        func_0014E4A0(n2);
        func_battle_01F2EBE8(D_battle_01F61518[n3]);
        func_0014E438(n2);
        goto loop_2;
    }
    func_0014DC50(n2);
    func_battle_01F2D848();
}

int func_battle_01F2F1D8(BtInfoInfo8 *self, int b, BtInfoInfo *info)
{
    int n2;

    func_battle_01F2D868(1);
    func_battle_01F10750(D_battle_01F63440, 0);
    n2 = func_battle_01F2F260(self, b, info);
    func_battle_01F10750(D_battle_01F63440, 1);
    func_battle_01F2D868(0);
    return n2;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2F260);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2F380);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2F3A8);

int func_battle_01F2F478(BtInfoInfo8 *self)
{
    int n3;
    int n2;

    n2 = self->x0 * func_00147C90();
    D_battle_01F61288->xA8 = n2 + 8;
    D_battle_01F61288->xA6 = n2 + 0x1A;
    n3 = func_battle_01F2DEA0(8, 0x32);
    func_battle_01F2DE18(D_battle_01F61540, n3);
    return n3;
}
