#include "common.h"


#ifndef NULL
#define NULL 0
#endif

/* Up to 16 handles polled every frame (a per-frame callback); a handle whose status
 * goes negative is dropped. */
/* A poll entry is a two-int array in the original (its element offsets go into the index
 * offset, which keeps the &D_002CAA00 + 4 base of ent[] in its own register). */
enum { POLL_ID, POLL_STATUS };

typedef struct PollEnt {
    int v[2];                       /* POLL_ID, POLL_STATUS */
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
            my.used[i]->v[POLL_STATUS] = func_0010FBB0(my.used[i]->v[POLL_ID]);
            if (my.used[i]->v[POLL_STATUS] < 0)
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

/* Add a poll for id unless one exists. The loop is written as the original lays it out: a
 * rotated goto loop entered at its first slot test, which loop.c leaves alone. */
void func_00148FD0(int id)
{
    int i;
    PollEnt *p;

    i = 0;
    p = my.used[i];
    if (p != NULL)
        goto cmp;
found:
    my.used[i] = &my.ent[i];
    my.ent[i].v[POLL_ID] = id;
    (&my.ent[i])->v[POLL_STATUS] = -1;
    return;
next:
    if (i >= 16)
        return;
    p = my.used[i];
    if (p == NULL)
        goto found;
cmp:
    if (p->v[POLL_ID] == id)
        return;
    i++;
    goto next;
}

void func_00149050(int id)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (my.used[i] != NULL && my.used[i]->v[POLL_ID] == id) {
            func_0010FEE0(my.used[i]->v[POLL_STATUS]);
            my.used[i] = NULL;
            return;
        }
    }
}

