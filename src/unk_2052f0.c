#include "common.h"


/* Small setters for rectangles, colours and points, and a one-line message box. */
typedef __builtin_va_list hh_va_list;

typedef struct Rect {
    int x, y, w, h;
} Rect;

extern int func_0014FBE8(int x, int w);                         /* align x */
extern int func_0014FC10(int y, int h);                         /* align y */
extern int func_001C0FC8(char *buf, const char *fmt, hh_va_list ap);   /* vsprintf */
extern unsigned int func_001BE7EC(const char *s);               /* strlen */
extern void *func_0014C5D0(int x, int y, int w, int h, int color);  /* debug message window */
extern void func_0014C670(void *win, const char *s);
extern void func_0014C7A0(void *win);
extern void func_0014C610(void *win);

/* An aligned rectangle (x, y: positions or 0x4000 for centred). */
void func_001490B8(Rect *r, int x, int y, int w, int h)
{
    r->w = w;
    r->x = func_0014FBE8(x, w);
    r->h = h;
    r->y = func_0014FC10(y, h);
}

void func_00149118(unsigned char *c, int r, int g, int b, int a)
{
    c[0] = r;
    c[1] = g;
    c[2] = b;
    c[3] = a;
}

void func_00149130(short *p, int x, int y)
{
    p[0] = x;
    p[1] = y;
}

void func_00149140(int *p, int a, int b, int c, int d, int e, int f)
{
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    p[4] = e;
    p[5] = f;
}

void func_00149160(int *p, int a, int b, int c, int d)
{
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
}

void func_00149178(Rect *dst, Rect *src)
{
    *dst = *src;
}

/* Show a formatted one-line message and wait for it to close. */
void func_001491A0(const char *fmt, ...)
{
    char buf[256];
    hh_va_list ap;
    void *win;

    __builtin_stdarg_start(ap, fmt);
    func_001C0FC8(buf, fmt, ap);
    win = func_0014C5D0(0x4000, 0x4000, (int)func_001BE7EC(buf) / 2 + 1, 1, -1);
    func_0014C670(win, buf);
    func_0014C7A0(win);
    func_0014C610(win);
}

