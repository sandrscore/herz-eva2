#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
/* Host (PC) file reads through the debugger's file server: blocking, and a two-entry asynchronous
 * queue serviced each frame. */
#include "common.h"
#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

#define SCE_RDONLY 0x0001
#define SCE_NOWAIT 0x8000
#define SCE_SEEK_SET 0
#define SCE_SEEK_END 2
#define SCE_FS_EXECUTING 1

/* One asynchronous read: 1 open, 2 wait for the seek, 3 read, 4 wait, 5 close. */
typedef struct PcReq {
    int state;                      /* +0x00 0 idle */
    char name[0x20];                /* +0x04 */
    void *buf;                      /* +0x24 */
    int size;                       /* +0x28 */
    int seek;                       /* +0x2C */
    int fd;                         /* +0x30 */
} PcReq;

extern PcReq D_00231B18[2];
extern PcReq *D_00231B80;                                       /* current request */
extern PcReq *D_00231B84;                                       /* next free request */
extern int D_001D838C;                                          /* reads run asynchronously */

#define PC_QUEUE_END (&D_00231B18[2])

extern void func_00105160(const char *fmt, ...);
extern char *func_001BE6D8(char *dst, const char *src);        /* strcpy */
extern void hhTaskTrans(void);
extern const char *func_00146E20(const char *name);            /* host path */
extern const char *func_00146DD0(const char *name);
extern int func_0019DF00(const char *name, int mode);           /* sceOpen */
extern int func_0019E188(int fd);                               /* sceClose */
extern int func_0019E540(int fd, void *buf, int size);          /* sceRead */
extern int func_0019E308(int fd, int off, int whence);          /* sceLseek */
extern int func_0019EA60(int fd, int cmd, void *arg);           /* sceIoctl */
extern void func_0019A520(int v);
extern void func_001434B0(const char *name);
extern void func_00143520(const char *name, void *buf, int seek, int size);

int func_00108840(const char *name);
void func_00108A70(const char *name, void *buf, int seek, int size);
int func_00108B28(const char *name, void *buff, int seek, int size);
int func_00108BF0(void);

int func_00108840(const char *name)
{
    int fd;
    long size;

    fd = func_0019DF00(func_00146E20(name), SCE_RDONLY);
    if (fd < 0) {
        return -1;
    }
    size = func_0019E308(fd, 0, SCE_SEEK_END);
#line 93
    ASSERT(size>=0);
    func_0019E188(fd);
    return size;
}

void func_001088D0(const char *name, void *buf)
{
    if (D_001D838C != 0) {
        func_00105160("pcfileLoad(%s,%p)\n", name, buf);
        while (func_00108B28(name, buf, 0, func_00108840(name)) == 0) {
            hhTaskTrans();
        }
        while (func_00108BF0() == 0) {
            hhTaskTrans();
        }
        return;
    }
    func_00108A70(name, buf, 0, func_00108840(name));
}

void func_001089A0(const char *name, void *buf, int seek, int size)
{
    if (D_001D838C != 0) {
        while (func_00108B28(name, buf, seek, size) == 0) {
            hhTaskTrans();
        }
        while (func_00108BF0() == 0) {
            hhTaskTrans();
        }
        return;
    }
    func_00108A70(name, buf, seek, size);
}

void func_00108A70(const char *name, void *buf, int seek, int size)
{
    int fd;
    int ret;

    fd = func_0019DF00(func_00146E20(name), SCE_RDONLY);
#line 171
    ASSERT(fd>=0);
    func_0019E308(fd, seek, SCE_SEEK_SET);
    ret = func_0019E540(fd, buf, size);
#line 173
    ASSERT(ret>=0);
    func_0019E188(fd);
}

int func_00108B28(const char *name, void *buff, int seek, int size)
{
    PcReq *next;

#line 198
    ASSERT(buff!=NULL);
    if (D_00231B84->state != 0) {
        return 0;
    }
    D_00231B84->state = 1;
    func_001BE6D8(D_00231B84->name, name);
    D_00231B84->buf = buff;
    D_00231B84->seek = seek;
    D_00231B84->size = size;
    next = D_00231B84 + 1;
    D_00231B84 = next < PC_QUEUE_END ? next : D_00231B18;
    return 1;
}

int func_00108BF0(void)
{
    return D_00231B80->state == 0;
}

void func_00108C08(void)
{
    int stat;
    int fd;
    PcReq *r;
    PcReq *next;

    switch (D_00231B80->state) {
    case 0:
        break;
    case 1:
        fd = func_0019DF00(func_00146E20(D_00231B80->name), SCE_RDONLY | SCE_NOWAIT);
        D_00231B80->fd = fd;
        if (fd < 0) {
            break;
        }
        if (D_00231B80->seek == 0) {
            D_00231B80->state = 3;
            goto read;
        }
        func_0019E308(fd, D_00231B80->seek, SCE_SEEK_SET);
        D_00231B80->state++;
    case 2:
        func_0019EA60(D_00231B80->fd, SCE_FS_EXECUTING, &stat);
        if (stat != 0) {
            break;
        }
        D_00231B80->state++;
    case 3:
    read:
        func_0019E540(D_00231B80->fd, D_00231B80->buf, D_00231B80->size);
        D_00231B80->state++;
        break;
    case 4:
        func_0019EA60(D_00231B80->fd, SCE_FS_EXECUTING, &stat);
        if (stat != 0) {
            break;
        }
        D_00231B80->state++;
    case 5:
        func_0019A520(0);
        stat = func_0019E188(D_00231B80->fd);
        if (stat != D_00231B80->fd) {
            func_00105160("sceClose(%d)error : %d\n", D_00231B80->fd, stat);
            break;
        }
        r = D_00231B80;
        next = r + 1;
        r->state = 0;
        D_00231B80 = next < PC_QUEUE_END ? next : D_00231B18;
        break;
    }
}

void func_00108DB0(const char *name)
{
    func_001434B0(func_00146DD0(name));
}

void func_00108DD0(const char *name, void *buf)
{
    func_00143520(func_00146DD0(name), buf, 0, -1);
}

void func_00108E08(const char *name, void *buf, int seek, int size)
{
    func_00143520(func_00146DD0(name), buf, seek, size);
}
