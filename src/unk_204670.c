#include "common.h"


#ifndef NULL
#define NULL 0
#endif

/* Debug image viewer: archives sent by the host (through the receiver in inrecv) become
 * sprites in a list of up to 99, newest first. Left/right pick one, up/down its scale, the
 * shoulder buttons the background brightness, triangle opens a menu. */
typedef unsigned long u_long;       /* EE: 64-bit */

typedef struct Viewer {
    int spr[99];                    /* +0x000 sprites, newest first */
    int count;                      /* +0x18C */
    int cur;                        /* +0x190 */
    int scale;                      /* +0x194 index into D_001DA240 */
    int dirty;                      /* +0x198 redraw */
    int bg;                         /* +0x19C background brightness */
    void *txt;                      /* +0x1A0 status window */
    int bgprim;                     /* +0x1A4 background primitive */
    int all;                        /* +0x1A8 draw every sprite */
    char ip[16];                    /* +0x1AC this machine's address */
} Viewer;

typedef struct BgPrim {             /* a four-colour rectangle */
    u_long d[3];
    unsigned char col[4][4];
} BgPrim;

/* Task callback slots. */
typedef struct CbSlot {
    void *task;                     /* +0x0 */
    void (*func)(void *arg);        /* +0x4 */
    void *arg;                      /* +0x8 */
    int paused;                     /* +0xC */
} CbSlot;

typedef struct CbTable {
    CbSlot slot[48];                /* +0x000 */
    CbSlot *used[48];               /* +0x300 */
} CbTable;

#define my D_002CA008

extern Viewer D_002CA008;
extern char D_002C9FF8[16];
extern float D_001DA240[];                                      /* scales */
extern BgPrim D_001DA250;
extern CbTable D_002CA1C8;
extern unsigned short D_00215814;                               /* pad: repeat */
extern unsigned short D_00215804;                               /* pad: trigger */
extern unsigned short D_00215808;                               /* pad: held */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void func_0014A530(void *p);                             /* free */
extern void hhTaskTrans(void);
extern int func_00143918(void);                                 /* interface address */
extern void func_00144188(void (*func)(void *buf, int size));   /* start the receiver */
extern void *hhFileArchiveSet(void *data, int size);
extern void func_00114F88(void *har);                           /* archive free */
extern int func_0014B898(const char *name, int x, int y, int pri);  /* sprite from archive */
extern void func_0014B988(int spr);                             /* sprite free */
extern void func_0014B838(int spr, int a);
extern void func_0014B410(int spr);                             /* show */
extern void func_0014B458(int spr);                             /* hide */
extern void func_0014BA90(int spr, float scale);
extern int func_0014B9D8(int spr);                              /* width */
extern int func_0014BA18(int spr);                              /* height */
extern void func_0014B5A0(int spr, int x, int y);
extern void *func_0014DAB0(int x, int y, int w, int h, int color);  /* debug menu window */
extern void func_0014DCB0(void *win, const char *s);            /* add item */
extern int func_0014DDF8(void *win, int a);                     /* run, returns the item or -1 */
extern void func_0014DC50(void *win);                           /* close */
extern void *func_0014CFB0(int x, int y, int w, int h, int color);  /* text window */
extern void func_0014D0A0(void *win);
extern void func_0014D1B8(void *win);                           /* clear */
extern void func_0014D1F8(void *win, const char *s);
extern void func_0014D238(void *win, const char *fmt, ...);
extern int func_0014FBD0(int v, int min, int max);              /* clamp */
extern int func_00146000(BgPrim *p);
extern void func_00146130(int prim);
extern void *func_001171F8(void (*func)(void *, void *), void (*free_func)(void *, void *), void *work);
extern void func_001172A0(void *task);
void func_00145180(void);
void func_00144D08(void *data, int size);
void func_00145100(void);
void func_00145058(void);

void func_001449A0(void)
{
    int addr = func_00143918();

    func_001BE248(my.ip, "%d.%d.%d.%d", ((unsigned char *)&addr)[3], ((unsigned char *)&addr)[2],
                  ((unsigned char *)&addr)[1], ((unsigned char *)&addr)[0]);
}

/* Delete the current sprite. */
void func_001449E8(void)
{
    int n = my.count;
    int cur = my.cur;
    int i;

    if (n > 0) {
        func_0014B988(my.spr[cur]);
        for (i = cur; i < n - 1; i++)
            my.spr[i] = my.spr[i + 1];
        my.count--;
        if (cur + 1 == n)
            my.cur--;
    }
    my.dirty = 1;
}

/* Delete every sprite. */
void func_00144AA8(void)
{
    int i;

    for (i = 0; i < my.count; i++)
        func_0014B988(my.spr[i]);
    my.count = 0;
    my.cur = 0;
    my.scale = 1;
    my.dirty = 1;
}

void func_00144B30(int all)
{
    my.all = all;
    my.dirty = 1;
}

void func_00144B48(int on)
{
    int i;
    int a = on == 0 ? 0x80 : 0;

    for (i = 0; i < my.count; i++)
        func_0014B838(my.spr[i], a);
}

int func_00144BD0(void)
{
    void *win;
    int sel;

    win = func_0014DAB0(0x4000, 0x4000, 4, 6, -1);
    func_0014DCB0(win, "一枚削除");
    func_0014DCB0(win, "全部削除");
    func_0014DCB0(win, "重複オン");
    func_0014DCB0(win, "重複オフ");
    func_0014DCB0(win, "抜きオン");
    func_0014DCB0(win, "抜きオフ");
    sel = func_0014DDF8(win, 0);
    func_0014DC50(win);
    return sel;
}

/* The archive's first file name (12 characters at +0xC), cut at '.' or ' '. */
char *func_00144C90(char *data)
{
    int i;

    __builtin_memcpy(D_002C9FF8, data + 0xC, 12);
    for (i = 0; i < 12; i++) {
        if (D_002C9FF8[i] == '.' || D_002C9FF8[i] == ' ') {
            D_002C9FF8[i] = 0;
            break;
        }
    }
    return D_002C9FF8;
}

#ifdef NON_MATCHING /* the original keeps the 99 limit in s2 and derives the shift loop's start from it */
/* Receiver callback: add the archive's sprite at the head of the list. */
void func_00144D08(void *data, int size)
{
    void *har;
    int i;
    int n = 99;

    if (my.count >= n)
        func_0014B988(my.spr[my.count - 1]);
    else
        my.count++;
    for (i = n - 1; i > 0; i--)
        my.spr[i] = my.spr[i - 1];
    my.scale = 1;
    my.cur = 0;
    har = hhFileArchiveSet(data, size);
    my.spr[0] = func_0014B898(func_00144C90(data), 0x4000, 0x4000, 100);
    func_00114F88(har);
    func_0014A530(data);
    my.dirty = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_204670", func_00144D08);
#endif

void func_00144E08(void)
{
    BgPrim prim;
    int v;

    prim = D_001DA250;
    v = func_0014FBD0(my.bg, 0, 255);
    prim.col[0][0] = prim.col[0][1] = prim.col[0][2] = v;
    prim.col[1][0] = prim.col[1][1] = prim.col[1][2] = v;
    prim.col[2][0] = prim.col[2][1] = prim.col[2][2] = v;
    prim.col[3][0] = prim.col[3][1] = prim.col[3][2] = v;
    func_00146130(my.bgprim);
    my.bgprim = func_00146000(&prim);
}

void func_00144EB0(void)
{
    if (my.count > 0) {
        func_0014D1B8(my.txt);
        func_0014D238(my.txt, "%02d / %02d", my.cur + 1, my.count);
    } else {
        func_0014D1B8(my.txt);
        func_0014D1F8(my.txt, my.ip);
    }
}

void func_00144F20(void)
{
    int i;
    int spr;

    if (my.count > 0) {
        for (i = 0; i < my.count; i++) {
            if (my.all == 0) {
                if (i == my.cur)
                    func_0014B410(my.spr[i]);
                else
                    func_0014B458(my.spr[i]);
            } else {
                func_0014B410(my.spr[i]);
            }
        }
        spr = my.spr[my.cur];
        func_0014BA90(spr, D_001DA240[my.scale]);
        func_0014B5A0(spr, (512 - func_0014B9D8(spr)) / 2, (448 - func_0014BA18(spr)) / 2);
    }
}

void func_00145058(void)
{
    int i;

    func_001BD148(&my, 0, sizeof(my));
    my.bgprim = func_00146000(&D_001DA250);
    my.txt = func_0014CFB0(0x10, 0x10, 8, 1, -1);
    my.count = 0;
    my.cur = 0;
    my.scale = 1;
    my.dirty = 1;
    my.bg = 0;
    for (i = 98; i >= 0; i--)
        my.spr[i] = -1;
}

void func_00145100(void)
{
    int i;

    func_0014D0A0(my.txt);
    func_00146130(my.bgprim);
    for (i = 0; i < my.count; i++)
        func_0014B988(my.spr[i]);
}

void func_00145180(void)
{
    func_00144188(func_00144D08);
    func_001449A0();
    for (;;) {
        hhTaskTrans();
        if (D_00215804 & 0x40) {
            switch (func_00144BD0()) {
            case 0:
                func_001449E8();
                break;
            case 1:
                func_00144AA8();
                break;
            case 2:
                func_00144B30(1);
                break;
            case 3:
                func_00144B30(0);
                break;
            case 4:
                func_00144B48(1);
                break;
            case 5:
                func_00144B48(0);
                break;
            }
        }
        if ((D_00215814 & 0x8000) && my.cur > 0) {
            my.cur--;
            my.dirty = 1;
        }
        if ((D_00215814 & 0x2000) && my.cur < my.count - 1) {
            my.cur++;
            my.dirty = 1;
        }
        if ((D_00215814 & 0x1000) && my.scale > 0) {
            my.scale--;
            my.dirty = 1;
        }
        if ((D_00215814 & 0x4000) && my.scale < 2) {
            my.scale++;
            my.dirty = 1;
        }
        if ((D_00215808 & 6) && my.bg > 0) {
            my.bg -= 8;
            func_00144E08();
        }
        if ((D_00215808 & 9) && my.bg < 255) {
            my.bg += 8;
            func_00144E08();
        }
        if (my.dirty == 1) {
            func_00144F20();
            func_00144EB0();
            my.dirty = 0;
        }
    }
}

void func_001453A8(void)
{
    func_00145058();
    func_00145180();
    func_00145100();
}

/* A free callback slot, or -1. */
int func_001453D0(void)
{
    int i;

    for (i = 0; i < 48; i++) {
        if (D_002CA1C8.used[i] == NULL)
            return i;
    }
    return -1;
}

void func_00145418(void)
{
    func_001BD148(&D_002CA1C8, 0, sizeof(D_002CA1C8));
}

void func_00145440(void)
{
    func_001BD148(&D_002CA1C8, 0, sizeof(D_002CA1C8));
}

void func_00145468(void *task, CbSlot *slot)
{
    if (slot->paused == 0)
        slot->func(slot->arg);
}

#ifdef NON_MATCHING /* address order: the original adds the slot table base after the scaled index */
/* Run `func(arg)` every frame from a task; returns the slot or -1. */
int func_00145498(void (*func)(void *arg), void *arg)
{
    int i = func_001453D0();
    CbSlot *slot = &D_002CA1C8.slot[i];
    CbSlot **used = &D_002CA1C8.used[i];

    if (i != -1) {
        slot->func = func;
        slot->arg = arg;
        *used = slot;
        slot->paused = 0;
        (*used)->task = func_001171F8((void (*)(void *, void *))func_00145468, NULL, slot);
    }
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_204670", func_00145498);
#endif

void func_00145530(int i)
{
    if (i != -1) {
        func_001172A0(D_002CA1C8.used[i]->task);
        D_002CA1C8.used[i] = NULL;
    }
}

void func_00145578(int i)
{
    if (i != -1)
        D_002CA1C8.used[i]->paused = 0;
}

__asm__(".align 3");             /* old-as bug: keeps the lui below from becoming lw */
void func_001455A0(int i)
{
    if (i != -1)
        D_002CA1C8.used[i]->paused = 1;
}
