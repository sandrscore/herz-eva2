#define EVA2_NO_HEADER_STRINGS /* D_00204E00 carries the header block and two format strings */
#include "common.h"

#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

/* code.c: a bytecode interpreter. A code file has a label table and a code area; each
 * opcode is two bytes, followed by argc halfwords that are copied (with the variables
 * $0..$9, $a..$z substituted, see text.c) and passed to the opcode's function. */
typedef struct CodeState {
    int id;                         /* +0x28 */
    int sel;                        /* +0x2C */
    int flag;                       /* +0x30 */
    int word[36];                   /* +0x34 $0..$9, $a..$z */
    unsigned char *args;            /* +0xC4 in the code */
    short buf[16];                  /* +0xC8 substituted copy */
    int user;                       /* +0xE8 */
} CodeState;

typedef struct CodeFunc {
    unsigned short argc;            /* +0x0 */
    unsigned short pad;
    void (*func)(CodeState *st);    /* +0x4 */
    int pad8;
} CodeFunc;

typedef struct CodeLabel {
    char name[6];                   /* +0x0 */
    unsigned short pc;              /* +0x6 */
} CodeLabel;

typedef struct CodeHdr {
    int magic;                      /* +0x0 */
    int pad;                        /* +0x4 */
    unsigned short labels;          /* +0x8 offset */
    unsigned short nlabel;          /* +0xA */
    unsigned short code;            /* +0xC offset */
} CodeHdr;

typedef struct Code {
    void *buf;                      /* +0x00 */
    CodeHdr *data;                  /* +0x04 */
    CodeHdr *hdr;                   /* +0x08 */
    CodeLabel *labels;              /* +0x0C */
    unsigned char *code;            /* +0x10 */
    struct CodeRun {
        int func;                   /* +0x14 */
        int len;                    /* +0x18 */
        int pc;                     /* +0x1C */
        int mark;                   /* +0x20 */
        int stop;                   /* +0x24 */
    } run;
    CodeState st;                   /* +0x28 */
} Code;

typedef struct Codes {
    CodeFunc *funcs;                /* +0x00 */
    int size;                       /* +0x04 */
    Code *slot[32];                 /* +0x08 */
} Codes;

extern Codes D_002CA870;
extern unsigned char D_00215281[];                              /* ctype table */
extern const char *D_001DA280[];                                /* variable names */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void *func_001BCF94(void *d, const void *s, int n);      /* memcpy */
extern int func_001BE594(const char *a, const char *b);         /* strcmp */
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern int func_00146D40(const char *name);                     /* file size */
extern void func_00146FA8(const char *name, void *dst);         /* file load */
extern int func_00147E90(void);
extern void func_00147ED8(int i);
extern void func_00147F30(int i, int n, short *s);

#define isdigit(c) (D_00215281[(int)(c)] & 4)
#define islower(c) (D_00215281[(int)(c)] & 2)
#define my D_002CA870
void func_00148268(int sno, const char *label);
void func_001483F0(int sno, int v);
void func_00148418(int sno);
int func_00148700(int sno, const char *var);
void func_00148668(int sno, const char *var, int v);

INCLUDE_RODATA("asm/nonmatchings/code", D_00204E00);

/* Load a code file into a free slot. */
int func_001480A8(const char *name)
{
    int sno;
    int filesize;
    void *p;

    sno = func_00147E90();
    if (sno != -1) {
        my.slot[sno] = func_0014A420(sizeof(Code));
        func_001BD148(my.slot[sno], 0, sizeof(Code));
        filesize = func_00146D40(name);
#line 230
        ASSERT(filesize>0);
        p = func_0014A420(filesize);
        my.slot[sno]->buf = p;
        my.slot[sno]->data = p;
        func_001BD148(p, 0xFF, filesize);
        func_00146FA8(name, my.slot[sno]->data);
        my.slot[sno]->hdr = my.slot[sno]->data;
        my.slot[sno]->labels = (CodeLabel *)((char *)my.slot[sno]->hdr + my.slot[sno]->hdr->labels);
        my.slot[sno]->code = (unsigned char *)my.slot[sno]->hdr + my.slot[sno]->hdr->code;
        func_00147ED8(sno);
    }
    return sno;
}

void func_001481B8(int sno)
{
    if (sno != -1) {
        if (my.slot[sno]->buf != NULL)
            func_0014A530(my.slot[sno]->buf);
        func_0014A530(my.slot[sno]);
        my.slot[sno] = NULL;
    }
}

int func_00148218(int sno)
{
    if (sno != -1)
        return my.slot[sno]->run.pc;
    return 0;
}

void func_00148240(int sno, int pc)
{
    if (sno != -1)
        my.slot[sno]->run.pc = pc;
}

/* Jump to a label. */
void func_00148268(int sno, const char *label)
{
    int k;
    int n;

    if (sno != -1) {
        n = my.slot[sno]->hdr->nlabel;
        for (k = 0; k < n; k++) {
            if (func_001BE594(label, my.slot[sno]->labels[k].name) == 0) {
                my.slot[sno]->run.pc = my.slot[sno]->labels[k].pc;
                return;
            }
        }
    }
}

void func_00148320(int sno)
{
    if (sno != -1)
        my.slot[sno]->run.mark = my.slot[sno]->run.pc;
}

void func_00148348(int sno)
{
    if (sno != -1)
        my.slot[sno]->run.pc = my.slot[sno]->run.mark;
}

/* Read n bytes of code. */
int func_00148370(int sno, int n)
{
    int v = 0;

    if (sno != -1) {
        func_001BCF94(&v, my.slot[sno]->code + my.slot[sno]->run.pc, n);
        my.slot[sno]->run.pc += n;
    }
    return v;
}

void func_001483F0(int sno, int v)
{
    if (sno != -1)
        my.slot[sno]->st.user = v;
}

/* Run until an opcode sets stop. */
void func_00148418(int sno)
{
    struct CodeRun *code;
    unsigned char *base;
    CodeState *st;

    if (sno != -1) {
        code = &my.slot[sno]->run;
        base = my.slot[sno]->code;
        st = &my.slot[sno]->st;
        while (code->stop == 0) {
            code->func = func_00148370(sno, 2);
#line 444
            ASSERT(code->func<my.size);
            st->args = base + code->pc;
            code->len = my.funcs[code->func].argc * 2;
            func_001BCF94(st->buf, st->args, code->len);
            func_00147F30(sno, code->func, st->buf);
            code->pc += code->len;
            my.funcs[code->func].func(st);
        }
    }
}

void func_00148570(int sno, const char *label, int v)
{
    func_00148268(sno, label);
    func_001483F0(sno, v);
    func_00148418(sno);
}

void func_001485B0(int sno)
{
    if (sno != -1)
        my.slot[sno]->run.stop = 1;
}

void func_001485D8(int sno, int sel)
{
    if (sno != -1)
        my.slot[sno]->st.sel = sel;
}

void func_00148600(int sno)
{
    if (sno != -1)
        my.slot[sno]->st.flag = 1;
}

void func_00148628(int sno)
{
    if (sno != -1)
        my.slot[sno]->st.flag = 0;
}

void func_00148650(CodeFunc *funcs, int size)
{
    my.funcs = funcs;
    my.size = size;
}

#ifdef NON_MATCHING /* the original reloads var[1] after the first store and indexes the ctype table without a base register */
void func_00148668(int sno, const char *var, int v)
{
    if (sno != -1 && var[0] == '$') {
        if (isdigit(var[1]))
            my.slot[sno]->st.word[var[1] - '0'] = v;
        if (islower(var[1]))
            my.slot[sno]->st.word[var[1] - 'a' + 10] = v;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/code", func_00148668);
#endif

__asm__(".align 3");             /* old-as bug: keeps a lui below from becoming lw */
int func_00148700(int sno, const char *var)
{
    if (sno != -1 && var[0] == '$') {
        if (isdigit(var[1]))
            return my.slot[sno]->st.word[var[1] - '0'];
        if (islower(var[1]))
            return my.slot[sno]->st.word[var[1] - 'a' + 10];
    }
    return 0;
}

int func_00148788(int sno, int k)
{
    return func_00148700(sno, D_001DA280[k]);
}

void func_001487B0(int sno, int k, int v)
{
    func_00148668(sno, D_001DA280[k], v);
}

/* unk_204f00's rodata starts 16-aligned. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n");
