#include "common.h"


/* A small sprintf: %s, %d and %D (full-width Shift-JIS digits), with the flags + (sign),
 * - (left-justify strings), 0 (zero padding) and a width. */
typedef __builtin_va_list hh_va_list;

extern const char D_00215280[];                                 /* _ctype_ (newlib) */
extern int func_001BE7EC(const char *s);                        /* strlen */
extern void *func_001BCF94(void *d, const void *s, int n);      /* memcpy */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern char *func_001BE6D8(char *d, const char *s);             /* strcpy */

#define isdigit(c) ((D_00215280 + 1)[(int)(c)] & 4)

/* Number of decimal digits. */
int func_00150388(int v)
{
    int n = 1;
    int a = v < 0 ? -v : v;

    while (a >= 10) {
        a /= 10;
        n++;
    }
    return n;
}

#ifdef NON_MATCHING /* registers: the original keeps len in s3 and pad in s2, and uses beq where we use beql */
char *func_001503D0(char *d, const char *s, int flags, int width)
{
    int len = func_001BE7EC(s);
    int pad = width - len;

    if (width == 0 || pad <= 0) {
        func_001BE6D8(d, s);
        return d + len;
    }
    if (flags & 2) {
        func_001BCF94(d, s, len);
        d += len;
        func_001BD148(d, ' ', pad);
        d += pad;
    } else {
        func_001BD148(d, ' ', pad);
        d += pad;
        func_001BCF94(d, s, len);
        d += len;
    }
    return d;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_2063f0", func_001503D0);
#endif

char *func_001504C0(char *d, int v, int flags, int width)
{
    int sign;
    int n;
    int p;
    int k;
    int a;

    if (v < 0)
        flags |= 1;
    sign = flags & 1;
    width -= sign;
    n = func_00150388(v);
    if (flags & 4) {
        if (sign)
            *d++ = v < 0 ? '-' : '+';
        while (n < width) {
            width--;
            *d++ = '0';
        }
    } else {
        while (n < width) {
            width--;
            *d++ = ' ';
        }
        if (sign)
            *d++ = v < 0 ? '-' : '+';
    }
    p = 1;
    for (k = 1; k < n; k++)
        p *= 10;
    a = v < 0 ? -v : v;
    for (k = 0; k < n; k++) {
        *d++ = a / p + '0';
        a %= p;
        p /= 10;
    }
    return d;
}

/* Full-width digits: two bytes each. */
unsigned char *func_00150650(unsigned char *d, int v, int flags, int width)
{
    int n;
    int pad;
    int p;
    int k;
    int a;

    n = func_00150388(v);
    if (width != 0) {
        pad = width - n;
        if (v < 0)
            pad -= 1;
        else
            pad -= flags & 1;
        while (pad > 0) {
            if (flags & 4) {
                *d++ = 0x82;            /* ０ */
                *d++ = 0x4F;
            } else {
                *d++ = 0x81;            /* 　 */
                *d++ = 0x40;
            }
            pad--;
        }
    }
    if (v < 0) {
        *d++ = 0x81;                    /* － */
        *d++ = 0x7C;
    } else if (flags & 1) {
        *d++ = 0x81;                    /* ＋ */
        *d++ = 0x7B;
    }
    p = 1;
    for (k = 1; k < n; k++)
        p *= 10;
    a = v < 0 ? -v : v;
    for (k = 0; k < n; k++) {
        *d++ = 0x82;
        *d++ = a / p + 0x4F;
        a %= p;
        p /= 10;
    }
    return d;
}

#ifdef NON_MATCHING /* the original keeps the default case's store separate from the plain-character store (ours shares the tail) */
char *func_001507C8(char *d, const unsigned char *fmt, ...)
{
    hh_va_list ap;
    int flags;
    int width;

    __builtin_stdarg_start(ap, fmt);
    while (*fmt != '\0') {
        if (*fmt == '%') {
            fmt++;
            width = 0;
            flags = 0;
            if (*fmt == '+') {
                fmt++;
                flags = 1;
            }
            if (*fmt == '-') {
                fmt++;
                flags |= 2;
            }
            if (*fmt == '0') {
                flags |= 4;
                fmt++;
            }
            while (isdigit(*fmt)) {
                width = width * 10 + *fmt - '0';
                fmt++;
            }
            switch (*fmt) {
            case 's':
                d = func_001503D0(d, __builtin_va_arg(ap, char *), flags, width);
                fmt++;
                break;
            case 'd':
                d = func_001504C0(d, __builtin_va_arg(ap, int), flags, width);
                fmt++;
                break;
            case 'D':
                d = func_00150650(d, __builtin_va_arg(ap, int), flags, width);
                fmt++;
                break;
            default:
                *d++ = *fmt++;
                break;
            }
            fmt++;
        } else {
            *d++ = *fmt++;
        }
    }
    *d = '\0';
    return d;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_2063f0", func_001507C8);
#endif

