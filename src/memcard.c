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
extern int sceMcInit(void);                                 /* sceMcInit */
extern int func_001ADCB8(int port);
extern int sceMcSync(int mode, int *cmd, int *result);      /* sceMcSync */
extern int sceMcChdir(int port, int slot, const char *dir, char *cur);   /* sceMcChdir */
extern int sceMcClose(int fd);                               /* sceMcClose */
extern int sceMcDelete(int port, int slot, const char *name); /* sceMcDelete */
extern int sceMcFlush(int fd);                               /* sceMcFlush */
extern int sceMcFormat(int port, int slot);                   /* sceMcFormat */
extern int sceMcGetDir(int port, int slot, const char *name, unsigned mode, int maxent, void *table); /* sceMcGetDir */
extern int sceMcGetEntSpace(int port, int slot, const char *path); /* sceMcGetEntSpace */
extern int sceMcGetInfo(int port, int slot, int *type, int *free, int *format); /* sceMcGetInfo */
extern int sceMcMkdir(int port, int slot, const char *name); /* sceMcMkdir */
extern int sceMcOpen(int port, int slot, const char *name, int mode);   /* sceMcOpen */
extern int sceMcRead(int fd, void *buf, int size);          /* sceMcRead */
extern int sceMcRename(int port, int slot, const char *name, const char *newname); /* sceMcRename */
extern int sceMcSeek(int fd, int offset, int origin);       /* sceMcSeek */
extern int sceMcSetFileInfo(int port, int slot, const char *name, const void *info, unsigned valid); /* sceMcSetFileInfo */
extern int sceMcUnformat(int port, int slot);                   /* sceMcUnformat */
extern int sceMcWrite(int fd, const void *buf, int size);    /* sceMcWrite */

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
    ret = sceMcInit();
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
        ret = sceMcSync(0, &cmd, result);
    if (my.mode == 1)
        ret = sceMcSync(1, &cmd, result);
    if (my.mode == 2) {
        for (;;) {
            ret = sceMcSync(1, &cmd, result);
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

    ret = sceMcChdir(my.port, my.slot, dir, cur);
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
    ret = sceMcClose(my.file);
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

    ret = sceMcDelete(my.port, my.slot, name);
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
    ret = sceMcFlush(my.file);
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

    ret = sceMcFormat(my.port, my.slot);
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

    ret = sceMcGetDir(my.port, my.slot, name, mode, maxent, table);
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

    ret = sceMcGetEntSpace(my.port, my.slot, path);
#line 399
    ASSERT(ret==0);
    my.func = 0x12;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}


/* Get the card info; a failed wait is retried once. */
/* Both GetInfo assertions set up the two strings before the line number. */
#ifdef __R5900__
#define MC_INFO_ASSERT(e) do { \
    if (!(e)) { \
        const char *file = __FILE__; \
        const char *expr = #e; \
        __asm__ volatile ("" : "+r"(file), "+r"(expr)); \
        func_001051D0(file, __LINE__, expr); \
    } \
} while (0)
#else
#define MC_INFO_ASSERT(e) ASSERT(e)
#endif

int func_001410F0(int *type, int *free, int *format)
{
    int result, result2;
#ifdef __R5900__
    register int ret __asm__("$17");
#else
    int ret;
#endif
    int cmd;

    ret = sceMcGetInfo(my.port, my.slot, type, free, format);
#line 428
    MC_INFO_ASSERT(ret==0);
    cmd = 1;
#ifdef __R5900__
    __asm__("" : "+r"(ret));
#endif
    my.func = cmd;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    if (result >= 0)
        goto finish;

#ifdef __R5900__
    __asm__("");
#endif
    ret = sceMcGetInfo(my.port, my.slot, type, free, format);
#line 439
    MC_INFO_ASSERT(ret==0);
    func_00140BE0(&result2);
    func_001433A8("MemoryCardGetInfo: retry(%d->%d)\n", result, result2);
#ifdef __R5900__
    /* The game reloads both results here but returns the first one. */
    __asm__ volatile ("" : : "r"(result2));
#endif
finish:
    return result;
}

#undef MC_INFO_ASSERT

int func_001411F8(void)
{
    return func_001ADCB8(my.port);
}

int func_00141218(const char *name)
{
    int result;
    int ret;

    ret = sceMcMkdir(my.port, my.slot, name);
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

    ret = sceMcOpen(my.port, my.slot, name, mode);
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
    ret = sceMcRead(my.file, buf, size);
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

    ret = sceMcRename(my.port, my.slot, name, newname);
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
    ret = sceMcSeek(my.file, offset, origin);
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

    ret = sceMcSetFileInfo(my.port, my.slot, name, info, valid);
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

    ret = sceMcUnformat(my.port, my.slot);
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
    ret = sceMcWrite(my.file, buf, size);
#line 685
    ASSERT(ret==0);
    my.func = 6;
    if (my.mode == 1)
        return ret;
    func_00140BE0(&result);
    return result;
}
