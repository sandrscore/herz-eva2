#ifndef EVA2_DESKTOP_TASKS_H
#define EVA2_DESKTOP_TASKS_H
#include "platform.h"

/* One scheduler on the game thread. Task handles are valid until killed. */
typedef struct HHTask HHTask;

CROSS void desktop_tasks_init(void);
CROSS void desktop_tasks_shutdown(void);
CROSS void func_00137250(void); /* run one frame */
CROSS int func_00137078(void); /* active count */
CROSS HHTask *hhTaskMake(GameFunc entry, int priority);
CROSS HHTask *func_00137290(GameFunc entry, int priority); /* large game stack */
CROSS void hhTaskTrans(void);
CROSS void hhTaskSleep(unsigned short frames);
CROSS void func_001371E8(HHTask *task); /* suspend */
CROSS void func_00137248(HHTask *task); /* wake */
CROSS void hhTaskKill(HHTask *task);
CROSS void func_00137630(void); /* exit current task */
CROSS void func_00137218(HHTask *task, int value);
CROSS int func_00137600(HHTask *task);
CROSS char *func_00137608(HHTask *task, int size);
CROSS char *func_00137680(HHTask *task);

#endif
