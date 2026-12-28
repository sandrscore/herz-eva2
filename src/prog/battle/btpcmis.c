#include "common.h"
#include "battle.h"
#include "desktop_pointer.h"

static inline int btIsId(BtUnit *u, int id)
{
    return u->x4 == id;
}
void func_battle_01F143B8(BtPcmis *arg0, BtEnv *arg1)
{
    BtPos p;
    int a, k;
    float f;
#ifdef EVA2_DESKTOP
    BtUnit *to = desktop_map_unit(arg1, btFlagGet(arg1->flag, 33) ? 0 : 7);
#endif
    if (!btFlagGet(arg1->flag, 33)) {
        k = func_battle_01F3E770(0xB0B0);
#ifdef EVA2_DESKTOP
        if (to != NULL) {
            func_battle_01F149D0(arg0, arg1, to, -1);
            if (arg0->x4 == to)
                k = 0x2020;
        }
#endif
        if (k & 0x2020) {
            if (func_00159D20() == 5) {
                func_battle_01F15B38(arg0, arg1);
                return;
            }
            func_battle_01F14A20((BtPcmisInfo2 *) arg0, arg1);
            return;
        }
        if (k & 0x8080) {
            func_battle_01F14928(arg0, arg1, 1);
            return;
        }
        if (k & 0x1010) {
            func_battle_01F14928(arg0, arg1, 2);
            return;
        }
    }
    if (MAP_STICK(arg1, arg1->xA0, &a, &f) != 0) {
        func_battle_01F38118(arg1->xA0, (int) arg1, a, f);
    } else if (arg0->x4 != NULL && (btFlagGet(arg0->x4->flag, 3) || btIsId(arg0->x4, 0x11))) {
        p = arg0->x4->x60;
        func_battle_01F36ED8(arg1->xA0, &p);
    }
    func_battle_01F14748(arg0, arg1);
}

BtPcmis *func_battle_01F14510(BtEnv *env)
{
    func_battle_01F14560(D_battle_01F78F30, env);
    return D_battle_01F78F30;
}

void func_battle_01F14548(int a)
{
    func_battle_01F14678((void *) a);
}

struct En { char pad[0xB0]; BtUnit *v[4]; };
struct Pc { BtUnit *x0; BtUnit *x4, *x8; int xC[43]; int xB8; BtUnit *xBC[10]; BtEnv *xE4; };
void func_battle_01F14560(BtPcmis *arg0, BtEnv *arg1)
{
    BtUnit *u;
    BtUnit *n;
    int i;
    ((struct Pc *) arg0)->x0 = 0;
    ((struct Pc *) arg0)->xE4 = arg1;
    u = ((struct En *) arg1)->v[0];
    ((struct Pc *) arg0)->x4 = u;
    ((struct Pc *) arg0)->x8 = u;
    func_battle_01F36ED8(arg1->x98, &u->x60);
    arg1->x94 = u->x98;
    if (func_battle_01F44AF0() != 0) {
        u = ((BtUnit **) &arg1->xC0)[0];
        func_battle_01F378F8(u);
        func_battle_01F36ED8(arg1->x98, &u->x60);
    }
    func_battle_01F0CC58(arg1, arg1->x98);
    for (i = 0; i < (int) arg1->xAC; i++) {
        u = ((struct En *) arg1)->v[i];
        n = (void *) func_battle_01F36558(u->x4 + 0x100, u->x8);
        *(BtUnit **) &n->x8C = u;
        *(BtUnit **) &u->xA8->xC4 = n;
        n->xAC = arg1;
        ((struct Pc *) arg0)->xBC[i] = n;
        func_battle_01F15A80(n);
    }
    ((struct Pc *) arg0)->xB8 = i;
}

void func_battle_01F14678(BtPcmisInfo *self)
{
    int i;
    for (i = 0; i < self->xB8; i++) {
        func_battle_01F36B70(((int *) ((char *) self + 0xBC))[i]);
    }
}

void func_battle_01F146E0(BtPcmis *mis)
{
    BtUnit *unit;
    int i;

    for (i = 0; i < mis->xB8; i++) {
        unit = mis->xBC[i];
        func_battle_01F15A80(unit);
    }
    mis->x4 = NULL;
}

void func_battle_01F14748(BtPcmis *mis, BtEnv *env)
{
    BtUnit *u = func_battle_01F0F788(env, 7);
    mis->x4 = u;
    if (mis->x8 == u) {
        return;
    }
    mis->x8 = u;
    if (u == NULL) {
        return;
    }
    if (!btFlagGet(u->flag, 3)) {
        return;
    }
    func_battle_01F10328(env, u);
    if (!btFlagGet(u->flag, 11) && func_battle_01F3BF18(u) == 0) {
        func_battle_01F105B8(env, u->xA0);
        return;
    }
    func_battle_01F105B8(env, NULL);
}

void func_battle_01F14818(BtPcmis *mis, int b)
{
    BtUnit *unit;
    int i;

    for (i = 0; i < mis->xB8; i++) {
        unit = mis->xBC[i];
        func_battle_01F36DF8(unit, b);
    }
}

void func_battle_01F14890(BtPcmis *mis, int b)
{
    int i;
    for (i = 0; i < mis->xB8; i++) {
        BtUnit *u = mis->xBC[i];
        if (b != 0 && btFlagGet(u->flag, 44)) {
            func_battle_01F36CF0(u, 1);
        } else {
            func_battle_01F36CF0(u, 0);
        }
    }
}

void func_battle_01F14928(BtPcmis *mis, BtEnv *env, int c)
{
    BtUlistInfo *info;
    BtUnit *unit;
    BtUnit *unit2;

    info = &mis->xC;
    mis->x8 = NULL;
    func_battle_01F14748(mis, env);
    func_battle_01F0E078(env, mis->x4);
    unit = env->xA0;
    func_battle_01F45A28(info, env, c);
    if (mis->xC.x0 == 0) {
        return;
    }
    unit2 = func_battle_01F45E30(info, mis->x4, unit);
    if (unit2 != NULL) {
        func_battle_01F149D0(mis, env, unit2, -1);
    }
}

void func_battle_01F149D0(BtPcmis *mis, BtEnv *env, BtUnit *unit, int d)
{
    func_battle_01F0F598((int) env, (int) unit, d, 0, 0);
    func_battle_01F14748(mis, env);
}

void func_battle_01F14A20(BtPcmisInfo2 *self, BtEnv *env)
{
    BtUnit *unit;

    unit = self->x4;
    if (unit == NULL) {
        return;
    }
    if (unit->x4 == 0x16) {
        func_battle_01F0FBD0(env);
        func_battle_01F2EB68(unit);
    } else {
        if (btFlagGet(unit->flag, 3)) {
            func_battle_01F14A88((BtPcmisInfo3 *) self, env);
        }
    }
}

void func_battle_01F14A88(BtPcmisInfo3 *self, BtEnv *env)
{
    int l[65];
    BtUnitWork *w;
    BtUnit *u = self->x4;
    int r;
    w = u->xA8;
    func_battle_01F326F0(w, env, 1);
    func_battle_01F14C40((int) self, (void *) l, w);
    func_battle_01F0FC00(env, 0);
    r = func_battle_01F413D0((void *) l);
    func_battle_01F0FC00(env, 1);
    switch (r) {
    case 0:
        break;
    default:
        func_001051D0("btpcmis.c", 0x19A, "0");
        break;
    case 0x6C:
        func_battle_01F14E18(self, env);
        break;
    case 0x6D:
        func_battle_01F14BA8(u, env);
        break;
    case 0x6E:
        func_battle_01F0FBD0(env);
        func_battle_01F2D898(u);
        break;
    }
}

void func_battle_01F14BA8(BtUnit *unit, BtEnv *env)
{
    int n;

    func_battle_01F0FC00(env, 0);
    func_battle_01F582C8(0, D_battle_01F62DD0);
    n = func_001615B0((char **) D_battle_01F5AED0);
    func_battle_01F0FC00(env, 1);
    if (n == 0) {
        func_battle_01F0FBD0(env);
        func_battle_01F3CD58(unit);
    }
}

void func_battle_01F14C40(int a, BtPcmisInfo4 *self, BtUnitWork *uw)
{
    BtUnit *u = (BtUnit *) uw->x0;
    if (btFlagGet(u->flag, 8)) {
        ((void (*)(BtPcmisInfo4 *)) func_battle_01F14CB8)(self);
    } else if (btFlagGet(u->flag, 9)) {
        func_battle_01F14CD0((BtPcmisInfo5 *) self);
    } else if (btFlagGet(u->flag, 33)) {
        func_battle_01F14CE8((BtUlist *) self, (int) uw);
    } else {
        func_battle_01F14D18((char *) a, (BtUlist *) self, (BtPcmisInfo6 *) uw);
    }
}

void func_battle_01F14CB8(BtPcmisInfo4 *self, int b, int c, int d)
{
    self->x8 = 0x6E;
    self->x0 = 2;
    self->x4 = 0;
}

void func_battle_01F14CD0(BtPcmisInfo5 *self)
{
    self->x8 = 0x6E;
    self->x0 = 2;
    self->x4 = 0;
}

void func_battle_01F14CE8(BtPcmisInfo4 *self, int b)
{
    self->x8 = 0x6E;
    self->x0 = 2;
    self->x4 = 0;
    func_battle_01F14D68(self, (BtPcmisInfo5 *) b);
}

void func_battle_01F14D18(char *buf, BtUlist *list, BtPcmisInfo6 *self)
{
    list->x0 = 0;
    btUlistAdd(list, 0);
    btUlistAdd(list, 0x6E);
    if (!btFlagGet(buf, 1)) {
        btUlistAdd(list, 0x6C);
    }
    func_battle_01F14D68(list, self);
}

void func_battle_01F14D68(BtUlist *list, BtPcmisInfo6 *self)
{
    BtRefInfo9 *info;
    int n;
    int n2;

    n2 = self->x28;
    info = self->x0;
    if (n2 >= 0) {
        if (n2 >= 2) {
            if (n2 >= 6) {
                goto block_3;
            }
            goto block_5;
        }
        goto block_4;
    }
block_3:
    func_001051D0("btpcmis.c", 0x202, "0");
block_4:
    if (D_001D3914 == 1) {
block_5:
        if (btFlagGet(&info->x14, 7)) {
            n = list->x0;
            if (n < 0x10) {
                list->x4[n] = 0x6D;
                list->x0 = n + 1;
            }
        }
    }
}

void func_battle_01F14E18(BtPcmisInfo3 *self, BtEnv *env)
{
    int m[68];
    BtUnit *u = self->x4;
    BtUnitWork *w = u->xA8;
    int r;
    func_battle_01F14FB8(m, w->x28, u);
    func_battle_01F0FC00(env, 0);
    r = func_battle_01F15278(m, u);
    func_battle_01F0FC00(env, 1);
    switch (r) {
    case 0:
        break;
    case 103:
        func_battle_01F0FBD0(env);
        func_battle_01F1A3D8(u);
        break;
    case 111:
        func_battle_01F0FBD0(env);
        func_battle_01F15520(self, env, w);
        break;
    case 113:
        func_battle_01F0FBD0(env);
        func_battle_01F15380(w, 1, NULL);
        break;
    case 112:
        func_battle_01F0FBD0(env);
        func_battle_01F15380(w, 5, NULL);
        break;
    case 114:
        func_battle_01F0FBD0(env);
        func_battle_01F15380(w, 2, NULL);
        break;
    case 115:
        func_battle_01F0FBD0(env);
        func_battle_01F15380(w, 3, NULL);
        break;
    case 116:
        func_battle_01F0FBD0(env);
        func_battle_01F15380(w, 4, NULL);
        break;
    }
}

static inline void btCmdAdd(int *n, int *p, int id)
{
    if (*n < 16) {
        ((struct { int v[16]; } *) p)->v[(*n)++] = id;
    }
}
void func_battle_01F14FB8(void *arg0, int arg1, BtUnit *arg2)
{
    BtEnv *env = arg2->xAC;
    BtUlist *l = arg0;
    int *p = (int *) arg0 + 1;
    *(int *) l = 0;
    btCmdAdd((int *) l, p, 0);
    switch (arg1) {
    default:
        func_001051D0("btpcmis.c", 0x261, "0");
    case 0:
    case 1:
        btCmdAdd((int *) l, p, 0x6F);
        btCmdAdd((int *) l, p, 0x70);
        if (!btFlagGet(env->flag, 23)) {
            btCmdAdd((int *) l, p, 0x67);
        }
        break;
    case 2:
        btCmdAdd((int *) l, p, 0x6F);
        btCmdAdd((int *) l, p, 0x70);
        break;
    case 3:
        func_battle_01F15200(l, 0x72, (BtPcmisInfo7 *) arg2);
        btCmdAdd((int *) l, p, 0x73);
        btCmdAdd((int *) l, p, 0x71);
        break;
    case 4:
        func_battle_01F15200(l, 0x72, (BtPcmisInfo7 *) arg2);
        btCmdAdd((int *) l, p, 0x73);
        btCmdAdd((int *) l, p, 0x71);
        break;
    case 5:
        btCmdAdd((int *) l, p, 0x73);
        func_battle_01F15200(l, 0x74, (BtPcmisInfo7 *) arg2);
        btCmdAdd((int *) l, p, 0x71);
        break;
    }
}

void func_battle_01F15200(BtUlist *list, int b, BtPcmisInfo7 *self)
{
    int n;

    if ((func_battle_01F416B8(self->x40) != 0) && (self->x2C != 0)) {
        n = list->x0;
        if (n < 0x10) {
            list->x4[n] = b;
            list->x0 = n + 1;
        }
    }
}

int func_battle_01F15278(int *p, BtUnit *unit)
{
    char s[128];
    int i, id;
    void *r;
    char *name;
    {
        int t = unit->x4;
        name = (char *) func_battle_01F566B0(unit->x8 == 0 ? t : 0x22);
    }
    func_00161070();
    for (i = 0; i < p[0]; i++) {
        id = p[i + 1];
        if (id == 0x72 && func_battle_01F416B8(unit->x40) == 0) {
            continue;
        }
        r = func_battle_01F41378(id);
        func_001BE248(s, func_battle_01F40B80(id), name);
        if (func_battle_01F59510((int) r, id, s) < 0) {
            break;
        }
    }
#ifdef EVA2_DESKTOP
    for (i = 0; i < p[0]; i++) {
        if (p[i + 1] == 0)
            DESKTOP_BACK(1);
    }
#endif
    id = func_00161348();
    func_001614C8();
    return id;
}

int func_battle_01F15380(BtUnitWork *uw, int b, BtPos *pos)
{
    BtUnit *u = uw->x0;
    func_001433A8("instruct_exec(ewk:%p,cmd:%s\n", uw, func_battle_01F56960(b));
    if (func_battle_01F15460(u) != 0) {
        func_001433A8("コマンドは拒否された\n");
        func_battle_01F1E480(u, b, pos);
        func_battle_01F1E4D8(u);
        if (func_00164CA0(0xA48) == 0) {
            func_00164C18(0xA48, 1);
            func_battle_01F1DBB8();
        }
        func_battle_01F29D80(u->xC);
        return 0;
    }
    func_battle_01F325F0((BtNpc *) uw, b, pos);
    return 1;
}

int func_battle_01F15460(BtUnit *unit)
{
    int v[20];
    int t, a, b, n, m;
    if (func_battle_01F449A0() == 9) {
        return 0;
    }
    {
        func_00152D08(unit->xC, v);
        a = v[11];
        b = v[8];
        t = func_00152CB0(unit->xC, 4);
        n = -t;
        if (a <= 300 && b <= 300) {
            m = b < a ? a : b;
            if (func_0010CC00(900) < m) {
                return 1;
            }
        }
        if (t <= -500) {
            if (func_0010CC00(1500) < n) {
                return 1;
            }
        }
    }
    return 0;
}

void func_battle_01F15520(BtPcmisInfo3 *self, BtEnv *env, BtUnitWork *uw)
{
    BtPos pos;
    BtUnit *unit;
    int n;
    int n2;

    unit = uw->xC4;
    func_battle_01F15800(self, unit);
    func_battle_01F0F8D8(env, unit);
    do {
        hhTaskTrans();
        n = func_battle_01F15870((int) self, env);
        func_battle_01F0CC70(env);
        func_battle_01F0FE48(env);
    } while (n == 0);
    if (n == 1) {
        pos = unit->x60;
        func_battle_01F15678(&pos, &env->x60, (int) uw->x0->x2E);
        n2 = func_battle_01F15380(uw, 6, &pos);
        func_battle_01F0F8D8(env, env->x98);
        if (n2 != 0) {
            func_battle_01F36ED8(unit, &pos);
            func_battle_01F15A58(unit);
        }
        func_battle_01F0F598((int) env, (int) uw->x0, -1, 0, 0);
    } else {
        func_battle_01F0F8D8(env, env->x98);
        func_battle_01F0F598((int) env, (int) uw->x0, -1, 0, 0);
        func_battle_01F15830(self, unit);
    }
}

void func_battle_01F15678(BtPos *pos, BtCmap *cmap, int c)
{
    BtPos p = *pos;
    int a, i, k;
    func_battle_01F405D8(pos);
    if (func_battle_01F3F9F8(cmap, pos->x, pos->z, c) != 0) {
        return;
    }
    a = (func_battle_01F40440(pos, &p) / 0x2000) & 7;
    p = *pos;
    for (k = 1;; k++) {
        int *t = ((int (*)[4]) &D_battle_01F5AEE0)[a];
        for (i = 0; i < 4; i++) {
            int n = t[i];
            pos->x = p.x + ((float *) D_battle_01F5AF60)[n * 4] * k;
            pos->z = p.z + ((float *) D_battle_01F5AF60)[n * 4 + 2] * k;
            if (func_battle_01F3F9F8(cmap, pos->x, pos->z, c) != 0) {
                return;
            }
        }
    }
}

void func_battle_01F15800(BtPcmisInfo3 *self, BtUnit *unit)
{
    self->xD0 = unit->x60;
    self->xE0 = btFlagGet(unit->flag, 0);
}

void func_battle_01F15830(BtPcmisInfo3 *self, BtUnit *unit)
{
    func_battle_01F36ED8(unit, &self->xD0);
    func_battle_01F36CF0(unit, self->xE0);
}

int func_battle_01F15870(int a2, BtEnv *env)
{
    int a;
    float f;
    int k = func_battle_01F3E770(0xF0F0);
#ifdef EVA2_DESKTOP
    if (MAP_ARRIVED())
        return 1;
    desktop_map_unit(env, 0);
#endif
    if (k & 0x2020) {
        return 1;
    }
    if (k & 0x4040) {
        return 2;
    }
    if (MAP_STICK(env, env->xA0, &a, &f) != 0) {
        func_battle_01F38118(env->xA0, (int) env, a, f);
    }
    return 0;
}

void func_battle_01F158E0(BtPcmisInfo8 *self)
{
    BtUnit *u = self->x4;
    struct Pw { char pad0[0x28]; int x28; char pad2[0x20]; int x4C; float x50; int x54; float x58; char pad5[8]; int x64, x68; char pad6[0x5C]; int xC8, xCC; char padD[0x10]; int xE0; struct { short x0, x2; } *xE4; } *w;
    char *a;
    if (u == NULL) {
        return;
    }
    if (!btFlagGet(u->flag, 3)) {
        return;
    }
    w = (struct Pw *) u->xA8;
    func_001137C8(2, 2, "EWKST:%s", func_battle_01F568D0(w->x28));
    a = func_battle_01F56960(w->x4C & 0xF);
    func_001137C8(2, 3, "m_cmd:%s a_cmd:%s", a, func_battle_01F56960(w->x68));
    func_001137C8(2, 4, "m_pos(%g,%g)", (double) w->x50, (double) w->x58);
    func_001137C8(2, 5, "a_act:%s", func_battle_01F56A00(w->x64));
    func_001137C8(2, 6, "mseq :%s(%d/%d)", func_battle_01F56A80(w->xC8), w->xE0, w->xE4->x2);
    func_001137C8(2, 7, "mcnt :%d", w->xCC);
}

void func_battle_01F15A30(unsigned char *p, int b)
{
    unsigned char n;

    n = *p;
    if (b != 0) {
        *p = n | 2;
        return;
    }
    *p = n & 0xFD;
}

void func_battle_01F15A58(BtUnit *unit)
{
    btFlagOn(unit->flag, 44);
    func_battle_01F36CF0(unit, 1);
}

void func_battle_01F15A80(BtUnit *unit)
{
    btFlagOff(unit->flag, 44);
    func_battle_01F36CF0(unit, 0);
}
