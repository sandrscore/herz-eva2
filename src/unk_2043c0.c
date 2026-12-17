#include "common.h"


#ifndef NULL
#define NULL 0
#endif

/* Write the default network configuration (BWNETCNF) to the memory card in slot 1, with the
 * host address entered in a debug window. The files are stored compressed in the ELF. */
typedef struct FontSize { int w, h; } FontSize;

/* Quoted dotted decimal, padded to 17 characters plus the terminator. */
typedef char IPField[18];
typedef union IPAddress {
    char *text;
    IPField *field;
} IPAddress;

extern int *D_001DA228[];                                       /* packed files: size, data */
extern IPField D_002C9FE0;                                       /* the entered address */
extern unsigned short D_00215814;                               /* pad: repeat */
extern unsigned short D_00215804;                               /* pad: trigger */
extern int func_001BE594(const char *a, const char *b);         /* strcmp */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void *func_0014A420(int size);                           /* malloc */
extern void func_0014A530(void *p);                             /* free */
extern void func_00135DC8(void *src, void *dst);                /* decompress */
extern int func_001410F0(int *type, int *free, int *format);    /* memory card info */
extern int func_00140CF0(const char *path, int a);
extern int func_00141218(const char *path);                     /* mkdir */
extern int func_001412A0(const char *path, int mode);           /* open */
extern int func_00141648(void *buf, int size);                  /* write */
extern int func_00140D80(void);                                 /* close */
extern void hhTaskTrans(void);
extern void *func_0014C5D0(int x, int y, int w, int h, int color);  /* debug message window */
extern void func_0014C610(void *win);
extern void func_0014C670(void *win, const char *s);
extern void func_0014C9B8(void *win, int *pos);
extern void *func_0014CFB0(int x, int y, int w, int h, int color);  /* text window */
extern void func_0014D0A0(void *win);
extern void func_0014D1B8(void *win);                           /* clear */
extern void func_0014D238(void *win, const char *fmt, ...);
extern void *func_0014EF40(int x, int y, int w, int h, int color);  /* cursor */
extern void func_0014F000(void *cur);
extern void func_0014F040(void *cur, int x, int y);
extern void func_0014F0E8(void *cur, int w, int h);
extern FontSize *func_00147A48(void);
extern void func_0014FC38(const char *msg);                     /* message box */

/* Index of a configuration file in D_001DA228. */
int func_00144220(const char *name)
{
    if (func_001BE594(name, "net.db") == 0)
        return 0;
    if (func_001BE594(name, "icon.sys") == 0)
        return 1;
    if (func_001BE594(name, "sys_net.ico") == 0)
        return 2;
    if (func_001BE594(name, "net003.cnf") == 0)
        return 3;
    if (func_001BE594(name, "ifc003.cnf") == 0)
        return 4;
    if (func_001BE594(name, "dev003.cnf") == 0)
        return 5;
    return 0;
}

/* Unpack a configuration file; free it with func_00144348. */
void *func_001442E8(const char *name, int *size)
{
    int idx;
    int *src;
    void *buf;

    idx = func_00144220(name);
    src = D_001DA228[idx];
    *size = *src;
    buf = func_0014A420(*size);
    func_00135DC8(src + 1, buf);
    return buf;
}

void func_00144348(void *buf)
{
    func_0014A530(buf);
}

void func_00144360(const char *name, const char *path)
{
    int size;
    void *buf = func_001442E8(name, &size);

    if (func_001412A0(path, 0x202) == 0) {
        func_00141648(buf, size);
        func_00140D80();
    }
    func_00144348(buf);
}







char *func_001443C0(unsigned char a, unsigned char b, unsigned char c, unsigned char d);

/* Edit an IP address (left/right: field, up/down: value); returns it quoted and padded, or
 * NULL when cancelled. */
char *func_001443C0(unsigned char a, unsigned char b, unsigned char c, unsigned char d)
{
    int pos[2];
    unsigned char ip[4];
    char quoted[32];
    void *win, *cur, *txt;
    FontSize *font;
    unsigned char sel = 0;
    int cancel;
    IPAddress buf;

    ip[0] = a;
    ip[1] = b;
    ip[2] = c;
    ip[3] = d;
    win = func_0014C5D0(0x4000, 0x4000, 8, 1, -1);
    cur = func_0014EF40(0x4000, 0x4000, 2, 1, -1);
    txt = func_0014CFB0(0x4000, 0x4000, 8, 1, -1);
    font = func_00147A48();
    func_0014C9B8(win, pos);
    func_0014F0E8(cur, font->w / 2 * 3, font->h);
    func_0014F040(cur, pos[0], pos[1]);
    func_0014D238(txt, "%3d.%3d.%3d.%3d", ip[0], ip[1], ip[2], ip[3]);
    do {
        hhTaskTrans();
        if ((D_00215814 & 0x2000) && sel < 3) {
            sel++;
            func_0014F040(cur, pos[0] + sel * (font->w / 2) * 4, pos[1]);
        }
        if ((D_00215814 & 0x8000) && sel != 0) {
            sel--;
            func_0014F040(cur, pos[0] + sel * (font->w / 2) * 4, pos[1]);
        }
        if ((D_00215814 & 0x1000) && ip[sel] < 255) {
            ip[sel]++;
            func_0014D1B8(txt);
            func_0014D238(txt, "%3d.%3d.%3d.%3d", ip[0], ip[1], ip[2], ip[3]);
        }
        if ((D_00215814 & 0x4000) && ip[sel] != 0) {
            ip[sel]--;
            func_0014D1B8(txt);
            func_0014D238(txt, "%3d.%3d.%3d.%3d", ip[0], ip[1], ip[2], ip[3]);
        }
        cancel = 0;
        if (D_00215804 & 0x20)
            break;
        cancel = 1;
    } while (!(D_00215804 & 0x40));
    func_0014C610(win);
    func_0014D0A0(txt);
    func_0014F000(cur);
    func_001BE248(quoted, "\"%d.%d.%d.%d\"", ip[0], ip[1], ip[2], ip[3]);
    buf.field = &D_002C9FE0;
    func_001BE248(*buf.field, "%-17s", quoted);
    buf = cancel ? (IPAddress){NULL} : buf;
    return buf.text;
}

/* Create /BWNETCNF on the card if needed and put `ip` in ifc003.cnf. 0, or -1 (no card),
 * -2 (mkdir failed), -3 (open failed). */
int func_001446A8(const char *ip)
{
    char line[24];
    int type;
    int free;
    int size;
    char *buf;

    func_001410F0(&type, 0, &free);
    if (type != 2 || free == 0)
        return -1;
    {
        if (func_00140CF0("/BWNETCNF", 0) != 0) {
            if (func_00141218("/BWNETCNF") != 0)
                return -2;
            func_00144360("net.db", "/BWNETCNF/BWNETCNF");
            func_00144360("icon.sys", "/BWNETCNF/icon.sys");
            func_00144360("sys_net.ico", "/BWNETCNF/SYS_NET.ICO");
            func_00144360("net003.cnf", "/BWNETCNF/net003.cnf");
            func_00144360("ifc003.cnf", "/BWNETCNF/ifc003.cnf");
            func_00144360("dev003.cnf", "/BWNETCNF/dev003.cnf");
        }
        if (func_001412A0("/BWNETCNF/ifc003.cnf", 3) != 0)
            return -3;
        buf = func_001442E8("ifc003.cnf", &size);
        func_001BE248(line, "%-17s\r\n", ip);
        __builtin_memcpy(buf + 0x41, line, 19);
        func_00141648(buf, size);
        func_00140D80();
        func_00144348(buf);
        return 0;
    }
}

void func_00144840(void)
{
    void *win;
    char *ip;
    int ret;

    win = func_0014C5D0(0x4000, 0x40, 19, 2, -1);
    func_0014C670(win, "スロット１のメモリーカードに上記ＩＰのネットワーク設定ファイルを作成します。");
    ip = func_001443C0(192, 168, 1, 190);
    func_0014C610(win);
    if (ip != NULL) {
        win = func_0014C5D0(0x4000, 0x4000, 16, 1, -1);
        func_0014C670(win, "ネットワーク設定ファイルを作成中");
        ret = func_001446A8(ip);
        func_0014C610(win);
        switch (ret) {
        case -1:
            func_0014FC38("失敗しました。(-1)");
            break;
        case -2:
            func_0014FC38("失敗しました。(-2)");
            break;
        case -3:
            func_0014FC38("失敗しました。(-3)");
            break;
        default:
            func_0014FC38("作成しました。");
            break;
        }
    }
}
