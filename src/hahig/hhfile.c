#define EVA2_NO_HHMODEL /* header block is the warning only */
#include "common.h"

#include "hh_assert.h"

#ifndef NULL
#define NULL 0
#endif

/* Files come from loaded archives (.har, up to 64) or, given a path with a slash, from the
 * host. An open file is a record in a table of 16; compressed files ('.z' names on the host,
 * negative IDs in an archive) are inflated into a buffer when opened. */
extern void func_001051D0(const char *file, int line, const char *expr);
#define ASSERT(e) ((e) ? (void)0 : func_001051D0(__FILE__, __LINE__, #e))

#define OPEN_FILE_INFO_UNUSED -1
#define HHFILE_ZIPID 0x80000000      /* archive ID bit: stored compressed */

typedef struct HHOpenFileInfo {
    int index;
    int ofs;
    int size;                       /* -1: unused */
    int zipflg;                     /* 1: buf is an inflated copy */
    char *buf;                      /* NULL: read from the host by name */
    char filename[0x40];
} HHOpenFileInfo;                   /* 0x54 */

typedef struct HHArcEntry {
    int name[3];                    /* 8.3 name, blank padded */
    int id;                         /* negative: compressed */
    int size;
} HHArcEntry;                       /* the data follows; compressed: unpacked size, then the stream */
#define HHARC_DATA(e) ((char *)((e) + 1))

typedef struct HHArchive {
    int i0;
    unsigned short flags;           /* 1: valid, 2: hashed names, 4: hash on long names */
    unsigned short count;
    int ofs[1];                     /* entry offsets */
} HHArchive;

/* Statement form: keeps the strings of a constant condition. Defined directly so that #e
 * stringizes FALSE unexpanded. */
#define HH_ASSERTMSG_STMT(e, msg)                                                                 \
    if (!(e)) {                                                                                   \
        D_00215848 = #e;                                                                          \
        D_00215844 = __FUNCTION__;                                                                \
        D_0021583C = __FILE__;                                                                    \
        D_00215840 = __LINE__;                                                                    \
        func_00134B58 msg;                                                                        \
    }
#define HHFILE_ASSERTMSG_STMT(e, fn, msg)                                                         \
    if (!(e)) {                                                                                   \
        D_00215848 = #e;                                                                          \
        D_00215844 = fn;                                                                          \
        D_0021583C = __FILE__;                                                                    \
        D_00215840 = __LINE__;                                                                    \
        func_00134B58 msg;                                                                        \
    }
/* A few asserts name a function other than the one they are in. */
#define HHFILE_ASSERTMSG(e, fn, msg) \
    ((e) ? 0 : (D_00215848 = #e, D_00215844 = fn, D_0021583C = __FILE__, \
                D_00215840 = __LINE__, func_00134B58 msg))

typedef struct HHDbgHash { unsigned short hash, off; } HHDbgHash;

typedef struct HHFileMem {
    struct HHFileMem *next;
    void *pmem;
    int malloced;                   /* 1: pmem is freed on close */
    int size;
} HHFileMem;

extern HHOpenFileInfo D_0032F418[16];
extern char D_0032FA58[64][64];                                 /* archive file names */
extern HHFileMem *D_002A8FD8;                                   /* memory file chain */
extern int func_001BEBB0(const char *a, const char *b, int n);  /* strncmp */
extern char *func_001BED68(char *dst, const char *src, int n);  /* strncpy */
extern char *func_001BEF28(const char *s, int c);               /* strrchr */
extern int func_001BE7EC(const char *s);                        /* strlen */
extern void func_00142CC8(void *buf, int size, int key);        /* decrypt */
extern int func_001139F0(int n);
HHArcEntry *func_00113E98(int arc, const char *name);
int func_00115100(int arc, int *ids, int type);
int func_00114AF0(int id);
int func_00114A30(const char *name);
void hhFileLoadByID(int id, void *dst);
void hhFileLoadByName(const char *name, void *dst);
extern HHArchive *D_0032F958[64];
extern int D_00330A58[64];
extern unsigned char D_00215281[];                              /* ctype table + 1 */

extern void *func_0014A420(int size);                           /* malloc */
extern void func_0014A530(void *p);                             /* free */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void *func_001BCF94(void *dst, const void *src, int n);  /* memcpy */
extern char *func_001BE6D8(char *dst, const char *src);         /* strcpy */
extern void func_00135D28(void *src, void *dst);                /* inflate */
extern int func_00146D40(const char *name);                     /* host file size, -1: none */
extern int func_00146FA8(const char *name, void *dst);          /* host file load */
extern int func_00147058(const char *name, void *dst, int ofs, int size); /* host read */
extern int func_00113A60(HHArchive *tbl, const char *name, int n);
extern void func_00113B58(void);
extern HHOpenFileInfo *func_00113B90(void);
extern int func_001433A8(const char *fmt, ...);
extern void func_0014A910(void);
extern void func_00105160(const char *fmt, ...);
void func_00115BF8(HHOpenFileInfo *pinfo);
HHArcEntry *func_00114000(int id);
HHArcEntry *func_00115078(int arc, int id);
void hhFileClose(int fh);
int hhFileSizeGet(int fh);
void func_00115B18(void);
void func_00115B28(void);
int func_00114C88(const char *name, int key);
void func_00114050(char *dst, const char *src);
HHArcEntry *func_00113FB0(const char *name);

void func_00113BD8(HHOpenFileInfo *pinfo)
{
#line 286
    ASSERT(pinfo->size != -1 && "hhFileClose:無効なファイルハンドルが渡されました");
    pinfo->size = -1;
}

/* Inflate an archive or host stream (unpacked size, then data) into a new buffer. */
void func_00113C30(HHOpenFileInfo *pinfo, int *src)
{
    pinfo->zipflg = 1;
    pinfo->size = *src;
    pinfo->buf = func_0014A420(pinfo->size);
    if (pinfo->buf == NULL)
        func_00115BF8(pinfo);
#line 308
    ASSERT(pinfo->buf!=NULL);
    func_001BD148(pinfo->buf, 0, pinfo->size);
    func_00135D28(src + 1, pinfo->buf);
}

void func_00113CC8(HHOpenFileInfo *pinfo)
{
    func_0014A530(pinfo->buf);
}

void func_00113CE0(HHOpenFileInfo *pinfo, const char *name, int size)
{
    pinfo->size = size;
    pinfo->zipflg = 0;
    pinfo->buf = NULL;
    func_001BE6D8(pinfo->filename, name);
}

void func_00113D08(HHOpenFileInfo *pinfo, char *buf, int size)
{
    pinfo->buf = buf;
    pinfo->size = size;
    pinfo->zipflg = 0;
}

int func_00113D18(int id)
{
    HHArcEntry *e = func_00114000(id);
    int size = -1;

    if (e != NULL)
        size = *(int *)HHARC_DATA(e);
    return size;
}

#ifdef NON_MATCHING /* the original's dot search is not strength-reduced (indexes name+i each pass); mine walks a pointer */
/* Is the extension compressed (first letter z)? */
int func_00113D48(const char *name)
{
    int i;

    for (i = 0; name[i] != 0; i++) {
        if (name[i] == '.') {
            if (name[i + 1] == 'z' || name[i + 1] == 'Z')
                return 1;
            break;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhfile", func_00113D48);
#endif

#ifdef NON_MATCHING /* same unreduced index loop as func_00113D48 */
/* The compressed name: the extension's first letter becomes z. */
void func_00113DC0(char *dst, const char *src)
{
    int i;

    func_001BE6D8(dst, src);
    for (i = 0; dst[i] != 0; i++) {
        if (dst[i] == '.') {
            i++;
            if (dst[i] == 0)
                dst[i + 1] = 0;
            dst[i] = 'z';
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhfile", func_00113DC0);
#endif

/* Lower-case copy. The table pointer assignment inside the test keeps the lookup's lui in
 * the loop (permuter). */
void func_00113E40(char *dst, const char *src)
{
    unsigned char *ctype;
    int d;

    while (*src != 0) {
        char c = *src++;

        d = ((ctype = D_00215281)[c] & 1) ? c + 0x20 : c;
        *dst++ = d;
    }
    *dst = 0;
}

HHArcEntry *func_00113E98(int arc, const char *name)
{
    int name83[4];
    char lower[64];
    HHArchive *har;
    const char *key;
    int *ofs;
    int i;

    func_00113E40(lower, name);
    func_00114050((char *)name83, lower);
    har = D_0032F958[arc];
    if (har == NULL)
        return NULL;
    key = (har->flags & 4) ? lower : name;
    if (har->flags & 1) {
        ofs = har->ofs;
        if (har->flags & 2) {
            i = func_00113A60(har, key, har->count);
            if (i >= 0) {
                ofs += i;
                return (HHArcEntry *)((char *)har + *ofs);
            }
        } else {
            for (i = 0; i < har->count; i++) {
                HHArcEntry *e = (HHArcEntry *)((char *)har + *ofs++);

                if (e->name[0] == name83[0] && e->name[1] == name83[1] && e->name[2] == name83[2])
                    return e;
            }
        }
    }
    return NULL;
}

HHArcEntry *func_00113FB0(const char *name)
{
    HHArcEntry *e;
    int i;

    i = 0;
    do {
        e = func_00113E98(i++, name);
        if (e != NULL)
            break;
    } while (i < 64);
    return e;
}

HHArcEntry *func_00114000(int id)
{
    HHArcEntry *e;
    int i;

    i = 0;
    do {
        e = func_00115078(i++, id);
        if (e != NULL)
            break;
    } while (i < 64);
    return e;
}

#ifdef NON_MATCHING /* 8.3 name copy: loop shapes differ */
/* Blank-padded 8.3 name; the extension keeps its dot. */
void func_00114050(char *dst, const char *src)
{
    int i;

    for (i = 0; *src != '.' && *src != 0 && i < 8; i++)
        dst[i] = *src++;
    for (; i < 8; i++)
        dst[i] = ' ';
    for (i = 8; *src != 0 && i < 12; i++)
        dst[i] = *src++;
    for (; i < 12; i++)
        dst[i] = ' ';
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhfile", func_00114050);
#endif

/* A host path (has a slash)? */
int func_00114158(const char *name)
{
    int i;

    for (i = 0; name[i] != 0; i++) {
        if (name[i] == '\\' || name[i] == '/')
            return 1;
    }
    return 0;
}


int hhFileSizeGet(int fh)
{
    HHOpenFileInfo *pinfo = &D_0032F418[fh];

#line 647
    HH_ASSERTMSG(pinfo->size != OPEN_FILE_INFO_UNUSED, ("無効なファイルハンドル%dが渡されました", fh));
    return pinfo->size;
}



void hhFileReadByName(const char *name, void *dst, int ofs, int size)
{
    HHArcEntry *fi;
    char *data;

    if (func_00114158(name)) {
        func_00147058(name, dst, ofs, size);
        return;
    }
    fi = func_00113FB0(name);
#line 674
    HH_ASSERTMSG(fi != NULL, ("指定したファイル(%s)が見つかりません", name));
    data = HHARC_DATA(fi);
    func_001BCF94(dst, data + ofs, size);
}

void hhFileReadByID(int id, void *dst, int ofs, int size)
{
    HHArcEntry *fi = func_00114000(id);
    char *data;

#line 698
    HH_ASSERTMSG(fi != NULL, ("指定したファイルID=%xが見つかりません", id));
    data = HHARC_DATA(fi);
    func_001BCF94(dst, data + ofs, size);
}

#ifdef NON_MATCHING /* registers only (v0/v1 for fh*0x54, s1 copy of size) */
int func_001143F0(int fh, void *dst, int size)
{
    HHOpenFileInfo *pinfo = &D_0032F418[fh];

    if (size == 0)
        size = pinfo->size - pinfo->ofs;
    else if (size + pinfo->ofs > pinfo->size)
        size = pinfo->size - pinfo->ofs;
    if (pinfo->buf != NULL)
        func_001BCF94(dst, pinfo->buf + pinfo->ofs, size);
    else if (size == pinfo->size)
        func_00146FA8(pinfo->filename, dst);
    else
        func_00147058(pinfo->filename, dst, pinfo->ofs, size);
    pinfo->ofs += size;
    return size;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhfile", func_001143F0);
#endif



int hhFileOpenFile(HHOpenFileInfo *pinfo, const char *path)
{
    char name[64];
    int size;
    char *buf;

    func_001BE6D8(name, path);
    size = func_00146D40(name);
    if (size == -1) {
        func_00113DC0(name, path);
        size = func_00146D40(name);
        if (size == -1)
            return -1;
    }
    if (func_00113D48(name)) {
        buf = func_0014A420(size);
#line 784
        HH_ASSERTMSG(buf != NULL, ("メモリが確保できません"));
        func_00146FA8(path, buf);
        func_00113C30(pinfo, (int *)buf);
        func_0014A530(buf);
    } else {
        func_00113CE0(pinfo, name, size);
    }
    return 0;
}

int func_001145E8(HHOpenFileInfo *pinfo, const char *path)
{
    char name[64];
    HHArcEntry *e;

    func_001BE6D8(name, path);
    e = func_00113FB0(name);
    if (e == NULL) {
        func_00113DC0(name, path);
        e = func_00113FB0(name);
        if (e == NULL)
            return -1;
    }
    if (e->id & HHFILE_ZIPID)
        func_00113C30(pinfo, (int *)HHARC_DATA(e));
    else
        func_00113D08(pinfo, HHARC_DATA(e), e->size);
    return 0;
}

int func_00114680(const char *name)
{
    HHOpenFileInfo *pinfo = func_00113B90();
    int ret;

    if (pinfo == NULL)
        return -1;
    pinfo->ofs = 0;
    if (func_00114158(name))
        ret = hhFileOpenFile(pinfo, name);
    else
        ret = func_001145E8(pinfo, name);
    if (ret < 0) {
        func_00113BD8(pinfo);
        return -1;
    }
    return pinfo->index;
}

int func_00114700(int id)
{
    HHOpenFileInfo *pinfo = func_00113B90();
    HHArcEntry *e;

    if (pinfo == NULL)
        return -1;
    pinfo->ofs = 0;
    e = func_00114000(id);
    if (e != NULL) {
        if (id & HHFILE_ZIPID)
            func_00113C30(pinfo, (int *)HHARC_DATA(e));
        else
            func_00113D08(pinfo, HHARC_DATA(e), e->size);
        return pinfo->index;
    }
    e = func_00114000(id | HHFILE_ZIPID);
    if (e != NULL) {
        func_00113C30(pinfo, (int *)HHARC_DATA(e));
        return pinfo->index;
    }
    func_00113BD8(pinfo);
    return -1;
}


void hhFileLoadByName(const char *name, void *dst)
{
    int filehandle = func_00114680(name);

#line 933
    HH_ASSERTMSG(filehandle >= 0, ("指定したファイル%sが見つかりません", name));
    func_001143F0(filehandle, dst, hhFileSizeGet(filehandle));
    hhFileClose(filehandle);
}

void hhFileLoadByID(int id, void *dst)
{
    int fh = func_00114700(id);

#line 955
    HH_ASSERTMSG(fh != -1, ("指定したファイルID=%xが見つかりません", id));
    func_001143F0(fh, dst, 0);
    hhFileClose(fh);
}

void func_00114900(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_0032F958[i] = NULL;
        D_00330A58[i] = 0;
    }
    func_00113B58();
    func_00115B18();
}

void func_00114958(void) {
}

int func_00114960(void)
{
    return -1;
}

void func_00114968(void)
{
    func_00115B28();
}

void hhFileClose(int fh)
{
    HHOpenFileInfo *pinfo = &D_0032F418[fh];

#line 1025
    HH_ASSERTMSG(pinfo->size != OPEN_FILE_INFO_UNUSED, ("無効なファイルハンドル%dが渡されました", fh));
    if (pinfo->zipflg == 1)
        func_00113CC8(pinfo);
    func_00113BD8(pinfo);
}

int func_00114A30(const char *name)
{
    HHArcEntry *e;
    int size = -1;

    if (func_00114158(name)) {
        size = func_00146D40(name);
        if (size == -1)
            func_00105160("NOT found the file<%s>\n", name);
    } else {
        e = func_00113FB0(name);
        if (e != NULL) {
            if (e->id & HHFILE_ZIPID) {
                size = func_00113D18(e->id);
                if (size == -1)
                    func_00105160("NOT found the file<%s>\n", name);
            } else
                size = e->size;
        }
    }
    return size;
}

int func_00114AF0(int id)
{
    HHArcEntry *e = func_00114000(id);
    int size;

    if (e == NULL)
        size = func_00113D18(id | HHFILE_ZIPID);
    else
        size = e->size;
    return size;
}

int hhFileSeek(int fh, int ofs, int whence)
{
    HHOpenFileInfo *pinfo = &D_0032F418[fh];

#line 1103
    HH_ASSERTMSG(pinfo->size != OPEN_FILE_INFO_UNUSED, ("無効なファイルハンドル%dが渡されました", fh));
    switch (whence) {
    case 0:
        pinfo->ofs = ofs;
        break;
    case 1:
        pinfo->ofs += ofs;
        break;
    case 2:
        pinfo->ofs = pinfo->size - ofs;
        break;
    }
    return pinfo->ofs;
}

int func_00114C30(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        if (D_0032F958[i] == NULL)
            return i;
    }
    return -1;
}

int hhFileArchiveLoad(const char *name)
{
    return func_00114C88(name, 0);
}

#ifdef NON_MATCHING /* registers only (i, the name pointer and buf) */
/* Load an archive (decrypting it when key != 0); an archive already loaded gains a reference. */
int func_00114C88(const char *name, int key)
{
    int size;
    char *buf;
    int i;

    func_00105160("ReadArchive=%s\n", name);
    size = func_00146D40(name);
#line 1171
    HHFILE_ASSERTMSG(size != -1, "hhFileArchiveLoad", ("%s is not exist.\n", name));
    for (i = 0; i < 64; i++) {
        if (D_0032F958[i] != NULL && func_001BEBB0(name, D_0032FA58[i], 64) == 0) {
            D_00330A58[i]++;
            return i;
        }
    }
    buf = func_0014A420(size);
#line 1184
    HHFILE_ASSERTMSG(buf != NULL, "hhFileArchiveLoad", ("メモリが確保できません"));
    func_00146FA8(name, buf);
    if (key != 0)
        func_00142CC8(buf, size, key);
    i = func_00114C30();
    if (i < 0) {
#line 1195
        ASSERT(0 && "hhFileArchiveLoad:アーカイブの読み込み上限数を越えました");
        return -1;
    }
    func_001433A8("Archive '%s' is loaded as ID %d\n", name, i);
    D_0032F958[i] = (HHArchive *)buf;
    D_00330A58[i] = 1;
    func_001BED68(D_0032FA58[i], name, 64);
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhfile", func_00114C88);
#endif

/* Register an archive already in memory. */
int hhFileArchiveSet(HHArchive *har)
{
    int i;

    for (i = 0; i < 64; i++) {
        if (D_0032F958[i] == NULL) {
            D_0032F958[i] = har;
            D_0032FA58[i][0] = 0;
            D_00330A58[i] = 1;
            return i;
        }
    }
#line 1234
    HH_ASSERTMSG_STMT(FALSE, ("アーカイブの読み込み上限数を越えました"));
    return -1;
}

void func_00114F88(int arc)
{
    if (--D_00330A58[arc] <= 0) {
        func_0014A530(D_0032F958[arc]);
        D_0032F958[arc] = NULL;
        func_00105160("archive unload ID:%d\n", arc);
    }
}

unsigned short func_00115010(int arc)
{
    HHArchive *har = D_0032F958[arc];
    unsigned short n = 0;

    if (har != NULL)
        n = har->count;
    return n;
}

int func_00115038(int arc, int id)
{
    return func_00115078(arc, id) != NULL;
}

int func_00115058(int arc, const char *name)
{
    return func_00113E98(arc, name) != NULL;
}

HHArcEntry *func_00115078(int arc, int id)
{
    HHArchive *har = D_0032F958[arc];
    int *ofs;
    int i;

    if (har == NULL)
        return NULL;
    ofs = har->ofs;
    for (i = 0; i < har->count; i++) {
        HHArcEntry *e = (HHArcEntry *)((char *)har + *ofs++);

        if (e->id == id)
            return e;
    }
    return NULL;
}

int func_001150E8(int arc, int *ids)
{
    return func_00115100(arc, ids, 0);
}

/* List an archive's IDs, all or of one type (the top byte). */
int func_00115100(int arc, int *ids, int type)
{
    HHArchive *har = D_0032F958[arc];
    int *start = ids;
    int *ofs;
    int i;

    if (har == NULL)
        return 0;
    ofs = har->ofs;
    for (i = 0; i < har->count; i++) {
        HHArcEntry *e = (HHArcEntry *)((char *)har + *ofs++);

        if (type == 0 || (e->id & 0x7F000000) == type)
            *ids++ = e->id;
    }
    return ids - start;
}

/* Open a memory buffer as a file. */
int func_00115188(char *buf, int size)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (D_0032F418[i].size == -1) {
            D_0032F418[i].buf = buf;
            D_0032F418[i].size = size;
            D_0032F418[i].ofs = 0;
            D_0032F418[i].zipflg = 0;
            return i;
        }
    }
    return -1;
}

#ifdef NON_MATCHING /* the hash-slot loop is unrotated in the original and the registers differ */
/* The name of the file with this ID, from the hash table's long names if there is one. */
void func_001151E0(int id, char *dst, int max)
{
    HHArchive **pp = D_0032F958;
    HHArchive *har;
    HHArcEntry *e;
    unsigned short idx = 0;
    int i, j;

    *dst = 0;
    id &= 0x7FFFFFFF;
    for (i = 0; i < 64; i++, pp++) {
        har = *pp;
        e = NULL;
        if (har != NULL) {
            int *ofs = har->ofs;

            for (j = 0; j < har->count; j++) {
                HHArcEntry *t = (HHArcEntry *)((char *)har + *ofs);

                if ((t->id & 0x7FFFFFFF) == id) {
                    e = t;
                    idx = j;
                    break;
                }
                ofs++;
            }
        }
        if (e != NULL) {
            har = *pp;
            if (har->flags & 1) {
                if (har->flags & 2) {
                    char *p = (char *)har + 8;
                    HHDbgHash *sl = (HHDbgHash *)(p + har->count * 4);
                    int n = func_001139F0(har->count);
                    unsigned char *strs = (unsigned char *)(sl + n);

                    for (j = 0; j < n; j++, sl++) {
                        unsigned char *s = strs + sl->off;

                        if (idx == (s[0] | (s[1] << 8)) && s[4] != 0) {
                            func_001BED68(dst, (char *)s + 4, max);
                            return;
                        }
                    }
                } else {
                    func_001BED68(dst, (char *)e->name, 12);
                }
            }
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhfile", func_001151E0);
#endif

#ifdef NON_MATCHING /* the archive lookup is laid out after the name hash in the original */
/* A file's ID: its archive ID, or one made from the first four letters of its base name. */
int func_00115370(const char *name)
{
    HHArcEntry *e;
    const char *p;
    int id;
    int n;

    if (func_00114158(name) || (e = func_00113FB0(name)) == NULL) {
        p = func_001BEF28(name, '/');
        if (p == NULL)
            p = func_001BEF28(name, '\\');
        id = 0;
        if (p != NULL)
            name = p + 1;
        p = name;
        n = func_001BE7EC(p);
        if (n > 4)
            n = 4;
        do {
            n--;
            id = (id << 8) + ((unsigned char *)p)[n];
        } while (n >= 0);
        id = (id & 0xFFFFFF) | 0x16000000;
    } else {
        id = e->id;
    }
    return id;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhfile", func_00115370);
#endif


HHFileMem *hhFileSearchFILEMEM(void *pmem)
{
    HHFileMem *pcur = D_002A8FD8;

    for (;;) {
#line 1562
        HH_ASSERTMSG(pcur != NULL, ("Not found in chain %08x\n", pmem));
        if (pcur->pmem == pmem)
            break;
        pcur = pcur->next;
    }
    return pcur;
}

void func_00115518(HHFileMem *pfilemem)
{
    pfilemem->next = D_002A8FD8;
    D_002A8FD8 = pfilemem;
}


void hhFileMemUnlinkChain(HHFileMem *pfilemem)
{
    HHFileMem *pcur = D_002A8FD8;

    if (pcur == pfilemem) {
        D_002A8FD8 = pfilemem->next;
    } else {
        for (;;) {
#line 1601
            HH_ASSERTMSG(pcur != NULL, ("Not found in chain %08x\n", pfilemem));
            if (pcur->next == pfilemem)
                break;
            pcur = pcur->next;
        }
        pcur->next = pfilemem->next;
    }
    pfilemem->next = NULL;
}

HHFileMem *hhFileMemCreate(void)
{
    HHFileMem *pfile = func_0014A420(sizeof(HHFileMem));

#line 1623
    HH_ASSERTMSG(pfile != NULL, ("メモリが確保できません"));
    func_001BD148(pfile, 0, sizeof(HHFileMem));
    func_00115518(pfile);
    return pfile;
}

void func_001156B0(HHFileMem *pfilemem)
{
    hhFileMemUnlinkChain(pfilemem);
    func_0014A530(pfilemem);
}


void hhFileMemLoadMallocByID(HHFileMem *pfilemem, int id)
{
    pfilemem->malloced = 1;
    pfilemem->size = func_00114AF0(id);
    pfilemem->pmem = func_0014A420(pfilemem->size);
#line 1658
    HH_ASSERTMSG(pfilemem->pmem != NULL, ("メモリが確保できません"));
    hhFileLoadByID(id, pfilemem->pmem);
}

void hhFileMemLoadMallocByName(HHFileMem *pfilemem, const char *name)
{
    pfilemem->malloced = 1;
    pfilemem->pmem = func_0014A420(func_00114A30(name));
#line 1677
    HH_ASSERTMSG(pfilemem->pmem != NULL, ("メモリが確保できません"));
    hhFileLoadByName(name, pfilemem->pmem);
}

void func_00115818(HHFileMem *pfilemem)
{
    func_0014A530(pfilemem->pmem);
    pfilemem->pmem = NULL;
}

void func_00115848(HHFileMem *pfilemem, void *pmem, int size)
{
    pfilemem->size = size;
    pfilemem->pmem = pmem;
    pfilemem->malloced = 0;
}

void func_00115858(HHFileMem *pfilemem)
{
    pfilemem->pmem = NULL;
}

void *func_00115860(int id) /* hhFileMeMOpenByID */
{
    HHFileMem *pfile = hhFileMemCreate();
    HHArcEntry *e = func_00114000(id);

    if (e != NULL) {
        if (id & HHFILE_ZIPID)
            hhFileMemLoadMallocByID(pfile, id);
        else
            func_00115848(pfile, HHARC_DATA(e), e->size);
        return pfile->pmem;
    }
    if (func_00114000(id | HHFILE_ZIPID) != NULL) {
        hhFileMemLoadMallocByID(pfile, id);
        return pfile->pmem;
    }
    func_001156B0(pfile);
#line 1757
    HHFILE_ASSERTMSG_STMT(0, "hhFileMeMOpenByID", ("file<%d> not found", id));
    return NULL;
}




void *hhFileMeMOpenByName(const char *name)
{
    HHFileMem *pfile = hhFileMemCreate();
    HHArcEntry *e;

    if (func_00114158(name)) {
        hhFileMemLoadMallocByName(pfile, name);
        return pfile->pmem;
    }
    e = func_00113FB0(name);
    if (e != NULL) {
        func_00115848(pfile, HHARC_DATA(e), e->size);
        return pfile->pmem;
    }
    func_001156B0(pfile);
#line 1791
    HH_ASSERTMSG_STMT(0, ("file<%s> not found", name));
    return NULL;
}

void func_00115A18(void *pmem)
{
    HHFileMem *pfilemem = hhFileSearchFILEMEM(pmem);

    switch (pfilemem->malloced) {
    case 0:
    default:
        func_00115858(pfilemem);
        break;
    case 1:
        func_00115818(pfilemem);
        break;
    }
    func_001156B0(pfilemem);
}

void *func_00115A78(int id)
{
    HHArcEntry *e = func_00114000(id);

    if (e != NULL)
        return HHARC_DATA(e);
#line 1839
    HHFILE_ASSERTMSG_STMT(0, "hhFileMeMOpenByID", ("file<%d> not found", id));
    return NULL;
}

int func_00115AF8(void *pmem)
{
    return hhFileSearchFILEMEM(pmem)->size;
}

void func_00115B18(void)
{
    D_002A8FD8 = NULL;
}

void func_00115B28(void)
{
    while (D_002A8FD8 != NULL)
        func_00115A18(D_002A8FD8);
}


int hhFileArchiveIDGetByName(int arc, const char *name)
{
    HHArcEntry *e = func_00113E98(arc, name);

    if (e != NULL)
        return e->id;
#line 1897
    HH_ASSERTMSG_STMT(0, ("file<%s> not found", name));
    return -1;
}

void func_00115BF8(HHOpenFileInfo *pinfo)
{
    func_001433A8("OpenFileInfo(%p)-------\n", pinfo);
    func_001433A8("index   :%d\n", pinfo->index);
    func_001433A8("ofs     :$%x\n", pinfo->ofs);
    func_001433A8("size    :$%x\n", pinfo->size);
    func_001433A8("zipflg  :%d\n", pinfo->zipflg);
    func_001433A8("buf     :%p\n", pinfo->buf);
    func_001433A8("filename:%s\n", pinfo->filename);
    func_0014A910();
}

/* hhfont's font set (hhfont.c), freed here three calls after its release. */
typedef struct HHFontSetF {
    void *fchar;                /* +0x00 */
    void *tex[2];               /* +0x04 */
    int aC[2];
    int i14;
    int nchar;
    void *chardata;
    void *info;                 /* +0x20 */
    int age;                    /* +0x24 */
    int count;
    void *glyphs;               /* +0x2C */
} HHFontSetF;
extern void hhMemFreePtr(void *pp);
extern void func_00130728(void *tex);                           /* texture release */
extern void func_001166A0(HHFontSetF *font);                   /* glyph images release */
extern void func_001172A0(void *self);                          /* font object end */

void func_00115C88(void *self, HHFontSetF *font)
{
    int i;

    if (++font->age < 3)
        return;
    if (font->fchar)
        hhMemFreePtr(&font->fchar);
    if (font->info)
        hhMemFreePtr(&font->info);
    for (i = 0; i < 2; i++) {
        if (font->tex[i])
            func_00130728(font->tex[i]);
    }
    if (font->glyphs) {
        func_001166A0(font);
        hhMemFreePtr(&font->glyphs);
    }
    func_0014A530(font);
    func_001172A0(self);
}
