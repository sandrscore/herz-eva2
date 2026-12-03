#include "common.h"

#include "game_assert.h"

/* Memory card access through libmc: each call starts the command on the current port and
 * slot, then waits for it unless the mode is asynchronous (1). */
typedef struct MemCard {
    int port;                       /* +0x00 */
    int slot;                       /* +0x04 */
    int mode;                       /* +0x08 0: wait, 1: no wait, 2: wait and run tasks */
    int file;                       /* +0x0C open descriptor or -1 */
    int func;                       /* +0x10 command in progress (sceMcFunc number) */
} MemCard;

extern MemCard D_002C9850;
#define my D_002C9850

extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void hhTaskTrans(void);
extern int func_001AD9B0(void);                                 /* sceMcInit */
extern int func_001ADCB8(int port);
extern int func_001AE3D0(int mode, int *cmd, int *result);      /* sceMcSync */
extern int func_001AE8C8(int port, int slot, const char *dir, char *cur);   /* sceMcChdir */
extern int func_001ADEE0(int fd);                               /* sceMcClose */
extern int func_001AEAD8(int port, int slot, const char *name); /* sceMcDelete */
extern int func_001AEBF0(int fd);                               /* sceMcFlush */
extern int func_001AEA08(int port, int slot);                   /* sceMcFormat */
extern int func_001AE6F8(int port, int slot, const char *name, unsigned mode, int maxent, void *table); /* sceMcGetDir */
extern int func_001AF098(int port, int slot, const char *path); /* sceMcGetEntSpace */
extern int func_001AE508(int port, int slot, int *type, int *free, int *format); /* sceMcGetInfo */
extern int func_001ADEA8(int port, int slot, const char *name); /* sceMcMkdir */
extern int func_001ADD80(int port, int slot, const char *name, int mode);   /* sceMcOpen */
extern int func_001AE100(int fd, void *buf, int size);          /* sceMcRead */
extern int func_001AEE70(int port, int slot, const char *name, const char *newname); /* sceMcRename */
extern int func_001ADF98(int fd, int offset, int origin);       /* sceMcSeek */
extern int func_001AECA8(int port, int slot, const char *name, const void *info, unsigned valid); /* sceMcSetFileInfo */
extern int func_001AEFC8(int port, int slot);                   /* sceMcUnformat */
extern int func_001AE218(int fd, const void *buf, int size);    /* sceMcWrite */

/* Port, slot and mode. */
int func_00140B10(void)
{
    return my.port;
}

void func_00140B20(int port)
{
    my.port = port;
}

int func_00140B30(void)
{
    return my.slot;
}

void func_00140B40(int slot)
{
    my.slot = slot;
}

int func_00140B50(void)
{
    return my.mode;
}

void func_00140B60(int mode)
{
    my.mode = mode;
}

void func_00140B70(void)
{
    int ret;

    func_001BD148(&my, 0, sizeof(my));
    my.file = -1;
    ret = func_001AD9B0();
#line 150
    ASSERT(ret==0);
}

void func_00140BD8(void) {
}



/* Wait for the command per the mode; returns sceMcSync's state (1: done, -1: none). */
int func_00140BE0(int *result)
{
    int cmd;
    int ret = -1;

    if (my.mode == 0)
        ret = func_001AE3D0(0, &cmd, result);
    if (my.mode == 1)
        ret = func_001AE3D0(1, &cmd, result);
    if (my.mode == 2) {
        for (;;) {
            ret = func_001AE3D0(1, &cmd, result);
            if (ret == -1)
                break;
            if (ret == 1) {
#line 203
                ASSERT(cmd==my.func);
                break;
            }
            hhTaskTrans();
        }
    }
    return ret;
}

int func_00140CF0(const char *dir, char *cur)
{
    int result;
    int ret;

    ret = func_001AE8C8(my.port, my.slot, dir, cur);
#line 232
    ASSERT(ret==0);
    my.func = 0xC;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}

int func_00140D80(void)
{
    int result;
    int ret;

#line 258
    ASSERT(my.file>=0);
    ret = func_001ADEE0(my.file);
#line 260
    ASSERT(ret==0);
    my.func = 3;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}

int func_00140E20(const char *name)
{
    int result;
    int ret;

    ret = func_001AEAD8(my.port, my.slot, name);
#line 287
    ASSERT(ret==0);
    my.func = 0xF;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}

int func_00140EA8(void)
{
    int result;
    int ret;

#line 313
    ASSERT(my.file>=0);
    ret = func_001AEBF0(my.file);
#line 315
    ASSERT(ret==0);
    my.func = 0xA;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}

int func_00140F48(void)
{
    int result;
    int ret;

    ret = func_001AEA08(my.port, my.slot);
#line 342
    ASSERT(ret==0);
    my.func = 0x10;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}

int func_00140FD0(const char *name, unsigned mode, int maxent, void *table)
{
    int result;
    int ret;

    ret = func_001AE6F8(my.port, my.slot, name, mode, maxent, table);
#line 372
    ASSERT(ret==0);
    my.func = 0xD;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}

int func_00141068(const char *path)
{
    int result;
    int ret;

    ret = func_001AF098(my.port, my.slot, path);
#line 399
    ASSERT(ret==0);
    my.func = 0x12;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}


#ifdef NON_MATCHING /* registers and branch layout of the retry path; the original also loads the second result after the message */
/* Get the card info; a failed wait is retried once. */
int func_001410F0(int *type, int *free, int *format)
{
    int result, result2;
    int ret;

    ret = func_001AE508(my.port, my.slot, type, free, format);
#line 428
    ASSERT(ret==0);
    my.func = 1;
    if (my.mode != 1) {
        func_00140BE0(&result);
        ret = result;
        if (ret < 0) {
            ret = func_001AE508(my.port, my.slot, type, free, format);
#line 439
            ASSERT(ret==0);
            func_00140BE0(&result2);
            func_001433A8("MemoryCardGetInfo: retry(%d->%d)\n", result, result2);
            ret = result;
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/memcard", func_001410F0);
#endif

int func_001411F8(void)
{
    return func_001ADCB8(my.port);
}

int func_00141218(const char *name)
{
    int result;
    int ret;

    ret = func_001ADEA8(my.port, my.slot, name);
#line 485
    ASSERT(ret==0);
    my.func = 0xB;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}

int func_001412A0(const char *name, int mode)
{
    int result;
    int ret;

    ret = func_001ADD80(my.port, my.slot, name, mode);
#line 513
    ASSERT(ret==0);
    my.func = 2;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    my.file = result;
    return result;
}

int func_00141330(void *buf, int size)
{
    int result;
    int ret;

#line 541
    ASSERT(my.file>=0);
    ret = func_001AE100(my.file, buf, size);
#line 543
    ASSERT(ret==0);
    my.func = 5;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}

int func_001413E8(const char *name, const char *newname)
{
    int result;
    int ret;

    ret = func_001AEE70(my.port, my.slot, name, newname);
#line 571
    ASSERT(ret==0);
    my.func = 0x13;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}

int func_00141478(int offset, int origin)
{
    int result;
    int ret;

#line 598
    ASSERT(my.file>=0);
    ret = func_001ADF98(my.file, offset, origin);
#line 600
    ASSERT(ret==0);
    my.func = 4;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}

int func_00141530(const char *name, const void *info, unsigned valid)
{
    int result;
    int ret;

    ret = func_001AECA8(my.port, my.slot, name, info, valid);
#line 629
    ASSERT(ret==0);
    my.func = 0xE;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}

int func_001415C0(void)
{
    int result;
    int ret;

    ret = func_001AEFC8(my.port, my.slot);
#line 656
    ASSERT(ret==0);
    my.func = 0x11;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}

int func_00141648(const void *buf, int size)
{
    int result;
    int ret;

#line 683
    ASSERT(my.file>=0);
    ret = func_001AE218(my.file, buf, size);
#line 685
    ASSERT(ret==0);
    my.func = 6;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}
