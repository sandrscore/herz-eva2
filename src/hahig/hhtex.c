#define EVA2_NO_HHMODEL /* header block is the warning only */
#include "common.h"

/* Texture objects: 0x2C bytes from the "Texture" pool, linked from a static root. A texture
 * made from another shares that one's reference count (link). */
typedef struct HHTexCell {
    short x, y, w, h;
} HHTexCell;

typedef struct HHTexImage {
    char pad0[0x54];
    short w;                    /* +0x54 */
    short h;                    /* +0x56 */
    char pad58[0x14];
    int i6C;
    int i70;
} HHTexImage;

typedef struct HHTex {
    HHTexImage *img;            /* +0x00 */
    HHTexCell *cells;           /* +0x04 cell table, or 0 for one full-size cell */
    struct HHTex *next;         /* +0x08 */
    struct HHTex *link;         /* +0x0C texture holding the shared count */
    int ref;                    /* +0x10 */
    int i14;
    int i18;
    int i1C;
    int i20;
    int i24;
    int i28;
} HHTex;

extern HHTex D_003337D0;                                        /* list root */
extern HHTex *D_00215838;                                       /* last texture */
extern void *D_002C0288;                                        /* texture pool */
extern void *hhMemPoolAlloc(void *pool);
extern void *func_00119868(void *heap, int size);               /* pool create */
extern void func_00119C70(void *pool, const char *name);        /* pool name */
extern void func_00119CB8(void *pool);                          /* pool destroy */
extern void *func_001BD148(void *d, int c, int n);              /* memset */
extern void func_0010A1E0(void);
extern void func_0010A228(void);
extern void func_0010B8B0(void *p);
extern void hhMemFreePtr(void **adi);
extern void *func_001191C0(void **a, int size);                 /* allocate into *a */
extern void hhMemCommentSet(void *p, const char *comment);
extern void hhFileClose(int fh);
extern int func_00115188(const char *name, int mode);           /* file open */
extern void func_0010B508(HHTexImage *img);                     /* image free */
extern HHTexImage *func_0010AC90(void *a, void *b, void *c);    /* image create */
extern const char D_002020A0[];
void func_0012FF90(HHTex *t, int fh);
HHTex *func_001306D8(void);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtex", D_00202008);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtex", D_00202020);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtex", func_0012FF90);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtex", func_00130518);

/* Take a reference; returns the previous count. */
int func_001305F8(HHTex *t)
{
    if (t->link == 0)
        return t->ref++;
    return t->link->ref++;
}

/* Drop a reference; returns the previous count. */
int func_00130638(HHTex *t)
{
    if (t->link == 0)
        return t->ref--;
    return t->link->ref--;
}

/* Find the end of the texture list. */
int func_00130678(void)
{
    HHTex *t = &D_003337D0;
    int pad[2];                 /* unused; the original keeps a 16-byte frame */

    while (t->next != 0)
        t = t->next;
    D_00215838 = t;
    return 0;
}

int func_001306C0(HHTex *t)
{
    return func_001305F8(t);
}

/* Allocate a cleared texture with one reference. */
HHTex *func_001306D8(void)
{
    HHTex *t = hhMemPoolAlloc(D_002C0288);

    func_001BD148(t, 0, sizeof(HHTex));
    t->ref = 1;
    t->i24 = 0;
    return t;
}

/* Texture release. */
int func_00130728(HHTex *t)
{
    return func_00130638(t);
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtex", D_002020A0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtex", hhTextureLoadFromFile);

/* Texture system init. */
void func_001308D0(void)
{
    func_0010A1E0();
    D_003337D0.i14 = -1;
    D_003337D0.ref = 1;
    D_003337D0.next = 0;
    D_002C0288 = func_00119868(0, sizeof(HHTex));
    func_00119C70(D_002C0288, "Texture");
}

/* Texture system shutdown. */
void func_00130928(void)
{
    func_00119CB8(D_002C0288);
    func_0010A228();
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhtex", func_00130950);

void func_00130A80(HHTex *t)
{
    func_0010B8B0(t->img);
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhtex", func_00130A98);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtex", func_00130BF8);

/* (Re)allocate the cell table for n cells. */
void func_00130D48(HHTex *t, int n)
{
    if (t->i18 != 0)
        hhMemFreePtr((void **)&t->i18);
    func_001191C0((void **)&t->i18, n * 8);
    hhMemCommentSet((void *)t->i18, D_002020A0);
    t->cells = (HHTexCell *)t->i18;
}

/* Set cell i. */
void func_00130DC8(HHTex *t, int i, int x, int y, int w, int h)
{
    t->cells[i].x = x;
    t->cells[i].y = y;
    t->cells[i].w = w;
    t->cells[i].h = h;
}

/* Cell width in pixels. */
int func_00130DE8(HHTex *t, int i)
{
    if (t->cells != 0)
        return t->cells[i].w;
    return t->img->w;
}

/* Cell height in pixels. */
int func_00130E10(HHTex *t, int i)
{
    if (t->cells != 0)
        return t->cells[i].h;
    return t->img->h;
}

/* Replace the image and append the texture to the list. */
void func_00130E38(HHTex *t, void *a, void *b, void *c)
{
    HHTex *p;

    if (t->img != 0)
        func_0010B508(t->img);
    t->img = func_0010AC90(a, b, c);
    p = &D_003337D0;
    while (p->next != 0)
        p = p->next;
    p->next = t;
}

int func_00130ED8(HHTex *t)
{
    return t->img->i6C;
}

int func_00130EE8(HHTex *t)
{
    return t->img->i70;
}

/* Load a texture from a file and append it to the list. */
HHTex *func_00130EF8(const char *name, int mode, int i24)
{
    HHTex *p = &D_003337D0;
    HHTex *t;
    int fh;

    while (p->next != 0)
        p = p->next;
    t = func_001306D8();
    p->next = t;
    t->i24 = i24;
    t->ref = 1;
    t->i14 = -1;
    t->next = 0;
    t->link = 0;
    fh = func_00115188(name, mode);
    func_0012FF90(t, fh);
    hhFileClose(fh);
    return t;
}

/* Rectangle of cell i (the whole image when there is no cell table). */
void func_00130FC0(HHTex *t, HHTexCell *r, int i)
{
    if (t->cells == 0) {
        r->x = 0;
        r->y = 0;
        r->w = t->img->w;
        r->h = t->img->h;
    } else {
        *r = t->cells[i];
    }
}

int func_00131008(void)
{
    return 0;
}

int func_00131010(void)
{
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhtex", func_00131018);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtex", func_00131088);
