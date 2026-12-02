#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"
#include "hh_assert.h"

#define NULL ((void *)0)
#define HHMM_BLOCK_HEADER 0x4D48 /* 'HM' */
/* Block header in front of every allocation (fields from use). */
typedef struct HHMemBlock {
    unsigned short hed;         /* -0x40 HHMM_BLOCK_HEADER */
    char comment[0x30 - 2];     /* -0x3E */
    int size;                   /* -0x10 */
    int i4;                     /* -0x0C */
    int user;                   /* -0x08 */
    int i12;                    /* -0x04 */
} HHMemBlock;
#define HHMM_BLOCK(p) ((HHMemBlock *)((char *)(p) - sizeof(HHMemBlock)))
/* Fixed-size object pool (0x1c bytes). */
typedef struct HHMemPool {
    int nfree;                  /* +0 free elements over all chunks */
    void *heap;                 /* +4 */
    struct HHMemChunk *chunk;   /* +8 chunk list */
    int size;                   /* +12 element size */
    int perchunk;               /* +16 elements per chunk */
    void *i20;                  /* +20 */
    int i24;                    /* +24 */
} HHMemPool;
/* 4 KB pool chunk ("blk"). */
typedef struct HHMemChunk {
    struct HHMemChunk *prev, *next;
    int nfree;                  /* +8 */
    void **freep;               /* +12 free list */
    void *data[1];              /* +16 */
} HHMemChunk;
/* Assert with the file string referenced by symbol until hh_mem_alloc (its first user) is C. */
#define HHMM_ASSERT(e, msg)                                                                       \
    ((e) ? 0 : (D_00215848 = #e, D_00215844 = __FUNCTION__, D_0021583C = D_001FFA38,              \
                D_00215840 = __LINE__, func_00134B58 msg))
typedef struct HHMemArea { char name[32]; unsigned int count, amount, minsize, maxsize; } HHMemArea;
extern const char D_001FFA38[];                                /* "../hahig/hhmem.c" (emitted by hh_mem_alloc) */
extern void *D_002A9278;                                       /* default heap */
extern void *D_002A9268[4];
extern char *func_001BED68(char *d, const char *s, int n);     /* strncpy */
void *hh_mem_alloc(void *heap, int a, int size, int high);
void hhMemFree(void *p);
void hhMemCommentSet(void *p, const char *comment);
HHMemChunk *func_00119740(HHMemPool *pool);
void *hhMemPoolAlloc(HHMemPool *pool);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmem", hh_mem_alloc);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmem", func_00118D90);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmem", func_00119080);

void *func_001191C0(int a, int size)
{
    return hh_mem_alloc(D_002A9278, a, size, 0);
}

void *func_001191E8(void *heap, int a, int size)
{
    return hh_mem_alloc(heap, a, size, 0);
}

void *func_00119200(int a, int size)
{
    return hh_mem_alloc(D_002A9278, a, size, 1);
}

void *func_00119228(void *heap, int a, int size)
{
    return hh_mem_alloc(heap, a, size, 1);
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFA38);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFA50);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFA78);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFA88);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFAB8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFAD8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFB10);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFB58);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFB68);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFBA0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmem", hhMemFree);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFBD0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFC18);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFC28);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmem", hhMemFreePtr);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmem", hhMemReduce);

void func_00119668(void **pp, int v)
{
    HHMM_BLOCK(*pp)->user = v;
}

void func_00119678(void) {
}

int func_00119680(void *p)
{
    return HHMM_BLOCK(p)->size;
}

void func_00119688(void *heap)
{
    D_002A9278 = heap;
}

void *func_00119698(void)
{
    return D_002A9278;
}

void func_001196A8(void) {
}

void hhMemCommentSet(void *p, const char *comment)
{
    HHMemBlock *mb = HHMM_BLOCK(p);

#line 1126
    HHMM_ASSERT(mb->hed == HHMM_BLOCK_HEADER, ("メモリヘッダーが壊れているか、不正な領域にコメントを設定しようとしました。adr=%x", p));
    func_001BED68(mb->comment, comment, 0x1F);
}

/* New 4 KB chunk with its elements threaded into a free list. */
HHMemChunk *func_00119740(HHMemPool *pool)
{
    int n = 0xFE0u / pool->size;
    HHMemChunk *blk = func_001191E8(pool->heap, 0, 0x1000);
    int i;

    hhMemCommentSet(blk, "Memory Pool Block");
    blk->next = 0;
    blk->freep = blk->data;
    blk->nfree = n;
    for (i = 0; i < n - 1; i++)
        blk->data[(i * pool->size) / 4] = &blk->data[((i + 1) * pool->size) / 4];
    blk->data[((n - 1) * pool->size) / 4] = 0;
    return blk;
}

/* Pool create: element size `size`, on `heap` (0 = default heap). */
HHMemPool *func_00119868(void *heap, int size)
{
    HHMemPool *pool;
    HHMemChunk *c;

    if (heap == NULL) {
        pool = func_001191E8(D_002A9278, 0, sizeof(HHMemPool));
        pool->heap = D_002A9278;
    } else {
        pool = func_001191E8(heap, 0, sizeof(HHMemPool));
        pool->heap = heap;
    }
    pool->size = size;
    c = func_00119740(pool);
    pool->chunk = c;
    pool->nfree = c->nfree;
    pool->perchunk = c->nfree;
    pool->i20 = hhMemPoolAlloc(pool);
    return pool;
}

#ifdef NON_MATCHING /* equivalent; chunk-list loops allocate registers differently */
void *hhMemPoolAlloc(HHMemPool *pool)
{
    HHMemChunk *blk = pool->chunk;
    void **obj;

    if (pool->nfree == 0) {
        while (blk->next != NULL)
            blk = blk->next;
        blk->next = func_00119740(pool);
        blk->next->prev = blk;
        pool->nfree += blk->next->nfree;
        blk = blk->next;
    } else {
        while (blk->nfree == 0)
            blk = blk->next;
    }
#line 1227
    HHMM_ASSERT(blk != NULL, ("メモリを確保する空きがありません "));
    obj = blk->freep;
    pool->nfree--;
    if (--blk->nfree != 0)
        blk->freep = (void **)*obj;
    else {
#line 1240
        HHMM_ASSERT(*obj == NULL, ("メモリプールブロックが破壊されました "));
    }
    return obj;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhmem", hhMemPoolAlloc);
#endif

INCLUDE_ASM("asm/nonmatchings/hahig/hhmem", hhMemPoolFree);

/* Name a pool (comment prefixed with 1). */
void func_00119C70(HHMemPool *pool, const char *name)
{
    char buf[32];

    buf[0] = 1;
    func_001BED68(buf + 1, name, 30);
    hhMemCommentSet(pool, buf);
}

void func_00119CB0(void) {
}

/* Pool destroy. */
void func_00119CB8(HHMemPool *pool)
{
    HHMemChunk *c, *next;

    for (c = pool->chunk; c != NULL; c = next) {
        next = c->next;
        hhMemFree(c);
    }
    hhMemFree(pool);
}

void func_00119D08(void)
{
    int i;

    for (i = 0; i < 4; i++)
        D_002A9268[i] = 0;
}

void func_00119D40(void) {
}

void func_00119D48(void) {
}

int func_00119D50(void)
{
    return 0;
}

void func_00119D58(void) {
}

void func_00119D60(void) {
}

int func_00119D68(void)
{
    int i, n = 0;

    for (i = 0; i < 4; i++)
        if (D_002A9268[i])
            n++;
    return n;
}

void *func_00119DA0(int k)
{
    int i, n = 0;

    for (i = 0; i < 4; i++) {
        if (D_002A9268[i]) {
            if (n == k)
                return D_002A9268[i];
            n++;
        }
    }
    return 0;
}

int func_00119DE8(int *heap)
{
    return *heap;
}

int func_00119DF0(int *heap)
{
    return heap[0] - heap[4];
}

void func_00119E00(HHMemArea *a, unsigned int size)
{
    a->count++;
    a->amount += size;
    if (size < a->minsize)
        a->minsize = size;
    if (a->maxsize < size)
        a->maxsize = size;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhmem", func_00119E48);
