#include "common.h"
#include "fmmap.h"

extern int D_free_01F8E8B0[][2], D_free_01FE9EE8[];
extern int D_free_01F8E798[][2];
extern struct {
    int cid, x4;
    int sprites[33];
    int sash;
    int face;
} D_free_01FE9E40;

#ifdef NON_MATCHING /* Register allocation and scheduling differ. */
void func_free_01F76380(int source, int part, int index)
{
    int *sprite = &D_free_01FE9E40.sprites[index];
    *sprite = func_0014BB88(D_free_01FE9E40.sprites[source], part, D_free_01F8E798[index][0], D_free_01F8E798[index][1], 48);
    func_0014B410(*sprite);
    func_0014B6C8(*sprite, 0);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/f2status", func_free_01F76380);
#endif

#ifdef NON_MATCHING /* Register allocation and scheduling differ. */
void func_free_01F76400(int index, const char *text)
{
    int *label;
    label = &D_free_01FE9EE8[index];
    *label = func_0014CFB0(D_free_01F8E8B0[index][0], D_free_01F8E8B0[index][1], 12, 1, -1);
    func_0014D1F8(*label, text);
    func_0014D358(*label, 0);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/f2status", func_free_01F76400);
#endif

INCLUDE_ASM("asm/prog/free/nonmatchings/f2status", func_free_01F76480);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2status", func_free_01F76570);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5318);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5330);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5340);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5358);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5370);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5380);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5398);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB53A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB53B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB53C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB53E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB53F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5408);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5418);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5430);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5448);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5458);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5468);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5488);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5498);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB54B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB54D0);

void func_free_01F76628(void)
{
    char name[16];
    func_001BE248(name, "stface%02d", D_free_01FE9E40.cid);
    D_free_01FE9E40.face = func_0014B898(name, D_free_01F8E798[34][0], D_free_01F8E798[34][1], 48);
    func_0014B410(D_free_01FE9E40.face);
    func_0014B6C8(D_free_01FE9E40.face, 0);
}

void func_free_01F76698(int skill, int index)
{
    char text[16];
    int i;
    func_001BE248(text, "%02d", func_0014FBD0(func_00165A38(D_free_01FE9E40.cid, skill), 0, 99));
    for (i = 0; i < 2; i++)
        func_free_01F76380(1, text[i] - 34, index + i);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2status", func_free_01F76728);

void func_free_01F767E0(void)
{
    char name[16];

    func_001BE248(name, "sash%02d", D_free_01FE9E40.cid);
    D_free_01FE9E40.sash = func_0014B898(name, D_free_01F8E798[33][0], D_free_01F8E798[33][1], 48);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2status", func_free_01F76838);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2status", func_free_01F769F0);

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

INCLUDE_ASM("asm/prog/free/nonmatchings/f2status", func_free_01F76B00);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2status", func_free_01F76C08);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2status", func_free_01F76D40);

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
