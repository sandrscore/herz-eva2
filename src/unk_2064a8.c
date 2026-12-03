#include "common.h"


#ifndef NULL
#define NULL 0
#endif

/* 32 archive slots. */
typedef struct ArcSlot {
    int arc;                        /* +0x0 */
} ArcSlot;

extern ArcSlot *D_00314E88[32];
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern int func_00114A30(const char *name);
extern int hhFileArchiveLoad(const char *name);
extern void func_00114F88(int arc);
extern int func_00115058(int arc, const char *name);
extern void hhFileReadByName(const char *name, void *dst, int ofs, int size);

int func_001509A0(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (D_00314E88[i] == NULL)
            return i;
    }
    return -1;
}

int func_001509E0(const char *name)
{
    int i;

    i = func_001509A0();
    if (i != -1) {
        D_00314E88[i] = func_0014A420(sizeof(ArcSlot));
        D_00314E88[i]->arc = hhFileArchiveLoad(name);
    }
    return i;
}

void func_00150A50(int i)
{
    if (i != -1) {
        func_00114F88(D_00314E88[i]->arc);
        func_0014A530(D_00314E88[i]);
        D_00314E88[i] = NULL;
    }
}

int func_00150AA0(int i, const char *name)
{
    if (i != -1)
        return func_00115058(D_00314E88[i]->arc, name);
    return 0;
}

int func_00150AE0(int i, const char *name)
{
    if (i != -1)
        return func_00114A30(name);
    return -1;
}

void func_00150B10(int i, const char *name, void *dst, int size)
{
    if (i != -1)
        hhFileReadByName(name, dst, 0, size);
}

