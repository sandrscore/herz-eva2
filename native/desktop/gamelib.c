/* Game side: the library routines and globals that game code expects from the
 * EE image. tools/gamecc.py renames the C library names to game_*. */
#include "platform.h"
#include "loop.h"

typedef __SIZE_TYPE__ size_t;

void *memcpy(void *d, const void *s, size_t n)
{
    void *r = d;
    __asm__ volatile("rep movsb" : "+D"(d), "+S"(s), "+c"(n) : : "memory");
    return r;
}

void *memset(void *d, int c, size_t n)
{
    void *r = d;
    __asm__ volatile("rep stosb" : "+D"(d), "+c"(n) : "a"(c) : "memory");
    return r;
}

void *memmove(void *d, const void *s, size_t n)
{
    char *to = d;
    const char *from = s;
    if (to <= from || to >= from + n)
        return memcpy(d, s, n);
    while (n--)
        to[n] = from[n];
    return d;
}

int memcmp(const void *a, const void *b, size_t n)
{
    const unsigned char *x = a, *y = b;
    for (; n; n--, x++, y++)
        if (*x != *y)
            return *x - *y;
    return 0;
}

float sqrtf(float x)
{
    __asm__("sqrtss %0, %0" : "+x"(x));
    return x;
}

void *func_001BD148(void *d, int c, int n) { return memset(d, c, n); }

unsigned func_001BE7EC(const char *s)               /* strlen */
{
    const char *e = s;
    while (*e)
        e++;
    return e - s;
}

char *func_001BE6D8(char *d, const char *s)         /* strcpy */
{
    return memcpy(d, s, func_001BE7EC(s) + 1);
}

char *func_001BED68(char *d, const char *s, int n)  /* strncpy */
{
    for (int i = 0; i < n; i++)
        d[i] = *s ? *s++ : 0;
    return d;
}

char *strcpy(char *d, const char *s) { return func_001BE6D8(d, s); }

int strcmp(const char *a, const char *b)
{
    while (*a && *a == *b)
        a++, b++;
    return (unsigned char)*a - (unsigned char)*b;
}

int func_001BE594(const char *a, const char *b) { return strcmp(a, b); }

/* Debug output and the two assertion reporters. */
#ifdef EVA2_GAME
extern const char *D_0021583C, *D_00215848;
extern int D_00215840;
#else
int func_001433A8(const char *fmt, ...) { (void)fmt; return 0; }

const char *D_0021583C, *D_00215844, *D_00215848;
int D_00215840;

/* Frame and mode globals that hold pointers. */
void (*D_00219000)(void);
signed char D_00219004;
const char *D_001DC338[] = {0, "prog/title.bin", "prog/free.bin", "prog/battle.bin",
                            "prog/ending.bin", "prog/minigame.bin"};
#endif
int func_00134B58(const char *fmt, ...)
{
    (void)fmt;
    platform_fail(D_0021583C, D_00215840, D_00215848);
}

void func_001051D0(const char *file, int line, const char *expr) { platform_fail(file, line, expr); }
