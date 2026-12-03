#include "common.h"


#ifndef NULL
#define NULL 0
#endif

/* Up to 16 handles polled every frame (a per-frame callback); a handle whose status
 * goes negative is dropped. */
typedef struct PollEnt {
    int id;                         /* +0x0 */
    int status;                     /* +0x4 */
} PollEnt;

typedef struct Polls {
    int cb;                         /* +0x00 frame callback */
    PollEnt ent[16];                /* +0x04 */
    PollEnt *used[16];              /* +0x84 */
} Polls;

extern Polls D_002CAA00;
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_0010FBB0(int id);                               /* status */
extern void func_0010FEE0(int status);
extern int func_00148D98(void (*func)(void));                   /* add a frame callback */
extern void func_00148E00(int i);                               /* remove it */
void func_00148EE8(void);

#define my D_002CAA00

void func_00148EE8(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (my.used[i] != NULL) {
            my.used[i]->status = func_0010FBB0(my.used[i]->id);
            if (my.used[i]->status < 0)
                my.used[i] = NULL;
        }
    }
}

void func_00148F50(void)
{
    func_001BD148(&my, 0, sizeof(my));
    my.cb = func_00148D98(func_00148EE8);
}

void func_00148F98(void)
{
    func_00148E00(my.cb);
    func_001BD148(&my, 0, sizeof(my));
}

#ifdef NON_MATCHING /* address order: the original keeps &D_002CAA00 + 4 in a register and indexes the slots from it (as unk_2050c8 func_00148D98) */
void func_00148FD0(int id)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (my.used[i] == NULL) {
            my.ent[i].status = -1;
            my.used[i] = &my.ent[i];
            my.ent[i].id = id;
            return;
        }
        if (my.used[i]->id == id)
            return;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_205238", func_00148FD0);
#endif

void func_00149050(int id)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (my.used[i] != NULL && my.used[i]->id == id) {
            func_0010FEE0(my.used[i]->status);
            my.used[i] = NULL;
            return;
        }
    }
}

