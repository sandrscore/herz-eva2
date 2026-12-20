#include "common.h"
#include "fmmap.h"
#include "fvmenu.h"

extern void func_free_01F75118(void);
extern struct {
    int x0[11], state, enabled, frame;
} D_free_01FE9DA0;
extern int D_free_01F8E798[][2];

extern int D_free_01FE9DD0, D_free_01FE9E3C;

extern struct {
    int cid, x4;
    int sprites[33];
    int sash;
    int face;
} D_free_01FE9E40;

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F749E8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F74A40);

void func_free_01F74AE8(int enabled)
{
    D_free_01FE9DD0 = enabled;
}

int func_free_01F74AF8(void)
{
    return D_free_01FE9DD0;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F74B08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4DC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4DD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4DE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4DF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4EA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4EB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4EC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4ED8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4EE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4EF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F90);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F74C20);

void func_free_01F74F80(void)
{
    D_free_01FE9DA0.frame++;
    func_free_01F75118();
    if (D_free_01FE9DA0.frame >= 15)
        D_free_01FE9DA0.state = 3;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F74FD0);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F75068);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F75118);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F75288);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F75398);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F754C8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F75540);

void func_free_01F755D0(int enabled)
{
    D_free_01FE9E3C = enabled;
}

int func_free_01F755E0(void)
{
    return D_free_01FE9E3C;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F755F0);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F75688);

void func_free_01F757C0(MenuNotice *notice)
{
    if (func_free_01F75C90(func_00159D20(), notice->id)) {
        if (++notice->frame >= 12) {
            notice->frame = 12;
            notice->state = 3;
        }
    } else {
        notice->state = 4;
    }
}

void func_free_01F75828(MenuNotice *notice)
{
    if (!func_free_01F75C90(func_00159D20(), notice->id)) {
        notice->frame = 12;
        notice->state = 4;
    }
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F75870);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F758F0);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F759C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4FA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4FB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4FC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4FC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4FD0);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F75AC8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F75C90);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F75E28);

static inline void show_at_requirement(void)
{
    char text[64];

    func_free_01F4AEC0();
    func_001507C8(text, "ΑΤを%D以上に上げてください。", func_free_01F401F8());
    func_0014FC38(text);
    func_free_01F4AEF0();
}

void func_free_01F75EB0(void)
{
    show_at_requirement();
    return;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F75EF8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", fv2dTitleBack_main);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F762E8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F76380);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F76400);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F76480);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F76570);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5318);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5330);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5340);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5358);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5370);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5380);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5398);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB53A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB53B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB53C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB53E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB53F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5408);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5418);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5430);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5448);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5458);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5468);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5488);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB5498);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB54B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB54D0);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F76628);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F76698);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F76728);

void func_free_01F767E0(void)
{
    char name[16];

    func_001BE248(name, "sash%02d", D_free_01FE9E40.cid);
    D_free_01FE9E40.sash = func_0014B898(name, D_free_01F8E798[33][0], D_free_01F8E798[33][1], 48);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F76838);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F769F0);

void func_free_01F76AA8(void)
{
    func_0016A3D8(D_free_01FE9E40.sash, 1, 2, D_free_01FE9E40.sprites[0], 48);
    func_0016A9D8();
}

void func_free_01F76AE0(void)
{
    func_0016AA48();
    func_0016A4C8();
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F76B00);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F76C08);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F76D40);

void func_free_01F76E90(void)
{
    func_free_01F73028(D_free_01FE9E40.cid, 70, 60, 48);
    func_free_01F72E68(D_free_01FE9E40.cid, 0);
    func_free_01F76838();
    func_free_01F76AA8();
    func_free_01F76B00();
    func_free_01F76C08();
}

void func_free_01F76EF0(void)
{
    func_free_01F76D40();
    func_free_01F76AE0();
    func_free_01F769F0();
    func_free_01F73040(D_free_01FE9E40.cid);
}

void func_free_01F76F28(void)
{
    D_free_01FE9E40.cid = func_00159D20();
    func_free_01F76E90();
    func_001433A8("%s:(%d)\n", "f2status.c", 737);
    do {
        hhTaskTrans();
    } while (!(D_00215804 & 0xFF));
    func_free_01F76EF0();
}
