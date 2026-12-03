#include "common.h"


/* A 2 KB message buffer; a second user gets a heap block instead. */
typedef struct MsgBuf {
    int busy;                       /* +0x000 */
    char buf[0x800];                /* +0x004 */
} MsgBuf;

extern MsgBuf D_00314680;
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */

void func_001502D8(void)
{
    func_001BD148(&D_00314680, 0, sizeof(D_00314680));
}

void func_00150300(void) {
}

char *func_00150308(void)
{
    char *p;

    if (D_00314680.busy == 0) {
        D_00314680.busy = 1;
        p = D_00314680.buf;
    } else {
        p = func_0014A420(sizeof(D_00314680.buf));
    }
    *p = 0;
    return p;
}

void func_00150350(char *p)
{
    if (p == D_00314680.buf)
        D_00314680.busy = 0;
    else
        func_0014A530(p);
}

