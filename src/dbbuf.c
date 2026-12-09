/* Per-frame scratch memory for DMA packets: allocated upward from the start of the half in use
 * (higdma.c swaps halves each frame) and downward from its end, and a list of objects freed at
 * the end of the frame. */
#include "common.h"
#include "game_assert.h"

typedef struct QWord {
    unsigned int w[4];
} QWord;

extern QWord *D_00281BF0;
extern QWord *D_00281BF4;
#define dbbuf D_00281BF0
#define dbend D_00281BF4

extern int D_00282200;
extern void *D_00281BF8;                                        /* objects freed each frame */
extern int D_00282204;
extern int D_00281BFC;

extern void func_001051D0(const char *file, int line, const char *expr);
extern void func_0010C2E0(void);
extern int func_0010C3C8(int align, int size);
extern void func_0010C828(void);
extern void func_0010C868(void);
extern void func_0010C688(int h);
extern void func_0010B5B8(void *obj);

QWord *func_0010A070(int size)
{
    QWord *p;

#line 126
    ASSERT((size&15)==0);
    p = dbbuf;
    dbbuf += size >> 4;
#line 127
    ASSERT(dbbuf<=dbend);
    return p;
}

QWord *func_0010A0F8(int size)
{
#line 141
    ASSERT((size&15)==0);
    dbend -= size >> 4;
#line 142
    ASSERT(dbbuf<=dbend);
    return dbend;
}

QWord *func_0010A180(void)
{
    return dbbuf;
}

void func_0010A190(QWord *p)
{
#line 166
    ASSERT(p<=dbend);
    dbbuf = p;
}

void func_0010A1E0(void)
{
    D_00281BF8 = 0;
    D_00282200 = 0;
    func_0010C2E0();
    D_00282204 = 0;
    D_00281BFC = func_0010C3C8(0x40, 0x800);
    func_0010C828();
}

void func_0010A228(void)
{
    void *obj;
    void *next;

    func_0010C868();
    func_0010C688(D_00281BFC);
    for (obj = D_00281BF8; obj != 0; obj = next) {
        next = *(void **)((char *)obj + 0x50);
        func_0010B5B8(obj);
    }
}

void func_0010A280(void)
{
}
