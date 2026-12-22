#include "common.h"
#include "battle.h"

int func_battle_01F321F0(BtUnitWork *uw)
{
    int n;

    n = uw->x9C;
    if (n == 0) {
        uw->x9C = uw->x94->x4;
        return 1;
    }
    uw->x9C = n - 1;
    return 0;
}

struct Dv { char pad[8]; char v[6]; };
int func_battle_01F32228(BtUnitWork *arg0)
{
    int i = 0;
    struct Dv *w = (struct Dv *) arg0->x94;
    int r = func_0010CC00(0x20);
    for (i = 0; i < 6; i++) {
        if (r < w->v[i]) {
            break;
        }
        r -= w->v[i];
    }
    return ((int *) &D_battle_01F61620)[i] + func_0010CC00(0x1000) - 0x800;
}

void func_battle_01F322B0(int *p, BtUnit *unit)
{
    p[0] = (int) unit;
    p[14] = 0;
    p[49] = 0;
    func_battle_01F35DD0((BtLaughInfo *) &p[1], unit);
    p[11] = 0;
    p[19] = 0;
    p[18] = 600;
    p[24] = 600;
    p[26] = 0;
    p[25] = 0;
    ((float *) p)[28] = (float) ((int *) unit->xAC)[25] * 0.1f - 5.599999f;
    p[50] = 0;
    p[12] = 0;
    p[57] = (int) func_battle_01F45FD8(0x10);
    func_battle_01F32AB0((BtUnitWork *) p);
}

void func_battle_01F32358(BtUnitWork *uw)
{
    func_battle_01F46010((void *) uw->xE4);
    uw->xE4 = 0;
    func_battle_01F35E20((int) &uw->x4);
}

int func_battle_01F32388(BtUnitstInfo *self)
{
    int n;

    n = self->x48 - 1;
    self->x48 = n;
    if (n == 0) {
        self->x48 = func_0010CC00(0x12C) + 0x258;
        return 1;
    }
    return 0;
}

int func_battle_01F323E0(BtUnitstInfo2 *self)
{
    int n;

    n = self->x60 - 1;
    self->x60 = n;
    if (n == 0) {
        self->x60 = func_0010CC00(0x3C) + 0x258;
        return 1;
    }
    return 0;
}

void func_battle_01F32438(BtNpc *npc, int b, BtPos *pos)
{
    BtEnv *env;
    BtUnit *unit;

    unit = npc->x0;
    env = unit->xAC;
    if (!((func_battle_01F32518(npc, b, pos) != 0) && btFlagGet(unit->flag, 4) && (btFlagGet(unit->flag, 32)))) {
        return;
    }
    func_battle_01F1E348(npc->x0, b, pos);
    if (b == 6) {
        func_battle_01F0F4D8(env, (BtPos *) &npc->x50);
        return;
    }
    func_battle_01F0F4D8(env, NULL);
}

int func_battle_01F32518(BtNpc *npc, int b, BtPos *pos)
{
    int n4;
    int n2;
    int n3;

    n3 = b;
    if (b == 6) {
        npc->x50 = pos->x;
        npc->x58 = pos->z;
        n3 = ((((int) (pos->x / 3.2f) & 0xF) * 0x10) + (((int) (pos->z / 2.7999998f) & 0xF) << 8)) | b;
    }
    n2 = npc->x4C;
    npc->x4C = n3;
    n4 = n2 != n3;
    func_battle_01F32840(npc);
    npc->x68 = b;
    if (n4 == 0) {
        npc->x6C = 0;
    }
    return n4;
}

void func_battle_01F325F0(BtNpc *npc, int b, BtPos *pos)
{
    func_battle_01F32518(npc, b, pos);
    npc->x64 = 0;
    func_battle_01F338C0(npc);
    func_battle_01F1E480(npc->x0, b, pos);
}

void func_battle_01F32648(BtUnitWork *uw)
{
    int *p = (int *) uw;
    p[0x1E] = -1;
    p[0x1D] = 0x80000000;
    p[0x1F] = 0x80000000;
}

int func_battle_01F32660(BtNpc *npc)
{
    int n;
    int n3;

    n3 = npc->x74;
    if (n3 == 0x80000000) {
        n = func_battle_01F3C428(npc->x0, npc->x38, &npc->x78);
        npc->x74 = n;
        n3 = n;
    }
    return n3;
}

int func_battle_01F326A8(BtNpc *npc)
{
    int n;
    int n3;

    n3 = npc->x7C;
    if (n3 == 0x80000000) {
        n = func_battle_01F3C398(npc->x0, npc->x38, &npc->x80);
        npc->x7C = n;
        n3 = n;
    }
    return n3;
}

int func_battle_01F326F0(BtUnitWork *uw, BtEnv *env, int c)
{
    BtUnit *me = uw->x0, *u;
    BtPos *p;
    float d, m;
    int i;
    if (env->xBC == 1) {
        uw->x38 = env->xC0;
        if (c != 0) {
            uw->x3C = &uw->x38->x60;
        } else {
            uw->x3C = func_battle_01F31C78(uw->x38->xA8);
        }
        func_battle_01F40518(&me->x60, uw->x3C, (int *) &uw->x40.y, &uw->x40.x);
    } else {
    uw->x38 = NULL;
    if (env->xBC != 0) {
    m = D_battle_01F70644;
    for (i = 0; i < env->xBC; i++) {
        u = (&env->xC0)[i];
        if (c != 0) {
            p = &u->x60;
        } else {
            p = func_battle_01F31C78(u->xA8);
        }
        d = func_battle_01F40318(&me->x60, p);
        if (d < m) {
            m = d;
            uw->x38 = u;
            uw->x3C = p;
        }
    }
    uw->x40.x = m;
    *(int *) &uw->x40.y = func_battle_01F40440(&me->x60, uw->x3C);
    }
    }
}

void func_battle_01F32840(BtNpc *npc)
{
    int v = npc->x68;
    npc->x68 = 0;
    switch (v & 0xF) {
    case 6:
        if (npc->xC4 != 0) {
            func_battle_01F15A80(npc->xC4);
        }
        break;
    }
}

void func_battle_01F32888(BtNpc *npc, BtPos *pos)
{
    BtUnit *unit;

    unit = npc->x0;
    npc->xD0 = *pos;
    func_battle_01F3FBA8((BtCmapInfo2 *) &unit->xAC->x60, &unit->x60, pos, npc->xE4);
    npc->xE0 = 0;
}

void *func_battle_01F328F0(BtNpc *npc)
{
    BtCmapInfo3 *info;
    BtPos *pos;
    BtPos *pos2;
    BtPos *n2;
    int n;

    info = npc->xE4;
    pos2 = (void *) ((char *) &info[npc->xE0 * 4] + 0x10);
    n2 = pos2;
    if (func_battle_01F40318(pos2, &npc->x0->x60) < 0.009999999f) {
        n = npc->xE0 + 1;
        npc->xE0 = n;
        if (n >= info->x2) {
            pos = &npc->xD0;
            if (func_battle_01F40318(pos2, pos) >= 0.2f) {
                func_battle_01F32888(npc, pos);
            }
        }
        n2 = (void *) ((char *) &info[npc->xE0 * 4] + 0x10);
    }
    return n2;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btunitst", D_battle_01F70644);

void func_battle_01F329C8(BtUnitWork *uw)
{
    char *name = func_0015BD80(uw->x0->x4);
    hhDbgPrintBegin(name);
    func_001137C8(2, 1, name);
    func_001137C8(2, 2, "stat:%s", func_battle_01F568D0(uw->x28));
    func_001137C8(2, 3, "m_cmd:%s m_pos(%g,%g)", func_battle_01F56960(*(int *) &uw->x40.w), *(float *) &uw->x50, *(float *) &uw->x58);
    func_001137C8(2, 4, "a_act:%s", func_battle_01F56A00(*(int *) &uw->x60.y));
    func_00113620();
}

void func_battle_01F32AB0(BtUnitWork *uw)
{
    uw->xF0 = 0;
    uw->xF8 = 0;
}

int func_battle_01F32AC0(BtNpc *npc, BtUnit *unit)
{
    if ((float) (int) func_battle_01F40318(&npc->xF0, &unit->x60) >= 0.1f) {
        npc->xF0 = unit->x60;
        npc->x100 = 0;
        btFlagOff(unit->flag, 45);
        return 0;
    }
    npc->x100 += 1;
    if (btFlagGet(unit->flag, 45)) {
        btFlagOff(unit->flag, 45);
        npc->x100 += 0x4B;
    }
    return npc->x100 >= 0x96;
}

static inline float btCos(int a)
{
    return cosf((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
static inline float btSin(int a)
{
    return func_001B51E8((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
void func_battle_01F32BB0(BtUnit *arg0, BtEnv *arg1)
{
    struct Nw { int x0, x4, ang; float len; BtUnit *x10; } *w;
    BtPos q, *p;
    int a;
    if (D_001DC368 & 0x400) {
        return;
    }
    a = func_battle_01F372D8(arg0);
    if (arg1->xBC == 1) {
        w = (struct Nw *) arg0->xA8;
        w->x10 = arg1->xC0;
        if (a != 0 || func_battle_01F32D58((void *) w, arg0) == 0) {
            p = func_battle_01F31C78(w->x10->xA8);
            if (func_battle_01F40318(&arg0->x60, p) >= w->len) {
                q.x = p->x + w->len * btCos(w->ang);
                q.z = p->z + w->len * btSin(w->ang);
                func_battle_01F37C20(arg0, arg1, func_battle_01F40440(&arg0->x60, &q), 1.0f);
            } else {
                func_battle_01F37288(arg0, func_battle_01F40440(&arg0->x60, p));
            }
        }
    }
}

int func_battle_01F32D58(BtUnitWork *uw, BtUnit *unit)
{
    int dir;
    float len;
    int *a;
    int d;
    func_battle_01F40518(&unit->x60, &((BtUnit *) uw->x10)->x60, &dir, &len);
    d = btAngleDiff(unit->x70, dir);
    a = (int *) uw->x4;
    if (func_battle_01F3FE98((void *) &a[2], d, len) == 0) {
        return 0;
    }
    func_battle_01F372C8(unit, ((short *) a)[8]);
    func_battle_01F30330((BtUnit *) uw->x10, ((short *) a)[10]);
    func_battle_01F38648((int) unit, (int) uw->x10, a[1]);
    return 1;
}

void func_battle_01F32E08(BtUnitstInfo3 *self, BtUnit *unit)
{
    BtInfoInfo6 *info;

    self->x0 = unit;
    self->x8 = func_0010CC00(0x8000);
    info = func_battle_01F40A50(0x29);
    self->x4 = info;
    self->xC = info->xC * 0.9f;
}

void func_battle_01F32E60(void)
{

}
