#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"


#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

/* malloc.c: the game's heap, between the end of the program (D_39ADE0) and 0x1E00000.
 * Free blocks form address-ordered lists behind dummy headers: the main list and, when
 * set up with a small-block area, a 1 MiB list for requests up to 0x400 bytes. A last
 * dummy header with next == NULL ends the heap. */
typedef struct MemBlk {
    struct MemBlk *next;            /* +0x00 next free block; 1 while allocated */
    unsigned int size;              /* +0x04 data size (multiple of 0x40) */
    unsigned int req;               /* +0x08 requested size */
    void *ra;                       /* +0x0C caller of malloc */
    unsigned int frame;             /* +0x10 frame counter at the last change */
    char name[0x2C];                /* +0x14 */
} MemBlk;

typedef struct MemHeap {
    MemBlk *heapadrs;               /* +0x0 main list head, at the start of the heap */
    MemBlk *small;                  /* +0x4 */
    MemBlk *last;                   /* +0x8 */
    unsigned int size;              /* +0xC */
} MemHeap;

typedef struct MemStat {
    unsigned int used;              /* +0x00 */
    unsigned int free;              /* +0x04 */
    unsigned int total;             /* +0x08 */
    unsigned int maxfree;           /* +0x0C largest free block */
    unsigned int large;             /* +0x10 bytes in blocks over 0x400 */
    int count;                      /* +0x14 allocated blocks */
} MemStat;

#define MEMORY_ALIGN 0x40
#define USED ((MemBlk *)1)
#define NEXTBLK(b) ((MemBlk *)((char *)(b) + (b)->size + sizeof(MemBlk)))

extern MemHeap D_002CAAC8;
extern volatile unsigned int D_001D3A38;                               /* frame counter */
extern char D_1E00000[];                                        /* end of the heap */
extern char D_39ADE0[];                                         /* end of the program */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void *func_001BC2B0(int align, int size);                /* libc memalign */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void *func_001BCF94(void *d, const void *s, int n);      /* memcpy */
extern char *func_001BED68(char *d, const char *s, int n);      /* strncpy */
void *func_0014A420(unsigned int n);
void func_0014A530(void *p);
void func_0014A328(int small);
void func_0014A7F8(unsigned int from, unsigned int to);

#define my D_002CAAC8

static __inline__ void blkprint(int c, MemBlk *b)
{
    func_001433A8("[%c][%08X][%08X][%08X][%8d](%8d)\n", c, b, b->next, b->ra, b->frame, b->req);
}

static __inline__ int blkfree(MemBlk *b)
{
    return b != my.heapadrs && b != my.small && b != my.last;
}

unsigned int func_0014A268(void)
{
    return (unsigned int)(D_1E00000 - D_39ADE0 - 0x1010) / 64 * 64;
}

void *func_0014A290(int size)
{
    return func_001BC2B0(0x40, size);
}

void func_0014A2B0(void)
{
    if (my.size == 0) {
        my.size = func_0014A268();
        my.heapadrs = func_0014A290(my.size - 0x10000);
#line 199
        ASSERT(my.heapadrs);
    }
    func_0014A328(0);
}

void func_0014A320(void) {
}

#ifdef NON_MATCHING /* scheduling: the original stores the header fields in another order and keeps the small-area size in a register */
void func_0014A328(int small)
{
    MemBlk *p;
    unsigned int avail;

    p = my.heapadrs;
    avail = my.size - sizeof(MemBlk);
    p->frame = D_001D3A38;
    p->name[0] = 0;
    p->size = 0;
    p->ra = 0;
    p->req = 0;
    p->next = p + 1;
    if (small) {
        p = p->next;
        p->frame = D_001D3A38;
        p->name[0] = 0;
        p->size = 0x100000;
        p->ra = 0;
        p->req = p->size;
        p->next = NEXTBLK(p);
        avail -= p->size + 2 * sizeof(MemBlk);
        p = p->next;
        p->frame = D_001D3A38;
        p->name[0] = 0;
        p->size = 0;
        p->ra = 0;
        p->req = 0;
        p->next = p + 1;
        my.small = p;
    }
    p = p->next;
    p->frame = D_001D3A38;
    p->name[0] = 0;
    p->size = avail - 2 * sizeof(MemBlk);
    p->ra = 0;
    p->req = p->size;
    p->next = NEXTBLK(p);
    p = p->next;
    p->frame = D_001D3A38;
    p->name[0] = 0;
    p->size = 0;
    p->ra = 0;
    p->req = 0;
    my.last = p;
    p->next = NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/malloc", func_0014A328);
#endif

#ifdef NON_MATCHING /* registers: the original keeps a copy of n for the requested size and fills the whole-block branch with the frame load (bnel) */
void *func_0014A420(unsigned int n)
{
    unsigned int size;
    void *ra;
    MemBlk *prev;
    MemBlk *b;
    MemBlk *next;
    MemBlk *nb;
    unsigned int rest;

    __asm__ __volatile__("move %0, $31" : "=r"(ra));
    size = (n + MEMORY_ALIGN - 1) / MEMORY_ALIGN * MEMORY_ALIGN;
    prev = my.heapadrs;
    if (my.small != NULL && size <= 0x400)
        prev = my.small;
    for (b = prev->next; b->next != NULL; prev = b, b = b->next) {
        next = b->next;
        if (b->size >= size) {
            rest = b->size - size;
            if (rest < sizeof(MemBlk)) {
                prev->next = next;
                b->req = n;
                b->next = USED;
                b->ra = ra;
                b->frame = D_001D3A38;
            } else {
                nb = (MemBlk *)((char *)b + size + sizeof(MemBlk));
                nb->name[0] = 0;
                nb->req = rest - sizeof(MemBlk);
                nb->frame = D_001D3A38;
                nb->size = rest - sizeof(MemBlk);
                nb->next = next;
                nb->ra = 0;
                prev->next = nb;
                b->size = size;
                b->next = USED;
                b->req = n;
                b->frame = D_001D3A38;
                b->ra = ra;
            }
            b->name[0] = 0;
            return b + 1;
        }
    }
    func_001433A8("[!] malloc: Cannot Allocate Momory.\n");
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/malloc", func_0014A420);
#endif

void func_0014A530(void *p)
{
    MemBlk *b;
    MemBlk *prev;
    MemBlk *next;

    if (p == NULL) {
        func_001433A8("[!] free: Request Null Pointer.\n");
        return;
    }
    b = (MemBlk *)p - 1;
    prev = my.heapadrs;
    if (my.small != NULL && b->size > 0x400)
        prev = my.small;
    for (next = prev->next; ; prev = next, next = next->next) {
        if (b < next) {
            prev->next = b;
            b->frame = D_001D3A38;
            b->next = next;
            b->req = b->size;
            b->ra = 0;
            b->name[0] = 0;
            if (NEXTBLK(b) == next && blkfree(next)) {
                b->size += next->size + sizeof(MemBlk);
                b->next = next->next;
                b->req = b->size;
                b->frame = D_001D3A38;
                b->name[0] = 0;
            }
            if (NEXTBLK(prev) == b && blkfree(prev)) {
                prev->size += b->size + sizeof(MemBlk);
                prev->frame = D_001D3A38;
                prev->next = b->next;
                prev->req = prev->size;
                prev->name[0] = 0;
            }
            return;
        }
        if (next->next == NULL) {
            func_001433A8("[!] free: Not Found Header.\n");
            return;
        }
    }
}

void *func_0014A6B8(void *p, unsigned int n)
{
    void *q;

    if (p == NULL)
        return func_0014A420(n);
    if (n == 0) {
        func_0014A530(p);
        return NULL;
    }
    q = func_0014A420(n);
    if (q != NULL) {
        func_001BCF94(q, p, ((MemBlk *)p - 1)->size);
        func_0014A530(p);
    }
    return q;
}

void *func_0014A740(int n, int size)
{
    int total = n * size;
    void *p;

    p = func_0014A420(total);
    if (p != NULL)
        func_001BD148(p, 0, total);
    return p;
}

void *func_0014A790(unsigned int line, unsigned int n)
{
#line 591
    ASSERT(line<=MEMORY_ALIGN);
    return func_0014A420(n);
}

void func_0014A7D8(void)
{
    func_0014A7F8(0, -1);
}

/* Print the blocks changed in frames from..to. */
void func_0014A7F8(unsigned int from, unsigned int to)
{
    MemBlk *b = my.heapadrs;

    blkprint('S', b);
    for (b = NEXTBLK(b); b->next != NULL; b = NEXTBLK(b)) {
        if (b->frame >= from && b->frame <= to) {
            if (b->next == USED)
                blkprint('U', b);
            else
                blkprint('F', b);
        }
    }
    blkprint('E', b);
}

#ifdef NON_MATCHING /* registers: the original swaps the registers of the block count and the small-block count */
/* Print heap statistics. */
void func_0014A910(void)
{
    MemBlk *b;
    unsigned int used = 0, free = 0, maxfree = 0;
    unsigned int large = 0, count = 0, nlarge = 0, small = 0, nsmall = 0;

    for (b = my.heapadrs, b = NEXTBLK(b); b->next != NULL; b = NEXTBLK(b)) {
        if (b->next == USED) {
            count++;
            used += b->size;
            if (b->size <= 0x400) {
                small += b->size;
                nsmall++;
            } else {
                large += b->size;
                nlarge++;
            }
        } else {
            free += b->size;
            maxfree = maxfree < b->size ? b->size : maxfree;
        }
    }
    func_001433A8("--------------------------------------------------\n");
    func_001433A8("used size : %8d / %8d ( %2d%% )\n", used, my.size, used * 100 / my.size);
    func_001433A8("free size : %8d / %8d ( %2d%% )\n", free, my.size, free * 100 / my.size);
    func_001433A8("max space : %8d / %8d ( %2d%% )\n", maxfree, free, maxfree * 100 / free);
    func_001433A8("use count : %4d\n", count);
    func_001433A8("min size  : %4d ( %2d%% ) %8d ( %2d%% )\n", nsmall, nsmall * 100 / count, small, small * 100 / used);
    func_001433A8("max size  : %4d ( %2d%% ) %8d ( %2d%% )\n", nlarge, nlarge * 100 / count, large, large * 100 / used);
    func_001433A8("--------------------------------------------------\n");
}
#else
INCLUDE_ASM("asm/nonmatchings/malloc", func_0014A910);
#endif

/* Print the allocated blocks sorted by frame. */
void func_0014ABA0(void)
{
    MemBlk *b;
    MemBlk *buf;
    MemBlk tmp;
    int n = 0;
    int i, j, k;

    for (b = my.heapadrs, b = NEXTBLK(b); b->next != NULL; b = NEXTBLK(b)) {
        if (b->next == USED)
            n++;
    }
    b = my.heapadrs;
    buf = func_0014A420(n * sizeof(MemBlk));
    if (buf != NULL) {
        k = 0;
        for (b = NEXTBLK(b); b->next != NULL; b = NEXTBLK(b)) {
            if (b->next == USED && buf != b + 1) {
                buf[k] = *b;
                buf[k].next = b;
                k++;
            }
        }
        for (i = 0; i < n - 1; i++) {
            for (j = i + 1; j < n; j++) {
                if (buf[j].frame < buf[i].frame) {
                    tmp = buf[i];
                    buf[i] = buf[j];
                    buf[j] = tmp;
                }
            }
        }
        for (i = 0; i < n; i++)
            func_001433A8("[%08X][%08X][%8d](%8d) %s\n", buf[i].next, buf[i].ra, buf[i].frame, buf[i].req, buf[i].name);
        func_0014A530(buf);
    }
}

#ifdef NON_MATCHING /* scheduling: the original zeroes the large-block total in the delay slot before the loop */
void func_0014AF30(MemStat *st)
{
    MemBlk *b;
    int count;
    unsigned int maxfree, used, free, large;

    count = 0;
    maxfree = 0;
    used = 0;
    large = 0;
    free = 0;
    for (b = my.heapadrs, b = NEXTBLK(b); b->next != NULL; b = NEXTBLK(b)) {
        if (b->next == USED) {
            count++;
            used += b->size;
            if (b->size > 0x400)
                large += b->size;
        } else {
            free += b->size;
            maxfree = maxfree < b->size ? b->size : maxfree;
        }
    }
    st->used = used;
    st->free = free;
    st->total = my.size;
    st->maxfree = maxfree;
    st->large = large;
    st->count = count;
}
#else
INCLUDE_ASM("asm/nonmatchings/malloc", func_0014AF30);
#endif

unsigned int func_0014AFD0(void)
{
    return my.size;
}

/* Bytes allocated. */
unsigned int func_0014AFE0(void)
{
    MemBlk *b;
    unsigned int used = 0;

    for (b = my.heapadrs, b = NEXTBLK(b); b->next != NULL; b = NEXTBLK(b)) {
        if (b->next == USED)
            used += b->size;
    }
    return used;
}

/* malloc with a block name (debug builds tag each allocation). */
void *func_0014B038(unsigned int n, const char *name)
{
    void *ra;
    void *p;
    MemBlk *b;

    __asm__ __volatile__("move %0, $31" : "=r"(ra));
    p = func_0014A420(n);
    if (p != NULL) {
        b = (MemBlk *)p - 1;
        b->ra = ra;
        func_001BED68(b->name, name, sizeof(b->name));
        b->name[sizeof(b->name) - 1] = 0;
    }
    return p;
}

void *func_0014B0A0(void *old, unsigned int n, const char *name)
{
    void *ra;
    void *p;
    MemBlk *b;

    __asm__ __volatile__("move %0, $31" : "=r"(ra));
    p = func_0014A6B8(old, n);
    if (p != NULL) {
        b = (MemBlk *)p - 1;
        b->ra = ra;
        func_001BED68(b->name, name, sizeof(b->name));
        b->name[sizeof(b->name) - 1] = 0;
    }
    return p;
}

void *func_0014B108(int count, int size, const char *name)
{
    void *ra;
    void *p;
    MemBlk *b;

    __asm__ __volatile__("move %0, $31" : "=r"(ra));
    p = func_0014A740(count, size);
    if (p != NULL) {
        b = (MemBlk *)p - 1;
        b->ra = ra;
        func_001BED68(b->name, name, sizeof(b->name));
        b->name[sizeof(b->name) - 1] = 0;
    }
    return p;
}

void *func_0014B170(unsigned int align, unsigned int n, const char *name)
{
    void *ra;
    void *p;
    MemBlk *b;

    __asm__ __volatile__("move %0, $31" : "=r"(ra));
    p = func_0014A790(align, n);
    if (p != NULL) {
        b = (MemBlk *)p - 1;
        b->ra = ra;
        func_001BED68(b->name, name, sizeof(b->name));
        b->name[sizeof(b->name) - 1] = 0;
    }
    return p;
}

void func_0014B1D8(void *p, void *ra)
{
    ((MemBlk *)p - 1)->ra = ra;
}

void func_0014B1E0(void *p, const char *name)
{
    MemBlk *b = (MemBlk *)p - 1;

    func_001BED68(b->name, name, sizeof(b->name));
    b->name[sizeof(b->name) - 1] = 0;
}

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B218);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B258);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B3E8);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B410);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B458);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B4A0);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B520);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B5A0);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B5D8);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B628);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B668);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B6C8);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B738);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B7B8);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B838);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B898);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B988);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014B9D8);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014BA18);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014BA58);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014BA90);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014BB08);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014BB88);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014BCB8);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014BCF8);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014BD10);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014BD80);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014BDF0);

INCLUDE_ASM("asm/nonmatchings/malloc", func_0014BE58);
