#include "common.h"

#ifndef NULL
#define NULL 0
#endif

/* HahiG sample: tasks. */
typedef struct HHSampleMenu {
    const char *name;
    void (*func)(void);
} HHSampleMenu;
typedef struct HHTask HHTask;

extern void func_0013D638(HHSampleMenu *menu, int n);           /* run a sample menu */
extern void func_0013D798(const char *msg);                      /* show a message */
extern HHTask *hhTaskMake(void (*func)(void), int prio);
extern void hhTaskSleep(unsigned short count);
extern void hhTaskTrans(void);
extern void func_001371E8(HHTask *t);                           /* suspend */
extern void func_00137248(HHTask *t);                           /* resume */
extern HHObject *func_00132938(int cols, int rows, int prio);   /* text object */
extern void hhTextCls(HHObject *self);
extern void hhTextPrintf(HHObject *self, const char *fmt, ...);
extern void func_001213D8(HHObject *obj, int show);
void func_0013EBB0(void);
void func_0013EC70(void);

void func_0013EB78(void)
{
    HHSampleMenu menu[1] = {
        { "タスクの基本：生成と終了", func_0013EBB0 },
    };

    func_0013D638(menu, 1);
}



/* Make a counting task, let it run two seconds, pause it, resume it for ten frames, pause it. */
void func_0013EBB0(void)
{
    HHTask *t;

    func_0013D798("○を押すとタスクが作られます。");
    t = hhTaskMake(func_0013EC70, 10);
    hhTaskSleep(120);
    func_001371E8(t);
    func_0013D798(NULL);
    func_00137248(t);
    hhTaskTrans();
    hhTaskTrans();
    hhTaskTrans();
    hhTaskTrans();
    hhTaskTrans();
    hhTaskTrans();
    hhTaskTrans();
    hhTaskTrans();
    hhTaskTrans();
    hhTaskTrans();
    func_001371E8(t);
    do {                        /* the original does not tail-call */
        func_0013D798(NULL);
    } while (0);
}

/* The task: a counter on screen. */
void func_0013EC70(void)
{
    HHObject *text = func_00132938(4, 1, 10);
    int i = 0;

    text->pos[0] = 100.0f;
    text->pos[1] = 100.0f;
    text->flags |= 0x440000;
    func_001213D8(text, 1);
    for (;;) {
        hhTextCls(text);
        hhTextPrintf(text, "%08d", i);
        i++;
        hhTaskTrans();
    }
}

/* Empty function after the task (no symbol; splat shows it as func_0013EC70's tail). */
void func_0013ED00(void) {
}
