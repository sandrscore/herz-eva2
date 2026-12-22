#include "common.h"
#include "battle.h"

void func_battle_01F22D18(void)
{
    func_battle_01F58AD0(0x78);
}

void func_battle_01F22D30(int *p)
{
    if (!(*p & 0xF)) {
        func_battle_01F22D18();
        return;
    }
    func_battle_01F20298((BtEnv *) p);
}

void func_battle_01F22D60(BtDemotInfo2 *self)
{
    BtEnv *env;
    BtUnit *unit;
    BtUnit *unit2;
    short n;
    short n2;
    int n3;
    int i;

    n2 = 0;
    env = self->x8;
    unit2 = func_battle_01F0DE78(env, 1);
    if (unit2 != NULL) {
        n2 = unit2->x20;
    }
    if (env->xBC <= 0) {
        return;
    }
    unit = env->xC0;
    n = unit->x20;
    for (i = 0; i < 0x1F; i += 1) {
        hhTaskTrans();
        n3 = i;
        if (unit2 != NULL) {
            unit2->x20 = func_0014FAA0((int) n2, 0, n3, 0x1E);
        }
        unit->x20 = func_0014FAA0((int) n, 0, n3, 0x1E);
        func_battle_01F10460(env);
    }
    hhTaskSleep(0x1EU);
    if (unit2 != NULL) {
        func_battle_01F36CF0(unit2, 0);
        func_battle_01F0DAD0(env, unit2);
    }
    func_battle_01F36CF0(unit, 0);
    func_battle_01F0DAD0(env, unit);
}

void func_battle_01F22E90(BtDemotInfo2 *self)
{
    if (!(self->x0 & 0xF)) {
        func_battle_01F22D60(self);
        return;
    }
    func_battle_01F20298((BtEnv *) self);
}

void func_battle_01F22EC0(BtDemotInfo *self)
{
    int n;
    int n2;

    n2 = -1;
    n = 0;
    if (D_battle_01F5E270->x0 == self) {
        n2 = D_battle_01F5E270->x4;
    } else {
loop_2:
        n += 1;
        if (n < 0xA) {
            if (D_battle_01F5E270[n].x0 == self) {
                n2 = D_battle_01F5E270[n].x4;
            } else {
                goto loop_2;
            }
        }
    }
    if ((n2 != -1) && (D_battle_01F79104 != n2)) {
        func_0010F9E8();
        func_0010F818(n2);
        D_battle_01F79104 = n2;
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D218);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D230);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D248);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D260);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D278);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D290);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D2A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D2B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D2D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D2E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D2F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D308);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D320);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D338);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D350);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D370);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D390);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D3A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D3B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D3D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D3E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D3F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D408);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D418);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D428);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D438);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D450);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D468);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D480);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D498);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D4B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D4C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D4D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D4E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D4F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D508);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D518);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D530);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D550);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D568);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D590);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D5B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D5D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D5F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D608);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D620);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D638);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D650);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D668);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D678);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D690);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D6A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D6B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D6D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D6E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D6F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D708);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D718);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D730);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D740);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D758);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D768);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D778);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D790);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D7A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D7B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D7D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D7E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D7F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D808);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D818);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D830);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D840);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D848);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D850);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D858);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6D860);

struct Dm { char *s; int name0; int p[6]; };
static inline int same2(int *a, int *b)
{
    return *a == *b;
}
void func_battle_01F22F68(void)
{
    int a[8];
    int i, sel, m, ok;
    struct Dm *dm;
    sel = 0;
    a[0] = 0;
    func_battle_01F28368(a);
    D_battle_01F79104 = -1;
    dm = (struct Dm *) D_battle_01F5D838;
    for (i = 0; i < 0x47; i++) {
        if (same2(&D_battle_01F5E2E0->x0, &dm[i].name0)) {
            sel = i;
            break;
        }
    }
    m = func_0014DAB0(0x4000, 0x10, 0x10, 8, -1);
    for (i = 0; i < 0x47; i++) {
        func_0014DD50(m, "%s", ((struct Dm *) D_battle_01F5D838)[i].s);
    }
    func_0014DD50(m, "全デモ自動実行");
    func_0014DD50(m, "全デモ簡易自動実行");
    func_0014DD50(m, "全デモロードテスト");
    func_0014DD50(m, "処理落ちテスト（開発機専用）");
loop:
    sel = func_0014DDF8(m, sel);
    if (sel >= 0) {
        func_0014E4A0(m);
        if (sel == 0x47) {
            func_battle_01F23B80(0, 0, -1, -1);
        } else if (sel == 0x48) {
            func_battle_01F23B80(1, 0, -1, -1);
        } else if (sel == 0x49) {
            func_battle_01F23B80(2, 0, -1, -1);
        } else if (sel == 0x4A) {
            func_battle_01F23B80(3, 0, -1, -1);
        } else if (func_battle_01F23278(D_battle_01F5E2E0, (BtDemotInfo3 *) &((struct Dm *) D_battle_01F5D838)[sel])) {
            ((void (*)(BtDemotInfo *)) func_battle_01F23AA0)(D_battle_01F5E2E0);
            if (D_battle_01F5E2E0->x0 == 0x14) {
                func_0010F9E8();
                func_0010F818(0xD);
                D_battle_01F79104 = 0xD;
            } else {
                func_battle_01F22EC0(D_battle_01F5E2E0->x14);
            }
            func_battle_01F4FF60(0, 0, 1);
            D_001D3A44 = 0;
            func_battle_01F24FE8(D_battle_01F5E2E0);
            ok = func_battle_01F28F28(D_battle_01F5E2E0->x0);
            if (ok) {
                func_battle_01F50768();
            }
            func_battle_01F26C30(D_battle_01F5E2E0);
            while (func_battle_01F28358()) {
                if (func_battle_01F3E868()) {
                    func_battle_01F28A40();
                    break;
                }
                hhTaskTrans();
            }
            func_battle_01F259B8();
            if (ok) {
                func_battle_01F507A8();
            }
            if (D_001D3A44 >= 2) {
                func_001433A8("****SlowDown %d ****\n", D_001D3A44);
            }
            func_battle_01F4FFB0();
        }
        func_0014E438(m);
        goto loop;
    }
    func_0014DC50(m);
    func_battle_01F28910();
}

int func_battle_01F23278(BtDemotInfo *self, BtDemotInfo3 *info)
{
    int m, r;
    self->x0 = info->x4;
    if (info->x8 == 0) {
        self->x4 = 0;
    }
    if (info->x10 >= 0) {
        self->xC = info->x10;
    }
    if (info->x10 < 0 && (self->xC == 0 || self->xC == 0x10 || self->xC == 0x24)) {
        self->xC = 2;
    }
    if (info->x14 >= 0) {
        self->x10 = info->x14;
    }
    if (info->x14 < 0 && self->x10 == 0) {
        self->x10 = 3;
    }
    if (info->x18 >= 0) {
        *(int *) &self->x14 = info->x18;
    }
    if (info->x18 < 0 && *(int *) &self->x14 == 0) {
        *(int *) &self->x14 = 6;
    }
    if (info->x1C >= 0) {
        self->x18 = info->x1C;
    }
    m = func_0014DAB0(0x4000, 0x20, 0x13, 0xA, -1);
    for (;;) {
        func_0014E3C0(m);
        func_0014DD50(m, "●%s", info->x0);
        func_0014DD50(m, "　左又は右　　:%s", self->x4 ? "Ｒ" : "Ｌ");
        func_0014DD50(m, "　アングル　　:%d", self->x8);
        func_0014DD50(m, "　エヴァ１　　:%s", func_battle_01F23798(self->xC));
        func_0014DD50(m, "　エヴァ２　　:%s", func_battle_01F23798(self->x10));
        func_0014DD50(m, "　使徒    　　:%s", func_battle_01F23798(*(int *) &self->x14));
        func_0014DD50(m, "　背景    　　:%s", D_battle_01F5E2C0[self->x18]);
        func_0014DD50(m, "　ケーブル　　:%s", self->x24 ? "On" : "Off");
        func_0014DD50(m, "　ダミープラグ:%s", self->x28 ? "On" : "Off");
        func_0014DD50(m, "　時間帯  　　:%s", D_battle_01F5E2D0[self->x2C]);
        r = func_0014DDF8(m, D_battle_01F5E314);
        if (r < 0) {
            goto end;
        }
        D_battle_01F5E314 = r;
        switch (r) {
        default:
            func_001051D0("btdemot.c", 0x156, "0");
            goto end;
        case 0:
            goto end;
        case 1:
            if (info->x8 != 0) {
                self->x4 = !self->x4;
            }
            continue;
        case 2:
            self->x8++;
            if (self->x8 >= info->xC) {
                self->x8 = 0;
            }
            continue;
        case 3:
            if (info->x10 == -1) {
                func_battle_01F237C8((int) D_battle_01F5E118, (int) &self->xC);
            }
            if (info->x10 == -3) {
                func_battle_01F237C8((int) D_battle_01F5E130, (int) &self->xC);
            }
            if (info->x10 == -4) {
                func_battle_01F237C8((int) D_battle_01F5E150, (int) &self->xC);
            }
            continue;
        case 4:
            if (info->x14 == -1) {
                func_battle_01F237C8((int) D_battle_01F5E118, (int) &self->x10);
            }
            continue;
        case 5:
            if (info->x18 == -1) {
                func_battle_01F237C8((int) &D_battle_01F5E170, (int) &self->x14);
            }
            if (info->x18 == -2) {
                func_battle_01F237C8((int) &D_battle_01F5E198, (int) &self->x14);
            }
            if (info->x18 == -3) {
                func_battle_01F237C8((int) &D_battle_01F5E1C0, (int) &self->x14);
            }
            if (info->x18 == -4) {
                func_battle_01F237C8((int) &D_battle_01F5E1E0, (int) &self->x14);
            }
            if (info->x18 == -5) {
                func_battle_01F237C8((int) &D_battle_01F5E200, (int) &self->x14);
            }
            if (info->x18 == -6) {
                func_battle_01F237C8((int) &D_battle_01F5E220, (int) &self->x14);
            }
            if (info->x18 == -7) {
                func_battle_01F237C8((int) &D_battle_01F5E248, (int) &self->x14);
            }
            continue;
        case 6:
            if (info->x1C == -1) {
                func_battle_01F23940(&self->x18);
            }
            continue;
        case 7:
            self->x24 = !self->x24;
            continue;
        case 8:
            self->x28 = !self->x28;
            continue;
        case 9:
            func_battle_01F239F0(&self->x2C);
            continue;
        }
    }
end:
    func_0014DC50(m);
    return r == 0;
}

void *func_battle_01F23798(int a)
{
    if (a == 0) {
        return "－－－－－";
    }
    return func_battle_01F566B0(a);
}

void func_battle_01F237C8(int a, int b)
{
    func_battle_01F426C8((int *) a, (int *) b, 0x4000, 0x120);
}

int func_battle_01F237E8(int *p, int *p2)
{
    int c = 0, i;
    void *w = func_0014C5D0(0x4000, 0x120, 0x10, 1, -1);
    void *m;
    func_0014C670(w, "表示するエヴァを選んでください。");
    m = func_0014DAB0(0x4000, 0x10, 0xA, 6, -1);
    func_0014DD50(m, "%s", "ランダム");
    for (i = 0; p[i] != 0; i++) {
        if (p[i] == *p2) {
            c = i;
        }
        func_0014DD50(m, "%s", func_battle_01F566B0(p[i]));
    }
    c = func_0014DDF8(m, c);
    func_0014DC50(m);
    if (c > 0) {
        *p2 = p[c - 1];
    } else {
        *p2 = -1;
    }
    func_0014C610(w);
    return c == 0;
}

int func_battle_01F23940(int *p)
{
    int *ptr;
    int n;
    int n2;
    int n3;
    int n4;

    n4 = 2;
    n3 = func_0014DAB0(0x4000, 0x120, 0xA, 3, -1);
    ptr = D_battle_01F5E2C0;
    do {
        n = *ptr;
        ptr += 1;
        n4 -= 1;
        func_0014DD50(n3, "%s", n);
    } while (n4 >= 0);
    n2 = func_0014DDF8(n3, 0);
    func_0014DC50(n3);
    if (n2 >= 0) {
        *p = n2;
    }
    return n2 == 0;
}

int func_battle_01F239F0(int *p)
{
    int *ptr;
    int n;
    int n2;
    int n3;
    int n4;

    n4 = 2;
    n3 = func_0014DAB0(0x4000, 0x120, 0xA, 3, -1);
    ptr = D_battle_01F5E2D0;
    do {
        n = *ptr;
        ptr += 1;
        n4 -= 1;
        func_0014DD50(n3, "%s", n);
    } while (n4 >= 0);
    n2 = func_0014DDF8(n3, 0);
    func_0014DC50(n3);
    if (n2 >= 0) {
        *p = n2;
    }
    return n2 == 0;
}

void func_battle_01F23AA0(void)
{

}

void func_battle_01F23AA8(BtDemotInfo4 *self)
{
    func_001433A8("scene:%d(%s)\n", self->x0, func_battle_01F56410(self->x0));
    func_001433A8("rl   :%d(%s)\n", self->x4, self->x4 ? "R" : "L");
    func_001433A8("angle:%d    \n", self->x8);
    func_001433A8("eva0 :%d(%s)\n", self->xC, func_0015BD80(self->xC));
    func_001433A8("eva1 :%d(%s)\n", self->x10, func_0015BD80(self->x10));
    func_001433A8("angel:%d(%s)\n", self->x14, func_0015BD80(self->x14));
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemot", func_battle_01F23B80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DB20);

struct Lv { char *name; int *list; };
static inline void addAll(int *w, int *list)
{
    for (; *list >= 0; list++) {
        func_battle_01F24720((void *) w, *list);
    }
}
static inline void addAll2(int *w, int *list)
{
    int *p;
    for (p = list; *p >= 0; p++) {
        func_battle_01F24720((void *) w, *p);
    }
}
void func_battle_01F24610(void)
{
    int v[8];
    int w[4];
    int cur = 0;
    int m, i, n;
    int *p;
    func_battle_01F4CFA8();
    hhTaskSleep(5);
    v[0] = 0;
    func_battle_01F28368(v);
    while (1) {
        do {
            m = func_0014DAB0(0x4000, 0x4000, 0x13, 8, -1);
            for (i = 0; i < 0x12; i++) {
                func_0014DD50(m, D_battle_01F6DB20, ((struct Lv *) D_battle_01F5ED88)[i].name);
            }
            n = func_0014DDF8(m, cur);
            func_0014DC50(m);
        } while (n < 0);
        cur = n;
        w[0] = 0;
        w[1] = 0;
        {
            int *l = ((int **) ((struct Lv *) &((int *) D_battle_01F5ED88)[1] + cur))[0];
            i = 0;
            while (l[i] >= 0) {
                func_battle_01F24720((void *) w, l[i]);
                i++;
            }
        }
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", jtbl_battle_01F6DB30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", jtbl_battle_01F6DB50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DB70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DB88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DB98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DBB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DBC8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DBE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DBF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DC10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DC18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DC28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DC38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DC40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DC50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DC60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DC70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DC78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DC80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DC90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DCA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DCB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DCC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DCD0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DCD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DCE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DCE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DCF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DD08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DD10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DD28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DD38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DD50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DD68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DD80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DD98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DDB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DDC8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DDE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DDF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DE08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DE18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DE28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DE38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DE48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DE60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DE70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DE88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DEA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DEB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DED0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DEE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DEF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DF08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DF20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DF38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DF48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DF50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DF58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DF60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DF68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DF80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DF88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DF98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DFA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DFB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DFC8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DFD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DFE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6DFF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6E008);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6E018);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6E020);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6E030);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6E038);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6E040);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6E048);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6E050);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemot", D_battle_01F6E058);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemot", func_battle_01F24720);

struct Mi { int a[8]; };
int func_battle_01F24DB0(BtDemotInfo5 *arg0, BtDemotInfo *arg1)
{
    struct Mi a, b;
    int r = 0;
    int n = arg0->x4;
    int k;
    hhTaskSleep(5U);
    func_0014AF30((void *) &a);
    hhTaskTrans();
    func_battle_01F22EC0(arg1->x14);
    func_battle_01F26C30(arg1);
    while (func_battle_01F28358() != 0) {
        hhTaskTrans();
        if (n > 0) {
            n--;
            if (n == 0) {
                func_battle_01F28A40();
                break;
            }
        }
        k = func_0012A358(0);
        if (k & 8) {
            func_battle_01F28A40();
            break;
        }
        if (k & 4) {
            r = 1;
            func_battle_01F28A40();
            break;
        }
        if (k & 0x600) {
            r = 2;
            break;
        }
    }
    func_battle_01F259B8();
    hhTaskSleep(5U);
    func_0014AF30((void *) &b);
    hhTaskTrans();
    if (b.a[0] > a.a[0] || b.a[5] > a.a[5]) {
        func_001433A8("何か漏れてます。%d,%d to %d,%d\n", b.a[0], a.a[0], b.a[5], a.a[5]);
    }
    arg0->x0++;
    return r;
}
