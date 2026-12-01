#include "common.h"

INCLUDE_ASM("asm/nonmatchings/cpget", func_00152DE0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00152E50);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00152E68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00152E90);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00152EB0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00152ED8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153010);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153148);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001538F0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153918);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153A88);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153B50);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153BA0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153BF0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153C10);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153C40);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153C98);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153CC8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153D80);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153F60);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00154850);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00154DA8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00155680);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001556E0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001557B0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00155820);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00155870);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001558E8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00155940);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001559A0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00155A28);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00155A78);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00155AD0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00155AE0);

typedef struct { int v[16]; int next_head; } CpRelRow;   /* 68 bytes; table symbol points at v[0] */
typedef struct { int head; int v[16]; } CpRel;
extern CpRelRow D_00317204[];

void func_00155AF0(int idx, CpRel *out)
{
    int i;
    for (i = 0; i < 16; i++)
        out->v[i] = D_00317204[idx].v[i];
}

void func_00155B38(void) {
}

INCLUDE_ASM("asm/nonmatchings/cpget", func_00155B40);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00155BC0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00155C10);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001560F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156300);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156380);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156420);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001564B8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156560);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001566D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001567F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156900);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001569D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156AB8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156B70);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156C58);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156D88);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156E88);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156E90);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156ED8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156FD8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157140);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_002068F8);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206908);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206930);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206938);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206940);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001571D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157338);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157380);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001573D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157438);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001574C8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001574F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157520);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157548);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001575D0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157688);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001576A8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001576E8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157820);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001579A8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001579C8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157A70);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157B18);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157B40);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157B68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157B90);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157BB8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157BE8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157C48);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157CF8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157D68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157D88);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157E10);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157E30);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157E88);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157EA8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157EE0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157F00);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157F38);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157F58);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158018);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158088);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158108);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158178);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001581A0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001581C0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158250);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001582A8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001582F0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001583A0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001583F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158450);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001584F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158500);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158508);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158510);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158518);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158520);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158550);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001585A8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158600);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158658);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001586B0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001586C8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001586E0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158740);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158770);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001587D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158818);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158858);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001588B0);

extern int func_00166C10(int id);
extern int func_001680F8(int id);

int func_00158928(int unused, int *out)
{
    int id, n = 0;
    for (id = 1; id < 17; id++) {
        if (func_00166C10(id) && func_001680F8(id)) {
            *out++ = id;
            n++;
        }
    }
    return n;
}

INCLUDE_ASM("asm/nonmatchings/cpget", func_001589A0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001589E0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158A68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158AB8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158AF8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158B18);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158B68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158BC8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158C08);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158C68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158CA8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158D50);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158D60);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158E40);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158E68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158EA0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158ED8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158F10);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158F68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158FA8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158FF0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159078);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001590B8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159128);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159180);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001591C0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159230);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206A00);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206A10);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159268);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159340);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206A50);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206A60);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206A80);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159360);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159448);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001594C0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001594D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159518);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159520);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159528);

void func_00159530(void) {
}

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159538);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159560);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159588);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001595B0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159618);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159650);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159668);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159680);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159698);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001596B0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001596C8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001596E0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001596F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001597B8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001597E0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159880);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159898);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001598B8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001598D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001598F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159910);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159930);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159950);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159970);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159988);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001599A8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001599C8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001599E8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159A00);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159A20);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159A40);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159A60);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159A78);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159A98);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159AB8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159AD8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159BA0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159D20);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159D30);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159D40);
