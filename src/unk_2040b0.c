#include "common.h"


#ifndef NULL
#define NULL 0
#endif

typedef __builtin_va_list hh_va_list;
typedef unsigned long u_long;       /* EE: 64-bit */
typedef struct GsQword { u_long lo, hi; } GsQword;
typedef struct GsPacket38 { GsQword q[38]; } GsPacket38;
typedef struct GsXy16 { short x, y; } GsXy16;

typedef struct ThreadParam {        /* libkernel ThreadParam */
    int status;
    void (*entry)(void);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
} ThreadParam;

typedef struct SemaParam {          /* libkernel SemaParam */
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
} SemaParam;

typedef struct InetParam {          /* sceInetParam */
    int type;
    int local_port;
    char remote_addr[16];
    int remote_port;
    int reserved[9];
} InetParam;

/* Debug link: a TCP connection to the development host (192.168.1.84:9012) through the
 * network library. A thread sends the printf log; host file requests go through it too.
 * Enabled by debug flag 4; the log copy by flag 0x4000. */
typedef struct NetLink {
    ThreadParam thread;             /* +0x000 log thread */
    int connected;                  /* +0x030 */
    int tick;                       /* +0x034 frames since the last send */
    int sema_a;                     /* +0x038 */
    int sema_b;                     /* +0x03C */
    int main_thread;                /* +0x040 */
    int tid;                        /* +0x044 log thread */
    char ifc[0x80];                 /* +0x048 interface configuration */
    char dev[0x80];                 /* +0x0C8 device configuration */
    int ctl[15];                    /* +0x148 network library client */
    void *rpcbuf;                   /* +0x184 */
    int cid;                        /* +0x188 connection */
    char *log;                      /* +0x18C 0x800 bytes */
    int loglen;                     /* +0x190 */
} NetLink;

/* A host file request (0x80 bytes); the reply comes back in the same layout. */
typedef struct HostReq {
    int cmd;                        /* 1 open ... 8 */
    int result;                     /* 0: ok */
    int arg0;
    int arg1;
    int arg2;
    int size;
    char name[0x68];
} HostReq;

#define my D_002C9DC0

extern NetLink D_002C9DC0;
extern char D_002C9CC0[];                                       /* log overflow */
extern int D_001D3910;                                          /* debug flags */
extern char D_0021D770[];                                       /* _gp */
extern GsPacket38 D_001D8D90[2];
extern char D_001D9570[], D_001D9680[], D_001D9700[], D_001D9780[], D_001D9900[], D_001D9B00[];
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern char *func_001BE6D8(char *dst, const char *src);         /* strcpy */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern int func_001C0FA0(const char *fmt, hh_va_list ap);       /* vprintf */
extern int func_001C0FC8(char *buf, const char *fmt, hh_va_list ap); /* vsprintf */
extern void *func_0014A790(int align, int size);                /* memalign */
extern void *func_0014A420(int size);                           /* malloc */
extern void func_0014A530(void *p);                             /* free */
extern int func_0019A0A0(ThreadParam *p);                       /* CreateThread */
extern void func_0019A0B0(int tid);                             /* DeleteThread */
extern void func_0019A0C0(int tid, void *arg);                  /* StartThread */
extern int func_0019A190(void);                                 /* GetThreadId */
extern int func_0019A2A0(SemaParam *p);                         /* CreateSema */
extern void func_0019A2C0(int sema);                            /* SignalSema */
extern void func_0019A2E0(int sema);                            /* WaitSema */
extern void func_00197AA8(int a, int b);                        /* GS path sync */
extern void *func_00199768(int ch);                             /* sceDmaGetChan */
extern void func_00199A98(void *ch, void *tag);                 /* DMA send (chain) */
extern void func_00199D38(void *ch, int mode, int timeout);     /* DMA sync */
extern int func_00109FC0(void);
extern void func_001098F8(void *p, int qwc);
extern void func_00109E58(void);
extern void func_00109370(void);
extern void func_00109EA0(void);
extern void func_001093E0(void);
extern void func_00192CA8(int a);
/* network library */
extern int func_001B32F0(int *ctl, int bufsize, int stack, int prio);   /* initialize */
extern void func_001B33C8(int *ctl);                                    /* terminate */
extern int func_001B3448(int *ctl, void *buf);
extern int func_001B3BC8(int *ctl, void *buf, const char *file, const char *name, int a);
extern int func_001B3880(int *ctl, void *buf, int *ids, int n, int *a, int b);
extern int func_001B2768(int *ctl, void *buf, char *ifc, int size, int *a);
extern int func_001B2808(int *ctl, void *buf, int a, char *dev, int size, int *b, int c, int d);
extern int func_001B26A8(int *ctl, void *buf, int a, char *addr, const char *name, int b, int c);
extern int func_001B28D8(int *ctl, void *buf, InetParam *param);        /* create */
extern int func_001B2948(int *ctl, void *buf, int cid, int ms);         /* open */
extern int func_001B2990(int *ctl, void *buf, int cid, int ms);         /* close */
extern int func_001B2BB0(int *ctl, void *buf, int cid, void *p, int n, int *flags, int ms); /* send */
extern int func_001B29D8(int *ctl, void *buf, int cid, void *p, int n, int *flags, int ms); /* recv */
int func_001433A8(const char *fmt, ...);
void func_00142F10(void);
void func_00143010(void);
void func_00143210(void *p, int n);
void func_001432F8(void *p, int n);

void func_00142A18(void)
{
    func_001433A8("Frame1Clear()\n");
    *(volatile int *)0x1000A020 = 11;
    *(volatile int *)0x1000A010 = (int)D_001D9570 & 0x0FFFFFFF;
    *(volatile int *)0x1000A000 = 0x101;
    func_00197AA8(0, 0);
}

#ifdef NON_MATCHING /* the original reduces the stores to a pointer at the last field and does not fold the scale into the offsets */
/* Move the mode-1 display rectangles to (x, y). */
void func_00142A80(int x, int y)
{
    int x0 = (x + 0x700) << 4;
    int x1 = (x + 0x900) << 4;
    int y0 = (y + 0x790) << 4;
    int y1 = (y + 0x870) << 4;
    GsPacket38 *p = D_001D8D90;
    int i;

    for (i = 0; i < 2; i++, p++) {
        ((GsXy16 *)&p->q[15])->x = x0;
        ((GsXy16 *)&p->q[15])->y = (y + 0x791) << 4;
        ((GsXy16 *)&p->q[17])->x = x1;
        ((GsXy16 *)&p->q[17])->y = (y + 0x871) << 4;
        ((GsXy16 *)&p->q[20])->x = x0;
        ((GsXy16 *)&p->q[20])->y = y0;
        ((GsXy16 *)&p->q[22])->x = x1;
        ((GsXy16 *)&p->q[22])->y = y1;
        ((GsXy16 *)&p->q[25])->x = x0;
        ((GsXy16 *)&p->q[25])->y = y0;
        ((GsXy16 *)&p->q[27])->x = x1;
        ((GsXy16 *)&p->q[27])->y = y1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_2040b0", func_00142A80);
#endif

/* Shift-JIS lead byte? */
int func_00142B08(int code)
{
    unsigned int c = code & 0xFF;

    if (c <= 0x80)
        return 0;
    if (c < 0xA0)
        return 1;
    if (c < 0xE0)
        return 0;
    return c < 0xFD;
}

void func_00142B40(int field)
{
    if (func_00109FC0())
        func_001098F8(D_001D9780, 17);
    if (field == 0)
        func_001098F8(D_001D9B00, 29);
}

int func_00142BA0(unsigned int *tag)
{
    tag[0] = 0x3000001D;
    tag[1] = (unsigned int)D_001D9900;
    tag[2] = 0;
    tag[3] = 0;
    return 16;
}

void func_00142BC8(void)
{
    func_00199A98(func_00199768(1), D_001D9680);
    func_00197AA8(0, 0);
    func_00109E58();
    func_00109370();
}

#ifdef NON_MATCHING /* argument order of the first DMA sync (a0 is set in the delay slot) */
void func_00142C08(void)
{
    func_00199A98(func_00199768(1), D_001D9680);
    func_00199D38(func_00199768(1), 0, 0);
    func_00199D38(func_00199768(2), 0, 0);
    func_00109EA0();
    func_001093E0();
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_2040b0", func_00142C08);
#endif

void func_00142C70(void)
{
    func_00199A98(func_00199768(1), D_001D9700);
    func_00199D38(func_00199768(1), 0, 0);
}

void func_00142CB0(void) {
}

void func_00142CB8(void) {
}

void func_00142CC0(void) {
}

void func_00142CC8(void) {
}

int func_00142CD0(void)
{
    return 1;
}

int func_00142CD8(void)
{
    return 1;
}

/* Load the network configuration from the memory card and bring the interface up. */
int func_00142CE0(void)
{
    int a[4];
    int ids[4];
    int *ctl;

    func_00192CA8(0);
    ctl = my.ctl;
    func_001B32F0(ctl, 0x800, 0x2000, 0x20);
    if (func_001B3448(ctl, my.rpcbuf) < 0) {
        func_001B33C8(ctl);
        return 0;
    }
    if (func_001B3BC8(ctl, my.rpcbuf, "mc0:/BWNETCNF/BWNETCNF", "Combination4", 6) < 0) {
        func_001B33C8(ctl);
        return 0;
    }
    if (func_001B3880(ctl, my.rpcbuf, ids, 1, a, 2) < 0) {
        func_001B33C8(ctl);
        return 0;
    }
    if (func_001B2768(ctl, my.rpcbuf, my.ifc, 0x80, a) != 0) {
        func_001B33C8(ctl);
        return 0;
    }
    func_001B2808(ctl, my.rpcbuf, 0, my.dev, 0x80, a, 0, 0);
    func_001B33C8(ctl);
    return 1;
}

/* Connect to the host; on failure the link is disabled and this thread stays parked. */
void func_00142DE8(void)
{
    InetParam param;
    int ret;

    func_001BD148(&param, 0, sizeof(param));
    param.type = 1;
    param.local_port = -1;
    func_001B26A8(my.ctl, my.rpcbuf, 0, param.remote_addr, "192.168.1.84", 0, 0);
    param.remote_port = 9012;
    my.cid = func_001B28D8(my.ctl, my.rpcbuf, &param);
    ret = func_001B2948(my.ctl, my.rpcbuf, my.cid, -1);
    if (ret != 0) {
        while (ret == -510)
            ret = func_001B2948(my.ctl, my.rpcbuf, my.cid, -1);
        if (ret != 0) {
            D_001D3910 &= ~4;
            for (;;) {
                func_0019A2C0(my.sema_a);
                func_0019A2E0(my.sema_b);
            }
        }
    }
}

/* Log thread: send the log once a frame; a keep-alive every 60 frames. */
void func_00142F10(void)
{
    for (;;) {
        if (my.loglen > 0) {
            func_00143210(my.log, my.loglen);
            my.loglen = 0;
            *my.log = 0;
        }
        if (my.tick++ >= 60) {
            func_00143210("\0\0\0", 4);
            my.tick = 0;
        }
        func_0019A2C0(my.sema_a);
        func_0019A2E0(my.sema_b);
    }
}

void func_00142F98(void)
{
    my.thread.entry = func_00142F10;
    my.thread.stack = func_0014A790(16, 0x2000);
    my.thread.stackSize = 0x2000;
    my.thread.gpReg = D_0021D770;
    my.thread.initPriority = 0x20;
    my.thread.option = 0;
    my.tid = func_0019A0A0(&my.thread);
    func_0019A0C0(my.tid, NULL);
}

void func_00143010(void)
{
    if (my.tid) {
        func_0014A530(my.thread.stack);
        func_0019A0B0(my.tid);
    }
}

void func_00143060(void)
{
    SemaParam sema;

    if (D_001D3910 & 4) {
        func_001BD148(&my, 0, sizeof(my));
        my.rpcbuf = func_0014A790(0x40, 0x800);
        if ((my.connected = func_00142CE0()) != 0) {
            D_001D3910 |= 4;
            my.main_thread = func_0019A190();
            my.log = func_0014A420(0x800);
            *my.log = 0;
            sema.maxCount = 1;
            sema.initCount = 0;
            my.sema_a = func_0019A2A0(&sema);
            my.sema_b = func_0019A2A0(&sema);
            func_001B32F0(my.ctl, 0x800, 0x2000, 0x20);
            func_00142DE8();
            func_00142F98();
        }
    }
}

/* Once a frame: let the log thread run. */
void func_00143138(void)
{
    if (my.connected) {
        func_0019A2E0(my.sema_a);
        func_0019A2C0(my.sema_b);
    }
}

#ifdef NON_MATCHING /* the log pointer is loaded into v1, not v0 */
void func_00143188(void)
{
    func_00143010();
    func_001B2990(my.ctl, my.rpcbuf, my.cid, -1);
    func_001B33C8(my.ctl);
    if (my.log != NULL)
        func_0014A530(my.log);
    if (my.rpcbuf != NULL)
        func_0014A530(my.rpcbuf);
    func_001BD148(&my, 0, sizeof(my));
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_2040b0", func_00143188);
#endif

#ifdef NON_MATCHING /* loop layout: the original advances the pointer in the latch delay slot and tests the size at the top */
/* Send n bytes to the host. */
void func_00143210(void *buf, int n)
{
    int flags;
    char *p;
    int ret;

    if (my.connected) {
        p = buf;
        while (n > 0) {
            ret = func_001B2BB0(my.ctl, my.rpcbuf, my.cid, p, n <= 0x800 ? n : 0x800, &flags, -1);
            n -= ret;
            if (ret < 0) {
                my.connected = 0;
                D_001D3910 &= ~4;
                break;
            }
            p += ret;
        }
        my.tick = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_2040b0", func_00143210);
#endif

#ifdef NON_MATCHING /* the size limit and the client address are in s4 and s3, swapped */
/* Receive n bytes from the host. */
void func_001432F8(void *buf, int n)
{
    int flags;
    char *p;
    int ret;

    if (my.connected) {
        p = buf;
        while (n > 0) {
            flags = 0;
            ret = func_001B29D8(my.ctl, my.rpcbuf, my.cid, p, n <= 0x800 ? n : 0x800, &flags, -1);
            if (ret >= 0) {
                p += ret;
                n -= ret;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_2040b0", func_001432F8);
#endif



/* printf: to the console and, with debug flag 0x4000, to the host log. */
int func_001433A8(const char *fmt, ...)
{
    hh_va_list ap;

    if (D_001D3910 & 0x4000) {
        __builtin_stdarg_start(ap, fmt);
        func_001C0FA0(fmt, ap);
        if (my.connected) {
            my.loglen += func_001C0FC8(my.log + my.loglen, fmt, ap);
            if (my.loglen > 0x800) {
                my.loglen = 0x800;
                func_001BE6D8(D_002C9CC0, my.log + 0x800);
                func_00143210(my.log, my.loglen);
                my.loglen = func_001BE248(my.log, "%s", D_002C9CC0);
            }
        }
    }
    return 0;
}

/* Host file requests. */
int func_001434B0(const char *name)
{
    HostReq req;

    func_001BD148(&req, 0, sizeof(req));
    req.cmd = 1;
    func_001BE6D8(req.name, name);
    func_00143210(&req, sizeof(req));
    func_001432F8(&req, sizeof(req));
    if (req.result != 0)
        return -1;
    return req.size;
}

int func_00143520(const char *name, void *buf, int offset, int size)
{
    HostReq req;

    func_001BD148(&req, 0, sizeof(req));
    req.cmd = 2;
    req.arg1 = offset;
    req.size = size;
    func_001BE6D8(req.name, name);
    func_00143210(&req, sizeof(req));
    func_001432F8(&req, sizeof(req));
    if (req.result != 0)
        return -1;
    func_001432F8(buf, req.size);
    return req.size;
}

int func_001435C8(const char *name, void *buf, int size)
{
    HostReq req;

    func_001BD148(&req, 0, sizeof(req));
    req.cmd = 3;
    req.size = size;
    func_001BE6D8(req.name, name);
    func_00143210(&req, sizeof(req));
    func_001432F8(&req, sizeof(req));
    if (req.result != 0)
        return -1;
    func_00143210(buf, req.size);
    func_001432F8(&req, sizeof(req));
    if (req.result == 0)
        return req.size;
    return -1;
}

int func_00143678(const char *name, int arg)
{
    HostReq req;

    func_001BD148(&req, 0, sizeof(req));
    req.cmd = 4;
    req.arg2 = arg;
    func_001BE6D8(req.name, name);
    func_00143210(&req, sizeof(req));
    func_001432F8(&req, sizeof(req));
    if (req.result != 0)
        return -1;
    return 0;
}

int func_001436F0(void)
{
    HostReq req;

    func_001BD148(&req, 0, sizeof(req));
    req.cmd = 5;
    func_00143210(&req, sizeof(req));
    func_001432F8(&req, sizeof(req));
    if (req.result != 0)
        return -1;
    return 0;
}

int func_00143740(void *buf, int size)
{
    HostReq req;

    func_001BD148(&req, 0, sizeof(req));
    req.cmd = 6;
    req.size = size;
    func_00143210(&req, sizeof(req));
    func_001432F8(&req, sizeof(req));
    if (req.result != 0)
        return -1;
    func_001432F8(buf, req.size);
    return req.size;
}

int func_001437C0(void *buf, int size)
{
    HostReq req;

    func_001BD148(&req, 0, sizeof(req));
    req.cmd = 7;
    req.size = size;
    func_00143210(&req, sizeof(req));
    func_001432F8(&req, sizeof(req));
    if (req.result != 0)
        return -1;
    func_00143210(buf, req.size);
    func_001432F8(&req, sizeof(req));
    if (req.result == 0)
        return req.size;
    return -1;
}

int func_00143858(int a, int b)
{
    HostReq req;

    func_001BD148(&req, 0, sizeof(req));
    req.cmd = 8;
    req.arg0 = a;
    req.arg1 = b;
    func_00143210(&req, sizeof(req));
    func_001432F8(&req, sizeof(req));
    if (req.result != 0)
        return -1;
    return 0;
}
