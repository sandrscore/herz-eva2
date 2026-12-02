#define EVA2_NO_HHMODEL /* header block is the warning only */
#include "common.h"
#include "hahig/hhobject.h"

/* Debug print pages: text lines printed between hhDbgPrintBegin(page) and func_00113620
 * show only while that page is selected; lines outside any page show when no page is. */
typedef __builtin_va_list hh_va_list;

typedef struct HHDbgPage {
    char name[0x50];
} HHDbgPage;

extern char D_002A88C8[];                                       /* line buffer */
extern HHDbgPage D_002A8968[];                                  /* pages */
extern int D_002A8FA8;                                          /* page count */
extern int D_002A8FAC;
#define CurrentEditDPage D_002A8FAC                             /* page being printed, -1: none */
extern int D_002A8FB0;                                          /* page shown */
extern int D_002A8FB4;                                          /* pages enabled */
extern int D_002A8FB8, D_002A8FBC, D_002A8FC0, D_002A8FC4;      /* printed extent: x0, y0, x1, y1 */
extern void *D_002A8FC8;                                        /* debug font */
extern HHObject *D_002A8FCC;                                    /* text object */
extern HHObject *D_002A8FD0;                                    /* background */
extern void *D_002A8FD4;                                        /* the text's own draw callback */

extern void *hhFileArchiveLoad(const char *name);
extern void func_00114F88(void *har);                           /* archive free */
extern void *func_00130BF8(const char *name, int a);            /* texture by name */
extern int func_00130728(void *tex);                            /* texture release */
extern void *func_00116740(int id);                             /* font create */
extern void func_00116708(void *font);                          /* font free */
extern HHObject *func_00132968(void *font, int cols, int rows, int prio); /* text create */
extern void func_00122820(HHObject *obj, void *draw);           /* draw callback set */
extern void func_00122880(HHObject *self, void (*on)(HHObject *, void *));
extern HHObject *hhPrimCreate(int prio);
extern void func_0012B7A0(HHObject *prim);                      /* primitive begin */
extern void func_0012B4A8(HHObject *prim);                      /* primitive end */
extern void hhPrimAddFRect(HHObject *prim, short *rect, unsigned int col);
extern void hhObjectGroupMasterSet(HHObject *self, HHObject *master);
extern void func_001213D8(HHObject *obj, int show);
extern void hhObjectDestroy(HHObject *obj);
extern void func_00113448();                                    /* draw */
extern void func_00113200(HHObject *self, void *work);          /* update */
extern int func_001C0FC8(char *buf, const char *fmt, hh_va_list ap); /* vsprintf */
extern void func_00132BA0(HHObject *self, int x, int y);        /* text cursor */
extern void hhTextPuts(HHObject *self, const char *s);
extern char *strcpy(char *dst, const char *src);
extern int strcmp(const char *a, const char *b);
extern int func_001BE7EC(const char *s);                        /* strlen */
int func_00113818(int x, int y, const char *fmt, hh_va_list ap);
int func_001139F0(int n);
typedef struct HHDbgHash { unsigned short hash, off; } HHDbgHash;
unsigned short func_001139F8(const char *s);


void func_00113490(void)
{
    short rect[4] = { 0, 0, 1, 1 };
    void *har;
    void *tex;

    D_002A8FB4 = 0;
    D_002A8FAC = -1;
    D_002A8FB8 = 80;
    D_002A8FBC = 40;
    D_002A8FC0 = 0;
    D_002A8FC4 = 0;
    har = hhFileArchiveLoad("sys/dbgfont.har");
    tex = func_00130BF8("dbgfont", 0);
    D_002A8FC8 = func_00116740(0xF00000);
    func_00114F88(har);
    func_00130728(tex);
    D_002A8FCC = func_00132968(D_002A8FC8, 79, 40, 1);
    D_002A8FD4 = D_002A8FCC->draw_func;
    func_00122820(D_002A8FCC, func_00113448);
    func_00122880(D_002A8FCC, func_00113200);
    D_002A8FD0 = hhPrimCreate(2);
    func_0012B7A0(D_002A8FD0);
    hhPrimAddFRect(D_002A8FD0, rect, 0x60800000);
    func_0012B4A8(D_002A8FD0);
    hhObjectGroupMasterSet(D_002A8FD0, D_002A8FCC);
    func_001213D8(D_002A8FCC, 1);
}

void func_001135F0(void)
{
    hhObjectDestroy(D_002A8FCC);
    func_00116708(D_002A8FC8);
}

void func_00113620(void)
{
    D_002A8FAC = -1;
}

void func_00113630(void) {
}

/* Name of the page shown, or NULL. */
char *func_00113638(void)
{
    if (D_002A8FB0 == -1 || D_002A8FB4 == 0)
        return 0;
    return D_002A8968[D_002A8FB0].name;
}

void hhDbgPrintBegin(const char *name)
{
    int i;

#line 247
    HH_ASSERTMSG(CurrentEditDPage == -1, (""));
    for (i = 0; i < D_002A8FA8; i++) {
        if (strcmp(D_002A8968[i].name, name) == 0) {
            D_002A8FAC = i;
            return;
        }
    }
    {
        int n = D_002A8FA8;

        D_002A8FA8 = n + 1;
        D_002A8FAC = n;
        strcpy(D_002A8968[n].name, name);
    }
}

void func_001137C8(int x, int y, const char *fmt, ...)
{
    hh_va_list ap;

    __builtin_stdarg_start(ap, fmt);
    func_00113818(x, y, fmt, ap);
    __builtin_va_end(ap);
}

int func_00113818(int x, int y, const char *fmt, hh_va_list ap)
{
    int len;

    if (D_002A8FB4 == 0) {
        if (D_002A8FAC != -1)
            return 0;
    } else if (D_002A8FAC != -1 && D_002A8FB0 != D_002A8FAC) {
        return 0;
    }
    if (D_002A8FB4 != 0 && D_002A8FAC == -1)
        return 0;
    func_001C0FC8(D_002A88C8, fmt, ap);
    if (D_002A88C8[0] != 0) {
        func_00132BA0(D_002A8FCC, x, y);
        hhTextPuts(D_002A8FCC, D_002A88C8);
    }
    if (x < D_002A8FB8)
        D_002A8FB8 = x;
    len = func_001BE7EC(D_002A88C8);
    if (D_002A8FC0 < x + len)
        D_002A8FC0 = x + len;
    if (y < D_002A8FBC)
        D_002A8FBC = y;
    if (D_002A8FC4 < y)
        D_002A8FC4 = y;
    return len;
}

void *func_00113968(void)
{
    return D_002A8FC8;
}

/* Print at a packed position: column in the low byte, line above it. */
void func_00113978(int pos, const char *fmt, ...)
{
    hh_va_list ap;

    __builtin_stdarg_start(ap, fmt);
    func_00113818(pos & 0xFF, pos / 256, fmt, ap);
    __builtin_va_end(ap);
}

int func_001139F0(int n)
{
    return n * 2;
}

unsigned short func_001139F8(const char *s)
{
    int len;
    unsigned int sum = 0;
    int i;

    len = func_001BE7EC(s);
    for (i = 0; i < len; i++)
        sum = (sum + s[i]) & 0xFFFF;
    return len * 101 + sum;
}

/* Look a name up in a hashed table: n entries, 2n slots of (hash, string offset). */
int func_00113A60(char *tbl, const char *name, int n)
{
    char *p = tbl + 8;
    HHDbgHash *slots = (HHDbgHash *)(p + n * 4);
    int size = func_001139F0(n);
    char *strs = (char *)(slots + size);
    unsigned short h = func_001139F8(name);
    unsigned short i = h % size;
    unsigned short tries = 0;

    do {
        HHDbgHash *sl = &slots[i];

        if (sl->hash == h) {
            char *e = strs + sl->off;

            if (strcmp(e + 4, name) == 0)
                return *(unsigned short *)e;
        }
        i++;
        tries++;
        if (i >= size)
            i = 0;
    } while (tries < size);
    return -1;
}

typedef struct HHDbgSlot {
    int id;
    int i4;
    int used;                   /* +0x08 -1: free */
    int iC;
    char pad[0x54 - 0x10];
} HHDbgSlot;

extern HHDbgSlot D_0032F418[16];

void func_00113B58(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        D_0032F418[i].id = i;
        D_0032F418[i].used = -1;
    }
}

HHDbgSlot *func_00113B90(void)
{
    HHDbgSlot *e = D_0032F418;
    int i;

    for (i = 0; i < 16; i++, e++) {
        if (e->used == -1) {
            e->iC = 0;
            e->used = 0;
            return e;
        }
    }
    return 0;
}

