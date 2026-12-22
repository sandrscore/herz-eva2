/* Game side: C library routines beyond gamelib.c. Text output has to be formatted
 * here, because the PC's printf expects other variable argument lists. */
#include "platform.h"

typedef __SIZE_TYPE__ size_t;
typedef __builtin_va_list va_list;
unsigned func_001BE7EC(const char *s);
char *func_001BE6D8(char *d, const char *s);
#define va_arg __builtin_va_arg

CROSS void desktop_format_double(char *out, char kind, int precision, double value);
CROSS void desktop_log(const char *text);

/* One conversion of %[flags][width][.precision][l]kind. Sizes follow the EE:
 * int has 4 bytes, long and long long 8. */
int func_001C0FC8(char *out, const char *f, va_list ap)     /* vsprintf */
{
    static const char low[] = "0123456789abcdef", high[] = "0123456789ABCDEF";
    char *o = out;

    while (*f) {
        char digits[400], sign = 0;
        const char *s = digits, *prefix = "";
        int left = 0, zero = 0, plus = 0, alt = 0, width = 0, precision = -1, wide = 0, n = 0;

        if (*f != '%') {
            *o++ = *f++;
            continue;
        }
        for (f++;; f++) {
            if (*f == '-') left = 1;
            else if (*f == '0') zero = 1;
            else if (*f == '+') plus = '+';
            else if (*f == ' ') plus = plus ? plus : ' ';
            else if (*f == '#') alt = 1;
            else break;
        }
        if (*f == '*') {
            width = va_arg(ap, int), f++;
            if (width < 0)
                left = 1, width = -width;
        }
        for (; *f >= '0' && *f <= '9'; f++)
            width = width * 10 + *f - '0';
        if (*f == '.') {
            precision = 0;
            if (*++f == '*')
                precision = va_arg(ap, int), f++;
            for (; *f >= '0' && *f <= '9'; f++)
                precision = precision * 10 + *f - '0';
        }
        for (; *f == 'l' || *f == 'h'; f++)
            wide |= *f == 'l';
        switch (*f) {
        case 'd': case 'i': case 'u': case 'x': case 'X': case 'o': case 'p': {
            int base = *f == 'x' || *f == 'X' || *f == 'p' ? 16 : *f == 'o' ? 8 : 10;
            char *e = digits + sizeof(digits);
            unsigned long long v;
            if (*f == 'd' || *f == 'i') {
                long long x = wide ? va_arg(ap, long long) : va_arg(ap, int);
                sign = x < 0 ? '-' : plus;
                v = x < 0 ? -(unsigned long long)x : (unsigned long long)x;
            } else {
                v = wide ? va_arg(ap, unsigned long long) : va_arg(ap, unsigned);
            }
            if (*f == 'p' || (alt && base == 16 && v))
                prefix = *f == 'X' ? "0X" : "0x";
            if (precision >= 0)
                zero = 0;
            if (precision < 0)
                precision = 1;
            for (; v || n < precision; v /= base, n++)
                *--e = (*f == 'X' ? high : low)[v % base];
            s = e;
            break;
        }
        case 'c':
            digits[0] = va_arg(ap, int), n = 1, zero = 0;
            break;
        case 's':
            s = va_arg(ap, const char *);
            if (!s)
                s = "(null)";
            while ((precision < 0 || n < precision) && s[n])
                n++;
            zero = 0;
            break;
        case 'e': case 'E': case 'f': case 'g': case 'G': {
            double v = va_arg(ap, double);
            if (v < 0 || (v == 0 && 1 / v < 0))
                sign = '-', v = -v;
            else
                sign = plus;
            desktop_format_double(digits, *f, precision < 0 ? 6 : precision, v);
            while (digits[n])
                n++;
            break;
        }
        case 0:
            goto done;
        default:
            digits[0] = *f, n = 1;
        }
        f++;
        int pad = width - n - (sign != 0) - (prefix[0] ? 2 : 0);
        for (; pad > 0 && !left && !zero; pad--)
            *o++ = ' ';
        if (sign)
            *o++ = sign;
        while (*prefix)
            *o++ = *prefix++;
        for (; pad > 0 && !left; pad--)
            *o++ = '0';
        while (n--)
            *o++ = *s++;
        for (; pad > 0; pad--)
            *o++ = ' ';
    }
done:
    *o = 0;
    return o - out;
}

int func_001BE248(char *out, const char *f, ...)            /* sprintf */
{
    va_list ap;
    __builtin_va_start(ap, f);
    int n = func_001C0FC8(out, f, ap);
    __builtin_va_end(ap);
    return n;
}

int func_001C0FA0(const char *f, va_list ap)                /* vprintf */
{
    char text[4096];
    int n = func_001C0FC8(text, f, ap);
    desktop_log(text);
    return n;
}

int abs(int x) { return x < 0 ? -x : x; }
unsigned strlen(const char *s) { return func_001BE7EC(s); }
char *strcpy(char *d, const char *s) { return func_001BE6D8(d, s); }
unsigned long long func_001B9A70(float x) { return (unsigned long long)x; }   /* __fixunssfdi */

void *func_001BCF94(void *d, const void *s, int n) { return __builtin_memcpy(d, s, n); }
int func_001BCF00(const void *a, const void *b, int n) { return __builtin_memcmp(a, b, n); }

char *func_001BE2D8(char *d, const char *s)                 /* strcat */
{
    __builtin_strcpy(d + __builtin_strlen(d), s);
    return d;
}

char *func_001BEA00(char *d, const char *s, int n)          /* strncat */
{
    char *e = d + __builtin_strlen(d);
    while (n-- > 0 && *s)
        *e++ = *s++;
    *e = 0;
    return d;
}

char *func_001BE404(const char *s, int c)                   /* strchr */
{
    for (; *s != (char)c; s++)
        if (!*s)
            return 0;
    return (char *)s;
}

char *func_001BC298(const char *s, int c) { return func_001BE404(s, c); }   /* index */

char *func_001BEF28(const char *s, int c)                   /* strrchr */
{
    const char *found = 0;
    do
        if (*s == (char)c)
            found = s;
    while (*s++);
    return (char *)found;
}

int func_001BEBB0(const char *a, const char *b, int n)      /* strncmp */
{
    for (; n > 0; n--, a++, b++)
        if (*a != *b || !*a)
            return (unsigned char)*a - (unsigned char)*b;
    return 0;
}

static int lower(int c) { return c >= 'A' && c <= 'Z' ? c + 32 : c; }

int func_001BE928(const char *a, const char *b, int n)      /* strncasecmp */
{
    for (; n > 0; n--, a++, b++)
        if (lower(*a) != lower(*b) || !*a)
            return lower(*(unsigned char *)a) - lower(*(unsigned char *)b);
    return 0;
}

char *func_001BF4C8(char *s)                                /* strupr */
{
    for (char *p = s; *p; p++)
        if (*p >= 'a' && *p <= 'z')
            *p -= 32;
    return s;
}

/* The order of equal elements differs between sorts, so this is newlib's. */
typedef int Compare(const void *, const void *);

static void swap(char *a, char *b, int n)
{
    while (n--) {
        char t = *a;
        *a++ = *b;
        *b++ = t;
    }
}

static char *median(char *a, char *b, char *c, Compare *cmp)
{
    return cmp(a, b) < 0 ? (cmp(b, c) < 0 ? b : cmp(a, c) < 0 ? c : a)
                         : (cmp(b, c) > 0 ? b : cmp(a, c) < 0 ? a : c);
}

void func_001BD2D8(void *base, unsigned n, int es, Compare *cmp)    /* qsort */
{
    char *a = base, *pa, *pb, *pc, *pd, *pn;
    int d, r, swapped;
again:
    swapped = 0;
    if (n < 7) {
        for (char *pm = a + es; pm < a + n * es; pm += es)
            for (char *pl = pm; pl > a && cmp(pl - es, pl) > 0; pl -= es)
                swap(pl, pl - es, es);
        return;
    }
    char *pm = a + n / 2 * es;
    if (n > 7) {
        char *pl = a;
        pn = a + (n - 1) * es;
        if (n > 40) {
            d = n / 8 * es;
            pl = median(pl, pl + d, pl + 2 * d, cmp);
            pm = median(pm - d, pm, pm + d, cmp);
            pn = median(pn - 2 * d, pn - d, pn, cmp);
        }
        pm = median(pl, pm, pn, cmp);
    }
    swap(a, pm, es);
    pa = pb = a + es;
    pc = pd = a + (n - 1) * es;
    for (;;) {
        while (pb <= pc && (r = cmp(pb, a)) <= 0) {
            if (r == 0) {
                swapped = 1;
                swap(pa, pb, es);
                pa += es;
            }
            pb += es;
        }
        while (pb <= pc && (r = cmp(pc, a)) >= 0) {
            if (r == 0) {
                swapped = 1;
                swap(pc, pd, es);
                pd -= es;
            }
            pc -= es;
        }
        if (pb > pc)
            break;
        swap(pb, pc, es);
        swapped = 1;
        pb += es;
        pc -= es;
    }
    if (!swapped) {
        for (pm = a + es; pm < a + n * es; pm += es)
            for (char *pl = pm; pl > a && cmp(pl - es, pl) > 0; pl -= es)
                swap(pl, pl - es, es);
        return;
    }
    pn = a + n * es;
    r = pa - a < pb - pa ? pa - a : pb - pa;
    swap(a, pb - r, r);
    r = pd - pc < pn - pd - es ? pd - pc : pn - pd - es;
    swap(pb, pn - r, r);
    if ((r = pb - pa) > es)
        func_001BD2D8(a, r / es, es, cmp);
    if ((r = pd - pc) > es) {
        a = pn - r;
        n = r / es;
        goto again;
    }
}

/* newlib's generator. */
static unsigned long long rand_next = 1;
void func_001BDCC8(unsigned seed) { rand_next = seed; }
int func_001BDCE0(void)
{
    rand_next = rand_next * 6364136223846793005ull + 1;
    return rand_next >> 32 & 0x7FFFFFFF;
}

char *func_001BEF78(const char *s, const char *find)        /* strstr */
{
    int n = __builtin_strlen(find);
    for (; *s || !n; s++)
        if (func_001BEBB0(s, find, n) == 0)
            return (char *)s;
    return 0;
}

/* The game takes its whole heap from the C library once (malloc.c). */
void *func_001BC2B0(int align, int size)                    /* memalign */
{
    extern char D_39ADE0[], D_1E00000[];
    static char *top = D_39ADE0;
    char *p = (char *)(((unsigned)top + align - 1) & -align);
    if (p + size > D_1E00000)
        platform_fail(__FILE__, __LINE__, "heap size");
    top = p + size;
    return p;
}

int func_001BC208(const char *s)                                    /* atoi */
{
    int n = 0, minus;
    while (*s == ' ' || (*s >= '\t' && *s <= '\r'))
        s++;
    minus = *s == '-';
    if (*s == '-' || *s == '+')
        s++;
    while (*s >= '0' && *s <= '9')
        n = n * 10 + *s++ - '0';
    return minus ? -n : n;
}
