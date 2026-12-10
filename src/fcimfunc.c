#include "common.h"


#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

/* gmdebug.c: debug output filtered per user and source file, and debug menus. */
typedef __builtin_va_list hh_va_list;

typedef struct GmPrintFilter {
    const char *file;               /* +0x0 matched with func_001BEF78 */
    int lo, hi;                     /* +0x4 line range */
} GmPrintFilter;

typedef struct GmPrintConf {
    int on;                         /* +0x0 */
    GmPrintFilter *filter;          /* +0x4 */
    int n;                          /* +0x8 */
} GmPrintConf;

typedef struct GmMenuItem {
    const char *name;
    int value;
} GmMenuItem;

/* Some functions here do not tail-call. gcc 2.96 drops every sibling call in a function that
 * takes a local's address (current_function_uses_addressof); this reproduces it. */
#define GM_NO_SIBCALL(v) { void *no_sibcall_ = &(v); }
#define Arraysize(a) ((int)(sizeof(a) / sizeof((a)[0])))
#define user D_001D3914
#define _gmprintfconf D_001DC0C8

extern unsigned char D_001D3914;                                /* whose debug output */
extern GmPrintConf D_001DC0C8[10];
extern int D_001DBF00;                                          /* print everything */
extern int func_001BE7EC(const char *s);                        /* strlen */
extern int func_001BEF78(const char *a, const char *b);
extern void func_001433A8(const char *fmt, ...);                /* debug print */
extern int func_001C0FA0(const char *fmt, hh_va_list ap);       /* vprintf */
extern int func_001C0FC8(char *buf, const char *fmt, hh_va_list ap);   /* vsprintf */
extern int func_0014DAB0(int x, int y, int w, int h, int color);    /* menu create */
extern void func_0014DD50(int menu, const char *fmt, ...);      /* menu item add (printf) */
extern int func_0014DDF8(int menu, int start);                  /* menu run: item or < 0 */
extern void func_0014DC50(int menu);                            /* menu delete */
extern int func_0014C5D0(int x, int y, int w, int h, int color);    /* window create */
extern void func_0014C610(int win);                             /* window delete */
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern void func_0014C760(int win);                             /* window clear */
extern void func_0014C7A0(int win);                             /* wait for a key */
extern int func_0019A020(int cause, void (*fn)(void), int arg);
extern int func_0019A030(int h);
extern unsigned short func_00115010(int arc);                   /* archive entry count */
extern int func_001150E8(int arc, int *ids);
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
void func_0015B328(const char *file, int line, const char *fmt, hh_va_list ap);
int func_0015B628(const char **names, int x, int y, int start);
void func_0015B918(void);

/* A signed number prompt: the number input edits the magnitude, L/R flips the sign. */
typedef struct GmNumParam {
    int max;                        /* +0x00 */
    int value;                      /* +0x04 start value; its sign is the start sign */
    int x, y;                       /* +0x08 */
    void (*fn)(int value, int arg, int raw);    /* +0x10 called on each change */
    int arg;                        /* +0x14 */
} GmNumParam;

typedef struct GmNumWork {
    GmNumParam *p;
    int sign;
    int win;
} GmNumWork;

typedef struct HHObject HHObject;
extern const char *D_001DC140[43];                              /* BIM names from 1100 */
extern const char *D_001DC1F0[61];                              /* IMP names */
extern const char *D_001DC2E8[];
extern const char *D_001DBF08[];                                /* NULL-terminated */
extern HHObject *func_001171F8(void (*func)(HHObject *, void *), void (*free_func)(HHObject *, void *), void *work);
extern void func_001172A0(HHObject *self);
extern int func_0012A358(int port);                             /* pad trigger bits */
extern int func_0014F398(int x, int y);                         /* number input create */
extern void func_0014F500(int i);
extern void func_0014F5E8(int i, int min);
extern void func_0014F610(int i, int max);
extern void func_0014F638(int i, int value);
extern void func_0014F730(int i, void (*func)(int value, void *arg), void *arg);
extern int func_0014F758(int i);
extern int func_0015C830(void);
extern int abs(int);
void func_0015C280(int value, void *arg);
void func_0015C2B8(HHObject *self, void *arg);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206D88);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206DA0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206DB8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206DD0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206DE8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206E00);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206E08);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206E10);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206E28);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206E38);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206E48);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206E58);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206E68);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206E78);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206E88);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206E98);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206EA0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206EB0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206EC0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206ED0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206EE0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206EF0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206F08);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206F18);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206F28);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206F40);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206F58);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206F68);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206F78);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206F88);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206F98);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206FA0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206FB0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206FC0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206FD0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206FE0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00206FF0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207000);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207018);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207028);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207030);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207040);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207050);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207060);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207070);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207080);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207090);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002070A0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002070B0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002070B8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002070C8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002070E0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002070E8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002070F8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207108);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207118);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207120);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207138);

/* Print when the current user's filter lists this file and line (or everything is on). */
void func_0015B328(const char *file, int line, const char *fmt, hh_va_list ap)
{
    GmPrintFilter *list, *f;
    int i, n;

#line 205 "gmdebug.c"
    ASSERT(user < Arraysize(_gmprintfconf));
    if (_gmprintfconf[user].on == 0)
        return;
    list = _gmprintfconf[user].filter;
    n = _gmprintfconf[user].n;
    if (D_001DBF00 == 0) {
        for (i = 0; i < n; i++) {
            f = &list[i];
            if (func_001BEF78(file, f->file) != 0 && line >= f->lo && line <= f->hi)
                goto print;
        }
        return;
    }
print:
    func_001433A8("<%s:%3d>: ", file, line);
    func_001C0FA0(fmt, ap);
}

void func_0015B498(const char *file, int line, const char *fmt, ...)
{
    hh_va_list ap;

    __builtin_stdarg_start(ap, fmt);
    func_0015B328(file, line, fmt, ap);
}

void func_0015B4E8(int on)
{
    D_001DBF00 = on;
}

/* Choose from n items; returns the item or < 0. */
int func_0015B4F8(GmMenuItem *items, int n, int x, int y, int start)
{
    int w = 0;
    int i, len, menu, r;

    for (i = 0; i < n; i++) {
        len = func_001BE7EC(items[i].name);
        if (w < len)
            w = len;
    }
    menu = func_0014DAB0(x, y, (w + 1) / 2, n < 9 ? n : 8, -1);
    for (i = 0; i < n; i++)
        func_0014DD50(menu, "%s\n", items[i].name);
    r = func_0014DDF8(menu, start);
    func_0014DC50(menu);
    return r;
}

int func_0015B610(const char **names, int x, int y)
{
    return func_0015B628(names, x, y, 0);
}

/* Choose from a NULL-terminated list of names. */
int func_0015B628(const char **names, int x, int y, int start)
{
    int w = 0;
    int n = 0;
    int i, len, menu, r;

    for (i = 0; names[i] != NULL; i++) {
        len = func_001BE7EC(names[i]);
        n++;
        if (w < len)
            w = len;
    }
    menu = func_0014DAB0(x, y, (w + 1) / 2 + 2, n < 9 ? n : 8, -1);
    for (i = 0; i < n; i++)
        func_0014DD50(menu, "%s\n", names[i]);
    r = func_0014DDF8(menu, start);
    func_0014DC50(menu);
    return r;
}

/* Show a message and wait for a key. */
void func_0015B740(const char *fmt, ...)
{
    char message[256];
    hh_va_list ap;
    int ret, win;

    __builtin_stdarg_start(ap, fmt);
    ret = func_001C0FC8(message, fmt, ap);
#line 355 "gmdebug.c"
    ASSERT(ret<Arraysize(message)-1);
    win = func_0014C5D0(0x4000, 0x4000, (func_001BE7EC(message) + 1) / 2 + 2, 1, -1);
    func_0014C760(win);
    func_0014C6B0(win, message);
    func_0014C7A0(win);
    func_0014C610(win);
}

int func_0015B828(const char *s, int n, int x, int y)
{
    int win = func_0014C5D0(x, y, (func_001BE7EC(s) + 1) / 2 + 6, 1, -1);

    func_0014C760(win);
    func_0014C6B0(win, "%s:%d", s, n);
    return win;
}

int func_0015B8C0(void)
{
    return func_0019A020(0xFFFF, func_0015B918, 0);
}

int func_0015B8E8(int h)
{
    if (h < 0)
        return 0;
    return func_0019A030(h);
}

void func_0015B918(void)
{
    /* noreorder: the assembler would otherwise move the ei into the return's delay slot */
    __asm__ volatile(".set noreorder\n\tsync.l\n\tei\n\t.set reorder");
}

/* List an archive's entries (the print is compiled out). */
void func_0015B928(int arc)
{
    int n = func_00115010(arc);
    int *ids = func_0014A420(n * 4);
    int i;

    func_001150E8(arc, ids);
    for (i = 0; i < n; i++)
        ;
    func_0014A530(ids);
}

/* Debug names. */
const char *func_0015B9A8(int id)
{
    switch (id) {
    case 0:
        return "None";
    case 1:
        return "Shinji";
    case 2:
        return "Asuka";
    case 3:
        return "Rei";
    case 4:
        return "Misato";
    case 5:
        return "Gendou";
    case 6:
        return "Fuyutsuki";
    case 7:
        return "Ritsuko";
    case 8:
        return "Maya";
    case 9:
        return "hyuga";
    case 10:
        return "Aoba";
    case 11:
        return "Kaji";
    case 12:
        return "Hikari";
    case 13:
        return "Touji";
    case 14:
        return "Kensuke";
    case 15:
        return "Kaworu";
    case 16:
        return "Penpen";
    case 21:
        return "Nerv";
    case 22:
        return "Eva00";
    case 23:
        return "Eva01";
    case 24:
        return "Eva02";
    case 25:
        return "Eva03";
    case 26:
        return "Eva04";
    case 27:
        return "Sachiel";
    case 28:
        return "Shamshel";
    case 29:
        return "Ramiel";
    case 30:
        return "Gagiel";
    case 31:
        return "Israfel";
    case 32:
        return "Sandalphon";
    case 33:
        return "Matriel";
    case 34:
        return "Sahaquiel";
    case 35:
        return "Yroul";
    case 36:
    case 37:
        return "Bardiel";
    case 38:
        return "Zeruel";
    case 39:
        return "Arael";
    case 40:
        return "Armisael";
    case 41:
        return "Tabris";
    case 42:
        return "Eva05";
    case 43:
        return "J.A.";
    case 45:
        return "Angel-02";
    case 46:
        return "Angel-03";
    case 47:
        return "Angel-04";
    case 48:
        return "Angel-05";
    case 49:
        return "Angel-06";
    case 50:
        return "Angel-07";
    case 51:
        return "Angel-08";
    case 52:
        return "Angel-09";
    case 53:
        return "Angel-10";
    case 54:
        return "Angel-11";
    case 55:
        return "Angel-12";
    case 56:
        return "Angel-13";
    case 57:
        return "Angel-14";
    case 58:
        return "Angel-15";
    case 59:
        return "Angel-16";
    case 60:
        return "Angel-17";
    case 61:
        return "Angel-18";
    case 62:
        return "Angel-19";
    case 63:
        return "Angel-20";
    }
    return "UnknownPid";
}

const char *func_0015BD80(int uid)
{
    switch (uid) {
    case 0:
        return "None";
    case 1:
        return "Eva0";
    case 2:
        return "Eva1";
    case 3:
        return "Eva2";
    case 4:
        return "Eva3";
    case 5:
        return "Eva4";
    case 6:
        return "Sachiel";
    case 7:
        return "Shamshel";
    case 8:
        return "Ramiel";
    case 23:
        return "Gagiel";
    case 9:
        return "Israfel";
    case 24:
        return "Sandalphon";
    case 10:
        return "Matriel";
    case 25:
        return "Sahaquiel";
    case 26:
        return "Yroul";
    case 27:
        return "Leliel";
    case 11:
        return "Bardiel";
    case 12:
        return "Zeruel";
    case 28:
        return "Arael";
    case 13:
        return "Armisael";
    case 14:
        return "Tabris";
    case 15:
        return "Eva6";
    case 16:
        return "J.A.";
    case 17:
        return "U.N. Force";
    case 18:
        return "Nerv";
    case 19:
        return "Attack Build.";
    case 20:
        return "Shield Build.";
    case 21:
        return "Power Build.";
    case 22:
        return "Weapon Build";
    case 31:
        return "New Tokyo";
    case 33:
        return "IsrafelW";
    }
    return "UnknownUid";
}

const char *func_0015BFA8(int equ)
{
    switch (equ) {
    case 0:
        return "None";
    case 1:
        return "SmashHawk";
    case 2:
        return "SonicGrave";
    case 3:
        return "Eva06Sword";
    case 4:
        return "Palette";
    case 5:
        return "HandGun";
    case 6:
        return "Bazooka";
    case 7:
        return "Rifle";
    case 8:
        return "PositronRifle";
    case 9:
        return "SniperPositron";
    case 10:
        return "Shield";
    }
    return "UnknownEqu";
}

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207760);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207770);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207788);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002077A8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002077C8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002077E0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207800);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207818);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207830);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207848);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207868);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207890);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002078A8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002078C8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002078E0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002078F8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207908);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207920);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207938);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207958);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207970);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207988);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002079A0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002079B0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002079C8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002079E8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207A00);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207A20);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207A38);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207A50);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207A68);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207A80);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207A98);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207AB0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207AC8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207AE0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207AF8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207B08);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207B20);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207B38);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207B48);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207B58);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207B68);

const char *func_0015C088(int id)
{
    if (id < 1100)
        return "Not BIM";
    id -= 1100;
    if (id >= 43)
        return "UnknownBIM";
    return D_001DC140[id];
}

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207B88);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207BA0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207BB0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207BC0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207BD0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207BE0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207BF0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207C00);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207C10);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207C20);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207C38);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207C48);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207C60);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207C70);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207C78);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207C88);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207C98);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207CA8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207CB8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207CC8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207CD8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207CE8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207CF8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207D08);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207D18);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207D20);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207D28);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207D30);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207D48);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207D60);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207D78);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207D88);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207D98);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207DA8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207DB8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207DC8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207DD0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207DD8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207DE0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207DE8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207DF8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207E08);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207E18);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207E28);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207E38);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207E48);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207E58);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207E60);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207E70);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207E80);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207E90);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207EA0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207EB0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207EC0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207ED0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207EE0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207EF0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207F00);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207F10);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207F20);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207F30);

const char *func_0015C0D8(int id)
{
    if (id >= 61)
        return "UnknownIMP";
    return D_001DC1F0[id];
}

const char *func_0015C110(int id)
{
    return D_001DC2E8[id];
}

const char *func_0015C128(int id)
{
    return D_001DBF08[id];
}

int func_0015C140(int x, int y)
{
    return func_0015B610(D_001DBF08, x, y);
}

/* Ask for a signed number; 0 and *out set when confirmed, 1 when cancelled. */
int func_0015C168(GmNumParam *p, int *out)
{
    GmNumWork w;
    HHObject *task;
    int num, r;

    w.p = p;
    w.sign = p->value < 0 ? -1 : 1;
    w.win = func_0014C5D0(p->x, p->y, 1, 1, -1);
    task = func_001171F8(func_0015C2B8, 0, &w);
    num = func_0014F398(p->x + 42, p->y);
    func_0014F5E8(num, 0);
    func_0014F610(num, p->max);
    func_0014F638(num, abs(p->value));
    func_0014F730(num, func_0015C280, &w);
    r = func_0014F758(num);
    func_001172A0(task);
    func_0014C610(w.win);
    func_0014F500(num);
    if (r < 0)
        return 1;
    *out = r * w.sign;
    return 0;
}

/* Number input change: pass the signed value and the raw one to the caller's function. */
void func_0015C280(int value, void *arg)
{
    GmNumWork *w = arg;
    int sign;

    if (w->p->fn != NULL) {
        do {                    /* (permuter) keeps value in a2, as the original */
            sign = w->sign;
        } while (0);
        w->p->fn(value * sign, w->p->arg, value);
    }
}

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207F48);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207F58);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207F60);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207F70);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207F78);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207F80);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207F88);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207F90);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207F98);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207FA0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207FA8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207FB0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207FC0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207FC8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207FD0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207FD8);

void func_0015C2B8(HHObject *self, void *arg)
{
    GmNumWork *w = arg;

    GM_NO_SIBCALL(arg);
    if (func_0012A358(0) & 0xC)
        w->sign = -w->sign;
    func_0014C760(w->win);
    func_0014C6B0(w->win, w->sign > 0 ? "＋" : "−");
}

int func_0015C328(void)
{
    func_001433A8("[関数名がまちがっています。]\n");
    return func_0015C830();
}
