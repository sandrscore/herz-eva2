#include "common.h"
#include "battle.h"

BtBuild *func_battle_01F39878(BtCity *city, BtEnv *env)
{
    int w = (city->xC + 7) / 8;
    int h = (city->xE + 6) / 7;
    int n = w * h;
    int i;
    BtBuild *b;
    if (!(n * 4 + 0x30 <= 0x1FA4U)) {
        func_001051D0("btbuild.c", 0x5E, "sizeofBTBUILD(wid,hei)<=btBUILD_SIZE");
    }
    b = D_battle_01F916A0;
    *(int *) b = 0;
    b->x4 = w;
    b->x6 = h;
    btFlagOn(&b->x0, 0);
    for (i = 0; i < n; i++) {
        b->x30[i] = NULL;
    }
    func_battle_01F399D8(b, city, env);
    if (!(b->x28 <= 0x30)) {
        func_001051D0("btbuild.c", 0x71, "build->pow_num<=btPOW_SIZE");
    }
    b->x2C = (BtUnit **) &D_battle_01F93648;
    func_battle_01F3A890(b);
    return b;
}

void func_battle_01F399C0(int a)
{
    func_battle_01F39B20((BtBuildInfo *) a);
}

void func_battle_01F399D8(BtBuild *build, BtCity *city, BtEnv *env)
{
    struct Bi { signed char id, n; short x, y; } *b;
    int i;
    BtUnit *u;
    int d = (int) func_battle_01F40A50(0x28);
    build->x28 = 0;
    b = (struct Bi *) city->x18;
    for (i = 0; i < city->x14; i++, b++) {
        switch (b->id) {
        default:
            func_001051D0("btbuild.c", 0x9D, "0");
            break;
        case 0:
        case 0x12:
            break;
        case 0x15:
            build->x28++;
        case 0x13:
        case 0x14:
        case 0x16:
            u = func_battle_01F36558(b->id, 0);
            u->xAC = env;
            func_battle_01F36E70(u, b->x, b->y);
            if (b->id == 0x16) {
                u->x40 = b->n;
            } else {
                u->x40 = 0;
            }
            if (b->id == 0x13) {
                u->x74 = (BtUnitInfo2 *) (d + 8);
            }
            func_battle_01F39B90(build, u);
            break;
        }
    }
}

void func_battle_01F39B20(BtBuildInfo *self)
{
    BtBuildInfo *info;
    int n;

    n = 0;
    if ((self->x4 * self->x6) > 0) {
        info = self + 6;
        do {
            n += 1;
            func_battle_01F36520(info->x0);
            info->x0 = NULL;
            info = (BtBuildInfo *) ((char *) info + 4);
        } while (n < (self->x4 * self->x6));
    }
}

void func_battle_01F39B90(BtBuild *build2, BtUnit *unit)
{
    BtUnit **unit2;
    int n;
    int n2;

    n = (int) (unit->x60.x / 0.8f);
    if ((n < 0) || (n >= build2->x4)) {
        func_001051D0("btbuild.c", 0xD3, "x>=0 && x<build->wid");
    }
    n2 = (int) (unit->x60.z / 0.69999993f);
    if (n2 >= 0) {
        if (n2 >= build2->x6) {
            goto block_6;
        }
    } else {
block_6:
        func_001051D0("btbuild.c", 0xD5, "z>=0 && z<build->hei");
    }
    unit2 = &build2->x30[(build2->x4 * n2) + n];
    unit->x0 = *unit2;
    *unit2 = unit;
}

void func_battle_01F39C98(BtBuild *build2, BtUnit *unit)
{
    int x = unit->x60.x / 0.8f;
    int z = unit->x60.z / 0.69999993f;
    BtUnit **p;
    if (!(x >= 0 && x < build2->x4)) {
        func_001051D0("btbuild.c", 0xEB, "x>=0 && x<build->wid");
    }
    if (!(z >= 0 && z < build2->x6)) {
        func_001051D0("btbuild.c", 0xEC, "z>=0 && z<build->hei");
    }
    for (p = &build2->x30[build2->x4 * z + x]; *p != NULL; p = (BtUnit **) &(*p)->x0) {
        if (*p == unit) {
            *p = unit->x0;
            return;
        }
    }
    func_001433A8("btBuildDel():削除するビルユニットが見つからない\n");
}

void func_battle_01F39DE8(BtBuild *build, BtEnv *env)
{
    BtPos p = env->x10.x20;
    float dz = env->x114 * 0.5f;
    float dx = env->x110 * 0.5f;
    int x0, x1, z0, z1, x, z;
    z0 = (p.z - dz) / 0.69999993f;
    if (z0 < 0) {
        z0 = 0;
    }
    z1 = (p.z + dz) / 0.69999993f;
    if (z1 >= build->x6) {
        z1 = build->x6 - 1;
    }
    x0 = (p.x - dx) / 0.8f;
    if (x0 < 0) {
        x0 = 0;
    }
    x1 = (p.x + dx) / 0.8f;
    if (x1 >= build->x4) {
        x1 = build->x4 - 1;
    }
    for (z = z0; z <= z1; z++) {
        for (x = x0; x <= x1; x++) {
            func_battle_01F3A108(build, x, z);
        }
    }
    z = z0 - 1;
    if (z >= 0) {
        for (x = x0 - 1; x <= x1 + 1; x++) {
            func_battle_01F3A080(build, x, z);
        }
    }
    z = z1 + 1;
    if (z < build->x6) {
        for (x = x0 - 1; x <= x1 + 1; x++) {
            func_battle_01F3A080(build, x, z);
        }
    }
    x = x0 - 1;
    if (x >= 0) {
        for (z = z0; z <= z1; z++) {
            func_battle_01F3A080(build, x, z);
        }
    }
    x = x1 + 1;
    if (x < build->x4) {
        for (z = z0; z <= z1; z++) {
            func_battle_01F3A080(build, x, z);
        }
    }
}

void func_battle_01F3A080(BtBuild *build, int b, int c)
{
    BtUnit *unit;
    BtUobj *uobj;
    short n;

    if (b >= 0) {
        n = build->x4;
        if ((b < n) && (c >= 0) && (c < build->x6)) {
            unit = build->x30[(n * c) + b];
            if (unit != NULL) {
                do {
                    uobj = unit->x80;
                    if (uobj != NULL) {
                        func_battle_01F47188((BtCable *) uobj);
                        unit->x80 = NULL;
                    }
                    unit = unit->x0;
                } while (unit != NULL);
            }
        }
    }
}

void func_battle_01F3A108(BtBuild *build, int b, int c)
{
    BtUnit *unit;
    BtUobj *uobj;
    int n;
    int n2;
    int n3;
    char n4;

    n4 = build->x0;
    unit = build->x30[(build->x4 * c) + b];
    n = n4 & 2;
    n2 = n4 & 1;
    if (unit != NULL) {
        do {
            if (unit->x80 == NULL) {
                n3 = unit->x4;
                if (n3 != 0x13) {
                    uobj = func_battle_01F470D8(n3, 0);
                    unit->x80 = uobj;
                    func_battle_01F47638(uobj, (int) &unit->x60);
                    func_battle_01F476B0(unit->x80, n);
                    func_battle_01F47950(unit->x80, n2);
                }
            }
            unit = unit->x0;
        } while (unit != NULL);
    }
}

void func_battle_01F3A1C0(BtBuild *build, int b)
{
    if (b != 0) {
        build->x0 |= 2;
    } else {
        build->x0 &= ~2;
    }
    func_battle_01F3A2F0(build, func_battle_01F3A230);
}

void func_battle_01F3A1F8(BtBuild *build, int b)
{
    if (b != 0) {
        build->x0 |= 1;
    } else {
        build->x0 &= ~1;
    }
    func_battle_01F3A2F0(build, func_battle_01F3A290);
}

void func_battle_01F3A230(BtBuildInfo2 *self, int b, int c)
{
    BtUnit *u = ((BtUnit **) ((char *) self + 0x30))[self->x4 * c + b];
    int f = btFlagGet(&self->x0, 1);
    for (; u != NULL; u = u->x0) {
        func_battle_01F36CF0(u, f);
    }
}

void func_battle_01F3A290(BtBuildInfo3 *self, int b, int c)
{
    BtUnit *u = ((BtUnit **) ((char *) self + 0x30))[self->x4 * c + b];
    int f = btFlagGet(&self->x0, 0);
    for (; u != NULL; u = u->x0) {
        func_battle_01F36DF8(u, f);
    }
}

void func_battle_01F3A2F0(BtBuild *build, void *p)
{
    int x, z;
    for (z = 0; z < build->x6; z++) {
        for (x = 0; x < build->x4; x++) {
            ((void (*)(BtBuild *, int, int)) p)(build, x, z);
        }
    }
}

int func_battle_01F3A398(BtBuildInfo5 *self, BtBuildInfo4 *info)
{
    int n;
    int n2;
    int n3;
    int n4;
    int n5;
    int n6;
    int n7;

    self->x8 = info;
    n2 = (int) ((info->x60 + 0.4f) / 0.8f);
    n = (int) ((info->x68 + 0.34999998f) / 0.69999993f);
    n7 = n2 - 1;
    n6 = n - 1;
    n4 = func_battle_01F3A4A0(self, n7, n6);
    n5 = n4 + func_battle_01F3A4A0(self, n2, n6);
    n3 = n5 + func_battle_01F3A4A0(self, n7, n);
    return n3 + func_battle_01F3A4A0(self, n2, n);
}

int func_battle_01F3A4A0(BtBuildInfo5 *self, int b2, int c)
{
    BtBuild *b = (BtBuild *) self;
    BtUnit *u;
    int dir;
    float len;
    int sum;
    if (b2 < 0 || b2 >= b->x4 || c < 0 || c >= b->x6) {
        return 0;
    }
    sum = 0;
    for (u = (BtUnit *) b->x30[b->x4 * c + b2]; u != NULL; u = u->x0) {
        if (u == b->x8) {
            continue;
        }
        func_battle_01F40518(&b->x8->x60, &u->x60, &dir, &len);
        if (len < 0.8f) {
            sum += dir;
            btFlagOn(b->x8->flag, 14);
        }
    }
    return sum;
}

BtUnit *func_battle_01F3A580(BtBuild *build, BtPos *pos)
{
    BtUnit *u;
    int x = (int) (pos->x / 0.8f);
    int z;
    if (x < 0 || x >= build->x4) {
        return NULL;
    }
    z = (int) (pos->z / 0.69999993f);
    if (z < 0 || z >= build->x6) {
        return NULL;
    }
    for (u = ((BtUnit **) build->x30)[build->x4 * z + x]; u != NULL; u = u->x0) {
        if (func_battle_01F3A870(u->x60.x, pos->x) < 0.009999999f && func_battle_01F3A870(u->x60.z, pos->z) < 0.009999999f) {
            return u;
        }
    }
    return NULL;
}

int func_battle_01F3A688(BtBuild *build, BtUnit *unit, int c)
{
    BtUnit *u;
    int x, z;
    u = unit;
    build->x8 = u;
    build->xC = c;
    x = (u->x60.x + 0.4f) / 0.8f;
    z = (u->x60.z + 0.34999998f) / 0.69999993f;
    u = (BtUnit *) func_battle_01F3A798(build, x - 1, z - 1);
    if (u == NULL) {
        u = (BtUnit *) func_battle_01F3A798(build, x, z - 1);
        if (u == NULL) {
            u = (BtUnit *) func_battle_01F3A798(build, x - 1, z);
            if (u == NULL) {
                u = (BtUnit *) func_battle_01F3A798(build, x, z);
            }
        }
    }
    return (int) u;
}

void *func_battle_01F3A798(BtBuild *build, int b, int c)
{
    BtUnit *u;
    if (b >= 0) {
        if (b >= build->x4 || c < 0 || c >= build->x6) {
            return NULL;
        }
        u = (BtUnit *) build->x30[build->x4 * c + b];
        goto loop;
    } else {
        return NULL;
    }
next:
    u = u->x0;
loop:
    if (u != NULL) {
        if (build->xC != -1 && u->x4 != build->xC) {
            goto next;
        }
        if (!(func_battle_01F40318(&build->x8->x60, &u->x60) < 0.29999998211860657)) {
            goto next;
        }
    }
    return u;
}

float func_battle_01F3A870(float f, float f2)
{
    if (f2 < f) {
        return f - f2;
    }
    return f2 - f;
}

void func_battle_01F3A890(BtBuild *build)
{
    build->x28 = 0;
    func_battle_01F3A2F0(build, func_battle_01F3A8B0);
}

void func_battle_01F3A8B0(BtBuildInfo6 *self, int b, int c)
{
    BtUnit *u;
    for (u = self->x30[self->x4 * c + b]; u != NULL; u = u->x0) {
        if (u->x4 == 0x15) {
            self->x2C[self->x28++] = u;
        }
    }
}

BtUnit *func_battle_01F3A918(BtBuild *build, BtUnit *unit)
{
    int n;
    int n2;
    int n3;
    int n4;

    build->x10 = D_battle_01F71710;
    build->x8 = unit;
    build->x14 = NULL;
    n = (int) ((unit->x60.x + 0.4f) / 0.8f);
    n2 = (int) ((unit->x60.z + 0.34999998f) / 0.69999993f);
    n3 = n2 - 1;
    n4 = n - 1;
    func_battle_01F3AA20(build, n4, n3);
    func_battle_01F3AA20(build, n, n3);
    func_battle_01F3AA20(build, n4, n2);
    func_battle_01F3AA20(build, n, n2);
    return build->x14;
}

void func_battle_01F3AA20(BtBuild *build, int b, int c)
{
    BtUnit *i;
    float val;
    short n;
    int n2;

    if (b >= 0) {
        n = build->x4;
        if ((b < n) && (c >= 0) && (c < build->x6)) {
            for (i = build->x30[(n * c) + b]; i != NULL; i = i->x0) {
                n2 = i->x4;
                if ((n2 == 0x16) && (func_battle_01F3DFA8(i) == 0)) {
                    val = func_battle_01F40318(&build->x8->x60, &i->x60);
                    if (val < build->x10) {
                        build->x10 = val;
                        build->x14 = i;
                    }
                }
            }
        }
    }
}

void func_battle_01F3AAF0(BtBuild *build, BtUnit *unit)
{
    int n;
    int n2;
    int n3;
    int n4;

    build->x8 = unit;
    n2 = (int) ((unit->x60.x + 0.4f) / 0.8f);
    n = (int) ((unit->x60.z + 0.34999998f) / 0.69999993f);
    n4 = n2 - 1;
    n3 = n - 1;
    func_battle_01F3ABE0(build, n4, n3);
    func_battle_01F3ABE0(build, n2, n3);
    func_battle_01F3ABE0(build, n4, n);
    func_battle_01F3ABE0(build, n2, n);
}

void func_battle_01F3ABE0(BtBuild *build, int b, int c)
{
    BtUnit *i;
    short n;
    int n2;

    if (b >= 0) {
        n = build->x4;
        if ((b < n) && (c >= 0) && (c < build->x6)) {
            for (i = build->x30[(n * c) + b]; i != NULL; i = i->x0) {
                n2 = i->x4;
                if (n2 == 0x13) {
                    func_battle_01F32E68(i, (int) build->x8);
                }
            }
        }
    }
}

void func_battle_01F3AC80(BtBuild *build, int b)
{
    build->x1C = (int) func_battle_01F32F90;
    func_battle_01F3ACC0(build, (BtUnit *) b);
}

void func_battle_01F3ACA0(BtBuild *build, int b)
{
    build->x1C = (int) func_battle_01F33020;
    func_battle_01F3ACC0(build, (BtUnit *) b);
}

void func_battle_01F3ACC0(BtBuild *build, BtUnit *unit)
{
    int n;
    int n2;
    int n3;
    int n4;

    build->x8 = unit;
    n2 = (int) ((unit->x60.x + 0.4f) / 0.8f);
    n = (int) ((unit->x60.z + 0.34999998f) / 0.69999993f);
    n4 = n2 - 1;
    n3 = n - 1;
    func_battle_01F3ADB0(build, n4, n3);
    func_battle_01F3ADB0(build, n2, n3);
    func_battle_01F3ADB0(build, n4, n);
    func_battle_01F3ADB0(build, n2, n);
}

void func_battle_01F3ADB0(BtBuild *build, int b, int c)
{
    BtUnit *i;
    short n;
    int n2;

    if (b >= 0) {
        n = build->x4;
        if ((b < n) && (c >= 0) && (c < build->x6)) {
            for (i = build->x30[(n * c) + b]; i != NULL; i = i->x0) {
                n2 = i->x4;
                if (n2 == 0x14) {
                    ((void (*)(BtUnit *, BtUnit *)) build->x1C)(i, build->x8);
                }
            }
        }
    }
}

void func_battle_01F3AE58(BtBuildInfo7 *self, BtAngel *angel)
{
    BtPos *pos;
    int n;
    int n2;
    int n3;
    int n4;

    pos = angel->x0;
    self->x18 = angel;
    n = (int) ((*(float *) ((char *) pos + 0x60) + 0.4f) / 0.8f);
    n2 = (int) ((*(float *) ((char *) pos + 0x68) + 0.34999998f) / 0.69999993f);
    n3 = n2 - 1;
    n4 = n - 1;
    func_battle_01F3AF48(self, n4, n3);
    func_battle_01F3AF48(self, n, n3);
    func_battle_01F3AF48(self, n4, n2);
    func_battle_01F3AF48(self, n, n2);
}

void func_battle_01F3AF48(BtBuildInfo7 *self, int b, int c)
{
    BtUnit *u;
    if (b < 0 || b >= self->x4 || c < 0 || c >= self->x6) {
        return;
    }
    for (u = self->x30[self->x4 * c + b]; u != NULL; u = u->x0) {
        func_battle_01F31FF0(self->x18, (BtUnitwkInfo *) u);
    }
}

int func_battle_01F3AFD0(BtBuild *build, int b, int c, int d)
{
    build->x24 = build->x2C;
    build->x20 = build->x28;
    return func_battle_01F3B100(build, (BtPos *) b, c, d);
}

int func_battle_01F3AFF8(BtBuild *build, int b, int c, int d)
{
    build->xC = 0x16;
    return func_battle_01F3B058(build, (BtPos *) b, c, d);
}

int func_battle_01F3B018(BtBuild *build, int b, int c, int d)
{
    build->xC = 0x13;
    return func_battle_01F3B058(build, (BtPos *) b, c, d);
}

int func_battle_01F3B038(BtBuild *build, int b, int c, int d)
{
    build->xC = 0x14;
    return func_battle_01F3B058(build, (BtPos *) b, c, d);
}

int func_battle_01F3B058(BtBuild *build, BtPos *pos, int c, int d)
{
    int r;
    build->x24 = NULL;
    build->x20 = 0;
    func_battle_01F3A2F0(build, func_battle_01F3B2C8);
    build->x24 = func_0014A420(build->x20 * 4);
    build->x20 = 0;
    func_battle_01F3A2F0(build, func_battle_01F3B2C8);
    r = func_battle_01F3B100(build, pos, c, d);
    func_0014A530(build->x24);
    return r;
}

int func_battle_01F3B100(BtBuild *build, BtPos *pos, int c, int d)
{
    BtUnit **out = (BtUnit **) c;
    int *idx;
    float *dist;
    int i, j;
    idx = (int *) func_0014A420(build->x20 * 8);
    dist = (float *) &idx[build->x20];
    for (i = 0; i < build->x20; i++) {
        idx[i] = i;
        dist[i] = func_battle_01F40318(&((BtUnit **) build->x24)[i]->x60, pos);
    }
    for (i = 0; i < build->x20 - 1 && i < d; i++) {
        for (j = i; j < build->x20; j++) {
            int b = idx[i];
            int a = idx[j];
            if (dist[a] < dist[b]) {
                idx[i] = a;
                idx[j] = b;
            }
        }
    }
    for (i = 0; i < d && i < build->x20; i++) {
        out[i] = ((BtUnit **) build->x24)[idx[i]];
    }
    func_0014A530(idx);
    return i;
}

void func_battle_01F3B2C8(BtBuildInfo8 *self, int b, int c)
{
    BtUnit *u;
    if (b < 0 || b >= self->x4 || c < 0 || c >= self->x6) {
        return;
    }
    for (u = self->x30[self->x4 * c + b]; u != NULL; u = u->x0) {
        if (u->x4 == self->xC) {
            if (self->x24 != 0) {
                ((BtUnit **) self->x24)[self->x20] = u;
            }
            self->x20++;
        }
    }
}

int func_battle_01F3B358(BtBuild *build, BtUnit *unit)
{
    int n;
    int n2;
    int n3;
    int n4;
    void *ptr;

    build->x8 = unit;
    n2 = (int) ((unit->x60.x + 0.4f) / 0.8f);
    n = (int) ((unit->x60.z + 0.34999998f) / 0.69999993f);
    n4 = n - 1;
    ptr = func_battle_01F3B458(build, n2, n);
    if (ptr == NULL) {
        ptr = func_battle_01F3B458(build, n2, n4);
        if (ptr == NULL) {
            n3 = n2 - 1;
            ptr = func_battle_01F3B458(build, n3, n);
            if (ptr == NULL) {
                ptr = func_battle_01F3B458(build, n3, n4);
            }
        }
    }
    return (int) ptr;
}

void *func_battle_01F3B458(BtBuild *build, int b, int c)
{
    BtUnit *u;
    if (b >= 0) {
        if (b >= build->x4 || c < 0 || c >= build->x6) {
            return NULL;
        }
        u = (BtUnit *) build->x30[build->x4 * c + b];
        goto loop;
    } else {
        return NULL;
    }
next:
    u = u->x0;
loop:
    if (u != NULL) {
        if (u->x4 != 0x14) {
            goto next;
        }
        if (!(func_battle_01F40318(&build->x8->x60, &u->x60) < 0.2f)) {
            goto next;
        }
    }
    return u;
}

int func_battle_01F3B520(BtBuild *build, BtMapInfo *self)
{
    int i;
    build->x24 = self;
    build->x20 = 0;
    for (i = 0; i < 4; i++) {
        build->xC = ((int *) D_battle_01F618F0)[i];
        func_battle_01F3A2F0(build, func_battle_01F3B2C8);
    }
    return build->x20;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btbuild", D_battle_01F71710);
