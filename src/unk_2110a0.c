/* The tutorial message window, a five-word scratch table, and an intro sequence. */
#include "common.h"
#ifdef EVA2_DESKTOP
#include "desktop_pointer.h"
#endif

/* Shared with unk_210f00.c (func_001818A0 pulses the picture's colour). */
typedef struct Tutorial {
    int win;                        /* +0x0 message window */
    int pict;                       /* +0x4 "tutorial" */
    int task;                       /* +0x8 colour pulse */
    int count;                      /* +0xC */
} Tutorial;
extern Tutorial D_0031F650;
extern int D_0031F660[5];

typedef struct HHTask HHTask;

/* The intro sequence's state (unk_211220.c). */
typedef struct Intro {
    int unk0;
    HHObject *unk4;                 /* +0x04 */
    char unk8[0xC];
    HHObject *unk14;                /* +0x14 */
    int unk18, unk1C, unk20;        /* +0x18 */
    HHTask *task;                   /* +0x24 */
    int unk28;                      /* +0x28 */
} Intro;
extern Intro D_0031F678;

extern int func_0014BF30(const char *name);
extern void func_0014BF50(int no);
extern void func_0014B410(int no);                              /* show */
extern int func_00145498(void (*func)(void), void *arg);        /* per-frame callback */
extern void func_00145530(int task);
extern int func_0016B728(int x, int y, int w, int h, int title, int prio);  /* message window */
extern void func_0016B740(int sno);
extern void func_0016B770(int sno);
extern void func_0016B7F0(int sno, const char *s);
extern void func_0016BF40(int sno);
extern char *func_00150308(void);                               /* buffer */
extern void func_00150350(char *p);
extern int func_00142B08(int c);                                /* Shift-JIS lead byte */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_0010CC00(int n);                                /* random below n */
extern void hhTaskSleep(int n);
extern HHTask *hhTaskMake(void (*func)(void), int prio);
extern void func_001213D8(HHObject *obj, int show);
extern void func_00138318(int id, int lev);
extern void func_001383C0(int id, int time);
extern void func_00138580(int id, int time);
extern void func_001382D8(void);
extern void func_001818A0(void);
extern void func_00181D38(Intro *p, int n);
extern void func_00181E28(Intro *p);
extern int func_00181F88(int i);
extern void func_001823D8(void);

void func_00181C58(int n);

void func_00181978(int x, int y, int w, int h, int prio)
{
    D_0031F650.pict = func_0014BF30("tutorial");
    D_0031F650.win = func_0016B728(x, y, w, h, D_0031F650.pict, prio);
    D_0031F650.task = func_00145498(func_001818A0, 0);
    func_0014B410(D_0031F650.pict);
}

void func_00181A20(void)
{
    func_00145530(D_0031F650.task);
    func_0016B740(D_0031F650.win);
    func_0014BF50(D_0031F650.pict);
}

#ifdef EVA2_DESKTOP
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern int memcmp(const void *a, const void *b, unsigned int n);

/* Start has another name on other controllers and on the keyboard. Moves both past it. */
static int desktop_start(const unsigned char **s, char **d)
{
    static const char ja[] = "スタートボタン", button[] = "ボタン", key[] = "キー";
    int english = memcmp(*s, "START", 5) == 0, kind;
    char name[20];

    if (!english && memcmp(*s, ja, sizeof(ja) - 1) != 0)
        return 0;
    kind = desktop_start_name(name, sizeof(name));
    if (kind == 0)
        return 0;
    *s += english ? 5 : sizeof(ja) - 1;
    *d += func_001BE248(*d, "%s%s", name, english ? "" : kind == 1 ? button : key);
    return 1;
}
#endif

/* Shows s page by page; "$n" ends a page. */
void func_00181A58(const unsigned char *s)
{
    char *buf = func_00150308();
    char *d = buf;

    while (*s) {
        if (s[0] == '$' && s[1] == 'n') {
            *d = 0;
            d = buf;
            func_0016B7F0(D_0031F650.win, buf);
            func_0016BF40(D_0031F650.win);
            func_0016B770(D_0031F650.win);
            s = s[2] == '\n' ? s + 3 : s + 2;
#ifdef EVA2_DESKTOP
        } else if (desktop_start(&s, &d)) {
            continue;
#endif
        } else {
            if (func_00142B08(*s))
                *d++ = *s++;
            *d++ = *s++;
        }
    }
    *d = 0;
    func_0016B7F0(D_0031F650.win, buf);
    func_00150350(buf);
}

void func_00181B78(void)
{
    func_0016BF40(D_0031F650.win);
}

void func_00181B98(void)
{
    func_0016B770(D_0031F650.win);
}

void func_00181BB8(void)
{
    func_001BD148(D_0031F660, 0, sizeof(D_0031F660));
}

void func_00181BE0(void)
{
    func_001BD148(D_0031F660, 0, sizeof(D_0031F660));
}

int func_00181C08(int i)
{
    return D_0031F660[i];
}

void func_00181C20(int i, int v)
{
    D_0031F660[i] = v;
}

void func_00181C38(void)
{
    func_00181C58(func_0010CC00(4));
}

void func_00181C58(int n)
{
    Intro *p = &D_0031F678;

    func_00181D38(p, n);
    p->unk28 = 0;
    p->unk18 = func_00181F88(0);
    hhTaskSleep(10);
    p->unk1C = func_00181F88(1);
    hhTaskSleep(10);
    p->unk20 = func_00181F88(2);
    hhTaskSleep(15);
    p->task = hhTaskMake(func_001823D8, 10);
    hhTaskSleep(30);
    func_001213D8(p->unk4, 1);
    func_001213D8(p->unk14, 0);
    func_00138318(0x58, 0xFF);
    func_001383C0(0x58, 0x1E);
    hhTaskSleep(0x78);
    func_00138580(0x4E, 0x3C);
    func_00181E28(p);
    hhTaskSleep(8);
    func_001382D8();
}
