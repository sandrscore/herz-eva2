#include "common.h"


#ifndef NULL
#define NULL 0
#endif

/* File access by device: 1 the CD, 2 the host, 3 the third loader (debug flag 4). Names
 * that start with "cdrom0:" always use the CD. Also a table of 4 loaded tables whose
 * entries are looked up by key (a random pick among equal keys). */
enum { FS_CD = 1, FS_HOST = 2, FS_ALT = 3 };

typedef struct KeyEnt {
    int key;
    int off;                        /* from the table start */
} KeyEnt;

typedef struct KeyHdr {
    int magic;                      /* +0x0 */
    int count;                      /* +0x4 */
    int off;                        /* +0x8 entries */
} KeyHdr;

typedef struct KeyTbl {
    KeyHdr *data;                   /* +0x000 */
    void *buf;                      /* +0x004 owned buffer or NULL */
    char work[0x244];
} KeyTbl;

extern int D_001D3910;                                          /* debug flags */
extern char D_001D3918[];                                       /* host directory */
extern char D_002CA7D8[0x50];                                   /* path buffer */
extern KeyTbl *D_002CA828[4];
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001BEBB0(const char *a, const char *b, int n);  /* strncmp */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern char *func_001BE6D8(char *dst, const char *src);         /* strcpy */
extern char *func_001BF4C8(char *s);                            /* strupr */
extern void func_00146C70(char *s, char from, char to);
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern int func_0010CC00(int n);                                /* random below n */
extern int func_00107578(const char *name);                     /* CD: size */
extern void func_001075B8(const char *name, void *dst);         /* CD: load */
extern void func_00107680(const char *name, void *dst, int off, int size);  /* CD: read */
extern int func_00108840(const char *name);                     /* host: size */
extern void func_001088D0(const char *name, void *dst);         /* host: load */
extern void func_001089A0(const char *name, void *dst, int off, int size);  /* host: read */
extern int func_00108DB0(const char *name);
extern void func_00108DD0(const char *name, void *dst);
extern void func_00108E08(const char *name, void *dst, int off, int size);
void func_00147338(int i);

int func_00146CC0(const char *name)
{
    if (func_001BEBB0(name, "cdrom0:", 7) == 0)
        return FS_CD;
    if (D_001D3910 & 4)
        return FS_ALT;
    if (D_001D3910 & 2)
        return FS_HOST;
    return FS_CD;
}

void func_00146D18(void)
{
    func_001BD148(D_002CA7D8, 0, sizeof(D_002CA7D8));
}

int func_00146D40(const char *name)
{
    int r;

    switch (func_00146CC0(name)) {
    case FS_ALT:
        r = func_00108DB0(name);
        break;
    case FS_HOST:
        r = func_00108840(name);
        break;
    case FS_CD:
        r = func_00107578(name);
        break;
    default:
        r = -1;
        break;
    }
    return r;
}


char *func_00146DD0(const char *name)
{
    func_001BE248(D_002CA7D8, "\\%s", name);
    func_00146C70(D_002CA7D8, '/', '\\');
    return D_002CA7D8;
}

char *func_00146E20(const char *name)
{
    func_001BE248(D_002CA7D8, "host:%s/%s", D_001D3918, name);
    func_00146C70(D_002CA7D8, '\\', '/');
    return D_002CA7D8;
}

char *func_00146E78(const char *name)
{
    if (func_001BEBB0(name, "cdrom0:", 7) == 0)
        func_001BE6D8(D_002CA7D8, name);
    else
        func_001BE248(D_002CA7D8, "cdrom0:\\%s;1", name);
    func_001BF4C8(D_002CA7D8 + 8);
    func_00146C70(D_002CA7D8, '/', '\\');
    return D_002CA7D8;
}

/* The device path for `name` (mode 0: by name and flags). */
char *func_00146F08(const char *name, int mode)
{
    if (mode == 0)
        mode = func_00146CC0(name);
    switch (mode) {
    case FS_ALT:
        return func_00146DD0(name);
    case FS_HOST:
        return func_00146E20(name);
    case FS_CD:
        return func_00146E78(name);
    }
    return NULL;
}

void func_00146FA8(const char *name, void *dst)
{
    switch (func_00146CC0(name)) {
    case FS_ALT:
        func_00108DD0(name, dst);
        break;
    case FS_HOST:
        func_001088D0(name, dst);
        break;
    case FS_CD:
        do {                    /* the original does not tail-call */
            func_001075B8(name, dst);
        } while (0);
        break;
    }
}

void func_00147058(const char *name, void *dst, int off, int size)
{
    switch (func_00146CC0(name)) {
    case FS_ALT:
        func_00108E08(name, dst, off, size);
        break;
    case FS_HOST:
        func_001089A0(name, dst, off, size);
        break;
    case FS_CD:
        do {                    /* the original does not tail-call */
            func_00107680(name, dst, off, size);
        } while (0);
        break;
    }
}

int func_00147140(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (D_002CA828[i] == NULL)
            return i;
    }
    return -1;
}

void func_00147180(void)
{
    func_001BD148(D_002CA828, 0, sizeof(D_002CA828));
}

void func_001471A8(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (D_002CA828[i] != NULL)
            func_00147338(i);
    }
    func_001BD148(D_002CA828, 0, sizeof(D_002CA828));
}

int func_00147218(KeyHdr *data)
{
    int i;

    i = func_00147140();
    if (i != -1) {
        D_002CA828[i] = func_0014A420(sizeof(KeyTbl));
        func_001BD148(D_002CA828[i], 0, sizeof(KeyTbl));
        D_002CA828[i]->data = data;
        D_002CA828[i]->buf = NULL;
    }
    return i;
}

int func_00147298(const char *name)
{
    int i;
    void *p;

    i = func_00147140();
    if (i != -1) {
        p = func_0014A420(func_00146D40(name));
        func_00146FA8(name, p);
        D_002CA828[i] = func_0014A420(sizeof(KeyTbl));
        func_001BD148(D_002CA828[i], 0, sizeof(KeyTbl));
        D_002CA828[i]->data = p;
        D_002CA828[i]->buf = p;
    }
    return i;
}

void func_00147338(int i)
{
    if (i != -1) {
        if (D_002CA828[i]->buf != NULL)
            func_0014A530(D_002CA828[i]->buf);
        func_0014A530(D_002CA828[i]);
        D_002CA828[i] = NULL;
    }
}

/* The data for `key`: a random one of the consecutive entries with that key. */
char *func_00147398(int i, int key)
{
    KeyHdr *h;
    KeyEnt *e;
    int k, j;

    if (i != -1) {
        h = D_002CA828[i]->data;
        e = (KeyEnt *)((char *)h + h->off);
        for (k = 0; k < h->count; k++) {
            if (key == e[k].key) {
                for (j = k + 1; j < h->count && key == e[j].key; j++)
                    ;
                return (char *)D_002CA828[i]->data + e[k + func_0010CC00(j - k)].off;
            }
        }
    }
    return NULL;
}
