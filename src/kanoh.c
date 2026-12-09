/* Kanoh's test programs: event start menus (every event by kind), a face plate test and the
 * Tabris battle. */
#include "common.h"

#ifndef NULL
#define NULL 0
#endif

typedef struct KnItem {
    const char *name;
    int value;
} KnItem;

typedef struct KnKind {
    const char *name;
    int type;                       /* event type */
} KnKind;

typedef struct KnFree {
    int id;
    const char *name;
} KnFree;

typedef struct KnRange {
    int type;
    int from, to;
} KnRange;

/* An event start block (see evseq.c), as the tests fill it in. */
typedef struct KnEvent {
    int type;                       /* +0x00 */
    int id;                         /* +0x04 */
    int unk8;
    void *work;                     /* +0x0C */
    int partner;                    /* +0x10 */
    int unk14, unk18, unk1C, unk20, unk24, unk28;
    int place;                      /* +0x2C */
    int unk30, unk34, unk38, unk3C, unk40, unk44;
    int unk48[4];
    int tod;                        /* +0x58 */
    int unk5C;
    int unk60[5];
} KnEvent;

typedef struct KnWork {
    void (*cb)(int face, const char *msg);  /* +0x00 message callback */
    int unk4[18];
} KnWork;

typedef struct KnResult {
    int action;
    int unk4[6];
} KnResult;

typedef struct FacePltParam {
    int cid;                        /* +0x00 */
    int kao;                        /* +0x04 expression */
    int pos;                        /* +0x08 */
    int noarc;                      /* +0x0C */
    int side;                       /* +0x10 */
} FacePltParam;

typedef struct KnModeWork {
    int prev;                       /* +0x00 */
    int unk4[16];
    int unk44, unk48, unk4C, unk50;
    int unk54[5];
} KnModeWork;

extern const char *D_001D32B0[3];                               /* test menu */
extern int D_001D32BC;                                          /* last event kind */
extern const char *D_001D32C0[93];                              /* demo events */
extern const char *D_001D3438[99];                              /* ending events */
extern const char *D_001D35C8[44];                              /* start events */
extern const char *D_001D3678[9];                               /* angel appearance events */
extern const char *D_001D36A0[58];                              /* non-play battle events */
extern const char *D_001D3788[16];                              /* Kaworu question events */
extern const char *D_001D37C8[17];                              /* briefing events */
extern const char *D_001D3810[12];                              /* real-time battle events */
extern const char *D_001D3840[4];                               /* non-real-time battle events */
extern const char *D_001D3850[];                                /* battle result conditions */
extern KnItem D_001D3898[5];                                    /* face test: characters */
extern KnItem D_001D38C0[7];                                    /* expressions */
extern KnItem D_001D38F8[3];                                    /* positions */
extern const KnKind D_001F8A08[10];                             /* event kinds */
extern const char D_001F8B58[];                                 /* "%s\n" */
extern const KnFree D_001FB8A0[39];                             /* free events */
extern KnRange D_001FBFF8[9];                                   /* every event by type */
extern struct { char pad[0x30]; int unk30; } *D_001DE41C;       /* the event sequencer */

extern void func_0012F470(int v);
extern int func_0012A390(int port);                             /* pad held bits */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern int func_0010CC00(int n);                                /* random below n */
extern void func_001051D0(const char *file, int line, const char *expr);
extern int func_00114A30(const char *name);                     /* file size */
extern int hhFileArchiveLoad(const char *name);
extern void hhTaskTrans(void);
extern void hhTaskSleep(int frames);
extern int func_001408B0(const char *name);
extern void func_00140990(KnModeWork *work);
extern int func_0014DAB0(int x, int y, int cols, int rows, int color); /* menu create */
extern void func_0014DC50(int menu);                            /* menu delete */
extern void func_0014DCB0(int menu, const char *s);             /* menu item add */
extern void func_0014DD50(int menu, const char *fmt, ...);      /* menu item add (printf) */
extern int func_0014DDF8(int menu, int start);                  /* menu run: item or < 0 */
extern void func_0014E770(int menu, int num, int value);        /* item value */
extern int func_0014F398(int x, int y);                         /* number input create */
extern void func_0014F500(int in);
extern void func_0014F5E8(int in, int min);
extern void func_0014F610(int in, int max);
extern void func_0014F638(int in, int value);
extern int func_0014F758(int in);                               /* run */
extern int func_00152BC8(int cid);                              /* AT */
extern void func_00152ED8(int cid);
extern void *func_001579C8(int cid, unsigned int time, unsigned char sub, int who, int what,
                           unsigned short tag, unsigned char kind, int power);
extern int func_0015B610(const char **names, int x, int y);    /* pick from a list */
extern int func_00159D20(void);                                 /* the stat player */
extern void func_00159D30(int cid, const char *who);
extern void func_00159D40(const char *name);
extern void func_0015D218(int uid);
extern void func_0015D960(void);
extern void func_00161830(int face);                            /* message window */
extern void func_00161928(void);
extern void func_00161B00(const char *fmt, ...);
extern void func_00161CE0(void);
extern void func_00164C18(int id, int v);                       /* game flag set */
extern void func_00165A88(int cid, int k, int v);
extern void func_00166BA0(int cid, int v);
extern int func_001646E0(FacePltParam *param);                  /* face plate open */
extern void func_00164758(int i);
extern void func_00164828(int i, int n);
extern void func_00164910(int i, int n);
extern int func_00164978(int i, FacePltParam *param, int n);
extern void func_00164AE0(int i);
extern void func_0016E720(int a, unsigned char b, int y, int z, int x, int t);
extern void func_0016E7A0(int a);
extern int func_0016FDE8(KnEvent *ev, KnResult *res);           /* run an event */
extern void func_00171278(int slot, int x, int y, int type);
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int abs(int);

void func_00104388(void);
void func_00104720(int face, const char *msg);
void func_00104890(int type, int id, void (*cb)(int face, const char *msg));
void func_00104B30(void);
void func_00104E18(void);
void func_00104F80(void);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F89A8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F89B8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F89D0);

/* Kanoh's test menu: event start, face plate test, Tabris battle. */
void func_00104178(void)
{
    int i, menu, sel;
    int arc[4];

    func_0012F470(1);
    func_0015D960();
    menu = func_0014DAB0(100, 100, 15, 4, -1);
    for (i = 0; i < 3; i++) {
        func_0014DCB0(menu, D_001D32B0[i]);
    }
    while ((sel = func_0014DDF8(menu, 0)) == -1) {
    }
    func_0014DC50(menu);
    switch (sel) {
    case 0:
        for (;;) {
            func_00104E18();
        }
    case 1:
        for (;;) {
            func_00104B30();
        }
    case 2:
    default:
        func_00166BA0(1, 1);
        func_00166BA0(2, 1);
        func_00166BA0(3, 1);
        func_00166BA0(4, 1);
        func_00166BA0(5, 1);
        func_00166BA0(6, 1);
        func_00166BA0(7, 1);
        func_00166BA0(8, 1);
        func_00166BA0(9, 1);
        func_00166BA0(10, 1);
        func_00166BA0(11, 1);
        func_00166BA0(12, 1);
        func_00166BA0(13, 1);
        func_00166BA0(14, 1);
        func_00166BA0(15, 1);
        func_00166BA0(16, 1);
        func_00159D30(2, "TestKanoh");
        func_00164C18(0xA07, 1);
        func_00164C18(0xA09, 1);
        func_00164C18(0xA0A, 1);
        func_00165A88(func_00159D20(), 4, 70);
        arc[0] = -1;
        if (func_00114A30("btl/bevent.har") > 0) {
            arc[0] = hhFileArchiveLoad("btl/bevent.har");
        }
        for (;;) {
            func_00104388();
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8A08);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8A58);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8A68);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8A80);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8A98);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8AB0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8AC8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8AE8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8B08);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8B28);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8B48);

/* "%s\n" is emitted here: the original's data-table strings sit between it and the jump table. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.align 3\nD_001F8B58:\n.asciz \"%s\\n\"\n# EVA2-ASM-END\n");

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8B60);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8B88);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8BB0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8BC0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8BD8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8BF8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8C18);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8C38);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8C50);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8C68);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8C80);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8C98);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8CB0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8CC8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8CE0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8CF8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8D10);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8D38);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8D60);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8D88);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8DB0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8DD8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8E00);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8E20);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8E48);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8E68);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8E90);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8EA8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8EC0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8ED8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8EF0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8F00);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8F20);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8F40);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8F60);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8F80);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8F90);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8FA0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8FB0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8FC0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8FD0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8FE0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F8FF0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9000);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9010);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9020);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9030);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9040);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9050);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9060);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9080);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F90A8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F90B8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F90C8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F90E0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F90F8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9110);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9128);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9138);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9148);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9158);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9168);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9180);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F91A0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F91B0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F91C8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F91E0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F91F8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9210);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9228);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9238);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9250);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9268);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9280);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9298);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F92B0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F92C8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F92E0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F92F0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9308);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9320);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9340);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9358);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9368);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9388);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F93A0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F93B0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F93C8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F93D8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F93E8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9408);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9420);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9438);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9448);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9490);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F94B8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F94F0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9518);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9530);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9548);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9568);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9588);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F95A8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F95C8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F95E0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F95F0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9608);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9628);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9648);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9660);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9678);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9690);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F96A8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F96C0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F96E0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9708);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9738);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9760);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9788);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F97B0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F97F0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9810);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9860);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9898);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F98C8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9900);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9920);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9950);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9978);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F99A0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F99C8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F99F8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9A40);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9A78);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9AA8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9AB8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9AC8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9AD8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9AE8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9AF8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9B08);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9B18);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9B28);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9B38);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9B48);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9B58);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9B68);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9B78);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9B88);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9B98);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9BA8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9BC0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9BF0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9C20);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9C30);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9C40);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9C50);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9C60);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9C70);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9C80);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9C98);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9CA8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9CC0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9CD0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9CE0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9CF0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9D00);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9D10);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9D20);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9D30);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9D40);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9D58);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9D68);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9D88);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9DA0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9DB0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9DD0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9DE0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9DF8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9E18);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9E30);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9E48);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9E60);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9E80);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9E98);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9EB0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9EC8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9EF0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9F08);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9F18);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9F28);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9F38);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9F48);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9F68);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9FA0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001F9FD8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA018);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA058);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA098);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA0D8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA110);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA148);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA178);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA1B0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA1E8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA220);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA258);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA288);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA2B8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA2F0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA328);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA360);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA398);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA3C8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA3F0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA418);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA440);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA460);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA498);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA4D0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA4F8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA520);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA550);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA580);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA5B0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA5E0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA610);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA640);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA658);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA678);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA690);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA6B8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA6D0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA6E8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA730);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA770);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA7B0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA7D0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA7E8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA800);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA828);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA848);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA868);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA880);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA8A8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA8E8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA938);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA988);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FA9D8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAA28);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAA78);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAAC8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAAF0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAB20);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAB60);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FABA0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FABE0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAC08);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAC28);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAC48);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAC70);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAC98);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FACB8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FACD8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAD00);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAD28);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAD40);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAD68);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAD88);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FADB0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FADD8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FADF0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAE08);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAE30);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAE58);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAE88);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAEB0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAED8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAEF8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAF18);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAF40);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAF60);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAF90);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAFB8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FAFD8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB000);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB020);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB040);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB068);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB088);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB0A0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB0B8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB0D8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB0F8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB118);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB148);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB178);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB1A0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB1C0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB1E0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB210);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB230);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB248);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB270);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB298);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB2C0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB2E8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB310);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB338);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB360);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB388);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB3B0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB3D8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB400);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB428);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB450);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB478);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB4A0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB4C0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB4E0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB4F0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB500);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB518);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB530);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB548);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB560);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB570);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB588);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB5A0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB5B8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB5D0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB5F0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB608);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB620);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB638);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB670);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB6A0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB6D0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB700);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB730);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB760);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB790);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB7C0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB7F0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB820);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB850);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB870);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB888);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB8A0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FB9D8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBA28);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBA60);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBA88);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBAD0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBAE8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBB08);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBB28);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBB48);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBB78);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBB98);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBBC0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBBE8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBC10);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBC38);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBC60);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBC90);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBCB8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBCE0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBD10);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBD40);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBD70);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBD98);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBDC0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBDE8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBE08);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBE30);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBE50);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBE78);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBE98);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBEB8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBED8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBEF8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBF18);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBF38);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBF58);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBF70);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBF90);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBFB0);


/* Pick an event kind, then an event of that kind, and run it. */
void func_00104388(void)
{
    int i, menu, kind, sel, type;

    menu = func_0014DAB0(0x4000, 0x4000, 16, 10, -1);
    for (i = 0; i < 10; i++) {
        func_0014DD50(menu, D_001F8B58, D_001F8A08[i].name);
    }
    kind = func_0014DDF8(menu, D_001D32BC);
    D_001D32BC = kind;
    if (kind == -1) {
        func_0014DC50(menu);
        return;
    }
    type = D_001F8A08[kind].type;
    func_0014DC50(menu);
    menu = func_0014DAB0(10, 50, 45, 15, -1);
    switch (type) {
    case 0:
    default:
        for (i = 0; i < 93; i++) {
            func_0014DD50(menu, D_001F8B58, D_001D32C0[i]);
        }
        break;
    case 1:
        for (i = 0; i < 99; i++) {
            func_0014DD50(menu, D_001F8B58, D_001D3438[i]);
        }
        break;
    case 2:
        for (i = 0; i < 44; i++) {
            func_0014DD50(menu, D_001F8B58, D_001D35C8[i]);
        }
        break;
    case 3:
        for (i = 0; i < 9; i++) {
            func_0014DD50(menu, D_001F8B58, D_001D3678[i]);
        }
        break;
    case 4:
        for (i = 0; i < 58; i++) {
            func_0014DD50(menu, D_001F8B58, D_001D36A0[i]);
        }
        break;
    case 5:
        for (i = 0; i < 16; i++) {
            func_0014DD50(menu, D_001F8B58, D_001D3788[i]);
        }
        break;
    case 6:
        for (i = 0; i < 17; i++) {
            func_0014DD50(menu, D_001F8B58, D_001D37C8[i]);
        }
        break;
    case 7:
        for (i = 0; i < 12; i++) {
            func_0014DD50(menu, D_001F8B58, D_001D3810[i]);
        }
        break;
    case 8:
        for (i = 0; i < 4; i++) {
            func_0014DD50(menu, D_001F8B58, D_001D3840[i]);
        }
        break;
    case 9:
        for (i = 0; i < 39; i++) {
            func_0014E770(menu, i, D_001FB8A0[i].id);
            func_0014DD50(menu, D_001F8B58, D_001FB8A0[i].name);
        }
        break;
    }
    sel = func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    if (sel != -1) {
        func_00104890(type, sel, NULL);
    }
}

/* Event message callback: show the message in a window for a frame. */
void func_00104720(int face, const char *msg)
{
    func_00161830(face);
    func_00161CE0();
    func_00161B00(msg);
    hhTaskSleep(1);
    func_00161928();
}

/* Run every event of every type in turn (a number input on the pad's 0x800 button jumps). */
void func_00104760(void)
{
    int i, id, in;

    for (i = 0; i < 9; i++) {
        for (id = D_001FBFF8[i].from; id <= D_001FBFF8[i].to; id++) {
            func_00104890(D_001FBFF8[i].type, id, func_00104720);
            if (func_0012A390(0) & 0x800) {
                in = func_0014F398(100, 100);
                func_0014F5E8(in, 0);
                func_0014F610(in, 9999);
                func_0014F638(in, id);
                id = func_0014F758(in) - 1;
                func_0014F500(in);
            }
        }
    }
}

/* Start an event with a battle result picked from a list. */
void func_00104890(int type, int id, void (*cb)(int face, const char *msg))
{
    KnWork work;
    KnEvent ev;
    KnResult res;

    func_001BD148(&work, 0, sizeof(work));
    work.cb = cb;
    func_001BD148(&ev, 0, sizeof(ev));
    ev.type = type;
    ev.id = id;
    ev.work = &work;
    ev.partner = func_0015B610(D_001D3850, 50, 100);
    if (ev.partner != -1) {
        ev.unk14 = 2;
        ev.unk18 = 3;
        ev.unk1C = 13;
        ev.unk20 = 3;
        ev.unk24 = 2;
        ev.unk28 = 13;
        ev.place = 8;
        ev.unk30 = 2;
        ev.unk34 = 3;
        ev.unk38 = 12;
        ev.unk3C = 199;
        ev.unk40 = 299;
        ev.unk44 = 399;
        ev.unk8 = 7;
        ev.tod = 1;
        ev.unk5C = 1;
        func_0016FDE8(&ev, &res);
        hhTaskTrans();
    }
}


INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FBFF8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC000);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC068);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC090);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC0B8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC0F0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC120);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC148);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC170);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC180);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC190);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC198);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC1A8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC1B8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC1D0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC1E8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC200);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC218);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC230);

#ifdef NON_MATCHING /* the loop's pad mask tests are scheduled in another order */
/* Move an event character with the pad (x, y) and cycle its type with the 0x10 button. */
void func_001049A0(int face, const char *msg)
{
    int pad, old, x, y, type;

    x = 0;
    y = 0;
    type = 2;
    func_0016E7A0(-1);
    func_0016E720(1, 1, 0, 0, 2, -1);
    func_00161830(face);
    func_00161CE0();
    func_00161B00(msg);
    pad = 0;
    while (1) {
        old = pad;
        pad = func_0012A390(0);
        if (pad & 0x1000) y--;
        if (pad & 0x8000) x--;
        if (pad & 0x20) break;
        if (pad & 0x2000) x++;
        if (pad & 0x4000) y++;
        if ((pad & 0x10) && !(old & 0x10)) {
            switch (type) {
            case 1:
                type = 2;
                break;
            case 2:
                type = 3;
                break;
            case 3:
            default:
                type = 1;
                break;
            }
        }
        func_00171278(D_001DE41C->unk30, x, y, type);
        func_001433A8("x = %d, y = %d\n", x, y);
        hhTaskTrans();
    }
    func_00161928();
    func_0016E7A0(-1);
    hhTaskTrans();
}
#else
INCLUDE_ASM("asm/nonmatchings/kanoh", func_001049A0);
#endif

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC248);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC250);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC258);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC260);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC268);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC270);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC280);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC290);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC298);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC2A0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC2B0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC2B8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC2C0);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC2C8);

INCLUDE_RODATA("asm/nonmatchings/kanoh", D_001FC2D0);

#ifdef NON_MATCHING /* the assert strings' %hi parts go to v0/v1, not a0/a2 (the do-while is a permuter find) */
/* Face plate test: pick a character, an expression and a position, then show it. */
void func_00104B30(void)
{
    FacePltParam param;
    int i, menu, cid, kao, pos, h;

    func_00164C18(0xA09, 1);
    func_00164C18(0xA0A, 1);
    while (1) {
        menu = func_0014DAB0(100, 100, 15, 4, -1);
        for (i = 0; i < 5; i++) {
            func_0014DCB0(menu, D_001D3898[i].name);
        }
        cid = func_0014DDF8(menu, 0);
        func_0014DC50(menu);
        if (cid == -1) {
            return;
        }
        cid = D_001D3898[cid].value;
        menu = func_0014DAB0(100, 100, 15, 4, -1);
        for (i = 0; i < 7; i++) {
            func_0014DCB0(menu, D_001D38C0[i].name);
        }
        kao = func_0014DDF8(menu, 0);
        func_0014DC50(menu);
        if (kao == -1) {
            continue;
        }
        kao = D_001D38C0[kao].value;
        menu = func_0014DAB0(100, 100, 15, 4, -1);
        for (i = 0; i < 3; i++) {
            func_0014DCB0(menu, D_001D38F8[i].name);
        }
        pos = func_0014DDF8(menu, 0);
        func_0014DC50(menu);
        if (pos == -1) {
            continue;
        }
        pos = D_001D38F8[pos].value;
        do { } while (0);
        func_001BD148(&param, 0, sizeof(param));
        param.pos = pos;
        param.cid = cid;
        param.kao = kao;
        h = func_001646E0(&param);
        if (h < 0) {
            func_001051D0("kanoh.c", 994, "hface>=0");
        }
        func_00164828(h, 15);
        while (!(func_0012A390(0) & 0xF0)) {
            hhTaskTrans();
        }
        switch (func_0010CC00(3)) {
        case 1:
            param.pos = 1;
            break;
        case 0:
        default:
            param.pos = 0;
            break;
        case 2:
            param.pos = 2;
            break;
        }
        h = func_00164978(h, &param, 15);
        func_00164AE0(h);
        while (!(func_0012A390(0) & 0xF0)) {
            hhTaskTrans();
        }
        func_00164910(h, 15);
        func_00164758(h);
        return;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/kanoh", func_00104B30);
#endif

/* The Tabris battle with every pilot raised. */
void func_00104E18(void)
{
    KnModeWork work;

    func_00159D30(1, "TestKanohTabris");
    func_00104F80();
    func_00166BA0(1, 1);
    func_00166BA0(15, 1);
    func_0015D218(2);
    func_0015D218(3);
    func_00164C18(0xA0A, 1);
    func_001BD148(&work, 0, sizeof(work));
    work.prev = 1;
    work.unk44 = 29;
    work.unk48 = 0;
    work.unk4C = 1;
    work.unk50 = 1;
    func_001408B0("prog/battle.bin");
    func_00140990(&work);
}

#ifdef NON_MATCHING /* the step counter's zero-extension is scheduled first, not last */
/* Move a character's AT toward a target in steps. */
void func_00104EB8(int cid, int target)
{
    int at, kind, n;

    n = 1;
    while (1) {
        at = func_00152BC8(cid);
        func_001433A8("_at = %d, %d\n", at, func_0010CC00(10));
        kind = at < target;
        at -= target;
        if (at < 0) at = -at;
        if (at < 5) break;
        func_001579C8(cid, -1, 0, cid, cid, n++, kind ? 0x3A : 0x3B, at * 5);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/kanoh", func_00104EB8);
#endif

/* Load the test save and raise every character's AT to 50. */
void func_00104F80(void)
{
    int cid, n;

    n = 1;
    func_00159D40("game/s001.dat");
    for (cid = 1; cid < 17; cid++) {
        while (func_00152BC8(cid) < 50) {
            func_001579C8(cid, -1, 0, cid, cid, n++, 0x3A, 800);
            func_00152ED8(cid);
        }
    }
}
