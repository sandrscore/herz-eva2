#include "common.h"
#include "battle.h"

/* Multiplies two packed colours: each channel is a * b / 128, at most 255. The arguments are
   colours, not objects. The original is handwritten MMI code. See notes/MATCH_AUDIT.md. */
HHObject *func_battle_01F57E80(HHObject *obj, HHObject *obj2)
{
#ifdef __R5900__
    __asm__ __volatile__(
        ".set noreorder\n"
        "lw $8, %0\n"
        "daddu $9, %2, $0\n"
        "pextlb $8, $0, $8\n"
        "pextlb $9, $0, $9\n"
        "pmulth $0, $8, $9\n"
        "addi $9, $0, 0xFF\n"
        "pmfhl.lh $8\n"
        "psrlh $8, $8, 7\n"
        "pcpyh $9, $9\n"
        "pcgth $9, $8, $9\n"
        "por $8, $8, $9\n"
        "ppacb $8, $8, $8\n"
        "sw $8, %0\n"
        "nop\n"
        ".set reorder\n"
        : "=m" (obj) : "m" (obj), "r" (obj2) : "$8", "$9", "hi", "lo");
    return obj;
#else
    unsigned int a = (unsigned int) obj;
    unsigned int b = (unsigned int) obj2;
    unsigned int out = 0;
    int i;

    for (i = 0; i < 32; i += 8) {
        unsigned int c = (((a >> i) & 0xFF) * ((b >> i) & 0xFF)) >> 7;
        out |= (c > 0xFF ? 0xFF : c) << i;
    }
    return (HHObject *) out;
#endif
}

struct Sp2 { short x, y; };
static inline float radOf(int a)
{
    return (((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
}
static inline float roundF(float x)
{
    if (x >= 0.0f) {
        x += 0.5f;
    }
    if (x < 0.0f) {
        x -= 0.5f;
    }
    return x;
}
static inline int angOf(float x, float y)
{
    return (int) (atan2f(y, x) * 32768.0f / PI) & 0xFFFF;
}
static inline int midOf(int a, int b)
{
    int m = (a + b + 0x8000) / 2;
    m &= 0xFFFF;
    if (m < a || m >= a + 0x8000) {
        m = (m + 0x8000) & 0xFFFF;
    }
    return m;
}
void func_battle_01F57ED0(HHObject *arg0, short *arg1, int arg2, int arg3, int arg4)
{
    struct Sp2 *s, *d, *buf;
    int prev = 0, cur = 0;
    int i, m;
    float r, x, y, k;
    if (arg3 < 2 || arg4 <= 0) {
        return;
    }
    if (arg4 == 1) {
        hhPrimAddFLines(arg0, arg1, arg2, arg3);
        return;
    }
    s = (struct Sp2 *) arg1;
    buf = func_0014A420(arg3 * 8);
    d = buf;
    for (i = 0; i < arg3; i++) {
        if (i != arg3 - 1) {
            cur = angOf(s[1].x - s[0].x, s[1].y - s[0].y);
            if (i == 0) {
                prev = cur;
            }
        }
        m = midOf(prev, cur);
        k = func_001B51E8(radOf(m - cur));
        r = arg4 * 0.5f * k;
        if (r < 0.0f) {
            r = -r;
        }
        x = roundF(r * cosf(radOf(m)));
        y = roundF(r * func_001B51E8(radOf(m)));
        d->x = s->x + x;
        d->y = s->y + y;
        d++;
        d->x = s->x - x;
        d->y = s->y - y;
        d++;
        s++;
        prev = cur;
    }
    func_0012C7E8(arg0, buf, arg2, arg3 * 2);
    func_0014A530(buf);
}

void func_battle_01F58270(HHObject *obj, int b, int c, int d)
{
    hhPrimAddFLine(obj, b, c, b, c, d);
}

void func_battle_01F58290(BtRingInfo *self, char *buf)
{
    int n;

    n = self->xE4->xC;
    if (n != 0) {
        func_0014B1E0((void *) n, buf);
    }
}

void func_battle_01F582C8(int a, char *buf)
{
    func_001623E0(a, 0, 0, 0, buf);
}

void func_battle_01F582F0(int a, char *fmt, ...)
{
    hh_va_list ap;
    __builtin_stdarg_start(ap, fmt);
    func_001C0FC8((char *) D_battle_01FE5C50, fmt, ap);
    func_001623E0(a, 0, 0, 0, (char *) D_battle_01FE5C50);
}

void func_battle_01F58380(int a, BtImInfo *self, ...)
{
    hh_va_list ap;
    __builtin_stdarg_start(ap, self);
    func_001C0FC8((char *) D_battle_01FE5C50, (char *) (self + 2), ap);
    func_00161830(a);
    func_00161C08(self->x0);
    func_00162210(a, 0, 0, 0, (char *) D_battle_01FE5C50, self->x0);
    func_00161928();
}

__asm__(".align 3");

struct Bk { int x0; short n; int p[3]; int t[8]; };
int func_battle_01F58438(int arg0)
{
    struct Bk *b = (struct Bk *) D_battle_01F632C0;
    int i;
    for (i = 0; i < b->n; i++) {
        if (b->t[i] == arg0) {
            goto found;
        }
    }
    goto end;
found:
    switch (arg0) {
    case 1:
        if (func_battle_01F44AB0() == 0 && func_battle_01F44AF0() == 0) {
            arg0 = 0x3E;
        } else {
            arg0 = 0x3F;
        }
        break;
    case 2:
        arg0 = 0x41;
        break;
    case 3:
        arg0 = 0x43;
        break;
    case 13:
        arg0 = 0x45;
        break;
    case 15:
        arg0 = 0x46;
        break;
    }
end:
    return arg0;
}

int func_battle_01F58510(int a)
{
    switch (a) {
    default:
        return a;
    case 1:
        return 0x3E;
    case 2:
        return 0x41;
    case 3:
        return 0x43;
    case 13:
        return 0x45;
    case 15:
        return 0x46;
    }
}
