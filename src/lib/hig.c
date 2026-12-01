/* Sony HiG library (built with ee-gcc 2.9-991111-01); does not use the game common header. */
#include "include_asm.h"

typedef unsigned int u32;

/* HiG data list and packet state (names unknown). */
typedef struct HigPkt { int pad0; int pad1; u32 *pkt; unsigned int room; int pad4[2]; struct HigSub *sub; } HigPkt;
typedef struct HigSub { int first; } HigSub;
typedef struct { u32 w0; } HigTex;
typedef struct { char pad0[16]; unsigned int flags; char pad1[8]; HigTex *tex; int id; } HigEnt; /* 36 bytes */
typedef struct { int pad0; int flag; } HigCfg;

extern HigEnt      *D_00323DC8;    /* entry table */
extern unsigned int D_00323DCC;    /* entry count */
extern HigPkt      *D_00323DD0;    /* current packet */
extern HigPkt       D_00323DD8;    /* static packet */
extern HigCfg       D_001F16A0;
extern int     func_0018DAE8(int err);
extern HigPkt *func_0018C248(HigPkt *p);
extern void    func_0018BF98(HigSub *s, int first);
extern void    func_0018DA08(HigEnt *e);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_00189998);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_001899B0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_001899D0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_001899E8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_00189AC8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_00189C78);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_00189D48);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_00189DD0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_00189DF8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_00189E18);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A020);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A1A0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A280);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A370);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A520);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A530);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A540);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A5D8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A5F0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A660);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A670);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A680);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A6A0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A740);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A788);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A820);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A878);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A8D0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A930);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018A9D8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018AA48);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018AA90);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018AAE8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018AB10);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018AB38);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018AB60);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018AB88);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018ABF8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018AD08);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018AE28);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018AEE8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018AF80);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018AFD8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018B048);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018B0B8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018B0C8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018B180);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018B290);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018B2D8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018B350);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018B360);

void func_0018B488(void)
{
    unsigned int i;
    for (i = 0; i < D_00323DCC; i++)
        if (D_00323DC8[i].flags & 4)
            func_0018DA08(&D_00323DC8[i]);
}

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018B508);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018B630);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002123C8);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212400);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212430);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212458);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212480);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002124A8);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002124D8);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212508);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212540);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212570);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002125A0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002125D0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212608);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212640);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212678);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002126B0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002126E8);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212700);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212740);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212768);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212790);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002127B8);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002127F0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212828);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212858);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212880);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002128B8);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002128E0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212918);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212948);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212978);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002129A0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002129C8);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002129F8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018B758);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018BE50);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018BE70);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018BE78);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018BF88);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018BF98);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C018);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C118);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C188);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C1E8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C248);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C328);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C398);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C410);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C488);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C5B8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C638);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C680);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C6C0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C7C8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C8A0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018C9A0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018CA78);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018CB50);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018CD00);

int func_0018CEC8(int id)
{
    HigTex *tex = 0;
    unsigned int i;
    u32 *p;

    if (D_00323DD0 == 0)
        return func_0018DAE8(3);
    if (D_00323DD0->room < 2) {
        if (D_00323DD0 == &D_00323DD8) {
            func_0018BF98(D_00323DD0->sub, D_00323DD0->sub->first);
        } else if ((D_00323DD0 = func_0018C248(D_00323DD0)) == 0) {
            return func_0018DAE8(0);
        }
    }
    for (i = 0; i < D_00323DCC; i++) {
        if (D_00323DC8[i].id == id) {
            tex = D_00323DC8[i].tex;
            break;
        }
    }
    if (tex == 0)
        return func_0018DAE8(5);
    {
        u32 w = tex->w0 & 0x7fffffff;
        *D_00323DD0->pkt = 0x50000000;
        p = D_00323DD0->pkt;
        p[1] = w;
    }
    D_00323DD0->pkt = p + 4;
    p[2] = D_001F16A0.flag << 31;
    p[3] = D_001F16A0.flag << 31;
    D_00323DD0->room--;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018D030);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018D118);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018D310);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018D3F8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018D548);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018D658);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018D760);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018D938);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018D948);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018D978);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018D9D8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DA00);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DA08);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DA38);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DAE8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DB18);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DB48);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DBD8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DDA8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DE10);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DE58);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DE98);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DED8);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212BB0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212BC0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212BE0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212C00);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DF20);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DF80);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DFB0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018DFC0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018E048);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018E3A0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212C50);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212C80);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018E448);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018E558);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018E6E8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018E808);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018E8A8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018E8F0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018EA88);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018EB40);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018EBF8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018EC28);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018EC68);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018EC78);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018EC88);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018ED18);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212ED0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212ED8);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00212F00);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018EF38);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F0A0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F0D0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F110);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F138);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F160);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F170);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F180);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F1F0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F248);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F3A8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F4D0);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F4E8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F648);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F700);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018F738);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018FA18);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018FC90);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018FCE8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018FD40);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018FE10);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018FEE8);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018FF68);

INCLUDE_ASM("asm/nonmatchings/lib/hig", func_0018FFF0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00213068);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002130A8);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002130E0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00213110);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00213148);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00213168);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00213190);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002131B0);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_002131D8);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00213208);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00213238);

INCLUDE_RODATA("asm/nonmatchings/lib/hig", D_00213268);
