#include "common.h"


#ifndef NULL
#define NULL 0
#endif

/* Debug primitives: host-described lines, triangles and rectangles (flat, gouraud and
 * textured) held in 128 slots. Each slot points to a record whose first word is the
 * primitive object. */
typedef struct DbgPrimObj { char pad[0xE4]; void **mat; } DbgPrimObj;

typedef struct DbgSlot {
    DbgPrimObj *prim;                    /* +0x0 hhPrim object */
    int rect[4];                    /* +0x4 x, y, w, h */
} DbgSlot;

typedef struct DbgPrims {
    int tex;                        /* +0x000 texture for textured rectangles */
    DbgSlot *slot[128];             /* +0x004 */
} DbgPrims;

typedef struct DbgColor { unsigned char r, g, b, a; } DbgColor;
typedef struct DbgLine { short x0, y0, x1, y1; } DbgLine;
typedef struct DbgTri { short x0, y0, x1, y1, x2, y2; } DbgTri;

typedef struct DbgDesc {            /* the host's description */
    int type;                       /* +0x00 */
    int pri;                        /* +0x04 */
    int v[12];                      /* +0x08 coordinates, then colours (and texture rects) */
} DbgDesc;
#define DCOL(d, n) ((DbgColor *)&(d)->v[n])

static __inline__ int dbgRgba(DbgColor *c)
{
    return c->a << 24 | c->b << 16 | c->g << 8 | c->r;
}

static __inline__ void dbgLine(DbgLine *l, int *v)
{
    l->x0 = v[0];
    l->y0 = v[1];
    l->x1 = v[2];
    l->y1 = v[3];
}

static __inline__ void dbgTri(DbgTri *t, int *v)
{
    t->x0 = v[0];
    t->y0 = v[1];
    t->x1 = v[2];
    t->y1 = v[3];
    t->x2 = v[4];
    t->y2 = v[5];
}

/* x, y, w, h to two corners. */
static __inline__ void dbgRect(DbgLine *l, int *v)
{
    l->x0 = v[0];
    l->y0 = v[1];
    l->x1 = v[0] + v[2];
    l->y1 = v[1] + v[3];
}

#define SLOT(i) (D_002CA590.slot[i])

extern void *D_002CA588;                                        /* sys/system.har */
extern DbgPrims D_002CA590;
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void *func_001509E0(const char *name);                   /* archive load */
extern void func_00150A50(void *har);                           /* archive free */
extern DbgPrimObj *hhPrimCreate(int pri);
extern void func_0012B7A0(void *prim);
extern void func_0012B4A8(void *prim);
extern void func_001213D8(void *obj, int a);
extern void hhPrimAddFLine(void *prim, int x0, int y0, int x1, int y1, int col);
extern void func_0012CBF0(void *prim, int x0, int y0, int x1, int y1, int c0, int c1);  /* gouraud line */
extern void hhPrimAddFTri(void *prim, DbgTri *t, int col);
extern void func_0012C528(void *prim, DbgTri *t, int *col, int n);  /* gouraud triangle */
extern void hhPrimAddFRect(void *prim, DbgLine *r, int col);
extern void hhPrimAddGRect(void *prim, DbgLine *r, int *col);
extern void hhPrimAddGTRect(void *prim, int a, DbgLine *r, int *col);
extern void func_00149178(int *dst, int *src);                  /* rect copy */
extern void func_00133F08(void *mat, int tex);
extern void func_00133E10(void *mat, int u, int v, int w, int h);
extern void func_0014A2B0(void);
extern void func_00145418(void);
extern void func_00148C60(void);
extern void func_00146D18(void);
extern void func_001467C0(void);
extern void func_00147AD8(void);
extern void func_00147180(void);
extern void func_00148F50(void);
extern void func_0014B3E8(void);
extern void func_0014C1B0(void);
extern void func_0014CE90(void);
extern void func_0014DA88(void);
extern void func_0014EF18(void);
extern void func_001502D8(void);
extern void func_00150300(void);
extern void func_00148F98(void);
extern void func_001471A8(void);
extern void func_00147B00(void);
extern void func_00148CA0(void);
extern void func_00145440(void);
extern void func_0014A320(void);
void func_00145FD0(void);
void func_00145FF8(void);

void func_001455C8(void)
{
    D_002CA588 = func_001509E0("sys/system.har");
}

void func_001455F0(void)
{
    func_00150A50(D_002CA588);
}

/* Debug system start-up and shut-down. */
void func_00145610(void)
{
    func_0014A2B0();
    func_00145418();
    func_00148C60();
    func_00146D18();
    func_001467C0();
    func_00147AD8();
    func_00147180();
    func_00145FD0();
    func_00148F50();
    func_0014B3E8();
    func_0014C1B0();
    func_0014CE90();
    func_0014DA88();
    func_0014EF18();
    func_001502D8();
}

void func_00145698(void)
{
    func_00150300();
    func_00148F98();
    func_00145FF8();
    func_001471A8();
    func_00147B00();
    func_00148CA0();
    func_00145440();
    func_0014A320();
}

void func_001456E8(void)
{
    func_001455C8();
}

void func_00145700(void)
{
    func_001455F0();
}

/* A free primitive slot, or -1. */
int func_00145718(void)
{
    int i;

    for (i = 0; i < 128; i++) {
        if (D_002CA590.slot[i] == NULL)
            return i;
    }
    return -1;
}

void func_00145760(int i, DbgDesc *d)
{
    DbgLine l;
    int col;

    dbgLine(&l, d->v);
    col = dbgRgba(DCOL(d, 4));
    SLOT(i)->prim = hhPrimCreate(d->pri);
    func_0012B7A0(SLOT(i)->prim);
    hhPrimAddFLine(SLOT(i)->prim, l.x0, l.y0, l.x1, l.y1, col);
    func_0012B4A8(SLOT(i)->prim);
    func_001213D8(SLOT(i)->prim, 1);
}

void func_00145840(int i, DbgDesc *d)
{
    DbgLine l;
    int col[2];

    dbgLine(&l, d->v);
    col[0] = dbgRgba(DCOL(d, 4));
    col[1] = dbgRgba(DCOL(d, 5));
    SLOT(i)->prim = hhPrimCreate(d->pri);
    func_0012B7A0(SLOT(i)->prim);
    func_0012CBF0(SLOT(i)->prim, l.x0, l.y0, l.x1, l.y1, col[0], col[1]);
    func_0012B4A8(SLOT(i)->prim);
    func_001213D8(SLOT(i)->prim, 1);
}

void func_00145950(int i, DbgDesc *d)
{
    DbgTri t;
    int col;

    dbgTri(&t, d->v);
    col = dbgRgba(DCOL(d, 6));
    SLOT(i)->prim = hhPrimCreate(d->pri);
    func_0012B7A0(SLOT(i)->prim);
    hhPrimAddFTri(SLOT(i)->prim, &t, col);
    func_0012B4A8(SLOT(i)->prim);
    func_001213D8(SLOT(i)->prim, 1);
}

void func_00145A38(int i, DbgDesc *d)
{
    DbgTri t;
    int col[3];

    dbgTri(&t, d->v);
    col[0] = dbgRgba(DCOL(d, 6));
    col[1] = dbgRgba(DCOL(d, 7));
    col[2] = dbgRgba(DCOL(d, 8));
    SLOT(i)->prim = hhPrimCreate(d->pri);
    func_0012B7A0(SLOT(i)->prim);
    func_0012C528(SLOT(i)->prim, &t, col, 3);
    func_0012B4A8(SLOT(i)->prim);
    func_001213D8(SLOT(i)->prim, 1);
}

void func_00145B80(int i, DbgDesc *d)
{
    DbgLine l;
    int col;

    func_00149178(SLOT(i)->rect, d->v);
    dbgRect(&l, d->v);
    col = dbgRgba(DCOL(d, 4));
    SLOT(i)->prim = hhPrimCreate(d->pri);
    func_0012B7A0(SLOT(i)->prim);
    hhPrimAddFRect(SLOT(i)->prim, &l, col);
    func_0012B4A8(SLOT(i)->prim);
    func_001213D8(SLOT(i)->prim, 1);
}

#ifdef NON_MATCHING /* scheduling: the original loads d->pri above the colour stores */
void func_00145C78(int i, DbgDesc *d)
{
    DbgLine l;
    int col[4];

    func_00149178(SLOT(i)->rect, d->v);
    dbgRect(&l, d->v);
    col[0] = dbgRgba(DCOL(d, 4));
    col[1] = dbgRgba(DCOL(d, 5));
    col[2] = dbgRgba(DCOL(d, 6));
    col[3] = dbgRgba(DCOL(d, 7));
    SLOT(i)->prim = hhPrimCreate(d->pri);
    func_0012B7A0(SLOT(i)->prim);
    hhPrimAddGRect(SLOT(i)->prim, &l, col);
    func_0012B4A8(SLOT(i)->prim);
    func_001213D8(SLOT(i)->prim, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_204880", func_00145C78);
#endif

/* Textured: v[4..7] is the texture rectangle. */

#ifdef NON_MATCHING /* the original loads d->pri above the first colour store (and so increments d to the rectangle there) */
void func_00145E00(int i, DbgDesc *d)
{
    DbgLine l;
    int col[4];
    int *r;

    func_00149178(SLOT(i)->rect, d->v);
    dbgRect(&l, d->v);
    col[0] = dbgRgba(DCOL(d, 8));
    col[1] = dbgRgba(DCOL(d, 9));
    col[2] = dbgRgba(DCOL(d, 10));
    col[3] = dbgRgba(DCOL(d, 11));
    SLOT(i)->prim = hhPrimCreate(d->pri);
    func_00133F08(*SLOT(i)->prim->mat, D_002CA590.tex);
    r = &d->v[4];
    func_00133E10(*SLOT(i)->prim->mat, r[0], r[1], r[2], r[3]);
    func_0012B7A0(SLOT(i)->prim);
    hhPrimAddGTRect(SLOT(i)->prim, 0, &l, col);
    func_0012B4A8(SLOT(i)->prim);
    func_001213D8(SLOT(i)->prim, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_204880", func_00145E00);
#endif

void func_00145FD0(void)
{
    func_001BD148(&D_002CA590, 0, sizeof(D_002CA590));
}

void func_00145FF8(void) {
}

/* unk_204950's rodata starts 16-aligned. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n");
