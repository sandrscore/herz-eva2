#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"

/* Overlay loader: a 1 MB code area at 0x1F00000 (the symbols give the address and the size). */
extern void func_1F00000(int arg);                              /* overlay entry */
extern const char eva2_image_base[];                             /* address 0x100000: the area size */
extern int D_001D3910;                                          /* debug flags */
extern void func_001088D0(const char *name, void *dst);         /* load from the host */
extern void func_00146FA8(const char *name, void *dst);         /* load from disc */
extern void FlushCache(int mode);
extern void *func_001BD148(void *p, int c, int n);              /* memset */
/* VSync semaphore (an interrupt handler signals it). */
typedef struct SemaParam {          /* libkernel SemaParam */
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
} SemaParam;
extern int D_002C9840;                                          /* main thread */
extern int D_002C9844;                                          /* semaphore */
extern int D_002C9848;                                          /* interrupt handler id */
extern int CreateSema(SemaParam *p);                         /* CreateSema */
extern int DeleteSema(int sema);                             /* DeleteSema */
extern int iSignalSema(int sema);                             /* iSignalSema */
extern int WaitSema(int sema);                             /* WaitSema */
extern int iReferSemaStatus(int sema, SemaParam *p);               /* iReferSemaStatus */
extern int GetThreadId(void);                                 /* GetThreadId */
extern int ChangeThreadPriority(int thid, int prio);                   /* ChangeThreadPriority */
extern void sceGsSyncV(int a);
extern int AddIntcHandler(int cause, int (*handler)(int), int next); /* AddIntcHandler */
extern int RemoveIntcHandler(int cause, int id);                    /* RemoveIntcHandler */
extern int EnableIntc(int cause);                            /* EnableIntc */
extern int DisableIntc(int cause);                            /* DisableIntc */
extern void func_00106EC0(void);
int func_00140AB8(int cause);

#ifndef NULL
#define NULL 0
#endif

/* EE side of a USB link to the host (an IOP server bound by RPC id 0xA1FA000). Each RPC call
 * sends a 16- or 64-byte command and gets a status back in the receive buffer. */
typedef struct EeUsb {
    int cd[16];                     /* +0x0000 sceSifClientData */
    unsigned char sbuf[0x1000];     /* +0x0040 command */
    unsigned char rbuf[0x1000];     /* +0x1040 reply */
} EeUsb;

typedef struct EeUsbSendHeader {    /* 0x40 */
    unsigned char f0;
    unsigned char cmd;              /* 4: send */
    unsigned short f2;
    int size;
    int pad[14];
} EeUsbSendHeader;

extern EeUsb D_002C7800;
extern void sceSifInitRpc(int mode);                            /* sceSifInitRpc */
extern int sceSifBindRpc(void *cd, int id, int mode);           /* sceSifBindRpc */
extern int func_0019CEB8(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                         void *end_func, void *end_para);       /* sceSifCallRpc */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void *func_0014A420(int size);                           /* alloc */
extern void func_0014A530(void *p);                             /* free */
extern void func_001BC538(void *p);                             /* free */
extern void *func_001BCF94(void *dst, const void *src, int n);  /* memcpy */
int func_00140690(void);
int func_001406F8(void *buf, int size);
int func_00140768(void);
int func_001407E0(void *buf, int size);

int func_001402D0(void)
{
    sceSifInitRpc(0);
    if (sceSifBindRpc(&D_002C7800, 0xA1FA000, 0) < 0) {
        func_001433A8("[EEUSB] RPC bind error.\n");
        return -1;
    }
    if (func_00140768())
        func_001407E0(D_002C7800.rbuf, 0x1000);
    return 0;
}

int func_00140350(void)
{
    func_0019CEB8(&D_002C7800, 0, 0, D_002C7800.sbuf, 0x10, D_002C7800.rbuf, 0x10, NULL, NULL);
    if (D_002C7800.rbuf[0] == 3) {
        func_001433A8("[EEUSB] device open successes.\n");
        return 0;
    }
    return -1;
}

int func_001403C8(void)
{
    func_0019CEB8(&D_002C7800, 5, 0, D_002C7800.sbuf, 0x10, D_002C7800.rbuf, 0x10, NULL, NULL);
    return 0;
}

int func_00140410(unsigned char *data, int size)
{
    EeUsbSendHeader hdr;
    unsigned char *p;
    int sent, n;

    func_001433A8("[EEUSB] USBSendExec begin.\n");
    hdr.cmd = 4;
    hdr.f0 = 0;
    hdr.f2 = 0;
    hdr.size = size;
    if (func_001406F8(&hdr, sizeof(hdr)) != 0)
        return -1;
    func_001433A8("[EEUSB] USBSendExec send length(%d) info.\n", size);
    for (p = data, sent = 0; sent < size; p += n) {
        n = size - sent;
        if (n > 0x1000)
            n = 0x1000;
        sent += n;
        if (func_001406F8(p, n) != 0) {
            func_001433A8("[EEUSB] USBSendError\n");
            return -1;
        }
    }
    return 0;
}

/* Receive a block: a size, then chunks of {offset, data[0xFFC]}. With a callback the buffer is
 * handed over and freed; otherwise it is returned. */
unsigned char *func_001404F8(void (*cb)(unsigned char *buf, int size))
{
    int *blk;
    unsigned char *buf, *dst;
    int size, remain, n, idx;

    func_001433A8("[EEUSB] USBRecvExec begin.\n");
    if (func_001407E0(D_002C7800.rbuf, 0x1000) != 0)
        return NULL;
    size = ((int *)D_002C7800.rbuf)[1];
    func_001433A8("[EEUSB] USBRecvExec recvlen %d, memsize %d\n", size, (size & ~0xFFF) + 0x1000);
    blk = func_0014A420(0x1000);
    buf = func_0014A420(size);
    remain = size;
    if (size > 0) {
        do {
            if (func_001407E0(blk, 0x1000) != 0) {
                func_0014A530(blk);
                func_0014A530(buf);
                return NULL;
            }
            idx = blk[0];
            n = size - idx;
            dst = buf + idx;
            if (n > 0xFFC)
                n = 0xFFC;
            func_001433A8("index %8d, remain %8d, amount %8d, %p<-%p/%d\n", idx, remain, n, dst, blk + 1, n);
            func_001BCF94(dst, blk + 1, n);
            remain -= n;
        } while (remain > 0);
    }
    func_001BC538(blk);
    if (cb != NULL) {
        cb(buf, size);
        func_001BC538(buf);
        buf = NULL;
    }
    return buf;
}

void func_00140678(void)
{
    func_001404F8(NULL);
}

/* 1 while the server is busy. */
int func_00140690(void)
{
    if (func_0019CEB8(&D_002C7800, 1, 0, D_002C7800.sbuf, 0x10, D_002C7800.rbuf, 0x10, NULL, NULL) != 0)
        return 0;
    return D_002C7800.rbuf[0] != 1;
}

int func_001406F8(void *buf, int size)
{
    while (func_00140690() == 0)
        ;
    return func_0019CEB8(&D_002C7800, 2, 0, buf, size, D_002C7800.rbuf, 0x40, NULL, NULL) == 0 ? 0 : -1;
}

/* 1 when data is ready. */
int func_00140768(void)
{
    while (func_00140690() == 0)
        ;
    if (func_0019CEB8(&D_002C7800, 3, 0, D_002C7800.sbuf, 0x10, D_002C7800.rbuf, 0x10, NULL, NULL) != 0)
        return 0;
    return D_002C7800.rbuf[0] == 1;
}

int func_001407E0(void *buf, int size)
{
    int n = 0;

    while (func_00140768() == 0) {
        n++;
        if (n % 10000 == 0)
            func_001433A8("[EEUSB] RecvProc: wait ready.(%d)\n", n);
    }
    return func_0019CEB8(&D_002C7800, 4, 0, D_002C7800.sbuf, 0x40, buf, size, NULL, NULL) == 0 ? 0 : -1;
}

void func_001408A8(void) {
}

#ifdef EVA2_DESKTOP    /* overlays are part of the program */
extern void desktop_overlay_load(const char *name);
extern int desktop_overlay_run(int arg);
int func_001408B0(const char *name)
{
    desktop_overlay_load(name);
    return 0;
}

int func_00140990(int arg)
{
    return desktop_overlay_run(arg);
}
#else
int func_001408B0(const char *name)
{
    func_001BD148(func_1F00000, 0, (int)eva2_image_base);
    if (D_001D3910 & 0x10) {
        func_001088D0(name, func_1F00000);
        return 0;
    }
    func_00146FA8(name, func_1F00000);
    return 0;
}

int func_00140928(void *src, int size)
{
    func_001BD148(func_1F00000, 0, (int)eva2_image_base);
    func_001BCF94(func_1F00000, src, size);
    return 0;
}

void func_00140990(int arg)
{
    FlushCache(0);
    FlushCache(2);
    do {                        /* the original does not tail-call */
        func_1F00000(arg);
    } while (0);
}
#endif

void func_001409C8(void)
{
    SemaParam sp;

    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    D_002C9844 = CreateSema(&sp);
    D_002C9840 = GetThreadId();
    ChangeThreadPriority(D_002C9840, 1);
    sceGsSyncV(0);
    D_002C9848 = AddIntcHandler(2, func_00140AB8, 0);
    EnableIntc(2);
}

void func_00140A40(void)
{
    DisableIntc(2);
    RemoveIntcHandler(2, D_002C9848);
    DeleteSema(D_002C9844);
}

/* Wait for the next VSync; returns the GS CSR FIELD bit. */
int func_00140A78(void)
{
    WaitSema(D_002C9844);
    return (int)(*(volatile long *)0x12001000 >> 13) & 1;
}

/* VSync interrupt: signal the semaphore unless a signal is already pending. */
int func_00140AB8(int cause)
{
    SemaParam sp;

    func_00106EC0();
    iReferSemaStatus(D_002C9844, &sp);
    if (sp.currentCount == 0)
        iSignalSema(D_002C9844);
    __asm__ volatile("sync.l\n\tei");
    return -1;
}
