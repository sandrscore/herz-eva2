/* The sample (test) menu: sound, BGM, movie, host file, window, sprite, ADPCM, conversation
 * and memory card tests. */
#include "common.h"

#ifndef NULL
#define NULL 0
#endif

/* A message scan over the conversation text (see im.c func_00168D98); func runs per message. */
typedef struct ImMsg {
    int xa;                         /* voice number, 0 for none */
    int expr;                       /* face expression */
    char text[1];
} ImMsg;

typedef struct ImScan {
    int person;                     /* +0x00 */
    int number;                     /* +0x04 message file number */
    int slot;                       /* +0x08 face slot, -1 for none */
    int no[3];                      /* +0x0C */
    int stop;                       /* +0x18 */
    void (*func)(struct ImScan *s); /* +0x1C */
    ImMsg *msg;                     /* +0x20 the current message */
} ImScan;

/* The part of the game data the memory card test adds up. */
typedef struct DbgGameData {
    char pad[0x5B050];
    int run[4000];                  /* +0x5B050 run counts */
    unsigned char flag[0x8000];     /* +0x5EED0 */
} DbgGameData;

extern struct PadWork D_00215800;
#define PAD_HOLD (((unsigned short *)&D_00215800)[4])
extern char *D_001D27F8;                                        /* "dev/sample.txt" */
extern char D_001D2800[];                                       /* "Hello world.\n" */
extern char *D_001D2810;                                        /* "dev/sample.txt" */
extern char *D_001D2818[];                                      /* expression names */
extern char *D_001D2840[];                                      /* BGM names */
extern const char *D_001D2898[];                                /* sample menu items */
extern const char *D_001D28F0[];                                /* debug program names */
extern void (*D_001D2928[])(void);                              /* debug programs */
extern char D_00215AA0[];                                       /* seek test buffer */
extern char D_00333A30[];                                       /* game data */
extern DbgGameData D_00333A44;                                  /* game data + 0x14 */

extern void func_001004B0(void);
extern int func_0010CC00(int n);                                /* random below n */
extern void func_00110600(int no);                              /* BGM select */
extern void func_00110780(void);                                /* BGM play */
extern void func_00140B20(int port);                            /* memory card port */
extern int func_001410F0(int *type, int *free, int *format);
extern int func_001412A0(const char *path, int mode);           /* open */
extern int func_00141330(void *buf, int size);                  /* read */
extern int func_00140D80(void);                                 /* close */
extern int func_00141AD0(int index);                            /* sound effect play */
extern void func_00141D58(void);
extern void func_00141E40(void);
extern int func_00141F68(void);                                 /* sound effect count */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern int func_00143678(const char *name, int arg);            /* host file open */
extern int func_001436F0(void);                                 /* host file close */
extern int func_00143740(void *buf, int size);                  /* host file read */
extern int func_001437C0(void *buf, int size);                  /* host file write */
extern int func_00143858(int a, int b);                         /* host file seek */
extern void func_00144840(void);                                /* write the default configuration */
extern void func_001453A8(void);
extern char *func_00146F08(const char *name, int mode);
extern void func_00149258(void);
extern void func_001492C0(void);
extern void func_001493B8(void);
extern void func_00149530(void);
extern void func_00149618(void);
extern void func_00149770(void);
extern void func_00149A70(void);
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern void func_0014A7D8(void);
extern void func_0014A910(void);
extern int func_0014C5D0(int x, int y, int cols, int rows, int prio); /* window create */
extern void func_0014C610(int win);                             /* window delete */
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern void func_0014C7A0(int win);
extern int func_0014DAB0(int x, int y, int cols, int rows, int color); /* menu create */
extern void func_0014DC50(int menu);                            /* menu delete */
extern void func_0014DCB0(int menu, const char *s);             /* menu item add */
extern void func_0014DCE0(int menu, int value, const char *s);  /* menu item with a value */
extern int func_0014DDF8(int menu, int start);                  /* menu run: item or < 0 */
extern void func_0014E648(int menu, char **items, int n);       /* menu items add */
extern int func_0014F968(int x, int y);
/* Number input: x, y, value, min, max, prio, change callback and its argument. */
extern int func_0014F9D8(int x, int y, int value, int min, int max, int prio, void (*func)(int, void *), void *arg);
extern void func_0014FC38(const char *msg);                     /* message box */
extern int func_0015B610(const char **names, int x, int y);    /* pick from a list */
extern void func_0015D960(void);
extern void func_0015DAE8(void);
extern void func_0015C168(int *prm, int *out);
extern void func_0013D5A0(void);
extern void func_001607E0(void);
extern void func_00162480(int person, int a, int b, int c, const char *text, int slot, int voice);
extern void func_00163368(int slot);                            /* face release */
extern int func_00163798(int slot, int person, int expr);       /* face show */
extern void func_00168D98(ImScan *s);                           /* scan a message file */
extern const char *func_001697A8(int cid);                      /* character name */
extern int func_00181C08(int n);
extern void func_00181C20(int i, int v);
extern void func_00183618(const char *name);                    /* movie play */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void hhTaskSleep(int frames);
extern void hhTaskTrans(void);

void func_00100658(void);
void func_001007C8(void);

/* Random sound effect test: plays effect 0x3AA1 at random intervals forever. */
void func_001004D0(void)
{
    int n;

    n = 0;
    for (;;) {
        n++;
        func_00141AD0(0x3AA1);
        hhTaskSleep((func_0010CC00(3) * 12) & 0xFFFC);
        func_00141D58();
        func_001433A8("count:(%d)\n", n);
    }
}

/* Sound effect test: pick an effect number and play it. */
void func_00100530(void)
{
    int no, max;

    no = 0;
    max = func_00141F68();
    while ((no = func_0014F9D8(0x4000, 0x4000, no, 0, max, 10, NULL, NULL)) >= 0) {
        func_00141AD0(no);
        func_00141E40();
    }
}

/* Movie test. */
void func_001005A8(void)
{
    int menu, sel;

    menu = func_0014DAB0(40, 40, 5, 1, -1);
    func_0014DCB0(menu, "サンプル１");
    sel = func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    if (sel == 0)
        func_00183618("movie/opening.pss");
}

void func_00100638(void)
{
    func_0014A7D8();
    func_0014A910();
}

void func_00100658(void) {
}

/* Host file write test: "Hello world." three times. */
void func_00100660(void)
{
    func_00143678(func_00146F08(D_001D27F8, 0), 2);
    func_001437C0(D_001D2800, 13);
    func_001437C0(D_001D2800, 13);
    func_001437C0(D_001D2800, 13);
    func_001436F0();
}

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6500);

/* Host file seek test. */
void func_001006C8(void)
{
    func_00143678(func_00146F08(D_001D2810, 0), 1);
    func_00143858(0, 10);
    func_00143740(D_00215AA0, 8);
    func_001433A8("Seek1:(%s)\n", D_00215AA0);
    func_001BD148(D_00215AA0, 0, 0x20);
    func_00143858(1, -18);
    func_00143740(D_00215AA0, 8);
    func_001433A8("Seek2:(%s)\n", D_00215AA0);
    func_001BD148(D_00215AA0, 0, 0x20);
    func_00143858(2, -10);
    func_00143740(D_00215AA0, 8);
    func_001433A8("Seek3:(%s)\n", D_00215AA0);
    func_001BD148(D_00215AA0, 0, 0x20);
    func_001436F0();
}

void func_001007B0(void)
{
    func_001453A8();
}

void func_001007C8(void) {
}

/* Window tests. */
void func_001007D0(void)
{
    int menu, sel;

    menu = func_0014DAB0(40, 40, 5, 5, -1);
    func_0014DCB0(menu, "サンプル１");
    func_0014DCB0(menu, "サンプル２");
    func_0014DCB0(menu, "サンプル３");
    func_0014DCB0(menu, "サンプル４");
    func_0014DCB0(menu, "サンプル５");
    sel = func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    switch (sel) {
    case 0:
        func_00149258();
        break;
    case 1:
        func_001492C0();
        break;
    case 2:
        func_001493B8();
        break;
    case 3:
        func_00149530();
        break;
    case 4:
        func_00149618();
        break;
    }
}

/* Sprite test. */
void func_00100910(void)
{
    int menu, sel;

    menu = func_0014DAB0(40, 40, 5, 1, -1);
    func_0014DCB0(menu, "サンプル１");
    sel = func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    if (sel == 0)
        func_00149770();
}

/* ADPCM test. */
void func_00100990(void)
{
    int menu, sel;

    menu = func_0014DAB0(40, 40, 5, 1, -1);
    func_0014DCB0(menu, "サンプル１");
    sel = func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    if (sel == 0)
        func_00149A70();
}

void func_00100A10(void)
{
    func_0014FC38("現在、未実装です。");
}

void func_00100A30(void)
{
    func_001607E0();
}

/* Picks a character (1-16) by name. */
int func_00100A48(void)
{
    int menu, cid, sel;

    menu = func_0014DAB0(0x4000, 0x4000, 8, 10, -1);
    cid = 1;
    do {
        func_0014DCE0(menu, cid, func_001697A8(cid));
        cid++;
    } while (cid < 17);
    sel = func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    return sel;
}

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F65B0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F65B8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F65C0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F65C8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F65D0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F65D8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F65E0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F65E8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F65F0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F65F8);

/* Conversation test callback: shows one message with its face; triangle (0x40) picks another
 * expression and shows it again, circle (0x10) stops after this message. */
void func_00100AD0(ImScan *s)
{
    int expr, again, win, menu, sel;
    char **names = D_001D2818;
    unsigned short *pad = &PAD_HOLD;

    expr = s->msg->expr;
    do {
        again = 0;
        s->slot = func_00163798(s->slot, s->person, expr);
        win = func_0014C5D0(20, 40, 6, 4, -1);
        func_0014C6B0(win, "IM-%04d\nNo:%d/%d/%d\nXA:%d\n表情：%s", s->number, s->no[0], s->no[1],
                      s->no[2], s->msg->xa, names[expr]);
        func_00162480(s->person, s->person, 0, 0, s->msg->text, s->slot, s->msg->xa);
        if (*pad & 0x10)
            s->stop = 1;
        if (*pad & 0x40) {
            again = 1;
            menu = func_0014DAB0(400, 40, 3, 10, -1);
            func_0014E648(menu, names, 10);
            sel = func_0014DDF8(menu, expr);
            func_0014DC50(menu);
            if (sel >= 0)
                expr = sel;
        }
        func_0014C610(win);
    } while (again);
}

/* Text dump callback: prints messages without a voice. */
void func_00100C58(ImScan *s)
{
    if (s->msg->xa == 0)
        func_001433A8("IM-%04d:(%d/%d/%d)\n%s\n", s->number, s->no[0], s->no[1], s->no[2],
                      s->msg->text);
}

/* Conversation test: a character, then message numbers from 2 up to 1099. */
void func_00100CA8(void)
{
    ImScan s;

    func_00181C20(1, 1);
    func_001BD148(&s, 0, sizeof(s));
    s.func = func_00100AD0;
    s.slot = -1;
    if ((s.person = func_00100A48()) > 0) {
        s.number = 2;
        for (;;) {
            if (func_00181C08(3) == 0)
                s.number = func_0014F9D8(40, 80, s.number, 2, 1099, 3, NULL, NULL);
            if (s.number < 0)
                break;
            func_001433A8("file:(%d)\n", s.number);
            func_00168D98(&s);
            if (s.slot != -1) {
                func_00163368(s.slot);
                s.slot = -1;
            }
            s.number = s.number < 1099 ? s.number + 1 : 2;
        }
    }
    if (s.slot != -1) {
        func_00163368(s.slot);
        s.slot = -1;
    }
    func_00181C20(1, 0);
}

/* Dumps every character's messages without a voice. */
void func_00100DC8(void)
{
    ImScan s;
    const char *line;

    func_001BD148(&s, 0, sizeof(s));
    s.func = func_00100C58;
    line = "---------------------------\n";
    s.person = 1;
    do {
        func_001433A8(line);
        func_001433A8("cid:(%d)\n", s.person);
        func_001433A8(line);
        s.number = 1;
        do {
            func_00168D98(&s);
        } while (++s.number < 1100);
    } while (++s.person < 17);
}

/* BGM test. */
void func_00100E78(void)
{
    int menu, sel;

    sel = 0;
    menu = func_0014DAB0(0x4000, 0x4000, 12, 8, -1);
    func_0014E648(menu, D_001D2840, 21);
    while ((sel = func_0014DDF8(menu, sel)) >= 0) {
        func_00110600(sel + 1);
        func_00110780();
    }
    func_0014DC50(menu);
}

void func_00100F08(void)
{
    func_0015D960();
    func_001004B0();
    for (;;)
        func_00100CA8();
}

void func_00100F30(void)
{
    func_00100CA8();
}

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6680);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6690);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F66A8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F66C0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F66D8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F66F0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6708);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6720);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6738);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6750);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6768);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6780);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6798);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F67B0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F67C8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F67E0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F67F8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6810);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6828);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6840);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6858);

/* Memory card test: reads the eight debug saves on both ports and adds their run counts and
 * flags into the game data. */
void func_00100F48(void)
{
    char path[0x40];
    int type, format;
    int win, port, no, ok, n, i, j;
    char *buf;
    int len;

    port = 0;
    win = func_0014C5D0(0x4000, 0x4000, 20, 16, -1);
    hhTaskSleep(2);
    do {
        func_00140B20(port);
        func_001410F0(&type, NULL, &format);
        if (type == 2 && format == 1) {
            len = 0x66EE8;
            no = 1;
            do {
                ok = 0;
                func_001BE248(path, "BISLPM-12345-%02d/BISLPM-12345-%02d", no, no);
                func_0014C6B0(win, "PORT:%d FILE:BISLPM-12345-%02d] ... ", port, no);
                hhTaskSleep(2);
                if (func_001412A0(path, 1) >= 0) {
                    buf = func_0014A420(0x66EE8);
                    n = func_00141330(D_00333A30, 0x66EE8);
                    func_00140D80();
                    if (n == len) {
                        ok = 1;
                        /* The original starts each 1000-word pass just four words later. */
                        for (i = 0; i < 3; i++)
                            for (j = 0; j < 1000; j++)
                                D_00333A44.run[i * 4 + j] += ((DbgGameData *)(buf + 0x14))->run[i * 4 + j];
                        {
#ifdef __R5900__
                            register int idx __asm__("$7");
#else
                            int idx;
#endif
                            for (idx = 0; idx < 0x8000; idx++) {
#ifdef __R5900__
                                /* Keep the shared flag offset in a register across the loop. */
                                __asm__ volatile ("" : : "r"((int)&((DbgGameData *)0)->flag));
#endif
                                D_00333A44.flag[idx] += ((DbgGameData *)(buf + 0x14))->flag[idx];
                            }
                        }
                    }
                    func_0014A530(buf);
                }
                if (ok == 1)
                    func_0014C6B0(win, "success\n");
                else
                    func_0014C6B0(win, "fatal\n");
                hhTaskSleep(2);
                no++;
            } while (no < 9);
        }
        port++;
    } while (port < 2);
    func_0014C7A0(win);
    func_0014C610(win);
}

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F68D8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F68E8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F68F8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6908);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6918);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6928);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6938);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6948);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6958);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6968);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6978);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6988);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6998);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F69A8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F69C0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F69D8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F69F0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6A00);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6A18);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6A28);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6410", D_001F6A40);

/* The sample menu. */
void func_001011A8(void)
{
    int menu, sel, i;

    for (;;) {
        menu = func_0014DAB0(40, 40, 10, 10, -1);
        for (i = 0; i < 21; i++)
            func_0014DCB0(menu, D_001D2898[i]);
        sel = func_0014DDF8(menu, 0);
        func_0014DC50(menu);
        if (sel == -1)
            return;
        switch (sel) {
        case 0:
            func_001004D0();
            break;
        case 1:
            func_00144840();
            break;
        case 2:
            func_001007B0();
            break;
        case 3:
            func_001007C8();
            break;
        case 4:
            func_001007D0();
            break;
        case 5:
            func_00100910();
            break;
        case 6:
            func_00100990();
            break;
        case 7:
            func_00100530();
            break;
        case 8:
            func_0014F968(40, 40);
            break;
        case 9:
            func_0014F9D8(40, 40, 123, 0, 999, 10, NULL, NULL);
            break;
        case 10:
            func_001005A8();
            break;
        case 11:
            func_00100638();
            break;
        case 12:
            func_00100658();
            break;
        case 13:
            func_00100660();
            break;
        case 14:
            func_001006C8();
            break;
        case 15:
            func_00100A10();
            break;
        case 16:
            func_00100E78();
            break;
        case 17:
            func_00100CA8();
            break;
        case 18:
            func_00100DC8();
            break;
        case 19:
            func_00100A30();
            break;
        case 20:
            func_00100F48();
            break;
        }
    }
}

void func_001013D8(void)
{
    func_0015D960();
    func_001004B0();
    func_001011A8();
}

/* Picks a debug program from a list and runs it, then idles. */
void func_00101400(void)
{
    int sel;

    func_0015D960();
    sel = func_0015B610(D_001D28F0, 10, 10);
    if (sel >= 0)
        D_001D2928[sel]();
    func_0015DAE8();
    for (;;)
        hhTaskTrans();
}

/* Debug program: runs func_0015C168 with a fixed parameter set forever. */
void func_00101458(void)
{
    int prm[6];
    int out[4];

    for (;;) {
        prm[0] = 1000;
        prm[1] = -500;
        prm[2] = 100;
        prm[3] = 100;
        prm[4] = 0;
        prm[5] = 0;
        func_0015C168(prm, out);
    }
}

void func_001014A8(void)
{
    func_0013D5A0();
}

int func_001014C0(void)
{
    return 0;
}

__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n");
