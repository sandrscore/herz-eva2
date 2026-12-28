#include "common.h"
#include "battle.h"
#include "desktop_pointer.h"

void func_battle_01F2D820(void)
{
    D_battle_01F79FC0 = hhFileArchiveLoad("btl/operat.har");
}

void func_battle_01F2D848(void)
{
    func_00114F88(D_battle_01F79FC0);
}

void func_battle_01F2D868(int a)
{
    if (a != 0) {
        func_00138528(0x3F, 0x80);
        return;
    }
    func_00138838(0x3F);
}

void func_battle_01F2D898(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    func_battle_01F0FD40(env);
    func_battle_01F2D820();
    func_battle_01F2D868(1);
    func_battle_01F10750(env, 0);
    func_battle_01F106E8(env, "%1i攻撃リスト　%2i戻る");
    if (func_battle_01F2D938(unit) == 0) {
        func_battle_01F106E8(env, "%1i戻る　%2i戻る");
        func_battle_01F2DF00(unit);
    }
    func_battle_01F10750(env, 1);
    func_battle_01F2D868(0);
    func_battle_01F2D848();
}

static inline void btObjPosSet2(HHObject *o, float x, float y)
{
    o->pos[0] = x;
    o->flags |= 0x440000;
    o->pos[1] = y;
    o->flags |= 0x440000;
}
int func_battle_01F2D938(BtUnit *arg0)
{
    HHObject *o[4];
    int i, t, r, y;
    o[0] = func_battle_01F2DD10(arg0);
    o[1] = func_battle_01F2DC10(arg0);
    o[2] = func_battle_01F2DB68(arg0);
    o[3] = func_battle_01F2DAC8(arg0);
    for (t = 0; t <= 30; t++) {
        hhTaskTrans();
        for (i = 0; i < 4; i++) {
            y = func_0014FAF8(((short (*)[2]) D_battle_01F61350)[i][0], ((short (*)[2]) D_battle_01F61350)[i][1], t, 30);
            func_001213D8(o[i], 1);
            o[i]->pos[0] = 18.0f;
            o[i]->pos[1] = y;
            o[i]->flags |= 0x440000;
        }
    }
    while (1) {
        hhTaskTrans();
        DESKTOP_NEXT();
        if (func_battle_01F3E770(0x202C) != 0) {
            r = 0;
            func_0010FBB0(0x3D);
            break;
        }
        if (func_battle_01F3E770(0x4043) != 0) {
            r = 1;
            func_0010FBB0(0x4F);
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        func_battle_01F53528(o[i]);
    }
    return r;
}

int func_battle_01F2DAC8(BtUnit *unit)
{
    int n2;

    n2 = func_battle_01F2DEA0(3, 0x2E);
    func_battle_01F2DE18(D_battle_01F61360, n2);
    if (btFlagGet(unit->flag, 12)) {
        func_battle_01F53818((HHObject *) n2, "%s", "装備不可");
    } else {
        func_battle_01F53818((HHObject *) n2, "%s", func_battle_01F41710(unit->x40));
    }
    return n2;
}

int func_battle_01F2DB68(BtUnit *unit)
{
    int n2;

    n2 = func_battle_01F2DEA0(2, 0x30);
    func_battle_01F2DE18(D_battle_01F61370, n2);
    func_battle_01F53818((HHObject *) n2, "%s", func_001527C8((int) (((unit->x48 * 12.5f) / 0.1f) * 60.0f)));
    return n2;
}

int func_battle_01F2DC10(BtUnit *unit)
{
    int n3;

    n3 = func_battle_01F2DEA0(1, 0x32);
    func_battle_01F2DE18(D_battle_01F61380, n3);
    func_battle_01F2DE18(D_battle_01F61380 + 1, n3);
    func_battle_01F2DE18(D_battle_01F61380 + 2, n3);
    func_battle_01F2DE18(D_battle_01F61380 + 3, n3);
    func_battle_01F2DE18(D_battle_01F61380 + 4, n3);
    func_battle_01F53818((HHObject *) n3, "%s", func_001527C8((int) unit->x20));
    func_battle_01F53818((HHObject *) n3, "\n%s％", func_001527C8(func_battle_01F37AD0(unit)));
    func_battle_01F53818((HHObject *) n3, "\n%s％", func_001527C8((int) unit->x28));
    func_battle_01F53818((HHObject *) n3, "\n%s％", func_001527C8((int) unit->x24));
    return n3;
}

int func_battle_01F2DD10(BtUnit *unit)
{
    int o = func_battle_01F2DEA0(0, 0x34);
    int k;
    func_battle_01F2DE18(D_battle_01F613C0, o);
    switch (unit->x4) {
    default:
        func_001051D0("btinfo.c", 0x140, "0");
    case 1:
        k = 0;
        break;
    case 2:
        k = 1;
        break;
    case 3:
        k = 2;
        break;
    case 4:
        k = 3;
        break;
    case 5:
        k = 4;
        break;
    }
    if (unit->x8 != 0) {
        k = 5;
    }
    func_battle_01F2DE18((void *) ((char *) D_battle_01F613D0 + k * 0xC), o);
    func_battle_01F53818((HHObject *) o, "%s", func_battle_01F561B8(func_battle_01F3C358(unit)));
    return o;
}

HHObject *func_battle_01F2DE18(BtInfoInfo2 *self, int b)
{
    HHObject *n;

    n = func_battle_01F573A0((int) self->x6, self->x0, (int) self->x4);
    n->pos[0] = (float) self->x8;
    n->flags |= 0x440000;
    n->pos[1] = (float) self->xA;
    func_battle_01F59368(n, (HHObject *) b);
    return n;
}

int func_battle_01F2DEA0(int a, int b)
{
    HHObject *obj;

    obj = func_battle_01F534B8((BtInfoInfo11 *) ((char *) D_battle_01F61288 + (a * 0x14)), b);
    func_battle_01F53888(obj, 1);
    func_battle_01F538B8(obj, -0x10, 0x1E);
    return (int) obj;
}

int func_battle_01F2DF00(BtUnit *unit)
{
    struct { int a, b; int pad[2]; int l[68]; int c; int *d; int e; } s;
    int m, r;
    s.l[0] = 0;
    func_battle_01F3DC38(unit, (BtUlist *) s.l);
    if (s.l[0] <= 0) {
        func_001051D0("btinfo2.c", 0x3B, "al->num>0");
    }
    s.a = func_battle_01F2E1F8((void *) s.l);
    s.b = func_battle_01F2E260((void *) s.l[1], (int) unit->x2C);
    s.c = s.b;
    s.d = s.l;
    s.e = (int) unit->x2C;
    m = func_battle_01F2E128((BtInfoInfo5 *) &s.c);
    func_battle_01F2E000((void *) &s, m);
    r = func_0014DDF8(m, 0) < 0;
    func_battle_01F53528((HHObject *) s.a);
    func_battle_01F53528((HHObject *) s.b);
    func_battle_01F56FE8(m);
    return r;
}

struct Iv { int x0; int v[1]; };
struct Ih { int x0; struct Iv *x4; int x8; };
void func_battle_01F2DFD0(int arg0, struct Ih *arg1)
{
    ((void (*)(int, int, int)) func_battle_01F2E328)(arg1->x0, arg1->x4->v[arg0], arg1->x8);
}

void func_battle_01F2E000(BtInfoInfo4 *self, BtCharaInfo *info)
{
    int i, x;
    for (i = 0; i < 0x1F; i++) {
        hhTaskTrans();
        x = func_0014FAF8(D_battle_01F61418->x0, D_battle_01F61418->x2, i, 30);
        btObjPosSet((HHObject *) self->x0, x, 78.0f);
        func_001213D8((HHObject *) self->x0, 1);
        func_0014E900((int) info, x + 4, 0x64);
        func_battle_01F57040(info, 1);
        x = func_0014FAF8(D_battle_01F61418->x4, D_battle_01F61418->x6, i, 30);
        btObjPosSet((HHObject *) self->x4, x, 78.0f);
        func_001213D8((HHObject *) self->x4, 1);
    }
}

BtCharaInfo *func_battle_01F2E128(BtInfoInfo5 *self)
{
    struct { int n; int id[1]; } *p = (void *) self->x4;
    int m, i;
    m = func_battle_01F56FA0(9, p->n);
    func_0014E2B0(m, (void (*)(int, void *)) func_battle_01F2DFD0, self);
    func_0014E8B8(m);
    for (i = 0; i < p->n; i++) {
        func_0014DD50(m, func_battle_01F56898(p->id[i]));
    }
    func_battle_01F57000(m, -0x190, 0, 0x32);
    func_0014EA18(m);
    return (BtCharaInfo *) m;
}

int func_battle_01F2E1F8(int *p)
{
    int n3;
    int n2;

    n2 = *p * func_00147C90();
    D_battle_01F61288->x58 = n2 + 8;
    D_battle_01F61288->x56 = n2 + 0x1A;
    n3 = func_battle_01F2DEA0(4, 0x32);
    func_battle_01F2DE18(D_battle_01F61420, n3);
    return n3;
}

int func_battle_01F2E260(int a, int b)
{
    int n2;

    n2 = func_battle_01F2DEA0(5, 0x34);
    func_battle_01F2DE18(D_battle_01F61430, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 1, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 2, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 3, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 4, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 5, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 6, n2);
    func_battle_01F2DE18(D_battle_01F61430 + 7, n2);
    func_battle_01F2E328(n2, a, b);
    return n2;
}

void func_battle_01F2E328(HHObject *obj, int b2, int c)
{
    char b[128];
    int n = 1;
    if (b2 != 0x2C) {
        n = c;
    }
    func_battle_01F53818(obj, "%l%s", func_battle_01F2E6C8(b2, b));
    func_battle_01F53818(obj, "\n%s", func_battle_01F2E8C0(b2, b));
    func_battle_01F53818(obj, "\n%s", func_battle_01F2E7A8(b2, b));
    func_battle_01F53818(obj, "\n%s", func_battle_01F2E9D8(b2, b));
    func_battle_01F53818(obj, "\n%s", func_battle_01F2EA30(b2, b, n));
    func_battle_01F53818(obj, "\n%s", func_battle_01F2EAA8(b2, b));
    func_battle_01F53818(obj, "\n\n");
    func_battle_01F53818(obj, "\n%s", func_battle_01F2E458(b2, b, 0x80));
}

void *func_battle_01F2E458(int a, int b, int c)
{
    if (a == 0) {
        return "";
    }
    return func_battle_01F2E4B8(func_battle_01F41358(a), (unsigned char *) b, c);
}

char *func_battle_01F2E4B8(char *buf2, char *buf3, int c2)
{
    char *s = buf2;
    char *d = buf3;
    int n = 0;
    while (*s != 0) {
        if (!((d - buf3) + 9 * 2 + 1 < c2)) {
            func_001051D0("btinfo2.c", 0x112, "d-buf+9*2+1<size");
        }
        if (*s == '\n') {
            d = func_battle_01F2E660(d, 18 - n);
            *d++ = '\n';
            s++;
            n = 0;
        } else if (func_battle_01F2E698(*s) == 0) {
            if (n >= 18) {
                *d++ = '\n';
                n = 0;
            }
            *d++ = *s++;
            n++;
        } else {
            if (n >= 17) {
                *d++ = '\n';
                n = 0;
            }
            *d++ = *s++;
            *d++ = *s++;
            n += 2;
        }
    }
    if (!((d - buf3) + 9 * 2 + 1 < c2)) {
        func_001051D0("btinfo2.c", 0x122, "d-buf+9*2+1<size");
    }
    if (n != 0) {
        d = func_battle_01F2E660(d, 18 - n);
    }
    *d = 0;
    return buf3;
}

int func_battle_01F2E660(char *buf, int b)
{
    int n;
    char *ptr;

    n = b;
    ptr = buf;
    if (n > 0) {
        do {
            n -= 1;
            *ptr = -0x60;
            ptr += 1;
        } while (n > 0);
    }
    return (int) ptr;
}

int func_battle_01F2E698(int a)
{
    int n;
    int n3;

    n = a & 0xFF;
    n3 = 0;
    if (((unsigned int) (n - 0x81) < 0x1FU) || (n >= 0xE0)) {
        n3 = 1;
    }
    return n3;
}

char *func_battle_01F2E6C8(int a, char *buf)
{
    unsigned short *m;
    if (a == 0) {
        return "－－";
    }
    m = (void *) func_battle_01F40A50(a);
    if (m[16] & 0x2A) {
        if (m[16] & 0x15) {
            return "近接(短〜長)";
        }
        return "近接(長)";
    }
    if (m[16] & 0x15) {
        return "近接(短)";
    }
    func_001BE248(buf, "%sｍ", func_001527C8((int) (((float *) m)[3] * 12.5f / 0.1f + 0.5f)));
    return buf;
}

static inline void degH(char *s, int a)
{
    func_001BE248(s, "%s度(片側)", func_001527C8(func_battle_01F595C0(a)));
}
static inline void degS(char *s, int a)
{
    func_001BE248(s, "%s度", func_001527C8(func_battle_01F595C0(a)));
}
char *func_battle_01F2E7A8(int arg0, char *arg1)
{
    BtMiscInfo *m;
    int a;
    if (arg0 == 0) {
        return "－－";
    }
    m = (void *) func_battle_01F40A50(arg0);
    if (((unsigned short *) m)[16] & 0x3F) {
        switch (func_battle_01F2E9B0((void *) m)) {
        default:
            func_001051D0("btinfo2.c", 0x178, "0");
        case 1:
            a = 0xFA4;
            break;
        case 5:
            a = 0x4000;
            break;
        case 21:
            a = 0xC000;
            break;
        case 4:
            a = 0x182E;
            goto half;
        case 16:
            a = 0x4000;
            goto half;
        case 20:
            a = 0x582E;
half:
            degH(arg1, a);
            goto end;
        }
    } else {
        a = ((int *) m)[2];
    }
    degS(arg1, a);
end:
    return arg1;
}

char *func_battle_01F2E8C0(int a, int b)
{
    BtMiscInfo *m;
    if (a == 0) {
        return "－－";
    }
    m = (void *) func_battle_01F40A50(a);
    if (!(((unsigned short *) m)[16] & 0x3F)) {
        return "正面";
    }
    {
        switch (func_battle_01F2E9B0((void *) m)) {
        default:
            func_001051D0("btinfo2.c", 0x19D, "0");
            return "正面";
        case 4:
            return "斜め前";
        case 16:
            return "真横";
        case 5:
            return "正面〜斜め前";
        case 21:
            return "正面〜真横";
        case 20:
            return "斜め前〜真横";
        case 1:
            return "正面";
        }
    }
}

int func_battle_01F2E9B0(BtInfoInfo6 *self)
{
    int r;
    r = 0;
    if (self->x20 & 3) {
        r |= 1;
    }
    if (self->x20 & 0xC) {
        r |= 4;
    }
    if (self->x20 & 0x30) {
        r |= 0x10;
    }
    return r;
}

void *func_battle_01F2E9D8(int a, char *buf)
{
    if (a == 0) {
        return "－－";
    }
    func_001BE248(buf, "%s", func_001527C8(func_battle_01F40A50(a)->x4));
    return buf;
}

char *func_battle_01F2EA30(int a, char *buf, int c)
{
    int n;
    if (a == 0) {
none:
        return "－－";
    }
    n = func_battle_01F40A50(a)->x16;
    if (n <= 0) {
        goto none;
    }
    func_001BE248(buf, "%s", func_001527C8((c >= 0) ? c : n));
    return buf;
}

char *func_battle_01F2EAA8(int a2, char *buf)
{
    char a[16];
    char b[16];
    int n, s, f;
    char *t;
    if (a2 == 0) {
        return "－－";
    }
    n = func_battle_01F40A50(a2)->x10;
    s = n / 60;
    f = (n % 60 * 10 + 30) / 60;
    t = func_001526F0(s, a);
    func_001BE248(buf, "%s.%s秒", t, func_001526F0(f, b));
    return buf;
}

void func_battle_01F2EB68(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    func_battle_01F0FD40(env);
    func_battle_01F2D820();
    func_battle_01F2D868(1);
    func_battle_01F10750(env, 0);
    func_battle_01F106E8(env, "%1i戻る %2i戻る");
    func_battle_01F2EBE8(unit->x40);
    func_battle_01F10750(env, 1);
    func_battle_01F2D868(0);
    func_battle_01F2D848();
}

int func_battle_01F2EBE8(int a)
{
    int buf[2];
    buf[0] = func_battle_01F2ED70(a);
    buf[1] = func_battle_01F2EDD8(a);
    func_battle_01F2EC80(buf);
    while (1) {
        hhTaskTrans();
        DESKTOP_NEXT();
        if (func_battle_01F3E848() != 0) {
            func_0010FBB0(0x4F);
            break;
        }
        if (func_battle_01F3E918() != 0) {
            func_0010FBB0(0x3D);
            break;
        }
    }
    func_battle_01F53528((HHObject *) buf[0]);
    func_battle_01F53528((HHObject *) buf[1]);
    return 1;
}

void func_battle_01F2EC80(BtInfoInfo7 *self)
{
    HHObject **o = (HHObject **) self;
    int i;
    for (i = 0; i <= 30; i++) {
        hhTaskTrans();
        btObjPosSet(o[0], func_0014FAF8(D_battle_01F61490->x0, D_battle_01F61490->x2, i, 30), 78);
        func_001213D8(o[0], 1);
        btObjPosSet(o[1], func_0014FAF8(D_battle_01F61490->x4, D_battle_01F61490->x6, i, 30), 78);
        func_001213D8(o[1], 1);
    }
}

int func_battle_01F2ED70(int a)
{
    int n2;

    n2 = func_battle_01F2DEA0(6, 0x32);
    func_battle_01F2DE18(D_battle_01F61498, n2);
    func_battle_01F53818((HHObject *) n2, "%s", func_battle_01F41710(a));
    return n2;
}

int func_battle_01F2EDD8(int a)
{
    int n2;

    n2 = func_battle_01F2DEA0(7, 0x34);
    func_battle_01F2DE18(D_battle_01F614A8, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 1, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 2, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 3, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 4, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 5, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 6, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 7, n2);
    func_battle_01F2DE18(D_battle_01F614A8 + 8, n2);
    func_battle_01F2EEA0(n2, a);
    return n2;
}

void func_battle_01F2EEA0(int a, int b)
{
    char buf[128];
    int n2;

    n2 = func_battle_01F41628(b);
    func_battle_01F53818((HHObject *) a, "%l%s", func_battle_01F2E6C8(n2, buf));
    func_battle_01F53818((HHObject *) a, "\n%s", func_battle_01F2E7A8(n2, buf));
    func_battle_01F53818((HHObject *) a, "\n%s", func_battle_01F2E8C0(n2, (int) buf));
    func_battle_01F53818((HHObject *) a, "\n%s", func_battle_01F2E9D8(n2, buf));
    func_battle_01F53818((HHObject *) a, "\n%s", func_battle_01F2EA30(n2, buf, -1));
    func_battle_01F53818((HHObject *) a, "\n%s", func_battle_01F2EAA8(n2, buf));
    func_battle_01F53818((HHObject *) a, "\n%s", func_battle_01F2EFF0(b, buf));
    func_battle_01F53818((HHObject *) a, "\n");
    func_battle_01F53818((HHObject *) a, "\n%s", func_battle_01F2F088(b, (int) buf, 0x80));
}

void *func_battle_01F2EFF0(int a, char *buf)
{
    float val;
    char *n;

    if (a == 0) {
        return "－－";
    }
    val = func_battle_01F415A0(a)->x10;
    n = "影響無し";
    if (!(val >= 1.0f)) {
        func_001BE248(buf, "%s／５", func_001527C8((int) ((val + 0.1f) * 5.0f)));
        n = buf;
    }
    return n;
}

void *func_battle_01F2F088(int a, int b, int c)
{
    if (a == 0) {
        return "";
    }
    return func_battle_01F2E4B8(func_battle_01F41650(a), (unsigned char *) b, c);
}

void func_battle_01F2F0E8(void)
{
    int n;
    int n2;
    int i;
    int n3;

    n3 = 0;
    func_battle_01F2D820();
    n2 = func_0014DAB0(0x4000, 0x4000, 0xA, 8, -1);
    for (i = 0; i < 9; i += 1) {
        n = D_battle_01F61518[i];
        func_0014DD50(n2, "%s", func_battle_01F41710(n));
    }
loop_2:
    n3 = func_0014DDF8(n2, n3);
    if (n3 >= 0) {
        func_0014E4A0(n2);
        func_battle_01F2EBE8(D_battle_01F61518[n3]);
        func_0014E438(n2);
        goto loop_2;
    }
    func_0014DC50(n2);
    func_battle_01F2D848();
}

int func_battle_01F2F1D8(BtInfoInfo8 *self, int b, BtInfoInfo *info)
{
    int n2;

    func_battle_01F2D868(1);
    func_battle_01F10750(D_battle_01F63440, 0);
    n2 = func_battle_01F2F260(self, b, info);
    func_battle_01F10750(D_battle_01F63440, 1);
    func_battle_01F2D868(0);
    return n2;
}

struct Li { int n; int id[8]; };
static inline int liFind(struct Li *l, int id)
{
    int i;
    for (i = 0; i < l->n; i++) {
        if (l->id[i] == id) {
            return i;
        }
    }
    return -1;
}
int func_battle_01F2F260(BtInfoInfo8 *arg0, int arg1, BtInfoInfo *arg2)
{
    struct { int a, b, c, d; } s;
    struct { int a; void *b; } t;
    int k;
    struct Li *l = (struct Li *) arg0;
    int m, i;
    s.a = func_battle_01F2F478(arg0);
    k = func_battle_01F2EDD8(l->id[0]);
    s.b = k;
    t.a = k;
    t.b = arg0;
    m = (int) func_battle_01F2F3A8((void *) &t);
    i = liFind(l, arg1);
    if (i < 0) {
        i = 0;
    }
    func_0014E560(m, i);
    func_battle_01F2E000((void *) &s, (void *) m);
loop:
    i = func_0014DDF8(m, i);
    if (i >= 0 && func_battle_01F04AF8(l->id[i], arg2) != 0) {
        goto loop;
    }
    func_battle_01F53528((HHObject *) s.a);
    func_battle_01F53528((HHObject *) s.b);
    func_battle_01F56FE8((void *) m);
    return i >= 0;
}

void func_battle_01F2F380(int arg0, struct Ih *arg1)
{
    func_battle_01F2EEA0(arg1->x0, arg1->x4->v[arg0]);
}

int func_battle_01F2F3A8(BtInfoInfo10 *self)
{
    BtUlist *l = (BtUlist *) self->x4;
    int i;
    int m = func_battle_01F56FA0(9, l->x0);
    func_0014E2B0(m, (void (*)(int, void *)) func_battle_01F2F380, self);
    func_0014E8B8(m);
    for (i = 0; i < l->x0; i++) {
        func_0014DD50(m, func_battle_01F41710(((int *) l)[i + 1]));
    }
    func_battle_01F57000((BtCharaInfo *) m, -0x190, 0, 0x32);
    func_0014EA18(m);
    return m;
}

int func_battle_01F2F478(BtInfoInfo8 *self)
{
    int n3;
    int n2;

    n2 = self->x0 * func_00147C90();
    D_battle_01F61288->xA8 = n2 + 8;
    D_battle_01F61288->xA6 = n2 + 0x1A;
    n3 = func_battle_01F2DEA0(8, 0x32);
    func_battle_01F2DE18(D_battle_01F61540, n3);
    return n3;
}
