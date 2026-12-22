#include "common.h"
#include "battle.h"

void func_battle_01F33068(BtUnit *unit, int b)
{
    func_battle_01F33090(unit, (BtNpcevaInfo *) b);
    func_battle_01F329C8(unit->xA8);
}

void func_battle_01F33090(BtUnit *unit, BtEnv *env)
{
    BtUnitWork *w = unit->xA8;
    int r;
    if (!btFlagGet(unit->flag, 4) && (D_001DC368 & 0x100)) {
        return;
    }
    func_battle_01F3C5D8(unit);
    func_battle_01F3C6C8(unit);
    func_battle_01F3AC80(env->x118, (int) unit);
    func_battle_01F32648(w);
    func_battle_01F50AD0(unit->x9C);
    r = func_battle_01F3C188(unit, (int) env);
    if (func_battle_01F35EC0((BtLaughInfo *) &w->x4) != 0) {
        return;
    }
    if (r == 0) {
        func_battle_01F353D8(w, env);
    } else {
        func_battle_01F353D8(w, env);
        func_battle_01F35400(w, (BtNpcevaInfo *) env);
        if (btFlagGet(unit->flag, 9)) {
            func_battle_01F34668((BtNpc *) w);
            return;
        }
        if (btFlagGet(unit->flag, 8)) {
            func_battle_01F34668((BtNpc *) w);
            return;
        }
        func_battle_01F33360((int) w, unit);
        if (func_battle_01F34508((BtNpcevaInfo8 *) w) != 0) {
            return;
        }
        if (func_battle_01F345C8(w) != 0) {
            return;
        }
        switch (*(int *) &w->x60.y) {
        default:
            func_001051D0("btnpceva.c", 0x90, "0");
        case 1:
            func_battle_01F347D0((BtNpc *) w);
            break;
        case 3:
            func_battle_01F348B8((BtNpc *) w);
            break;
        case 2:
            func_battle_01F34668((BtNpc *) w);
            break;
        case 0:
            switch (*(int *) &w->x60.z) {
            case 0:
                break;
            default:
                func_001051D0("btnpceva.c", 0x9B, "0");
            case 1:
                func_battle_01F33A60((BtNpc *) w);
                break;
            case 4:
                func_battle_01F33650((BtNpc *) w);
                break;
            case 2:
                func_battle_01F33428((BtNpc *) w);
                break;
            case 3:
                func_battle_01F33548((BtNpcevaInfo3 *) w);
                break;
            case 5:
                func_battle_01F337A0((BtNpcevaInfo3 *) w);
                break;
            case 6:
                func_battle_01F337C0((BtNpc *) w);
                break;
            }
            break;
        }
    }
    if (w->x28 == 2 && func_battle_01F3D190((BtEva2Info *) unit) == 0 && func_battle_01F3D1A0(unit) == 0) {
        if (func_battle_01F44AF0() != 0) {
            func_battle_01F1C4C0(unit, env);
        } else {
            func_battle_01F1E9D0(unit);
        }
    }
}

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

int func_battle_01F333F8(BtNpcevaInfo2 *self)
{
    switch (self->x28) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
    case 4:
    case 5:
        return 1;
    }
    return 0;
}

void func_battle_01F33428(BtNpc *npc)
{
    struct { int n; int id[64]; } l;
    BtUnit *u = npc->x0;
    BtUnit *t;
    if (npc->x38 == NULL) {
        return;
    }
    t = (BtUnit *) u->x74;
    if (t == NULL || u->x2C <= 0) {
        npc->x68 = 3;
        return;
    }
    if (u->x90 == 0) {
        l.n = 0;
        func_battle_01F3D330(u, (void *) &l, 2);
        if (l.n > 0) {
            func_battle_01F34BC8((int) u, (int) u->xAC, l.id[func_0010CC00(l.n)]);
            npc->x6C = 0;
            return;
        }
    }
    switch (npc->x6C) {
    default:
    case 0:
        if (npc->x40 < *(float *) &t->x4) {
            func_battle_01F37288(u, npc->x44);
        } else if (func_battle_01F33BB0(npc, (int) npc->x3C, 0) != 0) {
            func_battle_01F338C0(npc);
            npc->x6C = 1;
        }
        break;
    case 1:
        if (func_battle_01F338D0(npc, npc->x3C) != 0) {
            npc->x6C = 0;
        }
        break;
    }
}

void func_battle_01F33548(BtNpcevaInfo3 *self)
{
    struct { int n; int id[64]; } l;
    BtUnit *u = self->x0;
    if (self->x38 == 0) {
        return;
    }
    if (u->x90 == 0) {
        l.n = 0;
        func_battle_01F3D330(u, (void *) &l, 1);
        if (l.n > 0) {
            func_battle_01F34BC8((int) u, (int) u->xAC, l.id[func_0010CC00(l.n)]);
            self->x6C = 0;
            return;
        }
    }
    switch (self->x6C) {
    default:
    case 0:
        if (self->x40 < 0.256f) {
            func_battle_01F37288(u, self->x44);
        } else if (func_battle_01F33BB0((BtNpc *) self, self->x3C, 0) != 0) {
            func_battle_01F338C0((BtNpc *) self);
            self->x6C = 1;
        }
        break;
    case 1:
        if (func_battle_01F338D0((BtNpc *) self, (BtPos *) self->x3C) != 0) {
            self->x6C = 0;
        }
        break;
    }
}

static inline float btCos(int a)
{
    return cosf((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
static inline float btSin(int a)
{
    return func_001B51E8((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
void func_battle_01F33650(BtNpc *arg0)
{
    BtUnit *u = arg0->x0;
    int a;
    if (u->x90 == 0) {
        func_battle_01F33428(arg0);
    } else if (arg0->x40 >= 0.512f) {
        func_battle_01F37288(u, arg0->x44);
        arg0->x6C = 0;
    } else switch (arg0->x6C) {
    case 0:
    default:
        a = func_battle_01F40440(arg0->x3C, &u->x60);
        if (func_0010CC00(2) != 0) {
            a += 0x4000;
        } else {
            a -= 0x4000;
        }
        arg0->x50 = arg0->x3C->x + btCos(a) * 0.512f;
        arg0->x58 = arg0->x3C->z + btSin(a) * 0.512f;
        func_battle_01F338C0(arg0);
        arg0->x6C = 1;
    case 1:
        if (func_battle_01F338D0(arg0, (BtPos *) &arg0->x50) != 0) {
            arg0->x6C = 0;
        }
        break;
    }
    GM_NO_SIBCALL(arg0);
}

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

int func_battle_01F338D0(BtNpc *npc, BtPos *pos)
{
    BtPos b;
    BtUnit *u = npc->x0;
    BtPos *p;
    int r;
    switch (npc->xC8) {
    case 0:
        p = pos;
        break;
    default:
        func_001051D0("btnpceva.c", 0x215, "0");
    case 1:
        npc->xCC = 0;
        npc->xC8 = 2;
    case 2:
        if (func_battle_01F516B8(u->x9C, pos) != 0) {
            p = func_battle_01F51850(u->x9C, &b, 0);
            if (func_battle_01F40318(p, &u->x60) < 0.009999999f) {
                p = func_battle_01F51850(u->x9C, &b, 1);
            }
        } else {
            func_battle_01F32888(npc, pos);
            npc->xC8 = 3;
            p = func_battle_01F328F0(npc);
        }
        break;
    case 3:
        if (func_battle_01F40318(&npc->xD0, pos) >= 1.6f) {
            func_battle_01F32888(npc, pos);
        }
        p = func_battle_01F328F0(npc);
        break;
    }
    r = func_battle_01F33BB0(npc, p, 0);
    if (r == 4) {
        if (++npc->xCC < 30) {
            r = 0;
        }
    } else {
        npc->xCC = 0;
    }
    return r;
}

void func_battle_01F33A60(BtNpc *arg0)
{
    BtUnit *u = arg0->x0;
    BtPos *p;
    int a;
    switch (arg0->x6C) {
    case 0:
        p = &u->x60;
        if (func_battle_01F40318(p, arg0->x3C) >= 1.6f) {
            break;
        }
        if (func_battle_01F33BB0(arg0, (int) arg0->x3C, 1) == 0) {
            break;
        }
        a = func_battle_01F40440(arg0->x3C, p);
        if (func_0010CC00(2) != 0) {
            a += 0x4000;
        } else {
            a -= 0x4000;
        }
        arg0->x50 = arg0->x3C->x + btCos(a) * 1.6f;
        arg0->x58 = arg0->x3C->z + btSin(a) * 1.6f;
        func_battle_01F338C0(arg0);
        arg0->x6C = 1;
        break;
    case 1:
        if (func_battle_01F338D0(arg0, (BtPos *) &arg0->x50) != 0) {
            arg0->x6C = 0;
        }
        break;
    }
}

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

#define ABSF(x) ((x) >= 0.0f ? (x) : -(x))
static inline float btRad(int a)
{
    return (((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
}
static inline float absF(float x)
{
    if (x >= 0.0f) {
        return x;
    }
    return -x;
}
#define ABZ(x, z) ((x) >= (z) ? (x) : -(x))
static inline float absZ(float x, float z)
{
    if (x >= z) {
        return x;
    }
    return -x;
}
int func_battle_01F33C70(BtUnit **arg0, int arg1)
{
    BtUnit *u = *arg0;
    BtEnv *env = (BtEnv *) u->xAC;
    BtPos *p = &u->x60;
    BtCmap *c = &env->x60;
    float r, dx, dz, zero;
    int k, n;
    r = btRad(arg1);
    dx = u->x48 * cosf(r);
    dz = u->x48 * sinf(r);
    k = (signed char) u->x2E;
    if (!func_battle_01F3F9F8(c, p->x + dx, p->z + dz, k)) {
        zero = 0.0f;
        if (absZ(dx, zero) >= absZ(dz, zero)) {
            if (func_battle_01F3F9F8(c, p->x + dx, p->z, k)) {
                if (dx >= zero) {
                    arg1 = 0;
                } else {
                    arg1 = 0x8000;
                }
            } else if (func_battle_01F3F9F8(c, p->x, p->z + dz, k)) {
                if (dz >= zero) {
                    arg1 = 0x4000;
                } else {
                    arg1 = 0xC000;
                }
            }
        } else {
            if (func_battle_01F3F9F8(c, p->x, p->z + dz, k)) {
                if (dz >= zero) {
                    arg1 = 0x4000;
                } else {
                    arg1 = 0xC000;
                }
            } else if (func_battle_01F3F9F8(c, p->x + dx, p->z, k)) {
                if (dx >= zero) {
                    arg1 = 0;
                } else {
                    arg1 = 0x8000;
                }
            }
        }
    }
    n = func_battle_01F37C20(u, env, arg1, 1.0f);
    if (n == 1) {
        func_battle_01F33E98((void *) arg0);
    } else {
        func_battle_01F3CE78(u);
    }
    return n;
}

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

int func_battle_01F34018(BtNpc *npc)
{
    BtUnit *u = npc->x0;
    float d;
    int a, b, m, r;
    if (u->x48 == 0.0f) {
        return 0;
    }
    d = func_battle_01F40400(&u->x60, npc->x3C);
    m = func_battle_01F378E0(npc->x38);
    a = func_battle_01F326A8(npc);
    b = func_battle_01F32660(npc);
    if (b < a) {
        if (a == 0) {
            return 0;
        }
        if (u->x74 == NULL) {
            return 0;
        }
        r = (d - u->x74->x4) / u->x48;
        r += (m / a + 1) * npc->x80;
    } else {
        if (b == 0) {
            return 0;
        }
        r = d / u->x48;
        r += (m / b + 1) * npc->x78;
    }
    return r < u->xA0->x10;
}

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

int func_battle_01F342C0(BtNpc *npc)
{
    char list[64];
    float r;
    BtUnit *me = npc->x0;
    BtPos *pos = &me->x60;
    BtUnit *best = NULL;
    BtUnit *u;
    BtBuild *b;
    int i;
    func_battle_01F34140((int) list, (int) npc->x3C, (int) pos, (int) &r);
    r *= 0.2f;
    b = me->xAC->x118;
    for (i = 0; i < b->x28; i++) {
        u = ((BtUnit **) b->x2C)[i];
        if (func_battle_01F3DF90(u) != 0) {
            continue;
        }
        if (func_battle_01F341E8((int) list, (int) &u->x60, (int) pos, (int) &r) != 0) {
            best = u;
        }
    }
    if (best != NULL && (int) (func_battle_01F40400(pos, &best->x60) / me->x48) < me->xA0->x10) {
        npc->x84 = best;
        return 1;
    }
    return 0;
}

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

int func_battle_01F34508(BtNpcevaInfo8 *self)
{
    BtUnit *u = self->x0;
    int t;
    if (!btFlagGet(u->flag, 11)) {
        if (func_battle_01F3BF18(u) == 0 || !(func_battle_01F51028((int) u->x9C) >= 0.5f)) {
            t = func_battle_01F3BCA8(u);
            if (t != 0) {
                if (func_battle_01F3BF18(u) != 0) {
                    func_battle_01F3BE98(u);
                }
                func_battle_01F3BD68(u, t);
                func_battle_01F1EAA8((int) u);
                if (self->x64 == 1) {
                    self->x64 = 0;
                }
                return 1;
            }
        }
    }
    return 0;
}

int func_battle_01F345C8(BtNpc *npc)
{
    BtUnit *u = npc->x0;
    BtUnit *t;
    if (btFlagGet(u->flag, 29)) {
        return 0;
    }
    if (btFlagGet(u->flag, 12)) {
        return 0;
    }
    if (u->x40 == 0 || (unsigned short) u->x2C < 2) {
        t = func_battle_01F3BD08(u, 1);
        if (t != NULL) {
            func_battle_01F3BF28(u, t);
            return 1;
        }
        t = func_battle_01F10CF8(u);
        if (t != NULL) {
            func_battle_01F3BF28(u, t);
            return 1;
        }
    }
    return 0;
}

void func_battle_01F34668(BtNpc *npc)
{
    struct { int n; BtUnit *id[64]; } l;
    int dir;
    float len;
    BtUnit *t = (BtUnit *) npc->x38, *u = npc->x0;
    BtPos *p, *q;
    if (t == NULL) {
        return;
    }
    if (u->x90 == 0) {
        l.n = 0;
        func_battle_01F3D330(u, &l, 3);
        if (l.n > 0) {
            func_battle_01F34BC8((int) u, (int) u->xAC, l.id[func_0010CC00(l.n)]);
            npc->x6C = 0;
            return;
        }
    }
    switch (npc->x6C) {
    case 0:
    default:
        p = &t->x60;
        q = &u->x60;
        func_battle_01F40518(q, p, &dir, &len);
        if (len < 0.128f) {
        turn:
            func_battle_01F37288(u, dir);
            break;
        }
        if (u->x74 != NULL && len < u->x74->x4) {
            goto turn;
        }
        func_battle_01F33BB0(npc, (int) p, 0);
        if (len <= func_battle_01F40318(q, p)) {
            func_battle_01F338C0(npc);
            npc->x6C = 1;
        }
        break;
    case 1:
        if (func_battle_01F338D0(npc, &t->x60) != 0) {
            npc->x6C = 0;
        }
        break;
    }
}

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

void func_battle_01F348B8(BtNpc *npc)
{
    BtUnit *w = npc->xA0;
    if (!btFlagGet(w->flag, 2) || func_battle_01F3DFA8(w) != 0) {
        npc->x64 = 0;
        return;
    }
    func_001137C8(2, 9, "wep:%x(x:%g,z:%g)", w, (double) w->x60.x, (double) w->x60.z);
    func_001137C8(2, 0xA, "wepIsEmpty:%d,wep->alive:%d", func_battle_01F3DFA8(w), btFlagGet(w->flag, 2));
    switch (npc->x6C) {
    case 0:
    default:
        if (func_battle_01F33BB0(npc, (int) &w->x60, 0) != 0) {
            npc->xB0 = w->x60;
            func_battle_01F15678(&npc->xB0, &w->xAC->x60, 1);
            func_battle_01F338C0(npc);
            npc->x6C = 1;
        }
        break;
    case 1:
        if (func_battle_01F338D0(npc, &npc->xB0) != 0) {
            npc->x6C = 0;
        }
        break;
    }
}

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

int func_battle_01F34B38(BtNpc *npc)
{
    BtUnit *u = npc->x0;
    BtUnit *t;
    BtBuild *b = u->xAC->x118;
    if (u->x40 == 0 || u->x2C == 0) {
        t = func_battle_01F3A918(b, u);
        npc->xA0 = t;
        if (t != NULL) {
            if (b->x10 < 0.8f) {
                npc->x6C = 0;
                npc->x64 = 3;
                return 1;
            }
        }
    }
    return 0;
}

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

void func_battle_01F34C40(int a2, BtUnit *unit, BtUnit *unit2)
{
    BtPos a, b, p;
    float f;
    char *s;
    int r;
    a = *(BtPos *) unit2;
    b = *(BtPos *) unit;
    if (a.x > b.x) {
        a.x = ((BtPos *) unit)->x;
        b.x = ((BtPos *) unit2)->x;
    }
    if (a.z > b.z) {
        a.z = ((BtPos *) unit)->z;
        b.z = ((BtPos *) unit2)->z;
    }
    a.x -= 0.99999997f;
    a.z -= 0.99999997f;
    b.x += 0.99999997f;
    b.z += 0.99999997f;
    for (p.z = a.z; p.z < b.z; p.z += 0.2f) {
        for (p.x = a.x; p.x < b.x; p.x += 0.2f) {
            f = 6.8056469327705772e+38f;
            r = func_battle_01F341E8(a2, (int) &p, (int) unit2, (int) &f);
            if (func_battle_01F34BF8(&p, unit2) != 0) {
                s = r ? "◆" : "◇";
            } else if (func_battle_01F34BF8(&p, unit) != 0) {
                s = r ? "★" : "☆";
            } else {
                s = r ? "●" : "○";
            }
            func_001433A8("%s", s);
        }
        func_001433A8("\n");
    }
}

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

void func_battle_01F34F48(void)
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

void func_battle_01F35040(void)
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

void func_battle_01F35138(void)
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

int func_battle_01F352A8(BtNpc *npc)
{
    BtUnit *u = npc->x0;
    BtEnv *e = u->xAC;
    BtUnit *t = e->xA4;
    BtUnit *v;
    BtPos *p;
    float d;
    int i;
    if (u->xA0->x10 == 0) {
        return 0;
    }
    if (t == NULL) {
        if (npc->x3C->z < u->x60.z) {
            return 0;
        }
        for (i = 0; i < (int) e->xAC; i++) {
            v = (&e->xB0)[i];
            if (v != u && !btFlagGet(v->flag, 33) && func_battle_01F40318(npc->x3C, &v->x60) < npc->x40) {
                return 0;
            }
        }
        return 1;
    }
    p = &t->x60;
    d = func_battle_01F40318(npc->x3C, p);
    if (d < func_battle_01F40318(&u->x60, p)) {
        return 1;
    }
    return func_battle_01F32AC0(npc, u);
}
