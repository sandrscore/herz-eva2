#include "common.h"

#define NULL 0

/* The message window: a box with a face sprite and a text area. Messages are typed in time
 * with their voice; `%` starts a text control code, `$a`/`$b`/`$c` insert names, `$n` and `$m`
 * start a new page (`$m` also clears the face). */

typedef __builtin_va_list hh_va_list;

typedef void (*MsgFunc)(int who);

typedef struct MsgWin {
    int win;                        /* +0x00 -1: closed */
    int text;                       /* +0x04 */
    int face;                       /* +0x08 sprite */
    int who;                        /* +0x0C argument of the callbacks */
    MsgFunc talk;                   /* +0x10 mouth starts moving */
    MsgFunc stop;                   /* +0x14 mouth stops */
    MsgFunc wait;                   /* +0x18 wait for a key (default: the window's) */
} MsgWin;

/* A face slot (face.c). */
typedef struct FaceTrack {
    int a, b, c, d;
    int e, f, g;
} FaceTrack;

typedef struct FaceState {
    int a, b, c;
} FaceState;

typedef struct Face {
    int pad0, pad4;
    int chara;                      /* +0x08 */
    int expr;                       /* +0x0C */
    FaceState st;                   /* +0x10 */
    FaceTrack track[2];             /* +0x1C */
} Face;

typedef struct FaceWork {
    char pad[0x164];
    Face *slot[4];                  /* +0x164 */
} FaceWork;

extern const char D_00215280[];                                 /* _ctype_ (newlib) */
#define isdigit(c) ((D_00215280 + 1)[(int)(c)] & 4)

extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void hhTaskTrans(void);
extern int func_0014C5D0(int x, int y, int cols, int rows, int color);  /* window create */
extern void func_0014C610(int win);                             /* window delete */
extern void func_0014C2F0(int win, int x, int y);               /* move */
extern void func_0014C408(int win, int w, int h);               /* resize */
extern void func_0014C7A0(int win);                             /* wait for a key */
extern void func_0014C868(int win);                             /* show */
extern void func_0014C8C0(int win);                             /* hide */
extern void func_0014CC58(int win, int alpha);
extern int func_0014C9F8(int win, int a, int b);                /* yes/no */
extern int func_0014CFB0(int x, int y, int cols, int rows, int color);  /* text create */
extern void func_0014D0A0(int text);                            /* text delete */
extern void func_0014D128(int text);                            /* text show */
extern void func_0014D170(int text);                            /* text hide */
extern void func_0014D1B8(int text);                            /* text clear */
extern void func_0014D1F8(int text, const char *s);             /* print */
extern void func_0014D2A8(int text, const char *fmt, hh_va_list ap);  /* vprintf */
extern void func_0014D358(int text, int fade);
extern void func_0014D690(int text, int ch);                    /* put one character */
extern int func_0014B898(const char *name, int x, int y, int c);
extern void func_0014B410(int spr);                             /* show */
extern void func_0014B458(int spr);                             /* hide */
extern void func_0014B988(int spr);                             /* delete */
extern void func_0014B6C8(int spr, int v);
extern int func_0014FAA0(int from, int to, int t, int n);       /* interpolate */
extern int func_0014FAF8(int from, int to, int t, int n);
extern void func_00148FD0(int se);
extern int func_00142B08(int c);                                /* Shift-JIS lead byte */
extern void func_001616A8(void);                                /* reset the window work */
extern int func_001616F0(int voice);                            /* voice length */
extern int func_0017C548(int n);
extern int func_00181C08(int n);
extern int func_0012A358(int pad);                              /* buttons */
extern void func_00182F30(int voice);                           /* play */
extern void func_00182F78(void);                                /* stop */
extern void func_00182FA8(void);                                /* wait for the end */
extern char *func_001695D8(int person, int which);              /* name */
extern void func_00162F38(int who);
extern void func_00162F68(int who);

extern char D_0031BC50[16];             /* face sprite name */
extern MsgWin D_0031BC60;
extern int D_0031BC7C;                  /* window y */
extern int D_0031BC80;                  /* window colour */
extern FaceWork D_0031BC88;
extern unsigned int D_001D3A3C;         /* frame counter */
extern struct PadWork D_00215800;
#define PAD_HOLD (((unsigned short *)&D_00215800)[4])

#define msg D_0031BC60

#ifdef EVA2_DESKTOP
int desktop_message_lower;              /* how much lower the next window opens (evseq.c) */
static int lowered;                     /* and this one, whose face can change */
#define WINDOW_Y (D_0031BC7C + lowered)
#else
#define WINDOW_Y D_0031BC7C
#endif

void func_00161928(void);
void func_00161CE0(void);
void func_00162548(int who, MsgFunc talk, MsgFunc stop);
int func_001625E8(int slot, int chara, int expr);

char *func_00161788(int face)
{
    func_001BE248(D_0031BC50, "fs_%02d_01", face);
    return D_0031BC50;
}

void func_001617C8(void)
{
    func_001616A8();
    D_0031BC7C = 308;
    D_0031BC80 = 32;
}

void func_00161800(void)
{
    func_00161928();
    func_001BD148(&msg, 0, sizeof(MsgWin));
}

void func_00161830(int face)
{
    char *name;

    if (msg.win == -1) {
#ifdef EVA2_DESKTOP
        lowered = desktop_message_lower;
#endif
        name = func_00161788(face);
        msg.win = func_0014C5D0(0, 0, 1, 1, D_0031BC80);
        msg.text = func_0014CFB0(106, WINDOW_Y + 1, 17, 3, D_0031BC80);
        msg.face = func_0014B898(name, 16, WINDOW_Y - 30, D_0031BC80);
        func_0014C2F0(msg.win, 16, WINDOW_Y);
        func_0014C408(msg.win, 480, 72);
        func_0014B410(msg.face);
        msg.who = -1;
        msg.talk = NULL;
        msg.stop = NULL;
    }
}

void func_00161928(void)
{
    if (msg.win != -1) {
        func_0014C610(msg.win);
        func_0014D0A0(msg.text);
        func_0014B988(msg.face);
        func_001616A8();
    }
}

void func_00161988(int face)
{
    char *name;

    if (msg.win == -1)
        return;
    name = func_00161788(face);
    func_0014B988(msg.face);
    msg.face = func_0014B898(name, 16, WINDOW_Y - 30, D_0031BC80);
    func_0014B410(msg.face);
}

void func_00161A10(void)
{
    if (msg.win != -1) {
        func_0014C868(msg.win);
        func_0014D128(msg.text);
        func_0014B410(msg.face);
    }
}

void func_00161A68(void)
{
    if (msg.win != -1) {
        func_0014C8C0(msg.win);
        func_0014D170(msg.text);
        func_0014B458(msg.face);
    }
}

void func_00161AC0(const char *s)
{
    if (msg.text != -1)
        func_0014D1F8(msg.text, s);
}

void func_00161B00(const char *fmt, ...)
{
    hh_va_list ap;

    __builtin_stdarg_start(ap, fmt);
    if (msg.text != -1)
        func_0014D2A8(msg.text, fmt, ap);
}

void func_00161B78(void) {
}

void func_00161B80(void)
{
    if (msg.text != -1) {
        if (msg.wait == NULL)
            func_0014C7A0(msg.win);
        else
            msg.wait(msg.win);
    }
}

void func_00161BD0(void)
{
    if (msg.text != -1)
        func_0014D1B8(msg.text);
}

/* Slide the window open (with its sound when there is no voice). */
void func_00161C08(int voice)
{
    int i, v;
    int n;

    if (func_0017C548(3) == 1)
        voice = 0;
    if (!voice)
        func_00148FD0(75);
    n = 8;
    for (i = 1; i <= n; i++) {
        v = func_0014FAA0(0, 128, i, 8);
        func_0014CC58(msg.win, v);
        func_0014B6C8(msg.face, v);
        func_0014C408(msg.win, func_0014FAF8(360, 480, i, 8), 72);
        hhTaskTrans();
    }
    hhTaskTrans();
}

void func_00161CE0(void)
{
    func_00161C08(0);
}

void func_00161CF8(int face, const char *s)
{
    func_00161830(face);
    func_00161CE0();
    func_00161AC0(s);
    func_00161B80();
    func_00161928();
}

/* Display width of a message in half-width cells (control codes take none, `%i` two). */
int func_00161D38(const unsigned char *s)
{
    int n = 0;

    while (*s != 0) {
        if (*s == '%') {
            if (s[1] == '%') {
                s += 2;
            } else {
                s++;
                while (isdigit(*s))
                    s++;
                if (*s++ == 'i')
                    n += 2;
            }
        }
        if (func_00142B08(*s)) {
            n += 2;
            s += 2;
        } else {
            n++;
            s++;
        }
    }
    return n;
}

/* Copy one control code (`%%` or `%` digits and a letter) to d. */
const char *func_00161E10(const char *s, char *d)
{
    unsigned char ch;

    if (*s == '%') {
        *d++ = *s++;
        ch = *s;
        if (*s != '%') {
            while (*s != 0 && isdigit(*s)) {
                *d++ = ch;
                s++;
                ch = *s;
            }
        }
        *d++ = ch;
        s++;
    }
    *d = 0;
    return s;
}

/* Type a page in time with its voice (fade it in when there is no voice), then wait. */
void func_00161E88(const unsigned char *s, int voice, int talk)
{
    char esc[32];
    int len, dur, t, shown, open, ch, more;
    unsigned int start;

    dur = func_001616F0(voice);
    if (dur > 0) {
        func_00182F30(voice);
        len = func_00161D38(s);
        shown = 0;
        open = 0;
        if (msg.talk != NULL && talk)
            msg.talk(msg.who);
        for (t = 0; (more = t < dur); t++) {
            start = D_001D3A3C + 1;
            if (*s == '%') {
                s = (const unsigned char *)func_00161E10((const char *)s, esc);
                func_0014D1F8(msg.text, esc);
                continue;
            }
            if (*s != 0 && len * t / dur >= shown) {
                if (func_00142B08(*s)) {
                    ch = (s[0] << 8) | s[1];
                    shown += 2;
                    s += 2;
                } else {
                    ch = *s;
                    s++;
                    shown++;
                }
#ifdef EVA2_DESKTOP
                if (ch != '\n') {
                    extern const unsigned char *desktop_text_ahead;
                    desktop_text_ahead = s;
                }
#endif
                func_0014D690(msg.text, ch);
                if (open) {
                    if (msg.talk != NULL && talk)
                        msg.talk(msg.who);
                    open = 0;
                }
                if (ch == 0x8169) {
                    if (msg.stop != NULL && talk)
                        msg.stop(msg.who);
                }
                open = ch == 0x816A ? 1 : open;
            }
            hhTaskTrans();
            if (!func_00181C08(3) && (func_0012A358(0) & 0x6F))
                break;
            if (start < D_001D3A3C)
                t += D_001D3A3C - start;
        }
        func_00161AC0((const char *)s);
        if (!more)
            func_00182FA8();
        func_00182F78();
        if (msg.stop != NULL && talk)
            msg.stop(msg.who);
    } else {
        len = 8;
        func_0014D1F8(msg.text, (const char *)s);
        for (t = 1; t <= len; t++) {
            func_0014D358(msg.text, func_0014FAA0(0, 128, t, 8));
            hhTaskTrans();
        }
    }
    if (!func_00181C08(3))
        func_00161B80();
    func_00161BD0();
}

void func_00162198(const unsigned char *s, int voice, int talk)
{
    func_00161E88(s, voice, talk);
    if (func_00181C08(1)) {
        while (PAD_HOLD & 0x80)
            func_00161E88(s, voice, talk);
    }
}

/* Show a message: `$a`, `$b`, `$c` insert the names a, b, c; `$n` and `$m` end a page. */
void func_00162210(int person, int a, int b, int c, const char *fmt, int voice)
{
    char buf[512];
    char *d;
    const char *p;
    int who;
    unsigned char ch, current, test;

    if (msg.text == -1)
        return;
    p = fmt;
    who = person;
    d = buf;
    while ((current = *p, test = current) != 0) {
        ch = *p;                /* Read the copy byte separately from the test. */
        if ((char)test != '$') {
            *d = ch;
        } else if (p[1] == 'a') {
            p += 2;
            d += func_001BE248(d, func_001695D8(who, a));
            continue;
        } else if (p[1] == 'b') {
            p += 2;
            d += func_001BE248(d, func_001695D8(who, b));
            continue;
        } else if (p[1] == 'c') {
            p += 2;
            d += func_001BE248(d, func_001695D8(who, c));
            continue;
        } else if (p[1] == 'n') {
            *d = 0;
            func_00162198((unsigned char *)buf, voice, 1);
            voice += voice > 0;
            who = person;
            p = p[2] == '\n' ? p + 3 : p + 2;
            d = buf;
            continue;
        } else if (p[1] == 'm') {
            *d = 0;
            func_00162198((unsigned char *)buf, voice, 1);
            func_00161988(0);
            voice = 0;
            p = p[2] == '\n' ? p + 3 : p + 2;
            who = 0;
            d = buf;
            continue;
        } else {
            *d = ch;
        }
        d++;
        p++;
    }
    *d = 0;
    func_00162198((unsigned char *)buf, voice, 1);
}

void func_001623E0(int person, int a, int b, int c, const char *fmt)
{
    func_00161830(person);
    func_00161CE0();
    func_00162210(person, a, b, c, fmt, 0);
    func_00161928();
}

int func_00162458(int a, int b)
{
    return func_0014C9F8(msg.win, a, b);
}

/* Show a message with a talking face and its voice. */
void func_00162480(int person, int a, int b, int c, const char *fmt, int who, int voice)
{
    func_00161830(person);
    func_00162548(who, func_00162F38, func_00162F68);
    func_00161C08(voice);
    func_00162210(person, a, b, c, fmt, voice);
    func_00161928();
}

void func_00162528(MsgFunc wait)
{
    if (msg.text != -1)
        msg.wait = wait;
}

void func_00162548(int who, MsgFunc talk, MsgFunc stop)
{
    msg.who = who;
    msg.talk = talk;
    msg.stop = stop;
}

void func_00162560(int y)
{
    D_0031BC7C = y;
}

int func_00162570(void)
{
    return D_0031BC7C;
}

void func_00162580(int color)
{
    D_0031BC80 = color;
}

int func_00162590(void)
{
    return D_0031BC80;
}

/* The first free face slot, or -1. */
int func_001625A0(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (D_0031BC88.slot[i] == NULL)
            return i;
    }
    return -1;
}

int func_001625E8(int slot, int chara, int expr)
{
    Face *f;

    if (slot != -1) {
        f = D_0031BC88.slot[slot];
        if (f->chara == chara && f->expr == expr)
            return 1;
    }
    return 0;
}

int func_00162628(int slot, int chara, int expr)
{
    return func_001625E8(slot, chara, expr);
}

void func_00162640(int slot)
{
    Face *f = D_0031BC88.slot[slot];
    FaceState *st;
    FaceTrack *t;
    int i;

    st = &f->st;
    st->a = -1;
    st->b = -1;
    st->c = 0;
    t = f->track;
    for (i = 0; i < 2; i++) {
        t->a = 0;
        t->b = 0;
        t->c = 0;
        t->d = 0;
        t->e = -1;
        t->f = -1;
        t->g = -1;
        t++;
    }
}

__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n");
