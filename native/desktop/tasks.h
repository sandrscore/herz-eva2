#ifndef EVA2_DESKTOP_TASKS_H
#define EVA2_DESKTOP_TASKS_H

/* One scheduler on the game thread. Task handles are valid until killed. */
typedef struct HHTask HHTask;

void desktop_tasks_init(void);
void desktop_tasks_shutdown(void);
void func_00137250(void); /* run one frame */
int func_00137078(void); /* active count */
HHTask *hhTaskMake(void (*entry)(void), int priority);
HHTask *func_00137290(void (*entry)(void), int priority); /* large game stack */
void hhTaskTrans(void);
void hhTaskSleep(unsigned short frames);
void func_001371E8(HHTask *task); /* suspend */
void func_00137248(HHTask *task); /* wake */
void hhTaskKill(HHTask *task);
void func_00137630(void); /* exit current task */
void func_00137218(HHTask *task, int value);
int func_00137600(HHTask *task);
char *func_00137608(HHTask *task, int size);
char *func_00137680(HHTask *task);

#endif
