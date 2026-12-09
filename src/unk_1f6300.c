/* Program entry: debug switches per user, the main task, the debug task and the restart path. */
#include "common.h"

typedef struct HHTask HHTask;

/* Per user (D_001D3914): the main task's entry and the debug flags it turns on. */
typedef struct UserMain {
    void (*func)(void);
    int flags;
} UserMain;

extern UserMain D_001D2780[];
extern unsigned char D_001D3914;                                /* whose debug output */
extern int D_001D3910;                                          /* debug flags */
extern int D_001DC368;                                          /* battle flags */
extern HHTask *D_001D838C;                                      /* current task */
extern struct PadWork D_00215800;
#define PAD_COUNT (((int *)&D_00215800)[0])
#define PAD_TRG (((unsigned short *)&D_00215800)[2])
extern long D_002159D0[];                                       /* restart jmp_buf */
extern char D_001D27D0[];                                       /* a debug primitive's description */

extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void func_00105010(int argc, char **argv);               /* debug init */
extern void func_00105160(const char *fmt, ...);                /* printf */
extern void func_00106618(void *buf, int size);                 /* CD file layer init */
extern void func_00106780(void);
extern void func_00106818(void);
extern void func_001068C0(void);
extern void func_00106950(void);
extern HHTask *func_00137290(void (*func)(void), int prio);     /* task create */
extern void func_00137658(HHTask *t, const char *name);         /* task name set */
extern HHTask *hhTaskMake(void (*func)(void), int prio);
extern void hhTaskTrans(void);
extern void func_0014A7D8(void);
extern void func_0014A910(void);
extern int func_00146000(void *desc);                           /* debug primitive create */
extern void func_001B9CE8(void);
extern int func_001BDDA0(long *env);                            /* setjmp */
extern void func_001BDDF8(long *env, int v) __attribute__((noreturn)); /* longjmp */

/* Applies the user's debug flags. */
void func_001001D8(void)
{
    D_001D3910 |= D_001D2780[D_001D3914].flags;
    if (D_001D3914 == 7) {
        func_001433A8("戦闘デバッグＯＮ\n");
        D_001DC368 |= 0x80000000;
    }
    if (D_001D3914 == 6)
        D_001D3910 = 0x10;
}

/* Debug task: two pad buttons open the debug menus. */
void func_00100270(void)
{
    for (;;) {
        hhTaskTrans();
        if (PAD_TRG & 0x400)
            func_0014A910();
        if (PAD_TRG & 0x200)
            func_0014A7D8();
    }
}

/* Restarts the game from main's setjmp (unreferenced). */
void func_001002C8(void)
{
    D_001D838C = 0;
    func_001068C0();
    func_00106780();
    PAD_COUNT++;
    func_001BDDF8(D_002159D0, 1);
    do {
    } while (0);
}

/* main */
int func_00100310(int argc, char **argv)
{
    char heap[0x90000];

    func_001B9CE8();
    func_00105010(argc, argv);
    func_001001D8();
    func_001BDDA0(D_002159D0);
    func_00106618(heap, 0x200000);
    func_00106818();
    func_00137658(func_00137290(D_001D2780[D_001D3914].func, 1), "MainTask");
    if (D_001D3910 & 3)
        func_00137658(hhTaskMake(func_00100270, 2), "TaskFunc");
    func_00106950();
    func_001068C0();
    func_00106780();
    return 0;
}

/* Dumps n 64-bit words, two per line. */
void func_00100410(unsigned long *p, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if ((i & 1) == 0)
            func_00105160("\n%p:%016lx", &p[i], p[i]);
        else
            func_00105160(" %016lx", p[i]);
    }
    func_00105160("\n");
}

void func_001004B0(void)
{
    func_00146000(D_001D27D0);
}
