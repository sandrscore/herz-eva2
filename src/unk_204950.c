#include "common.h"


#ifndef NULL
#define NULL 0
#endif

/* Debug primitive slots (built by unk_204880) and a table of 16 host-loaded images. */
typedef struct DbgPrimObj {
    char pad0[0x80];
    float x, y;                     /* +0x80 */
    char pad88[0x18];
    float scale[3];                 /* +0xA0 */
    char padAC[0x38];
    void **mat;                     /* +0xE4 */
    char padE8[0x1C];
    unsigned int flags;             /* +0x104 */
} DbgPrimObj;

typedef struct DbgSlot {
    DbgPrimObj *prim;               /* +0x0 */
    int rect[4];                    /* +0x4 x, y, w, h */
} DbgSlot;

typedef struct DbgPrims {
    int tex;                        /* +0x000 */
    DbgSlot *slot[128];             /* +0x004 */
} DbgPrims;

typedef struct DbgDesc {
    int type;                       /* +0x00 */
    int pri;                        /* +0x04 */
} DbgDesc;

typedef union ImgSizes {            /* image sizes, as wide as ImgHdr.type */
    unsigned char b[1];
    unsigned short h[1];
    unsigned int w[1];
} ImgSizes;

typedef struct ImgHdr {
    int magic;                      /* +0x00 */
    unsigned short type;            /* +0x04 size width: 1, 2 or 4 bytes */
    unsigned short pad;
    int align;                      /* +0x08 */
    int base;                       /* +0x0C */
    ImgSizes size;                  /* +0x10 */
} ImgHdr;

typedef struct ImgEnt {
    void *data;                     /* +0x0 */
    ImgHdr *hdr;                    /* +0x4 */
    int user;                       /* +0x8 */
} ImgEnt;

extern DbgPrims D_002CA590;
extern ImgEnt *D_002CA798[16];
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern int func_00145718(void);
extern void func_00145760(int i, DbgDesc *d);
extern void func_00145840(int i, DbgDesc *d);
extern void func_00145950(int i, DbgDesc *d);
extern void func_00145A38(int i, DbgDesc *d);
extern void func_00145B80(int i, DbgDesc *d);
extern void func_00145C78(int i, DbgDesc *d);
extern void func_00145E00(int i, DbgDesc *d);
extern void hhObjectDestroy(void *obj);
extern int hhObjectDrawPrioSet(void *obj, int prio);
extern void func_001213D8(void *obj, int a);
extern int func_0014FBD0(int v, int lo, int hi);                /* clamp */
extern void func_00134020(void *mat, int alpha);
extern void func_00134038(void *mat, unsigned int col);
extern unsigned int func_00134040(void *mat);
extern int func_00146D40(const char *name);                     /* host file size */
extern int func_00146FA8(const char *name, void *dst);          /* host file load */
int func_00146780(void);

/* The header block is padded to 16 before the first jump table. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n");

/* Build a primitive from the host's description; returns its slot or -1. */
int func_00146000(DbgDesc *d)
{
    int i;

    i = func_00145718();
    if (i != -1) {
        D_002CA590.slot[i] = func_0014A420(sizeof(DbgSlot));
        func_001BD148(D_002CA590.slot[i], 0, sizeof(DbgSlot));
        switch (d->type) {
        case 0:
            func_00145760(i, d);
            break;
        case 1:
            func_00145840(i, d);
            break;
        case 2:
            func_00145950(i, d);
            break;
        case 3:
            func_00145A38(i, d);
            break;
        case 4:
            func_00145B80(i, d);
            break;
        case 5:
            func_00145C78(i, d);
            break;
        case 6:
            func_00145E00(i, d);
            break;
        }
    }
    return i;
}

void func_00146130(int i)
{
    if (i != -1) {
        hhObjectDestroy(D_002CA590.slot[i]->prim);
        func_0014A530(D_002CA590.slot[i]);
        D_002CA590.slot[i] = NULL;
    }
}

void func_00146180(int i)
{
    if (i != -1)
        func_001213D8(D_002CA590.slot[i]->prim, 1);
}

void func_001461C8(int i)
{
    if (i != -1)
        func_001213D8(D_002CA590.slot[i]->prim, 0);
}

void func_00146210(int i, int x, int y)
{
    DbgPrimObj *p;

    if (i != -1) {
        p = D_002CA590.slot[i]->prim;
        p->x = x;
        p->y = y;
        p->flags |= 0x440000;
    }
}

void func_00146260(int i, float x, float y)
{
    DbgPrimObj *p;

    if (i != -1) {
        p = D_002CA590.slot[i]->prim;
        p->x = x;
        p->y = y;
        p->flags |= 0x440000;
    }
}

void func_001462A0(int i, int prio)
{
    if (i != -1)
        hhObjectDrawPrioSet(D_002CA590.slot[i]->prim, prio);
}

void func_001462E0(int tex)
{
    D_002CA590.tex = tex;
}

void func_001462F0(int i, int a)
{
    if (i != -1) {
        a = func_0014FBD0(0x100 - a * 2, 0, 0xFF);
        func_00134020(*D_002CA590.slot[i]->prim->mat, a);
    }
}

/* Brightness: keeps the alpha. */
void func_00146368(int i, int v)
{
    if (i != -1) {
        unsigned int a;

        v = func_0014FBD0(v, 0, 0xFF);
        a = v | (func_00134040(*D_002CA590.slot[i]->prim->mat) >> 24) << 24 | (v << 16 | v << 8);
        func_00134038(*D_002CA590.slot[i]->prim->mat, a);
    }
}

/* Size in pixels: scales the primitive against its rectangle. */
void func_00146420(int i, int w, int h)
{
    DbgSlot *s;
    DbgPrimObj *p;
    float sx, sy;

    if (i != -1) {
        s = D_002CA590.slot[i];
        p = s->prim;
        sx = (float)w / (float)s->rect[2];
        sy = (float)h / (float)s->rect[3];
        p->scale[2] = 1.0f;
        p->flags |= 0x440000;
        p->scale[0] = sx;
        p->scale[1] = sy;
        p->flags = (p->flags & ~0x200000) | ((sx != 1.0f || sy != 1.0f) << 21);
    }
}

/* Clear a description of `type`. */
void func_001464D8(DbgDesc *d, int type, int pri)
{
    switch (type) {
    case 1:
        func_001BD148(d, 0, 0x20);
        break;
    case 2:
        func_001BD148(d, 0, 0x24);
        break;
    case 0:
    case 4:
        func_001BD148(d, 0, 0x1C);
        break;
    case 5:
        func_001BD148(d, 0, 0x28);
        break;
    case 6:
        func_001BD148(d, 0, 0x38);
        break;
    }
    d->type = type;
    d->pri = pri;
}

/* Size of image n in archive i. */
int func_001465A8(int i, int n)
{
    ImgHdr *h = D_002CA798[i]->hdr;
    ImgSizes *s;

    switch (h->type) {
    case 1:
        s = &h->size;           /* (permuter) indexing through a pointer, as the original */
        return s->b[n];
    case 2:
        s = &h->size;
        return s->h[n];
    case 4:
        s = &h->size;
        return s->w[n];
    }
    return 0;
}

#ifdef NON_MATCHING /* the original keeps the byte loop's index (no strength reduction) and copies n for the other two loops */
/* Offset of image n: the base plus the aligned sizes before it. */
int func_00146628(int i, int n)
{
    ImgHdr *h = D_002CA798[i]->hdr;
    int off;
    int k;

    switch (h->type) {
    case 1:
        off = h->base;
        for (k = 0; k < n; k++)
            off += (int)(h->size.b[k] + h->align - 1) / h->align * h->align;
        return off;
    case 2:
        off = h->base;
        for (k = 0; k < n; k++)
            off += (int)(h->size.h[k] + h->align - 1) / h->align * h->align;
        return off;
    case 4:
        off = h->base;
        for (k = 0; k < n; k++)
            off += (h->size.w[k] + h->align - 1) / h->align * h->align;
        return off;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_204950", func_00146628);
#endif

int func_00146780(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (D_002CA798[i] == NULL)
            return i;
    }
    return -1;
}

void func_001467C0(void)
{
    func_001BD148(D_002CA798, 0, sizeof(D_002CA798));
}

void func_001467E8(void)
{
}

/* Register an archive already in memory. */
int func_001467F0(ImgHdr *hdr)
{
    int i;
    ImgEnt *e;

    i = func_00146780();
    if (i != -1) {
        e = func_0014A420(sizeof(ImgEnt));
        e->hdr = hdr;
        D_002CA798[i] = e;
        e->data = NULL;
        e->user = 0;
    }
    return i;
}

/* Load an archive from the host. */
int func_00146858(const char *name)
{
    int i;
    int size;
    void *p;

    i = func_00146780();
    if (i != -1) {
        size = func_00146D40(name);
        D_002CA798[i] = func_0014A420(sizeof(ImgEnt));
        p = func_0014A420(size);
        D_002CA798[i]->data = p;
        D_002CA798[i]->hdr = p;
        D_002CA798[i]->user = 0;
        func_00146FA8(name, p);
    }
    return i;
}

/* bind's rodata starts 16-aligned. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n");
