#include "common.h"
#include "battle.h"

void func_battle_01F33068(BtUnit *unit, int b)
{
    func_battle_01F33090(unit, (BtNpcevaInfo *) b);
    func_battle_01F329C8(unit->xA8);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btnpceva", D_battle_01F70998);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btnpceva", D_battle_01F709A8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F33090);

void func_battle_01F33360(int a, BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    if (env->x0 != 2) {
        return;
    }
    if (func_battle_01F333F8((BtNpcevaInfo2 *) a) == 0) {
        return;
    }
    func_battle_01F58910();
    if (func_battle_01F44AF0() != 0) {
        func_battle_01F1B9B8(unit, env);
        return;
    }
    func_battle_01F1BB30(unit, env);
    func_battle_01F102F0(env);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F333F8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F33428);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F33548);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F33650);

void func_battle_01F337A0(BtNpcevaInfo3 *self)
{
    func_battle_01F37288(self->x0, self->x44);
}

void func_battle_01F337C0(BtNpc *npc)
{
    BtUnit *u = npc->x0;
    int r;
    switch (npc->x6C) {
    default:
    case 0:
        if (npc->xC8 != 3 || func_battle_01F40318(&npc->xD0, (BtPos *) &npc->x50) >= 0.8f) {
            func_battle_01F338C0(npc);
        }
        npc->x6C = 1;
    case 1:
        r = func_battle_01F338D0(npc, (BtPos *) &npc->x50);
        if (r != 0 && r != 4) {
            func_battle_01F32840(npc);
            return;
        }
        if (func_battle_01F40318(&u->x60, (BtPos *) &npc->x50) < 0.1f) {
            func_battle_01F1E510((int) npc->x0);
            func_battle_01F32840(npc);
        }
        break;
    }
}

void func_battle_01F338C0(BtNpc *npc)
{
    npc->xC8 = 1;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F338D0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F33A60);

int func_battle_01F33BB0(BtNpc *npc, int b, int c)
{
    BtPos pos;
    BtPos *pos2;
    BtUnit *unit;
    int n;
    int n3;

    unit = npc->x0;
    pos2 = &unit->x60;
    n = func_battle_01F40440(pos2, (BtPos *) b);
    if (c != 0) {
        n = (0x8000 - n) & 0xFFFF;
    }
    pos = unit->x60;
    n3 = func_battle_01F33C70(npc, n);
    if ((n3 == 0) && (func_battle_01F40318(&pos, pos2) < (unit->x48 * 0.5f))) {
        n3 = 4;
    }
    return n3;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F33C70);

void func_battle_01F33E98(BtNpc *npc)
{
    int mode;
    if (btFlagGet(npc->x0->flag, 9)) {
        goto back;
    }
    if (func_battle_01F33F78(npc) != 0) {
        if (func_battle_01F34018(npc) != 0) {
            goto back;
        }
        if (func_battle_01F342C0(npc) != 0) {
            goto attack;
        }
        goto other;
    }
    if (func_battle_01F342C0(npc) != 0) {
        goto attack;
    }
    if (func_battle_01F34018(npc) == 0) {
        goto other;
    }
back:
    func_battle_01F3BE18(npc->x0);
    func_battle_01F1EA90((int) npc->x0);
    mode = 2;
    goto set;
attack:
    func_battle_01F3BE18(npc->x0);
    func_battle_01F1EA90((int) npc->x0);
    mode = 1;
set:
    npc->x64 = mode;
    npc->x6C = 0;
    return;
other:
    if (func_battle_01F352A8(npc) != 0) {
        goto back;
    }
}

int func_battle_01F33F78(BtNpc *npc)
{
    BtUnit *u = npc->x0;
    BtUnit *t = u->xAC->xA4;
    float d;
    float e;
    if (t != NULL) {
        d = func_battle_01F40318(npc->x3C, &t->x60);
        e = func_battle_01F40318(&u->x60, &t->x60);
        return d + 0.4f < e;
    }
    return npc->x70 <= npc->x3C->z;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F34018);

void func_battle_01F34140(int a2, float *p, float *p2, float *p3)
{
    float dx = p[0] - p2[0];
    float dz = p[2] - p2[2];
    float a;
    *p3 = sqrtf(dx * dx + dz * dz);
    a = atan2f(dz, dx);
    sceVu0UnitMatrix((float (*)[4]) a2);
    sceVu0RotMatrixY((float (*)[4]) a2, (float (*)[4]) a2, a);
}

int func_battle_01F341E8(int a, int b, int c, int d2)
{
    float v[4];
    float d, dx, dz;
    dx = ((float *) b)[0] - ((float *) c)[0];
    dz = ((float *) b)[2] - ((float *) c)[2];
    v[0] = dx;
    v[2] = dz;
    d = sqrtf(dx * dx + dz * dz);
    if (d < *(float *) d2) {
        sceVu0ApplyMatrix(v, (float (*)[4]) a, v);
        if (v[2] * v[2] * 10.0f <= v[0]) {
            *(float *) d2 = d;
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F342C0);

void func_battle_01F34400(BtNpc *npc)
{
    int n;

    n = npc->x44;
    func_battle_01F33C70(npc, (!(((n - npc->x38->x70) & 0xFFFF) > 0x7FFF)) ? (n + 0x4000) : (n - 0x4000));
}

void func_battle_01F34440(BtNpcevaInfo6 *self, BtUnit *unit)
{
    int a;
    if (self->x40 < 0.128f) {
        func_battle_01F37288(self->x0, self->x44);
        return;
    }
    if (((self->x44 - *(int *) ((char *) unit + 0x70)) & 0xFFFF) < 0x8000) {
        a = *(int *) ((char *) unit + 0x70) + *(int *) ((char *) unit + 0x50);
    } else {
        a = *(int *) ((char *) unit + 0x70) - *(int *) ((char *) unit + 0x50);
    }
    func_battle_01F33C70((BtNpc *) self, a);
}

void func_battle_01F344B8(BtNpc *npc, BtNpcevaInfo7 *self)
{
    int p = self->x74 ? self->x74 : self->x78;
    if (*(float *) ((char *) p + 0x4) <= npc->x40) {
        func_battle_01F33C70(npc, npc->x44);
    } else {
        func_battle_01F37288((BtUnit *) self, npc->x44);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F34508);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F345C8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F34668);

void func_battle_01F347D0(BtNpc *npc)
{
    BtUnit *u = (BtUnit *) npc->x84;
    if (!btFlagGet(u->flag, 2) || func_battle_01F3DF90(u) != 0) {
        npc->x64 = 0;
        return;
    }
    switch (npc->x6C) {
    case 0:
    default:
        if (func_battle_01F33BB0(npc, (int) &u->x60, 0) != 0) {
            *(BtPos *) &npc->x90 = u->x60;
            func_battle_01F15678((void *) &npc->x90, &u->xAC->x60, 1);
            func_battle_01F338C0(npc);
            npc->x6C = 1;
        }
        break;
    case 1:
        if (func_battle_01F338D0(npc, (void *) &npc->x90) != 0) {
            npc->x6C = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F348B8);

int func_battle_01F34A10(BtUnitstInfo2 *self, BtNpcevaInfo *info)
{
    if (!((func_battle_01F34B30(self->x0) == 0) && (func_battle_01F323E0(self) != 0) && (func_battle_01F0FCC0(info) != 0))) {
    } else {
        func_battle_01F1A458((BtImInfo4 *) self->x0);
    }
}

int func_battle_01F34A78(BtNpc *npc)
{
    if (func_battle_01F34B30((int) npc->x0) != 0) {
    } else {
        func_battle_01F34B38(npc);
    }
}

void func_battle_01F34AB0(BtNpc *npc)
{
    BtPos *pos;

    if (func_battle_01F34B38(npc) == 0) {
        pos = npc->x3C;
        npc->x50 = pos->x;
        npc->x58 = pos->z;
        func_battle_01F337C0(npc);
    }
}

void func_battle_01F34B00(int a)
{
    func_battle_01F33428((BtNpc *) a);
}

void func_battle_01F34B18(int a)
{
    func_battle_01F33548((BtNpcevaInfo2 *) a);
}

int func_battle_01F34B30(int a)
{
    return 0;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F34B38);

void func_battle_01F34BC8(int a, int b, int c)
{
    if (c != 0x2C) {
        func_battle_01F3B8D0((BtUnit *) a, (BtEnv *) b, c);
    }
}

int func_battle_01F34BF8(BtPos *pos, BtUnit *unit)
{
    float val;
    float val2;
    int n2;

    val = pos->x - *(float *)&unit->x0;
    val2 = pos->z - *(float *)&unit->x8;
    n2 = 1;
    if (!(((val * val) + (val2 * val2)) < 0.009999999f)) {
        n2 = 0;
    }
    return n2;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F34C40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btnpceva", D_battle_01F70A44);

void func_battle_01F34E80(void)
{
    char mtx[64];
    float len;
    BtUnit *a = D_battle_01F63440->x9C;
    BtUnit *b = D_battle_01F63440->xC0;
    BtPos *p;
    BtPos *q;
    if (a == NULL) {
        a = D_battle_01F63440->xB0;
    }
    p = &b->x60;
    q = &a->x60;
    func_battle_01F34140((int) mtx, (int) p, (int) q, (int) &len);
    func_battle_01F34C40((int) mtx, (BtUnit *) p, (BtUnit *) q);
}

void func_battle_01F34EE8(void)
{
    int i = func_0015B4F8((GmMenuItem *) D_battle_01F61640, 7, 0x4000, 0x4000, 0);
    if (i >= 0) {
        if (D_battle_01F61640[i].x4 != NULL) {
            D_battle_01F61640[i].x4();
        }
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btnpceva", D_battle_01F70A48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btnpceva", D_battle_01F70A58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btnpceva", D_battle_01F70A68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btnpceva", D_battle_01F70A78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btnpceva", D_battle_01F70A88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btnpceva", D_battle_01F70A98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btnpceva", D_battle_01F70AA8);

void func_battle_01F34F48(int a, int b, int c, int d, int e, int f, int g, int h)
{
    BtUnit *l[12];
    BtUnit *u = func_battle_01F425D8(0x4000, 0x4000, D_battle_01F63440);
    BtUnitWork *w;
    int i, n;
    if (u == NULL) {
        return;
    }
    w = u->xA8;
    n = func_battle_01F3AFD0(D_battle_01F63440->x118, &u->x60, (int) l, 10);
    ((int *) w)[33] = 0;
    for (i = 0; i < n; i++) {
        if (func_battle_01F3DF90(l[i]) == 0) {
            ((int *) w)[33] = (int) l[i];
            break;
        }
    }
    if (((int *) w)[33] != 0) {
        func_battle_01F3BE98(u);
        ((int *) w)[25] = 1;
        ((int *) w)[27] = 0;
        func_battle_01F41F58("%sをact_powerにしました", func_battle_01F566B0(u->x4));
    } else {
        func_battle_01F41F58("空きの電源ビルがない");
    }
}

void func_battle_01F35040(int a, int b, int c, int d, int e, int f, int g, int h)
{
    BtUnit *l[12];
    BtUnit *u = func_battle_01F425D8(0x4000, 0x4000, D_battle_01F63440);
    BtUnitWork *w;
    int i, n;
    if (u == NULL) {
        return;
    }
    w = u->xA8;
    n = func_battle_01F3AFF8(D_battle_01F63440->x118, &u->x60, (int) l, 10);
    ((int *) w)[40] = 0;
    for (i = 0; i < n; i++) {
        if (func_battle_01F3DFA8(l[i]) == 0) {
            ((int *) w)[40] = (int) l[i];
            break;
        }
    }
    if (((int *) w)[40] != 0) {
        func_battle_01F3BFE0(u);
        ((int *) w)[25] = 3;
        ((int *) w)[27] = 0;
        func_battle_01F41F58("%sをact_weaponにしました", func_battle_01F566B0(u->x4));
    } else {
        func_battle_01F41F58("空でない武器庫ビルがない");
    }
}

void func_battle_01F35138(int a, int b, int c, int d, int e, int f, int g, int h)
{
    BtUnit *u = func_battle_01F425D8(0x4000, 0x4000, D_battle_01F63440);
    if (u != NULL) {
        *(int *) ((char *) u->xA8 + 0x64) = 2;
        *(int *) ((char *) u->xA8 + 0x6C) = 0;
        func_battle_01F41F58("%sをact_attackにしました", func_battle_01F566B0(u->x4));
    }
}

void func_battle_01F351A8(int a)
{
    BtUnit *u = func_battle_01F425D8(0x4000, 0x4000, D_battle_01F63440);
    if (u != NULL) {
        BtNpc *n = u->xA8;
        n->x64 = 0;
        n->x6C = 0;
        n->x68 = a;
        func_battle_01F41F58("%sを%sにしました", func_battle_01F566B0(u->x4), func_battle_01F56960(a));
    }
}

void func_battle_01F35248(void)
{
    func_battle_01F351A8(2);
}

void func_battle_01F35260(void)
{
    func_battle_01F351A8(3);
}

void func_battle_01F35278(void)
{
    func_battle_01F351A8(5);
}

void func_battle_01F35290(void)
{
    func_battle_01F351A8(4);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpceva", func_battle_01F352A8);
