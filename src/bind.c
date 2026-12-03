#include "common.h"

#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

/* bind.c: image archives in the debug image table (unk_204950), loaded from the host
 * file system by name. The header is read first, then the rest of the archive. */
#define EXTENDSIZE 0x40
#define strlen(s) func_001BE7EC(s)

typedef struct ImgHdr {
    int magic;                      /* +0x00 */
    unsigned short type;            /* +0x04 size width */
    unsigned short count;           /* +0x06 entries */
    int align;                      /* +0x08 */
    int size;                       /* +0x0C header size (data starts here) */
} ImgHdr;

typedef struct ImgEnt {
    void *data;                     /* +0x0 */
    ImgHdr *hdr;                    /* +0x4 */
    char *name;                     /* +0x8 */
} ImgEnt;

typedef struct Bind {
    ImgEnt *slot[16];
} Bind;

extern Bind D_002CA798;
extern unsigned int func_001BE7EC(const char *s);               /* strlen */
extern char *func_001BE6D8(char *dst, const char *src);         /* strcpy */
extern void *func_0014A420(int size);                           /* debug alloc */
extern void *func_0014A6B8(void *p, int size);                  /* debug realloc */
extern void func_0014A530(void *p);                             /* debug free */
extern int func_00146780(void);
extern int func_001465A8(int sno, int n);
extern int func_00146628(int sno, int n);
extern int func_00147058(const char *name, void *dst, int offset, int size);  /* host file read */

#define my D_002CA798


void func_001468F0(int sno)
{
    if (sno != -1) {
#line 258
        ASSERT(my.slot[sno]);
        if (my.slot[sno]->data != NULL)
            func_0014A530(my.slot[sno]->data);
        if (my.slot[sno]->name != NULL)
            func_0014A530(my.slot[sno]->name);
        func_0014A530(my.slot[sno]);
        my.slot[sno] = NULL;
    }
}

int func_00146988(int sno, int n)
{
    if (sno != -1)
        return func_001465A8(sno, n);
    return 0;
}

/* Address of entry n. */
char *func_001469B8(int sno, int n)
{
    if (sno != -1)
        return (char *)my.slot[sno]->hdr + func_00146628(sno, n);
    return NULL;
}

#ifdef NON_MATCHING /* scheduling: the original loads the header pointer after the name store (in the call's delay slot) */
int func_00146A10(const char *filename)
{
    int sno;
    int size;
    int rest;
    void *p;

    sno = func_00146780();
    if (sno != -1) {
#line 336
        ASSERT(strlen(filename)<EXTENDSIZE);
        my.slot[sno] = func_0014A420(sizeof(ImgEnt));
        my.slot[sno]->hdr = my.slot[sno]->data = func_0014A420(0x800);
        my.slot[sno]->name = func_0014A420(EXTENDSIZE);
        func_00147058(filename, my.slot[sno]->hdr, 0, 0x800);
        size = my.slot[sno]->hdr->size;
        rest = size - 0x800;
        if (rest > 0) {
            my.slot[sno]->hdr = my.slot[sno]->data = p = func_0014A6B8(my.slot[sno]->data, size);
            func_00147058(filename, (char *)p + 0x800, 0x800, rest);
        }
        func_001BE6D8(my.slot[sno]->name, filename);
    }
    return sno;
}
#else
INCLUDE_ASM("asm/nonmatchings/bind", func_00146A10);
#endif

/* Read entry n from the host into dst. */
void func_00146B30(int sno, int n, void *dst)
{
    char *name;
    int size;

    if (sno != -1) {
#line 377
        ASSERT(my.slot[sno]->name!=NULL);
        name = my.slot[sno]->name;
        size = func_001465A8(sno, n);
        func_00147058(name, dst, func_00146628(sno, n), size);
    }
}

int func_00146C10(int sno, int n)
{
    if (sno != -1)
        return func_00146628(sno, n);
    return 0;
}

int func_00146C40(int sno)
{
    if (sno != -1)
        return my.slot[sno]->hdr->count;
    return 0;
}

/* Replace every `from` in s with `to`. */
void func_00146C70(char *s, char from, char to)
{
    while (*s != 0) {
        if (*s == from)
            *s = to;
        s++;
    }
}
