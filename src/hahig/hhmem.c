#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"
#include "hh_assert.h"

#define NULL ((void *)0)
#define HHMM_BLOCK_HEADER 0x4D48 /* 'HM' */
/* Block header in front of every allocation ("sHMEMUSEBLK", 64 bytes; fields from use). */
typedef struct HHMemBlock {
    unsigned short hed;         /* +0x00 HHMM_BLOCK_HEADER */
    char comment[0x22];         /* +0x02 */
    struct HHMemBlock *next;    /* +0x24 used list, address order */
    struct HHMemHeap *heap;     /* +0x28 */
    int size;                   /* +0x2C bytes including this header */
    void **adi;                 /* +0x30 where the address was stored (or NULL) */
    int i34;                    /* +0x34 */
    void (*user)(int ev, void *p); /* +0x38 move callback: 2 before, 3 after compaction moves the block */
    short high;                 /* +0x3C allocated from the top of the heap */
    short i3E;
} HHMemBlock;
/* Free block ("sHMEMFREEBLK"): address-ordered list with head/tail sentinels. */
typedef struct HHMemBlk { struct HHMemBlk *next, *prev; int size; int pad[13]; } HHMemBlk;
/* Statement form: a constant condition still expands its strings (the ?: form folds them away). */
#define HHMM_ASSERT_STMT(e, msg)                                                                  \
    if (!(e)) {                                                                                   \
        D_00215848 = #e;                                                                          \
        D_00215844 = __FUNCTION__;                                                                \
        D_0021583C = HHMM_FILE;                                                                   \
        D_00215840 = __LINE__;                                                                    \
        func_00134B58 msg;                                                                        \
    }
typedef HHMemBlock sHMEMUSEBLK;
typedef HHMemBlk sHMEMFREEBLK;
typedef struct HHMemHeap {
    int size;                   /* +0x00 */
    HHMemBlock *used;           /* +0x04 used-list sentinel */
    HHMemBlk *head;             /* +0x08 free list, low end */
    HHMemBlk *tail;             /* +0x0C free list, high end */
    int free;                   /* +0x10 bytes free */
    void *bound;                /* +0x14 lowest high-end allocation */
} HHMemHeap;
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
#ifdef NON_MATCHING
#define HHMM_ASSERT HH_ASSERTMSG
#define HHMM_FILE __FILE__
#else
#define HHMM_FILE D_001FFA38
/* hh_mem_alloc (first user of the file string) is still asm: reference the string by symbol. */
extern const char D_001FFA38[];                                /* "../hahig/hhmem.c" */
#define HHMM_ASSERT(e, msg)                                                                       \
    ((e) ? 0 : (D_00215848 = #e, D_00215844 = __FUNCTION__, D_0021583C = D_001FFA38,              \
                D_00215840 = __LINE__, func_00134B58 msg))
#endif
typedef struct HHMemArea { char name[32]; int count, amount; unsigned int minsize, maxsize; } HHMemArea;
/* Memory statistics (printed by func_001187D0 in hhlight.c). */
typedef struct HHMemStat {
    HHMemArea use[20];          /* +0x000 used blocks by comment; [0] = "Memory Pool" */
    HHMemArea pool[20];         /* +0x3C0 pools: count = live elements, amount = element size */
    HHMemArea free;             /* +0x780 */
    int nuse, npool;            /* +0x7B0 */
    int totaluse, totalsize, heapsize; /* +0x7B8 blocks, bytes, heap size */
} HHMemStat;
extern const char D_001FF7A8[];                                /* "Memory Pool" (hhlight.c rodata) */
extern void *func_001BD148(void *d, int c, int n);             /* memset */
extern int func_001BE594(const char *a, const char *b);        /* strcmp */
extern void *D_002A9278;                                       /* default heap */
extern void *D_002A9268[4];
extern char *func_001BED68(char *d, const char *s, int n);     /* strncpy */
extern int D_002A8FE0;                                         /* size of the failed request */
extern int func_001433A8(const char *fmt, ...);                /* printf */
extern void hhTaskTrans(void);
extern void func_001187D0(void);                               /* memory summary (hhlight.c) */
extern void func_00118930(HHMemBlk *a, HHMemBlk *b);
extern void func_00118870(HHMemHeap *heap, HHMemBlk *b, int size); /* free-list insert (hhlight.c) */
void func_00118D90(HHMemHeap *heap);
void func_00119D60(HHMemHeap *heap);
void *hh_mem_alloc(HHMemHeap *heap, void **adi, int size, int high);
void hhMemFree(void *p);
void hhMemFreePtr(void **adi);
void hhMemCommentSet(void *p, const char *comment);
HHMemChunk *func_00119740(HHMemPool *pool);
void *hhMemPoolAlloc(HHMemPool *pool);

#ifdef NON_MATCHING /* equivalent; the low-end cut reads the block through a copy of minad in the original */
void *hh_mem_alloc(HHMemHeap *heap, void **adi, int size, int high)
{
    HHMemBlk *blk, *minad = NULL, *fb;
    HHMemBlock *mb, *q, *n;
    void *ret;
    unsigned int rest;
    int minsize, sz, retry;

#line 349
    HHMM_ASSERT(size != 0, ("サイズ0のメモリ確保をしようとしました。"));
#line 352
    HHMM_ASSERT(size > 0, ("負のサイズのメモリ確保をしようとしました。"));
#line 357
    HHMM_ASSERT(adi == NULL || *adi == 0, ("メモリアドレス格納先がＮＵＬＬに初期化されていません。"));
    sz = (size + 0x7F) / 64 * 64;
    if (high == 0)
        blk = heap->head;
    else
        blk = heap->tail;
    retry = 0;
    minsize = heap->size + 1;
    do {
        while (blk != NULL) {
            if (blk->size < minsize && blk->size >= sz) {
                minsize = blk->size;
                minad = blk;
            }
            if (high == 0) {
                if ((void *)blk->next < heap->bound)
                    blk = blk->next;
                else
                    break;
            } else {
                if ((void *)blk->prev < heap->bound)
                    break;
                blk = blk->prev;
            }
        }
        if (minsize != heap->size + 1)
            break;
        func_001187D0();
        if (retry == 0) {
            D_002A8FE0 = sz;
            func_00118D90(heap);
        } else {
            func_001433A8("Out Of Memory %d\n", size);
            for (;;)
                hhTaskTrans();
            HHMM_ASSERT(FALSE, ("メモリが確保できません。確保サイズ=%d", size));
        }
        retry++;
    } while (retry < 2);
#line 436
    HHMM_ASSERT(minad != NULL, ("フリーブロックが見つかりませんでした。確保サイズ=%d", size));
    if (high == 0) {
        rest = (blk = minad)->size - sz;
        if (rest <= 64) {
            fb = heap->head;
            while (fb->next != minad)
                fb = fb->next;
            fb->next = blk->next;
            sz = blk->size;
            minad->size = 0;
            blk->next->prev = fb;
        } else {
            fb = (HHMemBlk *)((char *)minad + sz);
            fb->size = rest;
            func_00118930(blk, fb);
        }
        mb = (HHMemBlock *)minad;
        if (heap->bound < (void *)mb)
            heap->bound = mb + mb->size;
        mb->high = 0;
    } else {
        rest = minad->size - sz;
        minad->size = rest;
        if (rest < 64) {
            fb = heap->head;
            while (fb->next != minad)
                fb = fb->next;
            fb->next = minad->next;
            sz += minad->size;
            minad->size = 0;
        }
        mb = (HHMemBlock *)((char *)minad + minad->size);
        if ((void *)mb < heap->bound)
            heap->bound = mb;
        mb->high = 1;
    }
    heap->free -= sz;
    for (q = heap->used; (n = q->next) < mb; q = n)
        ;
    mb->next = n;
    mb->comment[0] = 0;
    ret = mb + 1;
    mb->size = sz;
    mb->hed = HHMM_BLOCK_HEADER;
    q->next = mb;
    mb->adi = adi;
    mb->user = 0;
    mb->heap = heap;
    if (adi != NULL)
        *adi = ret;
    func_00119D60(heap);
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhmem", hh_mem_alloc);
#endif

/* Compaction step: slide the first movable block (one with an owner pointer) down into the
 * free gap before it, update the owner and notify the block's callback. */
#ifdef NON_MATCHING /* equivalent; one register choice for prev->size */
void func_00118D90(HHMemHeap *heap)
{
    HHMemBlock *prev, *mb, *nb;
    HHMemBlk fb;
    HHMemBlk *end, *old;
    int *src, *dst;
    int i, n;

    for (prev = heap->used; prev->next != NULL; prev = mb) {
        mb = prev->next;
        old = (HHMemBlk *)mb;
        if ((HHMemBlock *)((char *)prev + prev->size) == mb)
            continue;
        if (mb->adi == NULL)
            continue;
        *mb->adi = (char *)prev + prev->size + sizeof(HHMemBlock);
        if (mb->user != NULL)
            mb->user(2, mb + 1);
        fb = *(HHMemBlk *)((char *)prev + prev->size);
        src = (int *)mb;
        dst = (int *)((char *)prev + prev->size);
        n = mb->size / 4;
        for (i = 0; i < n; i++)
            *dst++ = *src++;
        end = (HHMemBlk *)((char *)mb + mb->size);
        if (end == (HHMemBlk *)mb->next) {
            *old = fb;
            fb.prev->next = old;
            fb.next->prev = old;
        } else {
            fb.prev->next = old;
            fb.size += end->size;
            fb.next = fb.next->next;
            fb.next->prev = old;
            *old = fb;
        }
        nb = (HHMemBlock *)((char *)prev + prev->size);
        prev->next = nb;
        if (nb->user != NULL)
            nb->user(3, nb + 1);
        break;
    }
    func_00119D60(heap);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhmem", func_00118D90);
#endif

/* Heap create in `mem` (`size` bytes): free-list head/tail and used-list start/end sentinels
 * around one free block; registered in the first empty heap slot. */
#ifdef NON_MATCHING /* draft: store schedule and frame differ */
HHMemHeap *func_00119080(void *mem, int size)
{
    HHMemHeap *heap = mem;
    HHMemBlk *fb = (HHMemBlk *)((char *)mem + 0xA0);
    HHMemBlock *ub = (HHMemBlock *)((char *)mem + 0x60);
    int i;

    heap->head = (HHMemBlk *)((char *)mem + 0x18);
    heap->head->next = fb;
    heap->used = ub;
    ub->next = (HHMemBlock *)((char *)mem + size - 0x80);
    heap->head->prev = NULL;
    heap->tail = (HHMemBlk *)((char *)mem + size - 0x40);
    heap->tail->next = NULL;
    heap->tail->prev = fb;
    heap->used->next->next = NULL;
    heap->size = size - 0x120;
    heap->free = size - 0x120;
    ub->size = 64;
    heap->used->next->size = 64;
    fb->prev = heap->head;
    fb->size = heap->size;
    ub->hed = HHMM_BLOCK_HEADER;
    heap->head->size = 64;
    ub->high = 0;
    heap->tail->size = 64;
    heap->used->next->hed = HHMM_BLOCK_HEADER;
    heap->used->adi = NULL;
    heap->used->next->high = 1;
    heap->used->next->adi = NULL;
    fb->next = heap->tail;
    heap->bound = heap->used->next;
    D_002A8FE0 = 0;
    func_00119D60(heap);
    for (i = 0; i < 4; i++) {
        if (D_002A9268[i] == NULL) {
            D_002A9268[i] = heap;
            break;
        }
    }
    return heap;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhmem", func_00119080);
#endif

void *func_001191C0(void **a, int size)
{
    return hh_mem_alloc(D_002A9278, a, size, 0);
}

void *func_001191E8(void *heap, void **a, int size)
{
    return hh_mem_alloc(heap, a, size, 0);
}

void *func_00119200(void **a, int size)
{
    return hh_mem_alloc(D_002A9278, a, size, 1);
}

void *func_00119228(void *heap, void **a, int size)
{
    return hh_mem_alloc(heap, a, size, 1);
}

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFA38);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFA50);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFA78);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFA88);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFAB8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFAD8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFB10);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFB58);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmem", D_001FFB68);

#endif

void hhMemFree(void *p)
{
    HHMemBlock *fmb = HHMM_BLOCK(p);
    HHMemHeap *heap;
    HHMemBlock *mb;
    int size;

#line 852
    HHMM_ASSERT(fmb->hed == HHMM_BLOCK_HEADER, ("メモリヘッダーが壊れているか、不正な領域を開放しようとしました。adr=%x", p));
    heap = fmb->heap;
    *(int *)p = 0;
    mb = heap->used;
    size = fmb->size;
    heap->free += size;
    while (mb->next != fmb) {
        mb = mb->next;
#line 874
        HHMM_ASSERT(mb!=NULL, ("解放しようとしたメモリが、リンクから見つかりませんでした。adr=%x", p));
    }
    mb->next = fmb->next;
    func_00118870(heap, (HHMemBlk *)fmb, size);
    func_00119D60(heap);
}

/* Free through the owner pointer: notifies the block's callback (1) and clears *adi. */
void hhMemFreePtr(void **adi)
{
    HHMemBlock *fmb = HHMM_BLOCK(*adi);
    HHMemHeap *heap;
    HHMemBlock *mb;
    int size;

#line 912
    HHMM_ASSERT(fmb->hed == HHMM_BLOCK_HEADER, ("メモリヘッダーが壊れているか、不正な領域を開放しようとしました。adr=%x", adi));
    if (fmb->user != NULL)
        fmb->user(1, *adi);
    heap = fmb->heap;
    *(int *)adi = (int)NULL;
    mb = heap->used;
    size = fmb->size;
    heap->free += size;
    while (mb->next != fmb) {
        mb = mb->next;
#line 944
        HHMM_ASSERT(mb!=NULL, ("解放しようとしたメモリが、リンクから見つかりませんでした。adr=%x", adi));
    }
    mb->next = fmb->next;
    func_00118870(heap, (HHMemBlk *)fmb, size);
    func_00119D60(heap);
}

/* Shrink an allocation in place; the cut tail goes back on the free list. */
#ifdef NON_MATCHING /* equivalent; *adi lands in a1 instead of v0 */
void hhMemReduce(int *adi, unsigned int size)
{
    HHMemBlock *mb;
    HHMemHeap *heap;
    unsigned int hsize;
    int rest;

#line 981
    HHMM_ASSERT((*adi != (int)NULL), ("メモリアドレス格納先がＮＵＬＬになっています。"));
    hsize = (size + 0x7F) / 64 * 64;
    mb = HHMM_BLOCK(*adi);
#line 995
    HHMM_ASSERT(mb->size >= hsize, ("サイズ拡大が指示されました。hhMemReduceでは縮小しかできません。"));
    if (mb->size - hsize >= 64) {
        heap = mb->heap;
        heap->free += mb->size - hsize;
        rest = mb->size - hsize;
        mb->size = hsize;
        func_00118870(heap, (HHMemBlk *)((char *)mb + hsize), rest);
        func_00119D60(heap);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhmem", hhMemReduce);
#endif

void func_00119668(void **pp, void (*v)(int, void *))
{
    HHMM_BLOCK(*pp)->user = v;
}

void func_00119678(void) {
}

void **func_00119680(void *p)
{
    return HHMM_BLOCK(p)->adi;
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

/* Return `obj` to its pool; a chunk whose elements are all free goes back to the heap. */
void hhMemPoolFree(HHMemPool *pool, void *obj)
{
    HHMemChunk *blk;

#line 1258
    HHMM_ASSERT(pool != NULL, ("ヌルポインタが渡されました"));
    blk = pool->chunk;
    while ((void **)obj < blk->data || (void **)obj >= &blk->data[pool->perchunk * pool->size / 4]) {
#line 1270
        HHMM_ASSERT(blk->next != NULL, ("メモリプールのリンクが破壊されました "));
        blk = blk->next;
    }
    if (blk->nfree == 0)
        *(void **)obj = NULL;
    else
        *(void ***)obj = blk->freep;
    blk->freep = obj;
    blk->nfree++;
    pool->nfree++;
    if (blk->nfree == pool->perchunk) {
        blk->prev->next = blk->next;
        if (blk->next != NULL)
            blk->next->prev = blk->prev;
        hhMemFree(blk);
        pool->nfree -= pool->perchunk;
    }
}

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

void hhMemInit(void)
{
    int i;

#line 1306
    HHMM_ASSERT_STMT(sizeof( sHMEMUSEBLK ) == 64, ("メモリ構造体のサイズが64バイトになっていません。"));
#line 1307
    HHMM_ASSERT_STMT(sizeof( sHMEMFREEBLK ) % 16 == 0, ("フリーエリア構造体のサイズが16の倍数になっていません。"));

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

void func_00119D60(HHMemHeap *heap) {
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

/* Gather statistics of the default heap: used blocks grouped by comment, free blocks, pools. */
void func_00119E48(HHMemStat *st)
{
    HHMemBlock *mb;
    HHMemBlk *fb;
    HHMemPool *pool;
    HHMemChunk *c;
    HHMemArea *a;
    unsigned int i;

    func_001BD148(st, 0, sizeof(HHMemStat));
    st->heapsize = func_00119DE8(D_002A9278);
    st->nuse = 1;
    func_001BED68(st->use[0].name, D_001FF7A8, 0x1F);
    st->use[0].name[0x1F] = 0;
    for (mb = ((HHMemHeap *)D_002A9278)->used; mb->next != NULL; mb = mb->next) {
        if (mb->comment[0] == 1)
            i = 0;
        else {
            for (i = 0; i < st->nuse; i++)
                if (func_001BE594(mb->comment, st->use[i].name) == 0)
                    break;
            if (i == st->nuse) {
                a = &st->use[i];
                func_001BED68(a->name, mb->comment, 0x1F);
                a->name[0x1F] = 0;
                a->minsize = 0x7FFFFFFF;
                st->nuse++;
            }
        }
        func_00119E00(&st->use[i], mb->size);
        st->totaluse++;
        st->totalsize += mb->size;
    }
    st->free.minsize = 0x7FFFFFFF;
    for (fb = ((HHMemHeap *)D_002A9278)->head->next; fb != NULL; fb = fb->next)
        func_00119E00(&st->free, fb->size);
    for (mb = ((HHMemHeap *)D_002A9278)->used; mb->next != NULL; mb = mb->next) {
        if (mb->comment[0] == 1) {
            pool = (HHMemPool *)(mb + 1);
            a = &st->pool[st->npool];
            func_001BED68(a->name, mb->comment + 1, 0x1F);
            a->name[0x1F] = 0;
            a->count = -1;
            for (c = pool->chunk; c != NULL; c = c->next)
                a->count += pool->perchunk - c->nfree;
            a->amount = pool->size;
            if (a->count > 0)
                st->npool++;
        }
    }
}
