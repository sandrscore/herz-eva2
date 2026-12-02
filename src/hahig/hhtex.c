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
extern int D_001D8230;                                          /* texture count */
#ifndef NULL
#define NULL 0
#endif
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
extern const char D_002020A0[];                                 /* "Texture Bounds Buffer" */
extern const char D_00202008[];                                 /* "../hahig/hhtex.c" */
extern const char D_00202020[];                                 /* "fh != -1" */
extern int func_00114700(int id);                               /* file open by ID */
extern int func_00114158(const char *name);
extern int func_001433A8(const char *fmt, ...);                 /* printf */
void hhTextureLoadFromFile(HHTex *t, const char *name);
static inline int hhStrlen(char *s) { return func_001BE7EC(s); }
extern char *func_001BE6D8(char *d, const char *s);              /* strcpy */
extern char *func_001BE2D8(char *d, const char *s);              /* strcat */
extern int func_00114680(const char *name);                     /* file open by name */
int func_001305F8(HHTex *t);
void func_00130518(char *dst, char *s);

#define HHTEX_ASSERT_S(e, es, fn, msg)                                                          \
    ((e) ? 0 : (D_00215848 = es, D_00215844 = fn, D_0021583C = D_00202008,                    \
                D_00215840 = __LINE__, func_00134B58 msg))
void func_0012FF90(HHTex *t, int fh);
extern int func_001BE7EC(const char *s);                        /* strlen */
extern char *D_002C06C0;                                        /* text vprintf output pointer */
extern unsigned short D_001D7DD0[];                             /* ASCII to Shift-JIS full width */
HHTex *func_001306D8(void);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtex", D_00202008);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtex", D_00202020);

extern int hhFileSizeGet(int fh);
extern int func_001143F0(int fh, void *dst, int size);         /* read an open file */
extern int func_0011A0C0(void);                                 /* temp buffers from the heap */
extern void *func_0014A420(int size);                           /* packet buffer allocation */
extern void func_0014A530(void *buf);                           /* packet buffer free */
extern HHTexImage *func_0010A628(void *data, int i24);         /* image create from file data */
extern void func_001051D0(const char *file, int line, const char *expr);
#define HHTEX_CHECK(e) ((e) ? (void)0 : func_001051D0(__FILE__, __LINE__, #e))

/* Texture file: 12-byte header, an optional block of per-texture records, then the image
 * data. The image becomes t; record ID -1 fills t's cells, any other record creates a
 * sub-texture sharing t's count (link) with its own ID, optional 8-character name and
 * cells. */
typedef struct HHTexFileHeader {
    int magic;
    unsigned short hsize;       /* +4 header bytes including this one */
    unsigned short nrec;        /* +6 records */
    unsigned short ncell;       /* +8 cells over all records */
    unsigned char named;        /* +0xA records carry a name */
    char padB;
} HHTexFileHeader;

typedef struct HHTexFileRecord {
    int id;
    unsigned short n;           /* cells */
    unsigned short pad6;
    int name[2];                /* when named */
} HHTexFileRecord;

#ifdef NON_MATCHING /* two sub-texture field stores swapped (rec->id local from the permuter) */
void func_0012FF90(HHTex *t, int fh)
{
    HHTexFileHeader hdr;
    char *hbuf;
    char *tbuf;
    int htype;
    int ttype;
    int sz, size, off, nc, i, j, id;
    HHTexImage *img;
    HHTex *prev, *tex, *owner;
    HHTexFileRecord *rec;
    HHTexCell *cells;

    prev = &D_003337D0;
    while (prev->next != 0)
        prev = prev->next;
    D_00215838 = prev;
    hbuf = 0;
    tbuf = 0;
#line 103
    HHTEX_CHECK(fh != -1);
    sz = hhFileSizeGet(fh);
#line 106
    HHTEX_CHECK(sz != 0);
    htype = 0;
    func_001143F0(fh, &hdr, sizeof(hdr));
    if (hdr.hsize > sizeof(hdr)) {
        int headersize = hdr.hsize - sizeof(hdr);
#line 115
        HHTEX_CHECK(headersize > 0);
        hbuf = 0;
        if (func_0011A0C0() == 1) {
            func_001191C0((void **)&hbuf, headersize);
            htype = 2;
            hhMemCommentSet(hbuf, "Texture Header");
        }
        if (hbuf == 0) {
            htype = 1;
            hbuf = func_0014A420(headersize);
            if (hbuf == 0) {
                func_001191C0((void **)&hbuf, headersize);
                htype = 2;
                hhMemCommentSet(hbuf, "Texture Header");
#line 131
                HHTEX_CHECK(hbuf != NULL);
            }
        }
        func_001143F0(fh, hbuf, headersize);
    } else {
        hbuf = 0;
    }
    {
        int memsize = sz - hdr.hsize;

        ttype = 0;
        tbuf = 0;
#line 141
        HHTEX_CHECK(memsize > 0);
        if (func_0011A0C0() == 1) {
            func_001191C0((void **)&tbuf, memsize);
            ttype = 2;
            hhMemCommentSet(tbuf, "Texture Buffer");
        }
        if (tbuf == 0) {
            ttype = 1;
            tbuf = func_0014A420(memsize);
            if (tbuf == 0) {
                func_001191C0((void **)&tbuf, memsize);
                ttype = 2;
                hhMemCommentSet(tbuf, "Texture Buffer");
#line 156
                HHTEX_CHECK(tbuf != NULL);
            }
        }
        func_001143F0(fh, tbuf, memsize);
    }
    img = func_0010A628(tbuf, t->i24);
    switch (ttype) {
    case 1:
        func_0014A530(tbuf);
        break;
    case 2:
        hhMemFreePtr((void **)&tbuf);
        break;
    default:
#line 171
        HHTEX_CHECK(0);
        break;
    }
    prev = D_00215838;
    tex = t;
    prev->next = tex;
    prev = tex;
    owner = tex;
    tex->ref = 1;
    tex->next = 0;
    tex->link = 0;
    tex->i18 = 0;
    if (hdr.ncell != 0) {
        func_001191C0((void **)&tex->i18, hdr.ncell * 8);
        hhMemCommentSet((void *)tex->i18, D_002020A0);
    }
    tex->img = img;
    nc = 0;
    off = 0;
    tex->cells = 0;
    D_001D8230++;
    for (i = 0; i < hdr.nrec; i++) {
        rec = (HHTexFileRecord *)(hbuf + off);
        off += 16;
        if (hdr.named == 0)
            off -= 8;
        cells = (HHTexCell *)(hbuf + off);
        off += rec->n * 8;
        if (rec->id == -1) {
            owner->cells = (HHTexCell *)owner->i18 + nc;
            tex->i28 = rec->n;
            nc += rec->n;
            for (j = 0; j < rec->n; j++) {
                tex->cells[j].x = cells[j].x;
                tex->cells[j].y = cells[j].y;
                tex->cells[j].w = cells[j].w;
                tex->cells[j].h = cells[j].h;
            }
        } else {
            tex = func_001306D8();
            prev->next = tex;
            id = rec->id;
            tex->link = owner;
            tex->cells = (HHTexCell *)owner->i18 + nc;
            tex->next = 0;
            tex->i14 = id;
            tex->img = img;
            tex->i28 = rec->n;
            if (hdr.named == 1) {
                tex->i1C = rec->name[0];
                tex->i20 = rec->name[1];
            }
            nc += rec->n;
            for (j = 0; j < rec->n; j++) {
                tex->cells[j].x = cells[j].x;
                tex->cells[j].y = cells[j].y;
                tex->cells[j].w = cells[j].w;
                tex->cells[j].h = cells[j].h;
            }
            prev = tex;
        }
    }
    if (hbuf != 0) {
        switch (htype) {
        case 1:
            func_0014A530(hbuf);
            break;
        case 2:
            hhMemFreePtr((void **)&hbuf);
            break;
        default:
#line 277
            HHTEX_CHECK(0);
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhtex", func_0012FF90);
#endif

#ifdef NON_MATCHING /* the copy's character and counter registers are swapped (a2/a3) */
/* Copy the file name of a path (from its last separator, at most 8 characters, without the
 * extension) into an 8-byte zero-padded name. The separator itself is copied too. */
void func_00130518(char *dst, char *s)
{
    int i = 0, j;

    while (s[i] != 0) {
        if (s[i] == '\\' || s[i] == '/') {
            s += i;
            i = 0;
        }
        i++;
    }
    i = 0;
    while (*s != '.' && *s != 0 && i < 8)
        dst[i++] = *s++;
    for (j = i; j < 8; j++)
        dst[j] = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhtex", func_00130518);
#endif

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

/* Find the end of the texture list. Unprototyped: the loader calls it with the file name. */
int func_00130678()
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

#ifdef NON_MATCHING /* scheduling of the extension check and two constant registers swapped */
/* Load a texture file: the name gets ".hpt" unless it has an extension, then the .?pt/.?mt
 * and .z?t variants are tried in turn. */
void hhTextureLoadFromFile(HHTex *t, const char *name)
{
    char path[256];
    int len;
    int fh;

    func_00130678(name);
    func_001BE6D8(path, name);
    len = func_001BE7EC(path);
    if (path[len - 4] != '.') {
        func_001BE2D8(path, ".hpt");
        len = hhStrlen(path);
    }
    path[len - 2] = 'p';
    fh = func_00114680(path);
    if (fh == -1) {
        do {
            path[len - 2] = 'm';
            fh = func_00114680(path);
        } while (0);
        if (fh == -1) {
            path[len - 2] = 'p';
            path[len - 3] = 'z';
            fh = func_00114680(path);
            if (fh == -1) {
                path[len - 2] = 'm';
                fh = func_00114680(path);
#line 503
                HHTEX_ASSERT_S(fh != -1, D_00202020, __FUNCTION__, ("指定したテクスチャ%sが見つかりません。", name));
            }
        }
    }
    func_0012FF90(t, fh);
    hhFileClose(fh);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhtex", hhTextureLoadFromFile);
#endif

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

extern void hhMemPoolFree(void *pool, void *p);
extern void func_0010A600(HHTexImage *img);                     /* image release */
extern void func_0010A288(void);

/* Free textures that are no longer referenced: first the shared ones whose owner's count
 * reached zero, then the unreferenced owners with their image and cell table. */
void func_00130950(void)
{
    HHTex *t, *prev;

    for (prev = t = &D_003337D0; t != 0; ) {
        if (t->link != 0 && t->link->ref == 0) {
            prev->next = t->next;
            hhMemPoolFree(D_002C0288, t);
            D_001D8230--;
            t = prev->next;
        } else {
            prev = t;
            t = t->next;
        }
    }
    for (prev = t = &D_003337D0; t != 0; ) {
        if (t->ref == 0 && t->link == 0) {
            prev->next = t->next;
            func_0010A600(t->img);
            if (t->i18 != 0)
                hhMemFreePtr((void **)&t->i18);
            hhMemPoolFree(D_002C0288, t);
            D_001D8230--;
            t = prev->next;
        } else {
            prev = t;
            t = t->next;
        }
    }
    func_0010A288();
}

void func_00130A80(HHTex *t)
{
    func_0010B8B0(t->img);
}

/* Texture by ID: take a reference to a loaded one, or load it (file ID class 0x10). */
HHTex *func_00130A98(int id, int i24)
{
    HHTex *t = &D_003337D0;
    HHTex *n;
    int fh;

    id &= 0x7FFFFFFF;
    while (t->next != 0 && t->i14 != id)
        t = t->next;
    D_00215838 = t;
    if (t->i14 == id) {
        func_001305F8(t);
        return t;
    }
    n = func_001306D8();
    t->next = n;
    n->ref = 1;
    n->i24 = i24;
    n->next = 0;
    n->i14 = id;
    n->link = 0;
    fh = func_00114700((id & 0xFFFFFF) | 0x10000000);
    if (fh < 0)
        func_001433A8("[Texture Load] Cannot allocate file handle with ID=%08x\n", id);
#line 664
    HHTEX_ASSERT_S(fh != -1, D_00202020, "hhObjectGetByID", ("指定したテクスチャID=%xが見つかりません。", id));
    func_0012FF90(n, fh);
    hhFileClose(fh);
    return n;
}

/* Texture by file name: a loaded one with the same 8-character name gets a reference;
 * otherwise (or when func_00114158 accepts the name) a new texture is loaded. */
HHTex *func_00130BF8(const char *name, int i24)
{
    HHTex *t;
    int key[3];

    if (func_00114158(name) != 0) {
        t = func_001306D8();
        t->i24 = i24;
        hhTextureLoadFromFile(t, name);
        return t;
    }
    func_00130518((char *)key, (char *)name);
    t = &D_003337D0;
    key[2] = 0;
    while (t->next != 0 && (t->i1C != key[0] || t->i20 != key[1]))
        t = t->next;
    if (t->i1C == key[0] && t->i20 == key[1]) {
        func_001305F8(t);
        return t;
    }
    t = func_001306D8();
    t->i24 = i24;
    hhTextureLoadFromFile(t, name);
    t->i1C = key[0];
    t->i20 = key[1];
    return t;
}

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

/* Emit one character for hhTextVprintf, as its Shift-JIS full-width form when the format
 * character is a 2-byte code. */
void func_00131018(char c, int fmt)
{
    int w;

    if (fmt < 0x100) {
        *D_002C06C0++ = c;
    } else {
        w = D_001D7DD0[(unsigned char)c];
        *D_002C06C0++ = w >> 8;
        *D_002C06C0++ = w;
    }
}

/* Emit a string for hhTextVprintf, right-aligned in width (left-aligned when negative). */
void func_00131088(const char *s, int width)
{
    int len = func_001BE7EC(s);
    int n;

    if (len < width) {
        for (n = width - len; n != 0; n--)
            *D_002C06C0++ = ' ';
    }
    while (*s != 0)
        *D_002C06C0++ = *s++;
    if (width < 0 && len < -width) {
        for (n = -width - len; n != 0; n--)
            *D_002C06C0++ = ' ';
    }
}

/* The original pads the end of this unit's rodata to 16 bytes. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n");
