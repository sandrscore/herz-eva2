#include "common.h"


#include "hahig/hhobject.h"

#ifndef NULL
#define NULL 0
#endif

/* Text windows: up to 48 HahiG text objects with their size in characters. */
typedef __builtin_va_list hh_va_list;

typedef struct TextWin {
    HHObject *obj;                  /* +0x0 */
    int rows;                       /* +0x4 */
    int cols;                       /* +0x8 */
} TextWin;

typedef struct TextWins {
    TextWin win[48];                /* +0x000 */
    TextWin *slot[48];              /* +0x240 */
} TextWins;

extern TextWins D_002CB360;
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void hhObjectDestroy(HHObject *obj);
extern int hhObjectDrawPrioSet(HHObject *obj, int prio);
extern void func_001213D8(HHObject *obj, int show);
extern HHObject *func_00132938(int cols, int rows, int prio);  /* text create */
extern void func_00132330(HHObject *self, const char *fmt, hh_va_list ap);  /* hhTextVprintf */
extern void hhTextPrintf(HHObject *self, const char *fmt, ...);
extern void hhTextPutc(HHObject *self, unsigned short c);
extern void hhTextAddCR(HHObject *self);
extern void hhTextCls(HHObject *self);
extern void hhTextLinkTexAdd(HHObject *self, int id);
extern void func_00132B60(HHObject *self, int v);
extern void func_00132B70(HHObject *self, int v);
extern void func_00132B88(HHObject *self, int v);
extern void func_00132BC8(HHObject *self, int v);
extern void func_00132BE8(HHObject *self, int size);
extern void func_00132C70(HHObject *self, int v);
extern void func_00132CD0(HHObject *self, int v);
extern int *func_001479F8(void);                                /* font spacing */
extern int *func_00147A48(void);                                /* font cell size */
extern int func_00147C90(void);                                 /* cell height */
extern unsigned char *func_00148ED0(int i);                     /* palette colour */
extern int func_0014FBD0(int v, int lo, int hi);                /* clamp */
extern int func_0014FBE8(int x, int w);                         /* align x */
extern int func_0014FC10(int y, int h);                         /* align y */
int func_0014D528(int t);
int func_0014D5A0(int t);

#define my D_002CB360

int func_0014CE48(void)
{
    int i;

    for (i = 0; i < 48; i++) {
        if (my.slot[i] == NULL)
            return i;
    }
    return -1;
}

void func_0014CE90(void)
{
    func_001BD148(&my, 0, sizeof(my));
}

/* Move; 0x8000 keeps a coordinate, 0x4000 aligns it (see func_0014FBE8). */
void func_0014CEB8(int t, int x, int y)
{
    if (t != -1) {
        if (x != 0x8000) {
            if (x & 0x4000)
                x = func_0014FBE8(x, func_0014D528(t));
            my.slot[t]->obj->pos[0] = x;
            my.slot[t]->obj->flags |= 0x440000;
        }
        if (y != 0x8000) {
            if (y & 0x4000)
                y = func_0014FC10(y, func_0014D5A0(t));
            my.slot[t]->obj->pos[1] = y;
            my.slot[t]->obj->flags |= 0x440000;
        }
    }
}

int func_0014CFB0(int x, int y, int cols, int rows, int color)
{
    int t;

    t = func_0014CE48();
    if (t != -1) {
        my.slot[t] = &my.win[t];
        my.slot[t]->cols = cols;
        my.slot[t]->rows = rows;
        my.slot[t]->obj = func_00132938(cols, rows, color < 0 ? 0x18 : color);
        func_00132BE8(my.slot[t]->obj, func_00147C90());
        func_001213D8(my.slot[t]->obj, 1);
        func_0014CEB8(t, x, y);
    }
    return t;
}

void func_0014D0A0(int t)
{
    if (t != -1) {
        hhObjectDestroy(my.slot[t]->obj);
        my.slot[t] = NULL;
    }
}

__asm__(".align 3");             /* old-as bug: keeps the lui below from becoming lw */
void func_0014D0E8(int t, int prio)
{
    if (t != -1)
        hhObjectDrawPrioSet(my.slot[t]->obj, prio);
}

void func_0014D128(int t)
{
    if (t != -1)
        func_001213D8(my.slot[t]->obj, 1);
}

void func_0014D170(int t)
{
    if (t != -1)
        func_001213D8(my.slot[t]->obj, 0);
}

__asm__(".align 3");             /* old-as bug: keeps the lui below from becoming lw */
void func_0014D1B8(int t)
{
    if (t != -1)
        hhTextCls(my.slot[t]->obj);
}

void func_0014D1F8(int t, const char *s)
{
    if (t != -1)
        hhTextPrintf(my.slot[t]->obj, s);
}

void func_0014D238(int t, const char *fmt, ...)
{
    hh_va_list ap;

    __builtin_stdarg_start(ap, fmt);
    if (t != -1)
        func_00132330(my.slot[t]->obj, fmt, ap);
}

void func_0014D2A8(int t, const char *fmt, hh_va_list ap)
{
    if (t != -1)
        func_00132330(my.slot[t]->obj, fmt, ap);
}

void func_0014D2E8(int t, int v)
{
    if (t != -1) {
        v = func_0014FBD0(0x100 - v * 2, 0, 0xFF);
        func_00132B88(my.slot[t]->obj, v);
    }
}

void func_0014D358(int t, int v)
{
    if (t != -1) {
        v = func_0014FBD0(0x100 - v * 2, 0, 0xFF);
        func_00132CD0(my.slot[t]->obj, v);
    }
}

void func_0014D3C8(int t, int v)
{
    if (t != -1) {
        v = func_0014FBD0(v * 2, 0, 0xFF);
        func_00132B70(my.slot[t]->obj, v);
    }
}

void func_0014D430(int t, int v)
{
    if (t != -1) {
        v = func_0014FBD0(v * 2, 0, 0xFF);
        func_00132C70(my.slot[t]->obj, v);
    }
}

void func_0014D498(int t, int v)
{
    if (t != -1)
        func_00132B60(my.slot[t]->obj, v);
}

int func_0014D4D8(int t)
{
    if (t != -1)
        return my.slot[t]->rows;
    return 0;
}

int func_0014D500(int t)
{
    if (t != -1)
        return my.slot[t]->cols;
    return 0;
}

/* Width in pixels. */
int func_0014D528(int t)
{
    int n;
    int *cell, *sp;

    if (t != -1) {
        n = my.slot[t]->cols;
        if (n > 0) {
            cell = func_00147A48();
            sp = func_001479F8();
            return (cell[0] + sp[0]) * n - sp[0];
        }
    }
    return 0;
}

/* Height in pixels. */
int func_0014D5A0(int t)
{
    int n;
    int *cell, *sp;

    if (t != -1) {
        n = my.slot[t]->rows;
        if (n > 0) {
            cell = func_00147A48();
            sp = func_001479F8();
            return (cell[1] + sp[1]) * n - sp[1];
        }
    }
    return 0;
}

__asm__(".align 3");             /* old-as bug: keeps the lui below from becoming lw */
void func_0014D618(int t, int k)
{
    unsigned char *c;

    if (t != -1) {
        c = func_00148ED0(k);
        do {
            func_00132BC8(my.slot[t]->obj, c[3] << 24 | c[2] << 16 | c[1] << 8 | c[0]);
        } while (0);
    }
}

void func_0014D690(int t, int c)
{
    if (t != -1) {
        if (c == '\n')
            hhTextAddCR(my.slot[t]->obj);
        else
            hhTextPutc(my.slot[t]->obj, c);
    }
}

void func_0014D700(int t, int id)
{
    if (t != -1)
        hhTextLinkTexAdd(my.slot[t]->obj, id);
}
