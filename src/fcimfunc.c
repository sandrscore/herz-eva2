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

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002071B8);

INCLUDE_ASM("asm/nonmatchings/fcimfunc", func_0015B9A8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207248);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207250);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207258);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207260);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207268);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207270);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207278);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207280);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207290);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207298);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002072A0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002072A8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002072B8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002072C0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002072D0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002072D8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002072E0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002072E8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002072F0);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207300);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207308);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207310);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207318);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207328);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207338);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207348);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207358);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207368);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207378);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207388);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207398);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002073A8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002073B8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002073C8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002073D8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002073E8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_002073F8);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207408);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207418);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207428);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207438);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", D_00207448);

INCLUDE_RODATA("asm/nonmatchings/fcimfunc", jtbl_00207460);

INCLUDE_ASM("asm/nonmatchings/fcimfunc", func_0015BD80);

INCLUDE_ASM("asm/nonmatchings/fcimfunc", func_0015BFA8);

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

INCLUDE_ASM("asm/nonmatchings/fcimfunc", func_0015C088);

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

INCLUDE_ASM("asm/nonmatchings/fcimfunc", func_0015C0D8);

INCLUDE_ASM("asm/nonmatchings/fcimfunc", func_0015C110);

INCLUDE_ASM("asm/nonmatchings/fcimfunc", func_0015C128);

INCLUDE_ASM("asm/nonmatchings/fcimfunc", func_0015C140);

INCLUDE_ASM("asm/nonmatchings/fcimfunc", func_0015C168);

INCLUDE_ASM("asm/nonmatchings/fcimfunc", func_0015C280);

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

INCLUDE_ASM("asm/nonmatchings/fcimfunc", func_0015C2B8);

INCLUDE_ASM("asm/nonmatchings/fcimfunc", func_0015C328);
