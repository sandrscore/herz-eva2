#include "common.h"


/* The interpreter's built-in opcodes (code.c): null, exit, goto, call, return and the
 * conditional call and goto. Each prints a trace when the code's trace flag is set. */
typedef __builtin_va_list hh_va_list;

typedef struct CodeState {
    int id;                         /* +0x00 code slot */
    int sel;                        /* +0x04 */
    int flag;                       /* +0x08 trace */
    int word[36];                   /* +0x0C */
    unsigned char *args;            /* +0x9C */
    unsigned short buf[16];         /* +0xA0 arguments */
    int user;                       /* +0xC0 */
} CodeState;

typedef struct IfArgs {
    unsigned short a;               /* +0x0 */
    unsigned short op;              /* +0x2 1 ==, 2 !=, 3 <=, 4 >=, 5 <, 6 > */
    short b;                        /* +0x4 */
    unsigned short label;           /* +0x6 */
} IfArgs;

extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern int func_001C0FA0(const char *fmt, hh_va_list ap);       /* vprintf */
extern void func_00148240(int sno, int pc);                     /* jump */
extern void func_00148320(int sno);                             /* mark (call) */
extern void func_00148348(int sno);                             /* back to the mark */
extern void func_001485B0(int sno);                             /* stop */

static __inline__ void func_00148B80(int on, const char *name, const char *fmt, ...)
{
    hh_va_list ap;

    if (on) {
        func_001433A8("%s(", name);
        __builtin_stdarg_start(ap, fmt);
        func_001C0FA0(fmt, ap);
        func_001433A8(")\n");
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk_204f00", D_00204FC8);

INCLUDE_RODATA("asm/nonmatchings/unk_204f00", D_00204FD0);

INCLUDE_RODATA("asm/nonmatchings/unk_204f00", D_00204FD8);

INCLUDE_RODATA("asm/nonmatchings/unk_204f00", D_00204FE0);

INCLUDE_RODATA("asm/nonmatchings/unk_204f00", D_00204FE8);

INCLUDE_RODATA("asm/nonmatchings/unk_204f00", D_00204FF0);

INCLUDE_RODATA("asm/nonmatchings/unk_204f00", D_00204FF8);

INCLUDE_RODATA("asm/nonmatchings/unk_204f00", D_00205000);

INCLUDE_RODATA("asm/nonmatchings/unk_204f00", D_00205008);

INCLUDE_RODATA("asm/nonmatchings/unk_204f00", D_00205010);

void func_001487D8(CodeState *st)
{
    func_00148B80(st->flag, "fn_null", "");
    func_001485B0(st->id);
}

void func_00148818(CodeState *st)
{
    func_00148B80(st->flag, "fn_exit", "");
    func_001485B0(st->id);
}

void func_00148858(CodeState *st)
{
    unsigned short *arg = st->buf;

    func_00148B80(st->flag, "fn_goto", "%d", arg[0]);
    func_00148240(st->id, arg[0]);
}

void func_001488A8(CodeState *st)
{
    unsigned short *arg = st->buf;

    func_00148B80(st->flag, "fn_call", "%d", arg[0]);
    func_00148320(st->id);
    func_00148240(st->id, arg[0]);
}

void func_00148900(CodeState *st)
{
    func_00148B80(st->flag, "fn_return", "");
    func_00148348(st->id);
}

void func_00148940(CodeState *st)
{
    IfArgs *arg = (IfArgs *)st->buf;
    int a;
    int ok;

    func_00148B80(st->flag, "fn_ifcall", "%d,%d,%d,%d", arg->a, arg->op, arg->b, arg->label);
    a = arg->a;
    ok = 0;
    switch (arg->op) {
    case 1:
        if (a == arg->b)
            ok = 1;
        break;
    case 2:
        if (a != arg->b)
            ok = 1;
        break;
    case 3:
        if (!(arg->b < a))
            ok = 1;
        break;
    case 4:
        if (!(a < arg->b))
            ok = 1;
        break;
    case 5:
        if (a < arg->b)
            ok = 1;
        break;
    case 6:
        ok = arg->b < a;
        break;
    }
    if (ok) {
        func_00148320(st->id);
        func_00148240(st->id, arg->label);
    }
}

void func_00148A68(CodeState *st)
{
    IfArgs *arg = (IfArgs *)st->buf;
    int a;
    int ok;

    func_00148B80(st->flag, "fn_ifgoto", "%d,%d,%d,%d", arg->a, arg->op, arg->b, arg->label);
    a = arg->a;
    ok = 0;
    switch (arg->op) {
    case 1:
        if (a == arg->b)
            ok = 1;
        break;
    case 2:
        if (a != arg->b)
            ok = 1;
        break;
    case 3:
        if (!(arg->b < a))
            ok = 1;
        break;
    case 4:
        if (!(a < arg->b))
            ok = 1;
        break;
    case 5:
        if (a < arg->b)
            ok = 1;
        break;
    case 6:
        ok = arg->b < a;
        break;
    }
    if (ok)
        func_00148240(st->id, arg->label);
}


