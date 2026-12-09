#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
/* GS memory: a list of allocated blocks between the head and tail sentinels in D_001D3C30
 * (0xC4000..0xD0000), blocks taken from a free pool (texture.c), and the table of textures in use. */
#include "common.h"
#include "game_assert.h"
#include "game/texture.h"

#define NULL 0
/* Taking an address stops gcc 2.96 from turning the last call into a sibling call. */
#define GM_NO_SIBCALL(v) { void *no_sibcall_ = &(v); }

typedef struct TexSlot {
    TexInfo *tex;
    short n;
    short pad;
} TexSlot;

extern GsMem D_001D3C30[2];                                     /* head and tail */
extern TexSlot D_00282218[0x60];
extern int D_00282210;
extern int D_00282698;

extern void func_001051D0(const char *file, int line, const char *expr);
extern int func_001433A8(const char *fmt, ...);
extern int func_00105160(const char *fmt, ...);
extern GsMem *func_0010C390(void);
extern void func_0010C360(GsMem *m);
extern void func_0010B630(void);
extern void func_0010B698(void);

GsMem *func_0010C4F8(unsigned int align, unsigned int size);
GsMem *func_0010C5B8(unsigned int align, unsigned int size);
void func_0010C720(void);
void func_0010C870(void);

GsMem *func_0010C3C8(unsigned int align, unsigned int size)
{
    GsMem *(*alloc)(unsigned int, unsigned int);
    GsMem *m;

    if (size >= 0x400) {
        alloc = func_0010C4F8;
    } else {
        alloc = func_0010C5B8;
    }
    m = alloc(align, size);
    if (m == NULL) {
        func_0010B630();
        m = alloc(align, size);
        if (m == NULL) {
            func_0010B698();
            m = alloc(align, size);
            if (m == NULL) {
                func_001433A8("GsMemory Exsaust.(alloc %d bytes)\n", size);
#line 134
                ASSERT(0);
            }
        }
    }
    if (m->addr + m->size > 0xD0000) {
        func_001433A8("GsMemAlloc(%x,%x) Error!!(ret->addr:%x,size:%x)\n", align, size, m->addr, m->size);
        func_0010C720();
#line 139
        ASSERT(0);
    }
    return m;
}

GsMem *func_0010C4F8(unsigned int align, unsigned int size)
{
    GsMem *prev;
    GsMem *next;
    GsMem *m;
    GsMem *tmp;
    unsigned int addr;

    prev = &D_001D3C30[0];
    next = prev->next;
    for (;;) {
        addr = (prev->addr + prev->size + align - 1) & -align;
        if (next->addr >= addr && next->addr - addr >= size) {
            m = func_0010C390();
            m->next = next;
            m->prev = prev;
            m->addr = addr;
            m->size = size;
            m->stat = 0;
            next->prev = m;
            prev->next = m;
            return m;
        }
        prev = next;
        tmp = prev->next;
        next = tmp;
        if (tmp == NULL) {
            return NULL;
        }
    }
}

GsMem *func_0010C5B8(unsigned int align, unsigned int size)
{
    GsMem *prev;
    GsMem *next;
    GsMem *m;
    GsMem *tmp;
    unsigned int addr;

    next = &D_001D3C30[1];
    prev = next->prev;
    for (;;) {
        addr = (prev->addr + prev->size + align - 1) & -align;
        if (addr < next->addr && next->addr - addr >= size) {
            m = func_0010C390();
            m->addr = (next->addr - size) & -align;
            m->prev = prev;
            m->next = next;
            m->size = size;
            m->stat = 0;
            prev->next = m;
            next->prev = m;
            return m;
        }
        next = prev;
        tmp = next->prev;
        prev = tmp;
        if (tmp == NULL) {
            return NULL;
        }
    }
}

void func_0010C688(GsMem *m)
{
    GsMem *tbl;

    tbl = &D_001D3C30[0];
    do {
        if (tbl->next == m) {
            break;
        }
        tbl = tbl->next;
#line 296
        ASSERT(tbl->next!=NULL);
    } while (1);
    tbl->next = m->next;
    m->next->prev = tbl;
    func_0010C360(m);
    GM_NO_SIBCALL(m)
}

void func_0010C720(void)
{
    GsMem *m;

    for (m = D_001D3C30[0].next; m->next != NULL; m = m->next) {
        func_00105160("addr=0x%x, size=0x%x, stat=0x%x\n", m->addr, m->size, m->stat);
    }
}

void func_0010C780(void)
{
    GsMem *prev;
    GsMem *m;
    GsMem *next;
    int over;

    prev = &D_001D3C30[0];
    over = 0;
    m = prev->next;
    if (m != NULL) {
        do {
            if (m->addr < prev->addr + prev->size) {
                over = 1;
                func_00105160("GsMemOver:%x(%x) %x(%x)\n", prev->addr, prev->size, m->addr, m->size);
            }
            prev = m;
            next = prev->next;
            m = next;
        } while (next != NULL);
    }
    if (over) {
        func_0010C720();
    }
}

void func_0010C828(void)
{
    int i;

    for (i = 0x5F; i >= 0; i--) {
        D_00282218[i].tex = NULL;
    }
    func_0010C870();
}

void func_0010C868(void)
{
}

void func_0010C870(void)
{
    TexInfo *tex;
    int i;

    for (i = 0; i < 0x60; i++) {
        tex = D_00282218[i].tex;
        if (tex != NULL) {
            D_00282218[i].tex = NULL;
            tex->stat &= ~0x80;
        }
    }
    D_00282218[0].n = 0x60;
    D_00282218[0].tex = NULL;
    D_00282210 = 0;
    D_00282698 = 0;
}
