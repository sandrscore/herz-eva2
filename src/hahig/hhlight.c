#include "common.h"

#define NULL ((void *)0)
#define HHLI_OBJTYPE 0x494C /* 'LI' */
typedef struct HHQword { unsigned int w[4]; } HHQword;                         /* 4-aligned copy unit */
typedef struct HHVec8 { float f[4]; } __attribute__((aligned(8))) HHVec8;    /* 8-aligned copy unit */
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

/* Light data (the object's work). */
typedef struct HHLightWork {
    float dir[4];               /* +0 direction (directional lights) */
    float col[4];               /* +16 colour */
    float power;                /* +32 point-light intensity (0 = directional) */
    int i36;                    /* +36 */
    char pad40[48 - 40];
} HHLightWork;
typedef struct HHLight {
    char pad0[0x90];
    float quat[4];              /* +0x90 pending rotation applied to dir */
    char pad1[212 - 0xA0];
    void (*free_func)();        /* +212 */
    char pad2[228 - 216];
    HHLightWork *work;          /* +228 */
    char pad3[244 - 232];
    unsigned short objtype;     /* +244 */
} HHLight;

extern void *D_002A8FDC;                                       /* light pool */
extern void *hhMemPoolAlloc(void *pool);
extern void hhMemPoolFree(void *pool, void *p);
extern void *func_00119868(int a, int size);
extern void func_00119C70(void *pool, const char *name);
extern void func_00119CB8(void *pool);
extern HHLight *hhObjectCreate(void);
extern void func_00122A40(void *obj, int flags);
extern void func_00120FF8(int type, void *msg, void *lookup);
extern float (*func_00121C00(void *obj))[4];                   /* object world matrix */
extern void func_00133068(sceVu0FMATRIX m, float *quat);       /* quaternion -> matrix */
extern void func_001988C8(float *v0, sceVu0FMATRIX m, float *v1); /* sceVu0ApplyMatrix */
extern void func_00198B30(float *v0, float *v1, float t);      /* sceVu0ScaleVector */
extern void func_00198988(float *v0, float *v1);               /* sceVu0Normalize */
static inline void hhVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1) { func_001988C8(v0, m, v1); }
static inline void hhVu0ScaleVector(float *v0, float *v1, float t) { func_00198B30(v0, v1, t); }
static inline void hhVu0Normalize(float *v0, float *v1) { func_00198988(v0, v1); }
typedef struct HHScene { void *camera; void *light[4]; } HHScene;
extern HHScene *func_00139138(void);
void func_001176C0(); void func_00117888();
HHLight *func_00117E70(void);
void func_00117CD8(HHLight *self, float *dir);
void func_00117EF8(HHLight *self, float *col, void *obj, float w);

/* Destroy callback: free the work and clear the light from the current scene's slots. */
void hh_light_destroy_func(HHLight *self, HHLightWork *work)
{
    int i;

#line 178
    HH_ASSERTMSG(self != NULL, ("ヌルオブジェクトが渡されました。"));
#line 181
    HH_ASSERTMSG(self->objtype == HHLI_OBJTYPE, ("ライトオブジェクトではありません。"));
    hhMemPoolFree(D_002A8FDC, work);
    for (i = 0; i < 4; i++) {
        if (func_00139138()->light[i] == self)
            func_00139138()->light[i] = 0;
    }
}

void hhLightColorSet(HHLight *self, float *col)
{
#line 200
    HH_ASSERTMSG(self != NULL, ("ヌルオブジェクトが渡されました。"));
#line 203
    HH_ASSERTMSG(self->objtype == HHLI_OBJTYPE, ("ライトオブジェクトではありません。"));
    *(HHQword *)self->work->col = *(HHQword *)col;
}

/* Directional light with the given direction. */
HHLight *func_00117AE0(float *dir)
{
    HHLight *l = func_00117E70();

    *(HHQword *)l->work->dir = *(HHQword *)dir;
    return l;
}

void hhLightColorRGBSet(HHLight *self, float r, float g, float b)
{
    HHLightWork *w;

#line 260
    HH_ASSERTMSG(self != NULL, ("ヌルオブジェクトが渡されました。"));
#line 263
    HH_ASSERTMSG(self->objtype == HHLI_OBJTYPE, ("ライトオブジェクトではありません。"));
    w = self->work;
    w->col[0] = r;
    w->col[1] = g;
    w->col[2] = b;
}

void hhLightDirectionSet(HHLight *self, float *dir)
{
#line 281
    HH_ASSERTMSG(self->objtype == HHLI_OBJTYPE, ("ライトオブジェクトではありません。"));
    *(HHQword *)self->work->dir = *(HHQword *)dir;
    /* cleared as ints in the original (the stores stay after the copy) */
    ((int *)self->quat)[0] = 0;
    ((int *)self->quat)[1] = 0;
    ((int *)self->quat)[2] = 0;
    ((int *)self->quat)[3] = 0;
}

/* Current direction: apply a pending rotation (quat) to (0,-1,0) first. */
void func_00117CD8(HHLight *self, float *dir)
{
    HHLightWork *w = self->work;
    sceVu0FMATRIX m;

    if (self->quat[0] != 0.0f || self->quat[1] != 0.0f || self->quat[2] != 0.0f || self->quat[3] != 0.0f) {
        func_00133068(m, self->quat);
        w->dir[0] = 0;
        w->dir[1] = -1.0f;
        w->dir[2] = 0;
        hhVu0ApplyMatrix(w->dir, m, w->dir);
        self->quat[0] = 0.0f;
        self->quat[1] = 0.0f;
        self->quat[2] = 0.0f;
        self->quat[3] = 0.0f;
    }
    *(HHVec8 *)dir = *(HHVec8 *)w->dir;
}

void func_00117DB0(HHLight *self, float power)
{
    self->work->power = power;
}

/* Class init. */
void func_00117DC0(void)
{
    func_00120FF8(HHLI_OBJTYPE, func_001176C0, func_00117888);
    D_002A8FDC = func_00119868(0, sizeof(HHLightWork));
    func_00119C70(D_002A8FDC, "Light");
}

void func_00117E10(void)
{
    func_00119CB8(D_002A8FDC);
}

/* Light vector for shading: towards the light, normalised. */
void func_00117E30(HHLight *self, float *dir)
{
    func_00117CD8(self, dir);
    hhVu0ScaleVector(dir, dir, -1.0f);
    hhVu0Normalize(dir, dir);
}

HHLight *func_00117E70(void)
{
    HHLight *l = hhObjectCreate();
    HHLightWork *w = hhMemPoolAlloc(D_002A8FDC);

    l->free_func = hh_light_destroy_func;
    l->objtype = HHLI_OBJTYPE;
    l->work = w;
    w->i36 = 0;
    w->power = 0;
    func_00122A40(l, 0);
    return l;
}

void func_00117ED8(HHLight *self, float *col, void *obj)
{
    return func_00117EF8(self, col, obj, 1.0f);
}

/* Point light colour at `obj`: colour x power x w / distance^2, clamped to [0, 1]. */
void func_00117EF8(HHLight *self, float *col, void *obj, float w)
{
    float (*a)[4] = func_00121C00(self);
    float (*b)[4] = func_00121C00(obj);
    HHLightWork *lw = self->work;
    float dx = a[3][0] - b[3][0];
    float dy = a[3][1] - b[3][1];
    float dz = a[3][2] - b[3][2];

    hhVu0ScaleVector(col, lw->col, w * lw->power / (dx * dx + dy * dy + dz * dz));
    col[0] = col[0] > 1.0f ? 1.0f : col[0];
    col[1] = col[1] > 1.0f ? 1.0f : col[1];
    col[2] = col[2] > 1.0f ? 1.0f : col[2];
    col[0] = col[0] < 0.0f ? 0.0f : col[0];
    col[1] = col[1] < 0.0f ? 0.0f : col[1];
    col[2] = col[2] < 0.0f ? 0.0f : col[2];
}

/* Point light direction: from `obj` towards the light, normalised. */
void func_00118060(HHLight *self, float *dir, void *obj)
{
    float (*a)[4] = func_00121C00(self);
    float (*b)[4] = func_00121C00(obj);

    dir[0] = a[3][0] - b[3][0];
    dir[1] = a[3][1] - b[3][1];
    dir[2] = a[3][2] - b[3][2];
    hhVu0Normalize(dir, dir);
}

/* Debug pages "HahiG Heap" (used blocks grouped by comment) and "HahiG MemPool". */
typedef struct HHDbgBlk { struct HHDbgBlk *next; char hed[2]; char comment[0x22]; struct HHDbgBlk *unext;
                          void *heap; int size; } HHDbgUse; /* used-block header view (see hhmem.c) */
typedef struct HHDbgFree { struct HHDbgFree *next, *prev; int size; } HHDbgFree;
typedef struct HHDbgHeap { int size; struct HHDbgUseBlk *used; HHDbgFree *head; } HHDbgHeap;
typedef struct HHDbgUseBlk {
    unsigned short hed; char comment[0x22]; struct HHDbgUseBlk *next; void *heap; int size;
    int pad[4];
} HHDbgUseBlk;
typedef struct HHDbgChunk { struct HHDbgChunk *prev, *next; int nfree; } HHDbgChunk;
typedef struct HHDbgPool { int nfree; void *heap; HHDbgChunk *chunk; int size; int perchunk; } HHDbgPool;
extern char D_002A8FE8[][32];                                  /* debug page name table */
extern void *D_002A9278;                                       /* default heap */
extern void hhDbgPrintBegin(const char *page);
extern char *func_00113638(void);                              /* page being shown */
extern void func_00113620(void);                               /* page end */
extern void func_001137C8(int x, int y, const char *s);        /* print line */
extern int func_001BE248(char *buf, const char *fmt, ...);     /* sprintf */
extern int func_001BEBB0(const char *a, const char *b, int n); /* strncmp */
extern int func_001BE594(const char *a, const char *b);        /* strcmp */
extern char *func_001BED68(char *d, const char *s, int n);     /* strncpy */
extern int func_00119DE8(void *heap);                          /* heap size */

void func_001180E0(void)
{
    int count[20];
    int amount[20];
    char line[80];
    char s0[16], s1[16], s2[16];
    int n, used, nfree;
    HHDbgUseBlk *mb;
    HHDbgFree *fb;
    HHDbgPool *pool;
    HHDbgChunk *c;
    char *page;
    int i;

    n = 0;
    used = 0;
    hhDbgPrintBegin("HahiG Heap");
    page = func_00113638();
    if (page != NULL && func_001BE594(page, "HahiG Heap") == 0) {
        for (mb = ((HHDbgHeap *)D_002A9278)->used; mb->next != NULL; mb = mb->next) {
            for (i = 0; i <= n; i++) {
                if (i == n) {
                    if (mb->comment[0] == 1)
                        func_001BED68(D_002A8FE8[n], "Memory Pool", 0x1F);
                    else
                        func_001BED68(D_002A8FE8[n], mb->comment, 0x1F);
                    count[i] = 1;
                    n++;
                    amount[i] = mb->size;
                    used += mb->size;
                    break;
                }
                if (func_001BEBB0(D_002A8FE8[i], mb->comment, 0x1F) == 0
                    || (mb->comment[0] == 1 && func_001BEBB0(D_002A8FE8[i], "Memory Pool", 0x1F) == 0)) {
                    count[i]++;
                    amount[i] += mb->size;
                    used += mb->size;
                    break;
                }
            }
        }
        nfree = 0;
        for (fb = ((HHDbgHeap *)D_002A9278)->head->next; fb->next != NULL; fb = fb->next)
            nfree++;
        func_001137C8(1, 2, "  Total :   Ave : # : Name\n");
        func_001137C8(1, 3, "--------------------------------------------\n");
        for (i = 0; i < n; i++) {
            func_001BE248(s0, "%4.1fk", (float)amount[i] / 1024.0f);
            func_001BE248(s1, "%4.1fk", (float)amount[i] / 1024.0f / (float)count[i]);
            func_001BE248(s2, "%4d", count[i]);
            func_001BE248(line, "%7s %7s %4s  %s", s0, s1, s2, D_002A8FE8[i]);
            func_001137C8(1, i + 4, line);
        }
        func_001137C8(1, n + 4, "--------------------------------------------\n");
        func_001BE248(line, "Max%4.1fk - Use%4.1fk = Free%4.1fk FreeBlk %d",
                      (float)func_00119DE8(D_002A9278) / 1024.0f, (float)used / 1024.0f,
                      (float)(func_00119DE8(D_002A9278) - used) / 1024.0f, nfree);
        func_001137C8(1, n + 5, line);
    }
    func_00113620();

    n = 0;
    hhDbgPrintBegin("HahiG MemPool");
    page = func_00113638();
    if (page != NULL && func_001BE594(page, "HahiG MemPool") == 0) {
        for (mb = ((HHDbgHeap *)D_002A9278)->used; mb->next != NULL; mb = mb->next) {
            if (mb->comment[0] == 1) {
                func_001BED68(D_002A8FE8[n], mb->comment + 1, 0x1F);
                pool = (HHDbgPool *)(mb + 1);
                count[n] = -1;
                for (c = pool->chunk; c != NULL; c = c->next)
                    count[n] += pool->perchunk - c->nfree;
                amount[n] = pool->size;
                if (count[n] > 0)
                    n++;
            }
        }
        nfree = 0;
        for (fb = ((HHDbgHeap *)D_002A9278)->head->next; fb->next != NULL; fb = fb->next)
            nfree++;
        func_001137C8(1, 2, "  Total :  Size : # : Name\n");
        func_001137C8(1, 3, "--------------------------------------------\n");
        for (i = 0; i < n; i++) {
            func_001BE248(s0, "%4.1fk", (float)(count[i] * amount[i]) / 1024.0f);
            func_001BE248(s1, "%6db", amount[i]);
            func_001BE248(s2, "%3d", count[i]);
            func_001BE248(line, "%7s %7s %3s   %s", s0, s1, s2, D_002A8FE8[i]);
            func_001137C8(1, i + 4, line);
        }
        func_001137C8(1, n + 4, "--------------------------------------------\n");
    }
    func_00113620();
}

/* Memory statistics (filled by 0x119e48; names inferred). */
typedef struct HHMemArea { char name[32]; int count, amount, minsize, maxsize; } HHMemArea;
typedef struct HHMemStat {
    HHMemArea use[20];          /* +0 */
    HHMemArea pool[20];         /* +960 */
    HHMemArea free;             /* +1920 */
    int nuse, npool;            /* +1968 */
    int totaluse, totalsize, heapsize; /* +1976 */
} HHMemStat;
extern int func_001433A8(const char *fmt, ...);                /* printf */
extern void func_00119E48(HHMemStat *st);

void func_00118758(HHMemArea *a, int n)
{
    func_001433A8("AreaName                    :    Count   Amount  MinSize  MaxSize\n");
    if (n > 0) {
        do {
            func_001433A8("%-28s: %8d %8d %8d %8d\n", a->name, a->count, a->amount, a->minsize, a->maxsize);
            a++;
        } while (--n != 0);
    }
}

/* Print a memory summary. */
void func_001187D0(void)
{
    HHMemStat st;

    func_00119E48(&st);
    func_001433A8("**************** [ Summary ] **************** \n");
    func_001433A8("TotalUse:  %d\n", st.totaluse);
    func_001433A8("TotalSize: %d\n", st.totalsize);
    func_001433A8("HeapSize:  %d\n", st.heapsize);
    func_001433A8("**************** [ UseBlockStatus ] **************** \n");
    func_00118758(st.use, st.nuse);
    func_001433A8("**************** [ FreeBlockStatus ] **************** \n");
    func_00118758(&st.free, 1);
    func_001433A8("**************** [ PoolBlockStatus ] **************** \n");
    func_00118758(st.pool, st.npool);
}

/* Heap free list (address-ordered, coalescing). */
typedef struct HHMemBlk { struct HHMemBlk *next, *prev; int size; } HHMemBlk;
typedef struct HHMemHeap { int i0, i4; HHMemBlk *free; } HHMemHeap;

void func_00118870(HHMemHeap *heap, HHMemBlk *b, int size)
{
    HHMemBlk *p = heap->free;
    HHMemBlk *n;
    int ps;

    while ((n = p->next) < b && n != NULL)
        p = n;
    if ((HHMemBlk *)((char *)b + size) == n) {
        b->prev = p;
        size += n->size;
        b->size = size;
        ps = p->size;
        b->next = p->next->next;
        b->next->prev = b;
        p->next = b;
        if ((HHMemBlk *)((char *)p + ps) == b) {
            p->size = ps + size;
            p->next = b->next;
            b->next->prev = p;
        }
    } else if ((HHMemBlk *)((char *)p + p->size) == b)
        p->size += size;
    else {
        b->next = p->next;
        b->prev = p;
        b->size = size;
        p->next->prev = b;
        p->next = b;
    }
}

/* Insert `b` in place of `a`'s position: b takes a's links. */
void func_00118930(HHMemBlk *a, HHMemBlk *b)
{
    a->prev->next = b;
    a->next->prev = b;
    b->prev = a->prev;
    b->next = a->next;
}
