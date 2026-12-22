#include "common.h"
#include "battle.h"

void func_battle_01F19F00(void)
{
    int n;

    n = func_00146858("btl/btimtext.bin");
    D_battle_01F79038->x0 = n;
    if (n == -1) {
        func_001051D0("btim.c", 0x42, "btim->file!=-1");
    }
}

void func_battle_01F19F58(void)
{
    func_001468F0(D_battle_01F79038->x0);
}

void func_battle_01F19F78(int a, BtEnv *env)
{
    int n;

    func_battle_01F0FBD0(env);
    n = func_00147218(func_001469B8(D_battle_01F79038->x0, a));
    D_battle_01F79038->x4 = n;
    if (n == -1) {
        func_001051D0("btim.c", 0x5D, "btim->text!=-1");
    }
    D_battle_01F79038->x8 = env->x20C;
    D_battle_01F79038->xC = 1;
}

void func_battle_01F1A008(void)
{
    func_00147338(D_battle_01F7903C);
}

int func_battle_01F1A028(int a, int b, int c)
{
    return func_00147398(D_battle_01F7903C, (a & 0xFF) + (((c & 0xFF) << 0x10) + ((b & 0xFF) << 8)));
}

int func_battle_01F1A060(int a, int b, int c)
{
    return func_battle_01F1A028(a, b, c) + 8;
}

int func_battle_01F1A080(char *buf)
{
    return func_001615B0((char **) buf);
}

void func_battle_01F1A098(int a, BtImInfo *self, ...)
{
    hh_va_list ap;
    int w = D_battle_01F79038->x8;
    __builtin_stdarg_start(ap, self);
    if (D_battle_01F79038->xC != 0) {
        D_battle_01F79038->xC = 0;
        func_battle_01F4EA98(w, func_battle_01F58438(a), 0x28);
    } else {
        func_battle_01F4EBC8(w, func_battle_01F58438(a));
    }
    func_battle_01F4ECC0(w, self->x0, (int) (self + 2), ap);
}

void func_battle_01F1A158(BtEnv *env)
{
    BtImInfo2 local;

    local.x8 = func_00159D20();
    *(BtEnv * *) ((char *) &local + 0x4) = env;
    if ((func_battle_01F1A2B8(&local) == 0) && (func_battle_01F1A1C8((BtImInfo2 *) &local) == 0)) {
        func_battle_01F1A660((BtImInfo5 *) &local);
        btFlagOn(env->flag, 22);
    }
}

int func_battle_01F1A1C0(void)
{
    return 0;
}

int func_battle_01F1A1C8(BtImInfo2 *self)
{
    char buf[32];
    func_00161070();
    func_battle_01F59510(1, -1, (char *) D_battle_01F62778);
    if (func_001680F8(self->xC) != 0) {
        func_battle_01F59510(-1, 0, (char *) D_battle_01F62980);
    }
    if (self->xC == 4) {
        func_battle_01F59510(-1, 3, (char *) D_battle_01F62990);
    }
    func_battle_01F1A5C0(self);
    func_001BE248(buf, (char *) D_battle_01F629A8, func_battle_01F560E0(self->x10));
    func_battle_01F59510(-1, 4, buf);
    self->x0 = func_00161348();
    func_001614C8();
    if (self->x0 == 0) {
        func_battle_01F1A548(self, (int) D_battle_01F5D078, 4);
    }
    return ~self->x0 == 0;
}

int func_battle_01F1A2B8(BtImInfo3 *self)
{
    BtEnv *env;
    BtUnit **unit;
    BtUnit *unit2;
    int n;
    int n2;
    int n3;

    env = self->x4;
    func_00161070();
    func_battle_01F59510(1, 0, (char *) D_battle_01F62778);
    if (self->x8 != 4) {
        func_battle_01F59510(-1, 4, func_battle_01F560E0(4));
    }
    n3 = 0;
    if ((int) env->xAC > 0) {
        unit = &env->xB0;
        do {
            unit2 = *unit;
            unit += 1;
            n2 = unit2->xC;
            if (n2 != self->x8) {
                func_battle_01F59510(-1, n2, func_battle_01F560E0(n2));
            }
            n3 += 1;
        } while (n3 < (int) env->xAC);
    }
    self->xC = func_00161348();
    func_001614C8();
    n = self->xC;
    if (n != 0) {
        if (func_001680F8(n) == 0) {

        } else {
            self->x14 = func_battle_01F0DEF8(env, self->xC);
        }
    }
    return self->xC == 0;
}

void func_battle_01F1A3D8(BtUnit *unit)
{
    BtImInfo5 im;
    BtEnv *e = unit->xAC;
    if (!btFlagGet(e->flag, 23)) {
        *(BtPid *) &im.xC = unit->xC;
        im.x4 = e;
        im.x14 = (BtEvaInfo3 *) unit;
        im.x8 = 4;
        func_battle_01F1A548((BtImInfo2 *) &im, (char *) D_battle_01F5D080, 4);
        if (im.x0 != 4 || func_battle_01F1A5C0((BtImInfo2 *) &im) != 0) {
            func_battle_01F1A660(&im);
        }
    }
}

struct Im5 { int x0; BtEnv *e; int x8; int xC; int x10; void *x14; int pad[2]; };
void func_battle_01F1A458(BtImInfo4 *arg0)
{
    struct Im5 s;
    BtEnv *e = (BtEnv *) arg0->xAC;
    if (btFlagGet((char *) e + 4, 7)) {
        return;
    }
    if (func_001682D0(arg0->xC, func_00159D20()) == 0) {
        return;
    }
    s.x8 = arg0->xC;
    s.xC = func_00159D20();
    s.e = e;
    if (s.xC == 4) {
        func_battle_01F1A548((void *) &s, (int) D_battle_01F5D088, 2);
    } else {
        s.x14 = (void *) func_battle_01F0DEF8(e, s.xC);
        if (s.x14 == NULL) {
            return;
        }
        func_battle_01F1A548((void *) &s, (int) D_battle_01F5D090, 4);
    }
    if (s.x0 == 4 && func_battle_01F1A5C0((void *) &s) == 0) {
        return;
    }
    func_battle_01F1A660((BtImInfo5 *) &s);
}

void func_battle_01F1A548(BtImInfo2 *self, char *buf, int c)
{
    do {
        self->x0 = buf[func_0010CC00(c)];
    } while (self->x0 == 0 && (btFlagGet(&self->x14->x16, 2) || self->x8 == func_00159D20()));
}

int func_battle_01F1A5C0(BtImInfo2 *self)
{
    int n = 5;
    goto start;
retry:
    if (--n == 0) {
        return 0;
    }
start:
    self->x10 = func_0010CC00(0x10) + 1;
    if (self->x10 == self->x8 || self->x10 == self->xC || func_00167FA0(self->x10) == 0 || func_001682D0(self->x8, self->x10) == 0 || func_001682D0(self->xC, self->x10) == 0) {
        goto retry;
    }
    return 1;
}

void func_battle_01F1A660(BtImInfo5 *self)
{
    BtEvaInfo3 *info;
    int n;
    int n2;
    int n3;

    func_battle_01F1AB68(self);
    func_battle_01F19F78(3, self->x4);
    n3 = self->x0;
    switch (n3) {
    case 0:
        func_battle_01F1A7D0(self->x8, self->xC, func_00166E88(self->xC));
        break;
    case 1:
        info = self->x14;
        func_battle_01F1A888(self->x8, self->xC, func_0015D0F0(info->x4, (int) (info->x20 * 0x64) / func_battle_01F3CFD0(info)));
        break;
    case 2:
        func_battle_01F1A940(self->x8, self->xC, func_00152BC8(self->xC));
        break;
    case 3:
        func_battle_01F1A9C8(self->x8, func_battle_01F449A0());
        break;
    case 4:
        n2 = func_00152C40(self->xC, self->x10);
        n = func_00152C78(self->xC, self->x10);
        func_battle_01F1AA28(self->x8, self->xC, self->x10, func_battle_01F1AAB0(n2, n, func_00152C08(self->xC, self->x10)));
        break;
    }
    func_battle_01F1A008();
}

void func_battle_01F1A7D0(int a, int b, int c2)
{
    int k;
    func_battle_01F1A098(a, func_battle_01F1A028(1, a, 0));
    switch (c2) {
    case 4:
    default:
        func_001051D0("btim003.c", 0x17B, "0");
    case 0:
    case 1:
        k = 2;
        break;
    case 2:
        k = 3;
        break;
    case 3:
        k = 4;
        break;
    }
    func_battle_01F1A098(b, func_battle_01F1A028(k, b, 0));
}

void func_battle_01F1A888(int a, int b, int c2)
{
    int k;
    func_battle_01F1A098(a, func_battle_01F1A028(5, a, 0));
    switch (c2) {
    case 4:
    default:
        func_001051D0("btim003.c", 0x196, "0");
    case 0:
    case 1:
        k = 6;
        break;
    case 2:
        k = 7;
        break;
    case 3:
        k = 8;
        break;
    }
    func_battle_01F1A098(b, func_battle_01F1A028(k, b, 0));
}

void func_battle_01F1A940(int a, int b, int c)
{
    int n;

    func_battle_01F1A098(a, func_battle_01F1A028(9, a, 0));
    n = 0xA;
    if (c < 0x42) {
        n = (c >= 0x23) ? 0xB : 0xC;
    }
    func_battle_01F1A098(b, func_battle_01F1A028(n, b, 0));
}

void func_battle_01F1A9C8(int a, int b)
{
    func_battle_01F1A098(a, func_battle_01F1A028(0xD, a, 0));
    func_battle_01F1A098(4, func_battle_01F1A028(0xE, 4, b));
}

void func_battle_01F1AA28(int a, int b, int c, int d)
{
    char *ptr;

    ptr = func_001695D8(a, c);
    func_battle_01F1A098(a, func_battle_01F1A028(0xF, a, 0), ptr);
    func_battle_01F1A098(b, func_battle_01F1A028(d, b, 0));
}

int func_battle_01F1AAB0(int a2, int b2, int c2)
{
    int a = __builtin_abs(a2);
    int b = __builtin_abs(b2);
    int c = __builtin_abs(c2);
    if (a >= b) {
        if (a >= c) {
            goto x;
        }
        goto z;
    }
    if (b >= c) {
        goto y;
    }
    goto z;
x:
    if (a2 >= 0x190) {
        return 0x10;
    }
    return a2 >= -0x18F ? 0x11 : 0x12;
y:
    if (b2 >= 0x190) {
        return 0x13;
    }
    return b2 >= -0x18F ? 0x14 : 0x15;
z:
    if (c2 >= 0x190) {
        return 0x16;
    }
    return c2 >= -0x18F ? 0x17 : 0x18;
}

void func_battle_01F1AB68(BtImInfo5 *self)
{
    func_001433A8("------------im003_arg_dump(%p)\n", self);
    func_001433A8("topic  :%s\n", func_battle_01F1AC18(self->x0));
    func_001433A8("active :%s\n", func_battle_01F560E0(self->x8));
    func_001433A8("passive:%s\n", func_battle_01F560E0(self->xC));
    func_001433A8("eva    :%p\n", self->x14);
    func_001433A8("target :%s\n", func_battle_01F560E0(self->x10));
    func_001433A8("env    :%p\n", self->x4);
}

__asm__(".align 3");

void *func_battle_01F1AC18(int a)
{
    switch (a) {
    default:
        return "???";
    case 0:
        return "Wound";
    case 1:
        return "Damage";
    case 2:
        return "AT";
    case 4:
        return "Like";
    case 3:
        return "Hint";
    }
}

void func_battle_01F1AC98(void)
{
    D_battle_01F63440->x20C = func_battle_01F4E898();
    func_battle_01F1ACD0(D_battle_01F63440);
    func_battle_01F4E8C8((int) D_battle_01F63440->x20C);
}

void func_battle_01F1ACD0(BtEnv *env2)
{
    struct Im { int kind; BtEnv *env; int a, b, c; } m;
    int cur = 0;
    int w;
    m.env = env2;
    m.a = 1;
    m.b = 2;
    m.c = 3;
    m.kind = 0;
    w = func_0014DAB0(0x4000, 0x4000, 0xA, 5, -1);
loop:
    func_0014E3C0(w);
    func_0014DD50(w, "●実行");
    func_0014DD50(w, "話　題:%s", func_battle_01F1AC18(m.kind));
    func_0014DD50(w, "話し手:%s", func_battle_01F560E0(m.a));
    func_0014DD50(w, "聞き手:%s", func_battle_01F560E0(m.b));
    func_0014DD50(w, "第三者:%s", func_battle_01F560E0(m.c));
    cur = func_0014DDF8(w, cur);
    switch (cur) {
    case 0:
        func_0014E4A0(w);
        switch (m.kind) {
        case 0:
            func_battle_01F1AF48((BtImInfo6 *) &m);
            break;
        case 1:
            func_battle_01F1AFC0((BtImInfo7 *) &m);
            break;
        case 2:
            func_battle_01F1B038((BtImInfo8 *) &m);
            break;
        case 3:
            func_battle_01F1B0B0((BtImInfo9 *) &m);
            break;
        case 4:
            func_battle_01F1B128((BtImInfo10 *) &m);
            break;
        }
        func_0014E438(w);
        goto loop;
    case 1:
        if (++m.kind >= 5) {
            m.kind = 0;
        }
        goto loop;
    case 2:
        m.a = func_battle_01F430E8(m.a, (int *) D_battle_01F5D098);
        goto loop;
    case 3:
        m.b = func_battle_01F430E8(m.b, (int *) D_battle_01F5D098);
        goto loop;
    case 4:
        m.c = func_battle_01F43170(m.c);
        goto loop;
    }
    func_0014DC50(w);
}

void func_battle_01F1AF08(BtEnv *env)
{
    do {
        hhTaskTrans();
        func_battle_01F4ECF0(env->x20C);
    } while (func_battle_01F3E770(0x40) == 0);
}

void func_battle_01F1AF48(BtImInfo6 *self)
{
    int *ptr;
    int n;
    int n2;

    n2 = 2;
    ptr = D_battle_01F5D0B8;
    do {
        n2 -= 1;
        func_battle_01F19F78(3, self->x4);
        n = *ptr;
        func_battle_01F1A7D0(self->x8, self->xC, n);
        ptr += 1;
        func_battle_01F1AF08(self->x4);
        func_battle_01F1A008();
    } while (n2 >= 0);
}

void func_battle_01F1AFC0(BtImInfo7 *self)
{
    int *ptr;
    int n;
    int n2;

    n2 = 2;
    ptr = D_battle_01F5D0C8;
    do {
        n2 -= 1;
        func_battle_01F19F78(3, self->x4);
        n = *ptr;
        func_battle_01F1A888(self->x8, self->xC, n);
        ptr += 1;
        func_battle_01F1AF08(self->x4);
        func_battle_01F1A008();
    } while (n2 >= 0);
}

void func_battle_01F1B038(BtImInfo8 *self)
{
    int *ptr;
    int n;
    int n2;

    n2 = 2;
    ptr = D_battle_01F5D0D8;
    do {
        n2 -= 1;
        func_battle_01F19F78(3, self->x4);
        n = *ptr;
        func_battle_01F1A940(self->x8, self->xC, n);
        ptr += 1;
        func_battle_01F1AF08(self->x4);
        func_battle_01F1A008();
    } while (n2 >= 0);
}

void func_battle_01F1B0B0(BtImInfo9 *self)
{
    int *ptr;
    int n;
    int n2;

    n2 = 7;
    ptr = D_battle_01F5D0E8;
    do {
        n2 -= 1;
        func_battle_01F19F78(3, self->x4);
        n = *ptr;
        func_battle_01F1A9C8(self->x8, n);
        ptr += 1;
        func_battle_01F1AF08(self->x4);
        func_battle_01F1A008();
    } while (n2 >= 0);
}

void func_battle_01F1B128(BtImInfo10 *self)
{
    int *ptr;
    int n;
    int n2;

    n2 = 8;
    ptr = D_battle_01F5D108;
    do {
        n2 -= 1;
        func_battle_01F19F78(3, self->x4);
        n = *ptr;
        func_battle_01F1AA28(self->x8, self->xC, self->x10, n);
        ptr += 1;
        func_battle_01F1AF08(self->x4);
        func_battle_01F1A008();
    } while (n2 >= 0);
}

int func_battle_01F1B1A8(BtUnit *unit, int b)
{
    int id[4];
    BtEnv *e = unit->xAC;
    int w = ((int (*)(void)) func_battle_01F590D0)();
    func_battle_01F19F78(0x11, unit->xAC);
    func_battle_01F0D490(e, 0);
    func_battle_01F104B8(e, unit->xA0);
    id[0] = unit->x4;
    func_battle_01F35AB8(id, e->x208);
    if (b != 0) {
        func_battle_01F582F0(0, func_battle_01F1A060(1, 0, id[0]));
    }
    func_battle_01F582F0(0, func_battle_01F1A060(3, 0, 0));
    if (func_battle_01F1A080((char *) D_battle_01F5D130) == 0) {
        func_0010FBB0(0x105E);
        func_battle_01F3BE18(unit);
        hhTaskTrans();
        func_battle_01F58380(w, (BtImInfo *) func_battle_01F1A028(2, w, id[0]));
    } else {
        func_battle_01F10540(e);
    }
    func_battle_01F1A008();
}

int func_battle_01F1B2C8(BtUnit *unit, int b)
{
    int id[4];
    BtEnv *e = unit->xAC;
    int w = ((int (*)(void)) func_battle_01F590F0)();
    func_battle_01F19F78(0x12, unit->xAC);
    func_0010FBB0(0x105D);
    id[0] = unit->x4;
    func_battle_01F35AB8(id, e->x208);
    if (func_battle_01F3BF18(unit) == 0) {
        func_battle_01F3BD68(unit, b);
        func_battle_01F58380(w, (BtImInfo *) func_battle_01F1A028(1, w, id[0]));
    } else {
        func_battle_01F3BE98(unit);
        func_battle_01F3BD68(unit, b);
        func_battle_01F58380(w, (BtImInfo *) func_battle_01F1A028(2, w, id[0]));
    }
    func_battle_01F1A008();
}

void func_battle_01F1B3B8(BtUnit *unit, BtUnit *unit2)
{
    char a[128], b[128];
    int w, v;
    char *f, *n, *g;
    func_battle_01F19F78(0x13, unit->xAC);
    if (func_battle_01F3DFA8(unit2) != 0) {
        func_battle_01F582C8(0, func_battle_01F1A060(4, 0, 0));
    } else {
        w = unit->x40;
        v = unit2->x40;
        f = func_battle_01F1A060(1, 0, 0);
        n = func_battle_01F1B528(unit, a);
        func_battle_01F582F0(0, f, n, func_battle_01F1B548(unit2, b));
        if (func_battle_01F1A080((char *) D_battle_01F5D140) == 0) {
            func_0010FBB0(0x1049);
            func_battle_01F3BF28(unit, unit2);
            if (w != 0) {
                f = func_battle_01F1A060(2, 0, 0);
                n = func_battle_01F41710(w);
                func_battle_01F582F0(0, f, n, func_battle_01F41710(v));
            } else {
                g = func_battle_01F1A060(3, 0, 0);
                func_battle_01F582F0(0, g, func_battle_01F41710(v));
            }
        }
    }
    func_battle_01F1A008();
}

int func_battle_01F1B528(BtUnit *unit, int b)
{
    return func_battle_01F1B568(unit->x40, (int) unit->x2C, (char *) b);
}

int func_battle_01F1B548(BtUnit *unit, int b)
{
    return func_battle_01F1B568(unit->x40, -1, (char *) b);
}

char *func_battle_01F1B568(int a, int b, char *buf)
{
    char s[32];
    int n;
    BtMiscInfo *m;
    int r;
    if (a == 0) {
        func_001BE248(buf, "装備なし");
        return buf;
    }
    m = (void *) func_battle_01F415A0(a);
    r = func_001BE248(buf, "%s", func_battle_01F41710(a));
    if (((int *) m)[3] != -1) {
        n = func_001BE248(s, "残弾%s", func_001527C8(b != -1 ? b : ((int *) m)[3]));
        for (n = 0x1D - r - n; n > 0; n--) {
            func_001BE2D8(buf, " ");
        }
        func_001BE2D8(buf, s);
    }
    return buf;
}

void func_battle_01F1B660(BtUnit *unit, BtUnit *unit2)
{
    char buf[128];
    BtImInfo *info;
    BtImInfo *info2;
    BtImInfo *info3;
    int n;
    void *ptr;

    func_battle_01F19F78(0x17, unit->xAC);
    n = unit->x40;
    info = func_battle_01F1A060(1, 0, 0);
    func_battle_01F582F0(0, info, func_battle_01F1B528(unit, (int) buf));
    if (func_battle_01F1A080((char *) D_battle_01F5D150) == 0) {
        func_0010FBB0(0x1049);
        func_battle_01F3BF28(unit, unit2);
        if (n != 0) {
            info3 = func_battle_01F1A060(2, 0, 0);
            ptr = func_battle_01F41710(n);
            func_battle_01F582F0(0, info3, ptr, func_battle_01F41710(3));
        } else {
            info2 = func_battle_01F1A060(3, 0, 0);
            func_battle_01F582F0(0, info2, func_battle_01F41710(3));
        }
    }
    func_battle_01F1A008();
}

void func_battle_01F1B780(BtUnit *unit)
{
    BtImInfo *info;
    BtImInfo *info2;
    int n;

    n = unit->x40;
    func_battle_01F19F78(0x55, unit->xAC);
    info = func_battle_01F1A060(1, 0, 0);
    func_battle_01F582F0(0, info, func_battle_01F41710(n));
    if (func_battle_01F1A080((char *) D_battle_01F5D160) == 0) {
        func_0010FBB0(0x1049);
        func_battle_01F3BFE0(unit);
        info2 = func_battle_01F1A060(2, 0, 0);
        func_battle_01F582F0(0, info2, func_battle_01F41710(n));
    }
    func_battle_01F1A008();
}

void func_battle_01F1B840(int a, int b)
{
    BtImInfo *info;

    func_battle_01F19F78(0x55, (BtEnv *) b);
    info = func_battle_01F1A060(4, 0, 0);
    func_battle_01F582F0(0, info, func_battle_01F56480(a));
    func_battle_01F1A008();
}
