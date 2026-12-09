/* Debug support: the command-line user switch, the debug print, the assert handler, a DMA
 * chain dump and a memory dump; then the pad ports (open and the controller state machine). */
#include "common.h"

#ifndef NULL
#define NULL 0
#endif

typedef __builtin_va_list hh_va_list;

/* One controller port: the DMA buffer, then the state machine and the read values. */
typedef struct PadState {
    unsigned char dma[0x106];       /* +0x000 */
    unsigned char act[2];           /* +0x106 actuator alignment */
    unsigned char act2[4];          /* +0x108 */
    char pad10C[4];
    int state;                      /* +0x110 */
    int phase;                      /* +0x114 */
    int port;                       /* +0x118 */
    int slot;                       /* +0x11C */
    int id;                         /* +0x120 */
    int last;                       /* +0x124 */
    unsigned char press[16];        /* +0x128 */
    unsigned char level[16];        /* +0x138 */
    unsigned short held;            /* +0x148 */
    unsigned short trig;            /* +0x14A */
    unsigned short rel;             /* +0x14C */
    unsigned short rep;             /* +0x14E */
    unsigned short cnt;             /* +0x150 */
    short pad152;
    int stick[2];                   /* +0x154 */
    float sx;                       /* +0x15C */
    int sxi;                        /* +0x160 */
    int stick2[2];                  /* +0x164 */
    float sy;                       /* +0x16C */
    int syi;                        /* +0x170 */
    char pad174[0x0C];
} PadState;


extern int D_001D3910;                                          /* debug flags */
extern unsigned char D_001D3914;                                /* whose debug output */
extern char D_001D3918[0x50];                                   /* cdimg */
extern const char *D_001D3968[10];                              /* user names */
extern const char *D_001D3990[8];                               /* DMA tag ids */
extern long D_00215AC0[];                                       /* DMA dump jmp_buf */
extern unsigned short D_00215804;                               /* port 0 buttons (+0x14A) */
extern unsigned short D_00215806;
extern unsigned short D_00215808;                               /* port 0 buttons (+0x148) */
extern unsigned short D_0021580A;                               /* port 1 buttons (+0x148) */
extern unsigned short D_0021580C;
extern unsigned short D_0021580E;
extern float D_00215810;
extern unsigned short D_00215814;                               /* pad: repeat */
extern unsigned short D_00215816;
extern float D_00215818;
extern int D_0021581C;
extern unsigned short D_00215820;
extern int D_00215824;
extern PadState D_00215BC0[2];
extern short func_0018B508[];                                   /* read as code: lui/addiu immediates */

extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern int func_001C0FA0(const char *fmt, hh_va_list ap);       /* vprintf */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern int func_001BE594(const char *a, const char *b);         /* strcmp */
extern char *func_001BE6D8(char *d, const char *s);             /* strcpy */
extern unsigned int func_001BE7EC(const char *s);               /* strlen */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int setjmp(long *env) __asm__("func_001BDDA0");         /* gcc keeps locals live across it in memory */
extern void func_001BDDF8(long *env, int v) __attribute__((noreturn)); /* longjmp */
extern void func_0014A910(void);
extern void func_001382D8(void);                                /* stop the fades */
extern void func_0014FC38(const char *msg);                     /* message box */
extern int func_00193BA8(int mode);                             /* scePadInit */
extern int func_00193D88(void);                                 /* scePadEnd */
extern int func_00193E08(int port, int slot, void *buf);        /* scePadPortOpen */
extern int func_001942C0(int port, int slot);                   /* scePadGetState */
extern int func_00194460(int port, int slot, int actno, int term); /* scePadInfoAct */
extern int func_001946A0(int port, int slot, int term, int offs); /* scePadInfoMode */
extern int func_001947D8(int port, int slot, int offs, int lock); /* scePadSetMainMode */
extern int func_00194950(int port, int slot, const unsigned char *data); /* scePadSetActAlign */
extern int PaddataRead(PadState *p);
extern void func_001060C0(int *stick, int x, int y);

/* The original names, for the assert text. */
#define strlen(s) func_001BE7EC(s)
#define cdimg D_001D3918

void func_00105160(const char *fmt, ...);
void func_001051D0(const char *file, int line, const char *expr);
void func_001052A8(void);
void func_00105378(unsigned int *tag, int depth);
unsigned int *func_001053B0(unsigned int *tag, int depth);
unsigned int *func_001055A0(unsigned int *p, int qwc, int depth);
void func_00105930(PadState *p);
void func_00105C28(PadState *p);
#include "game_assert.h"

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC3E8);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC3F8);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC400);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC408);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC410);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC418);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC420);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC428);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC438);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC440);

/* Read the command line: argv[1] picks whose debug output is on, argv[2] a CD image name. */
void func_00105010(int argc, char **argv)
{
    int i;

    D_001D3914 = 0;
    D_001D3910 &= ~1;
    if (argc >= 2) {
        D_001D3910 |= 0x7001;
        for (i = 0; i < 10; i++) {
            func_001433A8("[%d] argv:(%s) name:(%s)\n", i, argv[1], D_001D3968[i]);
            if (func_001BE594(argv[1], D_001D3968[i]) == 0) {
                D_001D3914 = i;
                break;
            }
        }
        if (argc >= 3) {
            D_001D3910 |= 2;
#line 103
            ASSERT(strlen(argv[2])+1<sizeof(cdimg));
            func_001BE6D8(D_001D3918, argv[2]);
        }
    }
}

/* Debug print (on with flag 0x4000). */
void func_00105160(const char *fmt, ...)
{
    hh_va_list ap;

    __builtin_stdarg_start(ap, fmt);
    if (D_001D3910 & 0x4000) {
        func_001C0FA0(fmt, ap);
    }
}

/* Assertion failure: print it, show it in a message box (flag 2 off), then stop. */
void func_001051D0(const char *file, int line, const char *expr)
{
    char buf[64];

    if (D_001D3910 & 0x1000) {
        func_0014A910();
        func_00105160("assertion: %s\n%s:(%d)\n", expr, file, line);
        if (!(D_001D3910 & 2)) {
            func_001382D8();
            func_001BE248(buf, "assertion: %s\n%s:(%d)\n", expr, file, line);
            for (;;) {
                func_0014FC38(buf);
            }
        }
    }
    func_001052A8();
    *(int *)(*expr + 1) = 1;
    for (;;) {
    }
}

void func_001052A8(void) {
}

void func_001052B0(void) {
}

void func_001052B8(void) {
}

void func_001052C0(void) {
}

/* Dump a DMA chain (0: the one the battle work points at). */
void func_001052C8(unsigned int *tag)
{
    struct { char pad[0x1C]; unsigned int **p7; } *wk;

    if (tag == NULL) {
        func_00105160("p[4]:%04x,p[8]:%04x\n", func_0018B508[4], func_0018B508[8]);
        wk = *(void **)((func_0018B508[4] << 16) + func_0018B508[8]);
        if (wk == NULL) {
            return;
        }
        func_00105160("wk:%p wk->p7:%p\n", wk, wk->p7);
        if (wk->p7 == NULL) {
            return;
        }
        tag = *wk->p7;
    }
    if (setjmp(D_00215AC0) == 0) {
        func_001433A8("==========DmaDump===========\n");
        func_00105378(tag, 0);
    }
}

void func_00105378(unsigned int *tag, int depth)
{
    while ((tag = func_001053B0(tag, depth)) != NULL) {
    }
}

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC4F8);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC500);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC508);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC510);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC518);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC520);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC528);

INCLUDE_RODATA("asm/nonmatchings/debug", D_001FC530);

/* Print one DMA tag and its data; return the next tag. */
unsigned int *func_001053B0(unsigned int *tag, int depth)
{
    char indent[16];
    int qwc;
    unsigned int *r;

    func_001BD148(indent, '\t', sizeof(indent));
    if (depth < 16) {
        indent[depth] = 0;
    } else {
        indent[15] = 0;
    }
    func_00105160("%s%p:%08x %08x %08x %08x(%s)\n", indent, tag, tag[0], tag[1], tag[2], tag[3],
                  D_001D3990[(tag[0] >> 28) & 7]);
    qwc = tag[0] & 0xFFFF;
    switch (tag[0] & 0x70000000) {
    default:
#line 483
        ASSERT(0);
    case 0x00000000:                /* refe */
        func_001055A0((unsigned int *)tag[1], qwc, depth);
        func_001BDDF8(D_00215AC0, 1);
    case 0x10000000:                /* cnt */
        return func_001055A0(tag + 4, qwc, depth);
    case 0x20000000:                /* next */
        func_001055A0(tag + 4, qwc, depth);
        return (unsigned int *)tag[1];
    case 0x30000000:                /* ref */
        func_001055A0((unsigned int *)tag[1], qwc, depth);
        return tag + 4;
    case 0x50000000:                /* call */
        r = func_001055A0(tag + 4, qwc, depth);
        func_00105378((unsigned int *)tag[1], depth + 1);
        return r;
    case 0x60000000:                /* ret */
        func_001055A0(tag + 4, qwc, depth);
        return NULL;
    case 0x70000000:                /* end */
        func_001055A0(tag + 4, qwc, depth);
        func_001BDDF8(D_00215AC0, 1);
    }
}

/* Print the first quadwords of a transfer; return the address after it. */
unsigned int *func_001055A0(unsigned int *p, int qwc, int depth)
{
    char indent[16];
    int i;

    if (qwc != 0) {
        func_001BD148(indent, '\t', sizeof(indent));
        if (depth < 15) {
            indent[depth] = 0;
        } else {
            indent[15] = 0;
        }
        func_00105160("%s----Transfer----\n", indent);
        for (i = 0; i < qwc; i++, p += 4) {
            if (i < 5) {
                func_00105160("%s%p:%08x %08x %08x %08x\n", indent, p, p[0], p[1], p[2], p[3]);
            }
        }
        func_00105160("%s------------------\n", indent);
    }
    return p;
}

/* Hex dump of 256 bytes. */
void func_00105678(unsigned char *p)
{
    int i;

    for (i = 0; i < 16; i++, p += 16) {
        func_001433A8("%p: %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X\n",
                      p, p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], p[9], p[10], p[11],
                      p[12], p[13], p[14], p[15]);
    }
}

const char *func_00105758(unsigned int i)
{
    if (i >= 10) {
        return "???";
    }
    return D_001D3968[i];
}

/* Open both pad ports. */
void func_00105790(void)
{
    PadState *p;
    int i;

    D_0021580C = 0x1234;
    D_00215806 = 0x2345;
    D_0021580E = 0x3456;
    D_00215820 = 0x4567;
    func_00193BA8(0);
    for (i = 0, p = D_00215BC0; i < 2; i++, p++) {
        func_001BD148(p, 0, sizeof(*p));
        p->port = i;
        if (func_00193E08(i, 0, p) == 0) {
            func_00105160("Cannot Open Pad[%d]", i);
        }
    }
}

void func_00105850(void)
{
    func_00193D88();
}

/* Read both pads and publish port 0's values. */
void func_00105868(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        func_00105930(&D_00215BC0[i]);
    }
    D_00215808 = D_00215BC0[0].held;
    D_00215804 = D_00215BC0[0].trig;
    D_00215814 = D_00215BC0[0].rep;
    D_00215818 = D_00215BC0[0].sx;
    D_00215824 = D_00215BC0[0].sxi;
    D_00215810 = D_00215BC0[0].sy;
    D_0021581C = D_00215BC0[0].syi;
    D_0021580A = D_00215BC0[1].held;
    D_00215816 = D_00215BC0[1].trig;
}

#ifdef NON_MATCHING /* p and the pad state swap s0/s1, and the controller-type switch tree differs */
/* The controller state machine (after the pad library sample). */
void func_00105930(PadState *p)
{
    int state, phase, id, ext;

    state = func_001942C0(p->port, p->slot);
    p->state = state;
    if (state == 0) {
        p->phase = 0;
    }
    phase = p->phase;
    switch (phase) {
    case 0:
        p->id = 0;
        p->last = 0;
        func_00105C28(p);
        if (state != 6 && state != 2) {
            break;
        }
        id = func_001946A0(p->port, p->slot, 1, 0);
        if (id == 0) {
            break;
        }
        ext = func_001946A0(p->port, p->slot, 2, 0);
        if (ext > 0) {
            id = ext;
        }
        switch (id) {
        case 4:
            p->phase = 40;
            break;
        case 7:
            p->phase = 70;
            break;
        case 3:
        case 5:
        case 0x100:
            p->phase = 99;
            break;
        default:
            p->phase = 99;
            break;
        }
        break;
    case 40:
        if (func_001946A0(p->port, p->slot, 2, 0) == 0) {
            p->phase = 99;
            break;
        }
        if (func_001947D8(p->port, p->slot, 1, 0) == 1) {
            p->phase++;
        }
        break;
    case 41:
        if (func_001947D8(p->port, p->slot, 1, 3) == 1) {
            p->phase++;
        }
        break;
    case 42:
        if (func_001942C0(p->port, p->slot) != 5) {
            p->phase = 0;
        }
        break;
    case 70:
        if (func_00194460(p->port, p->slot, -1, 0) == 0) {
            p->phase = 99;
        }
        p->act[0] = 0;
        p->act[1] = 1;
        for (id = 0; id < 4; id++) {
            p->act2[id] = 0xFF;
        }
        if (func_00194950(p->port, p->slot, p->act) != 0) {
            p->phase++;
        }
        break;
    case 71:
        if (state == 5) {
            break;
        }
        if (state == 7) {
            p->phase = 0;
            break;
        }
        p->phase = 99;
        break;
    default:
        if (state == 6 || state == 2) {
            id = PaddataRead(p);
            p->id = id;
            if (id != 0) {
                if (p->last != 0 && id != p->last) {
                    p->last = 0;
                    p->phase = 0;
                }
                p->last = p->id;
            }
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/debug", func_00105930);
#endif

/* Clear a port's read values. */
void func_00105C28(PadState *p)
{
    int i;

    for (i = 0; i < 16; i++) {
        p->level[i] = 0;
        p->press[i] = 0;
    }
    p->cnt = 0;
    p->rep = 0;
    p->rel = 0;
    p->trig = 0;
    p->held = 0;
    func_001060C0(p->stick, 0x80, 0x80);
    func_001060C0(p->stick2, 0x80, 0x80);
}
