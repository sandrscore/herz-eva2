#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
/* The disc directory: a table of the directories and files on the disc, built from the ISO 9660
 * path table at start-up, and the file lookup (sceCdSearchFile replacement) that uses it. */
#include "common.h"
#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

#define SECTOR_SIZE 2048
#define DISKINFO_SIZE 160                                       /* sectors read for the tables */
#define DIR_TABLE_MAX 32
#define FILE_TABLE_MAX 0x1000

#define LE32(p) (((unsigned char *)(p))[0] | (((unsigned char *)(p))[1] << 8) | (((unsigned char *)(p))[2] << 16) | (((unsigned char *)(p))[3] << 24))

/* An ISO 9660 path table record. */
typedef struct PathRec {
    signed char namelen;
    signed char ext;
    short lsnl;
    short lsnh;
    short depth;                    /* parent directory number */
    char name[8];
} PathRec;

typedef struct CdDir {
    char name[12];
    int lsn;                        /* +0x0C */
    short first;                    /* +0x10 index of its first file */
    short count;                    /* +0x12 */
} CdDir;

typedef struct CdFileEnt {
    char name[16];
    int size;                       /* +0x10 */
    int lsn;                        /* +0x14 */
} CdFileEnt;

/* A file found on the disc (sceCdlFILE). */
typedef struct CdFile {
    unsigned int lsn;
    unsigned int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
} CdFile;

extern CdDir D_00219840[DIR_TABLE_MAX];
extern int D_00219AC0;
extern CdFileEnt D_00219AC8[FILE_TABLE_MAX];
extern int D_00231AC8;
extern char D_00231AD0[0x40];                                   /* the last name looked up */
extern CdFileEnt *D_00231B10;                                   /* and its entry */
extern char D_00231B18[0x68];
extern char *D_00231B80;
extern char *D_00231B84;
extern int D_001D3BF0;                                          /* sceCdRMode */
extern const char *D_001D3BF8[8];                               /* CD_Test names */

#define dir_max D_00219AC0
#define file_max D_00231AC8

extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void func_00105160(const char *fmt, ...);
extern void *func_0014A790(int align, int size);
extern void func_0014A530(void *p);
extern int func_001BE928(const char *a, const char *b, int n);
extern int func_001BEBB0(const char *a, const char *b, int n);
extern char *func_001BED68(char *d, const char *s, int n);
extern unsigned int func_001BE7EC(const char *s);               /* strlen */
extern char *func_001BE6D8(char *dst, const char *src);
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001958C0(CdFile *fp, const char *name);         /* sceCdSearchFile */
extern int func_001964F8(int lsn, int sectors, void *buf, int *mode); /* sceCdRead */
extern int func_00195AE8(int mode);                             /* sceCdSync */
extern int func_00196840(void);                                 /* sceCdGetError */

void func_00107FA0(CdDir *d, unsigned char *buf, int base);
CdFileEnt *func_00108228(const char *path);
int func_00108448(CdFile *file, const char *name);
void func_00108500(int lsn, int sectors, void *buf);
void func_00108588(int n);

void func_00107D88(void)
{
    unsigned char *buf;
    PathRec *s;
    int i = 0;
    int size;
    int lsn;
    int len;
    CdDir *d;

    func_00105160("CD_MakeFileTable()\n");
    buf = func_0014A790(0x40, SECTOR_SIZE * DISKINFO_SIZE);
    s = (PathRec *)buf;
    func_00108500(16, 2, buf);
    size = LE32(buf + 0x84);
    lsn = LE32(buf + 0x8C);
    func_00108500(lsn, DISKINFO_SIZE, buf);
    dir_max = 0;
    while (i < size) {
        if (s->depth == 1 && func_001BEBB0(s->name, "IOP", s->namelen) != 0 && s->name[0] != '\0') {
#line 179
            ASSERT(dir_max<DIR_TABLE_MAX);
            d = &D_00219840[dir_max++];
            func_001BED68(d->name, s->name, s->namelen);
            d->name[s->namelen] = '\0';
            d->lsn = s->lsnl + (s->lsnh << 16);
        }
        len = (s->namelen + 9) & ~1;
        i += len;
        s = (PathRec *)((char *)s + len);
    }
    file_max = 0;
    d = D_00219840;
    for (i = 0; i < dir_max; i++) {
        func_00107FA0(d++, buf, lsn);
    }
    func_0014A530(buf);
}

void func_00107FA0(CdDir *d, unsigned char *buf, int base)
{
    char *p;
    int dir_size;
    int off;
    int n;
    CdFileEnt *f;

    p = (char *)buf + ((d->lsn - base) << 11);
#line 222
    ASSERT(p<buf+SECTOR_SIZE*DISKINFO_SIZE);
    dir_size = LE32(p + 10);
#line 224
    ASSERT(p+dir_size <=buf+DISKINFO_SIZE*SECTOR_SIZE);
    d->count = 0;
    d->first = file_max;
    for (off = 0; off < dir_size; off += SECTOR_SIZE) {
        n = 0;
        p = (char *)buf + ((d->lsn - base) << 11) + off;
        while (*p != 0) {
            if (p[0x19] == 0) {
#line 236
                ASSERT(file_max<FILE_TABLE_MAX);
                f = &D_00219AC8[file_max++];
                d->count++;
                func_001BED68(f->name, p + 0x21, p[0x20]);
                f->name[p[0x20] - 2] = '\0';
                if (f->name[p[0x20] - 3] == '.') {
                    f->name[p[0x20] - 3] = '\0';
                }
                f->size = LE32(p + 10);
                f->lsn = LE32(p + 2);
            }
            p += *p;
            n += *p;
#line 249
            ASSERT(n < 2048);
        }
    }
}

#ifdef NON_MATCHING /* the loop index and the directory/file pointer swap s0 and s1 */
CdFileEnt *func_00108228(const char *path)
{
    int i;
    int sep;
    unsigned int len;
    unsigned int n;
    CdDir *d;
    CdFileEnt *f;

    if (path[0] != '\\') {
        return NULL;
    }
    if (func_001BEBB0(D_00231AD0, path, sizeof(D_00231AD0)) == 0) {
        return D_00231B10;
    }
    sep = -1;
    i = 1;
    for (;;) {
        switch (path[i]) {
        case '\\':
            if (sep >= 0) {
                return NULL;
            }
            sep = i;
            i++;
            continue;
        case ';':
        case '\0':
            break;
        default:
            i++;
            continue;
        }
        break;
    }
    if (sep < 0) {
        return NULL;
    }
    d = D_00219840;
    for (i = 0; i < dir_max; i++, d++) {
        n = func_001BE7EC(d->name);
        if (n == sep - 1 && func_001BEBB0(d->name, path + 1, n) == 0) {
            goto found;
        }
    }
    return NULL;
found:
    i = sep + 1;
    sep = i;
    for (;;) {
        switch (path[i]) {
        case '\0':
        case ';':
            break;
        default:
            i++;
            continue;
        }
        break;
    }
    len = i - sep;
    f = &D_00219AC8[d->first];
    for (i = d->count; i > 0; i--, f++) {
        if (func_001BE7EC(f->name) == len && func_001BEBB0(f->name, path + sep, len) == 0) {
            goto hit;
        }
    }
    return NULL;
hit:
    if (func_001BE7EC(path) < 0x3F) {
        func_001BE6D8(D_00231AD0, path);
        D_00231B10 = f;
    }
    return f;
}
#else
INCLUDE_ASM("asm/nonmatchings/cddir", func_00108228);
#endif

int func_00108448(CdFile *file, const char *name)
{
    CdFileEnt *e;
    int ok;

    if (func_001BE928(name, "cdrom0:", 7) == 0) {
        name += 7;
    }
    e = func_00108228(name);
    if (e != NULL) {
        ok = 1;
        file->lsn = e->lsn;
        file->size = e->size;
    } else {
        func_001433A8("sceCdSearchFile. name:(%s)\n", name);
        ok = func_001958C0(file, name);
    }
    if (ok == 0) {
        func_001433A8("_sceCdSearchFile() cannot find %s\n", name);
    }
    return ok;
}

void func_00108500(int lsn, int sectors, void *buf)
{
    do {
        while (func_001964F8(lsn, sectors, buf, &D_001D3BF0) == 0) {
            func_00108588(2);
        }
        func_00195AE8(0);
    } while (func_00196840() != 0);
}

void func_00108588(int n)
{
    int i;

    if (n > 0) {
        for (i = 0; i < 588; i++) {
            func_00108588(n - 1);
        }
    }
}

void func_001085D0(void)
{
    PathRec s[1];
    CdFile file;
    CdDir *d;
    CdFileEnt *f;
    int i;

    func_001433A8("CD_Test()\n");
    if (!((char*)&s->namelen-(char*)s == 0)) func_001051D0(__FILE__, __LINE__, "(char*)&s->namelen-(char*)s == 0");
    if (!((char*)&s->lsnl-(char*)s == 2)) func_001051D0(__FILE__, __LINE__, "(char*)&s->lsnl-(char*)s == 2");
    if (!((char*)&s->lsnh-(char*)s == 4)) func_001051D0(__FILE__, __LINE__, "(char*)&s->lsnh-(char*)s == 4");
    if (!((char*)&s->depth-(char*)s == 6)) func_001051D0(__FILE__, __LINE__, "(char*)&s->depth-(char*)s == 6");
    if (!((char*)&s->name[0]-(char*)s == 8)) func_001051D0(__FILE__, __LINE__, "(char*)&s->name[0]-(char*)s == 8");
    if (dir_max == 0 || file_max == 0) {
        func_00107D88();
    }
    d = D_00219840;
    for (i = 0; i < dir_max; i++, d++) {
        func_001433A8("dir(%s),lsn:$%x,files:%d,filetbl:%d\n", d->name, d->lsn, d->count, d->first);
    }
    f = D_00219AC8;
    for (i = 0; i < file_max; i++, f++) {
        func_001433A8("file(%s),lsn:$%x,size:%d\n", f->name, f->lsn, f->size);
    }
    func_001433A8("dir_max:%d , file_max:%d\n", dir_max, file_max);
    for (i = 0; i < 8; i++) {
        func_00108448(&file, D_001D3BF8[i]);
    }
    for (;;) {
    }
}

void func_00108708(void)
{
    CdDir *d;
    CdFileEnt *f;
    int i;

    d = D_00219840;
    for (i = 0; i < dir_max; i++, d++) {
        func_001433A8("dir(%s),lsn:$%x,files:%d,filetbl:%d\n", d->name, d->lsn, d->count, d->first);
    }
    f = D_00219AC8;
    for (i = 0; i < file_max; i++, f++) {
        func_001433A8("file(%s),lsn:$%x,size:%d\n", f->name, f->lsn, f->size);
    }
    func_001433A8("dir_max:%d , file_max:%d\n", dir_max, file_max);
}

void func_001087F0(void)
{
    func_001BD148(D_00231B18, 0, sizeof(D_00231B18));
    D_00231B80 = D_00231B18;
    D_00231B84 = D_00231B18;
}

void func_00108838(void)
{
}

INCLUDE_RODATA("asm/nonmatchings/cddir", D_001FCED8);

INCLUDE_RODATA("asm/nonmatchings/cddir", D_001FCEE8);

INCLUDE_RODATA("asm/nonmatchings/cddir", D_001FCF00);

INCLUDE_RODATA("asm/nonmatchings/cddir", D_001FCF18);

INCLUDE_RODATA("asm/nonmatchings/cddir", D_001FCF30);

INCLUDE_RODATA("asm/nonmatchings/cddir", D_001FCF48);

INCLUDE_RODATA("asm/nonmatchings/cddir", D_001FCF60);

INCLUDE_RODATA("asm/nonmatchings/cddir", D_001FCF78);
