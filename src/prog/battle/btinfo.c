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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2D898);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2D938);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btinfo", D_battle_01F6FAB8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2DAC8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2DB68);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2DC10);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2DD10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btinfo", D_battle_01F6FAE8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2DE18);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2E9B0);

void *func_battle_01F2E9D8(int a, char *buf)
{
    if (a == 0) {
        return D_battle_01F6FB60;
    }
    func_001BE248(buf, D_battle_01F6FAB8, func_001527C8(func_battle_01F40A50(a)->x4));
    return buf;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2EA30);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2EAA8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2EB68);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2EBE8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2EC80);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2ED70);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btinfo", func_battle_01F2EEA0);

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
        func_0014DD50(n2, D_battle_01F6FAB8, func_battle_01F41710(n));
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
