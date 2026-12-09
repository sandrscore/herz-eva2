#include "common.h"

/* unk_209fa0: item names and descriptions (used by the item table's data), the event
 * flag bytes D_0031BF10, and item flags kept in the game flags (func_00164C18). */

extern unsigned char D_0031BF10[0x400];
extern const unsigned char D_001DD490[];
extern int D_001DD3F8[];
extern const unsigned char D_001DD4C8[][17];
extern int D_001DD5F0[7];

extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_00158450(int cid);
extern void func_00164C18(int id, int on);
extern int func_00164CA0(int id);
extern int func_00166B80(int id);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A058);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A078);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A0C8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A0D8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A0F0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A108);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A158);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A170);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A1B8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A1D0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A218);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A228);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A268);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A280);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A2C0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A310);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A320);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A340);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A350);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A368);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A378);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A398);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A3B0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A3D0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A3E8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A428);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A438);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A488);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A498);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A4B8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A4C0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A508);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A518);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A530);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A548);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A588);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A598);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A5B0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A5C8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A600);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A618);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A630);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A650);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A690);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A6A8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A6C0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A6E0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A720);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A730);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A760);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A778);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A7B0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A7C8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A7E8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A7F8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A830);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A840);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A870);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A880);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A8D0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A8E8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A900);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A918);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A950);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A968);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A978);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A9C0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020A9D0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AA00);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AA50);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AA60);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AA80);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AAC8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AAD8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AAE8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AB38);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AB40);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AB68);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020ABC0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020ABD0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020ABF0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AC48);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AC60);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AC78);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020ACA8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020ACB0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020ACD0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020ACE0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020ACF8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AD50);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AD58);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AD70);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020ADA0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020ADA8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020ADC0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AE08);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AE10);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AE18);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AE70);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AE78);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AED0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AEE0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AF00);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AF48);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AF50);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AF88);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AFB0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AFD0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AFE0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020AFF0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B008);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B030);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B048);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B058);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B070);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B098);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B0A8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B0C0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B118);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B120);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B128);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B140);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B150);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B178);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B180);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B190);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B1A8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B1D0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B1E8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B200);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B210);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B238);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B248);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B260);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B2A8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B2B8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B2E0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B338);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B350);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B368);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B380);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B3D0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B3D8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B3E8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B418);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B420);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B448);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B468);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B498);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B4A0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B4C8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B4F8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B500);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B528);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B530);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B558);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B560);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B588);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B598);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B5A8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B5D0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B5F8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B608);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B620);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B648);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B650);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B678);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B688);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B6B0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B6C8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B6F0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B700);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B718);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B740);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B768);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B778);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B790);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B7B8);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B7E0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B7F0);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B808);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B830);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B860);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B870);

INCLUDE_RODATA("asm/nonmatchings/unk_209fa0", D_0020B878);

int func_001653F8(int n)
{
    switch (n) {
    case 11:
        return 0x20;
    case 41:
        return 0x1F;
    case 8:
    case 42:
        return 0x153;
    case 43:
        return 0x154;
    case 9:
    case 44:
        return 0x155;
    case 45:
        return 0x156;
    case 46:
        return 0x157;
    case 10:
    case 47:
        return 0x158;
    case 48:
        return 0x159;
    default:
        return 0x1F;
    }
}

void func_00165470(void)
{
    func_001BD148(D_0031BF10, 0, 0x400);
}

void func_00165498(void)
{
}

/* Flags below 0x100 are whole bytes; the rest are bits. */
void func_001654A0(int id, int v)
{
    if (id < 0x100) {
        D_0031BF10[id] = v;
        return;
    }
    if (v)
        D_0031BF10[id >> 3] |= 1 << (id & 7);
    else
        D_0031BF10[id >> 3] &= ~(1 << (id & 7));
}

int func_00165528(int id)
{
    int m;

    if (id < 0x100)
        return D_0031BF10[id];
    m = 1 << (id & 7);
    return (D_0031BF10[id >> 3] & m) != 0;
}

int func_00165570(int i)
{
    return D_001DD490[i];
}

int func_00165588(int n)
{
    return (unsigned int)(n - 0x3A3) < 0x18;
}

int func_00165598(int a, int b)
{
    return func_00158450(a) == func_00158450(b);
}

int func_001655D8(int i)
{
    return func_00164CA0(i + 0x800);
}

void func_001655F0(int i)
{
    func_00164C18(i + 0x800, 1);
    do { } while (0);
}

void func_00165610(int i)
{
    func_00164C18(i + 0x800, 0);
    do { } while (0);
}

int func_00165630(int i)
{
    int k = D_001DD3F8[i];

    if (k == 0)
        return 0;
    return func_00164CA0(k + 0x8E6);
}

void func_00165670(int i)
{
    int k = D_001DD3F8[i];

    if (k != 0) {
        do {
            func_00164C18(k + 0x8E6, 1);
        } while (0);
    }
}

void func_001656A8(int i)
{
    int k = D_001DD3F8[i];

    if (k != 0) {
        do {
            func_00164C18(k + 0x8E6, 0);
        } while (0);
    }
}

int func_001656E0(int i, int j)
{
    return D_001DD4C8[i][j];
}

int func_00165700(void)
{
    return func_00166B80(2) != 0;
}

void func_00165720(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        if (!func_00165630(D_001DD5F0[i]))
            return;
    }
    func_00164C18(0xA08, 1);
    do { } while (0);
}

/* The next unit's rodata starts 8-aligned. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 8\n# EVA2-ASM-END\n");
