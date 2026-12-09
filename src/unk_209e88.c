#include "common.h"

#define NULL 0

/* unk_209e88: script functions fn_getemotionrate and fn_getlove, with the call trace. */

typedef __builtin_va_list hh_va_list;

/* The interpreter state an opcode function gets (code.c's CodeState from +0x28). */
typedef struct CodeState {
    int id;                         /* +0x00 */
    int sel;                        /* +0x04 */
    int flag;                       /* +0x08 trace */
    int word[36];                   /* +0x0C */
    unsigned char *args;            /* +0x9C */
    unsigned short buf[16];         /* +0xA0 arguments */
    int user;                       /* +0xC0 */
} CodeState;

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern int func_001C0FA0(const char *fmt, hh_va_list ap);       /* vprintf */
extern void func_001487B0(int sno, int k, int v);               /* set a script variable */
extern int func_001582A8(int cid, int emo);
extern int func_00152C40(int cid, int other);

/* Trace a script call: name(args). */
static inline void func_00164E48(int on, const char *name, const char *fmt, ...)
{
    hh_va_list ap;

    if (on) {
        func_001433A8("%s(", name);
        __builtin_stdarg_start(ap, fmt);
        func_001C0FA0(fmt, ap);
        func_001433A8(")\n");
    }
}

/* fn_getemotionrate(var, cid, emo) */
void func_00164D58(CodeState *st)
{
    unsigned short *a = st->buf;
    int v;

    func_00164E48(st->flag, "fn_getemotionrate", "%d,%d,%d", a[0], a[1], a[2]);
    v = func_001582A8(a[1], a[2]);
    func_001433A8("value:(%d)\n", v);
    func_001487B0(st->id, *st->args, v);
}

/* fn_getlove(var, cid, other) */
void func_00164DD8(CodeState *st)
{
    unsigned short *a = st->buf;
    int v;

    func_00164E48(st->flag, "fn_getlove", "%d,%d,%d", a[0], a[1], a[2]);
    v = func_00152C40(a[1], a[2]);
    func_001487B0(st->id, *st->args, v);
}

/* Padding before the next unit's rodata. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.space 8\n# EVA2-ASM-END\n");
