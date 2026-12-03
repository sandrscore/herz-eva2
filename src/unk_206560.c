#include "common.h"


/* Window frame from the "window01" sprite sheet: a 3x3 frame (corners, edges, centre) around
 * a rectangle, two arrows above and below it and a corner icon, which bob up and down. */
typedef struct WinRect {
    int x, y;                       /* +0x0 */
    int w, h;                       /* +0x8 */
} WinRect;

enum {
    FR_TL, FR_T, FR_TR,
    FR_L, FR_C, FR_R,
    FR_BL, FR_B, FR_BR,
    FR_UP, FR_DOWN, FR_KEY,
    FR_NUM
};

typedef struct Frame {
    WinRect *rect;                  /* +0x00 */
    int spr;                        /* +0x04 sheet */
    int part[FR_NUM];               /* +0x08 */
    int pad38;
    int w[FR_NUM];                  /* +0x3C */
    int pad6C;
    int h[FR_NUM];                  /* +0x70 */
    int count;                      /* +0xA0 frame counter */
    int right;                      /* +0xA4 arrows at the right instead of centred */
} Frame;

extern signed char D_001DA310[40];                              /* bob offsets */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern void func_0014B258(int no, int mask, int on);
extern void func_0014B410(int no);                              /* show */
extern void func_0014B458(int no);                              /* hide */
extern void func_0014B5A0(int no, int x, int y);                /* position */
extern void func_0014B668(int no, int prio);
extern void func_0014B6C8(int no, int v);
extern int func_0014B898(const char *name, int x, int y, int prio);  /* sheet load */
extern void func_0014B988(int no);
extern int func_0014B9D8(int no);                               /* width */
extern int func_0014BA18(int no);                               /* height */
extern int func_0014BB88(int src, int part, int x, int y, int prio);  /* part create */
extern void func_0014BCF8(int no);
extern void func_0014BD10(int no, int *rect);                   /* rectangle get */
extern void func_0014BD80(int no, int *rect);                   /* rectangle set */
extern int func_0014BF68(int no);
void func_00150CB0(Frame *f);
void func_00150E90(Frame *f);

Frame *func_00150B50(WinRect *rect, int prio)
{
    Frame *f;
    int i;

    f = func_0014A420(sizeof(Frame));
    func_001BD148(f, 0, sizeof(Frame));
    f->rect = rect;
    f->spr = func_0014B898("window01", 0, 0, prio);
    for (i = 1; i <= FR_NUM; i++) {         /* sheet parts are numbered from 1 */
        f->part[i - 1] = func_0014BB88(f->spr, i, 0, 0, prio);
        f->w[i - 1] = func_0014B9D8(f->part[i - 1]);
        f->h[i - 1] = func_0014BA18(f->part[i - 1]);
    }
    func_00150E90(f);
    func_00150CB0(f);
    return f;
}

void func_00150C50(Frame *f)
{
    int i;

    for (i = 0; i < FR_NUM; i++)
        func_0014BCF8(f->part[i]);
    func_0014B988(f->spr);
    func_0014A530(f);
}

/* Place the pieces around the rectangle. */
void func_00150CB0(Frame *f)
{
    func_0014B5A0(f->part[FR_TL], f->rect->x - f->w[FR_TL], f->rect->y - f->h[FR_TL]);
    func_0014B5A0(f->part[FR_T], f->rect->x, f->rect->y - f->h[FR_T]);
    func_0014B5A0(f->part[FR_TR], f->rect->x + f->rect->w, f->rect->y - f->h[FR_TR]);
    func_0014B5A0(f->part[FR_L], f->rect->x - f->w[FR_L], f->rect->y);
    func_0014B5A0(f->part[FR_C], f->rect->x, f->rect->y);
    func_0014B5A0(f->part[FR_R], f->rect->x + f->rect->w, f->rect->y);
    func_0014B5A0(f->part[FR_BL], f->rect->x - f->w[FR_BL], f->rect->y + f->rect->h);
    func_0014B5A0(f->part[FR_B], f->rect->x, f->rect->y + f->rect->h);
    func_0014B5A0(f->part[FR_BR], f->rect->x + f->rect->w, f->rect->y + f->rect->h);
    func_0014B5A0(f->part[FR_UP], f->rect->x + (f->rect->w + f->w[FR_UP]) / 2, f->rect->y);
    func_0014B5A0(f->part[FR_DOWN], f->rect->x + (f->rect->w + f->w[FR_DOWN]) / 2,
                  f->rect->y + f->rect->h);
    func_0014B5A0(f->part[FR_KEY], f->rect->x + f->rect->w - f->w[FR_KEY] / 3,
                  f->rect->y + f->rect->h - f->w[FR_KEY] / 3);
}

/* Stretch the edges and the centre to the rectangle. */
void func_00150E90(Frame *f)
{
    int r[4];
    WinRect *rect = f->rect;

    func_0014BD10(f->part[FR_T], r);
    r[2] = rect->w;
    r[3] = f->h[FR_T];
    func_0014BD80(f->part[FR_T], r);
    func_0014B258(f->part[FR_T], 0x10, 1);
    func_0014BD10(f->part[FR_L], r);
    r[2] = f->w[FR_L];
    r[3] = rect->h;
    func_0014BD80(f->part[FR_L], r);
    func_0014B258(f->part[FR_L], 0x10, 1);
    func_0014BD10(f->part[FR_C], r);
    r[2] = rect->w;
    r[3] = rect->h;
    func_0014BD80(f->part[FR_C], r);
    func_0014B258(f->part[FR_C], 0x10, 1);
    func_0014BD10(f->part[FR_R], r);
    r[2] = f->w[FR_R];
    r[3] = rect->h;
    func_0014BD80(f->part[FR_R], r);
    func_0014B258(f->part[FR_R], 0x10, 1);
    func_0014BD10(f->part[FR_B], r);
    r[2] = rect->w;
    r[3] = f->h[FR_B];
    func_0014BD80(f->part[FR_B], r);
    func_0014B258(f->part[FR_B], 0x10, 1);
}

void func_00150FD8(Frame *f)
{
    int i;

    for (i = 0; i < FR_NUM; i++)
        func_0014B410(f->part[i]);
}

void func_00151020(Frame *f)
{
    int i;

    for (i = 0; i < FR_NUM; i++)
        func_0014B458(f->part[i]);
}

/* Show: 1 on, 2 frame, 8 up arrow, 0x10 down arrow, 4 key icon. */
void func_00151068(Frame *f, int mask)
{
    func_00151020(f);
    if (mask & 1) {
        if (mask & 2) {
            func_0014B410(f->part[FR_TL]);
            func_0014B410(f->part[FR_T]);
            func_0014B410(f->part[FR_TR]);
            func_0014B410(f->part[FR_L]);
            func_0014B410(f->part[FR_C]);
            func_0014B410(f->part[FR_R]);
            func_0014B410(f->part[FR_BL]);
            func_0014B410(f->part[FR_B]);
            func_0014B410(f->part[FR_BR]);
        }
        if (mask & 8)
            func_0014B410(f->part[FR_UP]);
        if (mask & 0x10)
            func_0014B410(f->part[FR_DOWN]);
        if (mask & 4)
            func_0014B410(f->part[FR_KEY]);
    }
}

void func_00151140(Frame *f, int prio)
{
    int i;

    for (i = 0; i < FR_NUM; i++)
        func_0014B668(f->part[i], prio);
}

void func_00151198(Frame *f, int v)
{
    int i;

    for (i = 0; i < FR_NUM; i++)
        func_0014B6C8(f->part[i], v);
}

#ifdef NON_MATCHING /* registers: the original keeps the rectangle in a3 and stores the counter before reading the table */
/* Bob the arrows and the icon. */
void func_001511F0(Frame *f)
{
    int d;
    int x;

    d = D_001DA310[f->count++ % 40];
    if (f->right == 0)
        x = f->rect->x + (f->rect->w - f->w[FR_UP]) / 2;
    else
        x = f->rect->x + f->rect->w - f->w[FR_UP];
    func_0014B5A0(f->part[FR_UP], x, f->rect->y - f->h[FR_UP] - d);
    if (f->right == 0)
        x = f->rect->x + (f->rect->w - f->w[FR_DOWN]) / 2;
    else
        x = f->rect->x + f->rect->w - f->w[FR_DOWN];
    func_0014B5A0(f->part[FR_DOWN], x, f->rect->y + f->rect->h + d);
    func_0014B5A0(f->part[FR_KEY], f->rect->x + f->rect->w - f->w[FR_KEY] / 3,
                  f->rect->y + f->rect->h - f->h[FR_KEY] / 3 - d);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_206560", func_001511F0);
#endif

void func_00151360(Frame *f, int right)
{
    f->right = right;
}

int func_00151368(Frame *f)
{
    return func_0014BF68(f->spr);
}
