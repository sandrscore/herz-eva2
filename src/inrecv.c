#include "common.h"

#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

/* Debug receiver: a TCP server (port 9012) that takes size-prefixed blocks from the host and
 * hands each to a callback, through the Insock library. The network configuration comes from
 * the memory card or, when there is none, from dev/NET.DB with an address chosen in a menu. */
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

typedef struct SockAddrIn {         /* struct sockaddr_in */
    unsigned char sin_len;
    unsigned char sin_family;
    unsigned short sin_port;
    unsigned int sin_addr;
    char sin_zero[8];
} SockAddrIn;

typedef struct InsockLink {
    int ctl[15];                    /* +0x00 network library client */
    void *rpcbuf;                   /* +0x3C */
    int sock;                       /* +0x40 listening socket */
    int conn;                       /* +0x44 accepted connection */
    int ifid;                       /* +0x48 interface */
} InsockLink;

typedef struct InRecv {
    ThreadParam thread;             /* +0x00 receive thread */
    int tid;                        /* +0x30 */
    void (*func)(void *buf, int size);  /* +0x34 block handler */
} InRecv;

#define my D_002C9F58

extern InsockLink D_002C9F58;
extern InRecv D_002C9FA8;
extern char D_0021D770[];                                       /* _gp */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void *func_0014A790(int align, int size);                /* memalign */
extern void *func_0014A420(int size);                           /* malloc */
extern void func_0014A530(void *p);                             /* free */
extern int func_0019A0A0(ThreadParam *p);                       /* CreateThread */
extern void func_0019A0B0(int tid);                             /* DeleteThread */
extern void func_0019A0C0(int tid, void *arg);                  /* StartThread */
extern void func_0019A0F0(int tid);                             /* TerminateThread */
extern void func_00192CA8(int a);
extern void func_00140B20(int port);                            /* memory card port */
extern int func_00140FD0(const char *name, unsigned mode, int maxent, void *table);
extern int func_001410F0(int *type, int *free, int *format);    /* memory card info */
extern void func_00144840(void);                                /* write the default configuration */
extern void *func_0014DAB0(int x, int y, int w, int h, int color);  /* debug menu window */
extern void func_0014E258(void *win, int a, int b);
extern void func_0014DD50(void *win, const char *fmt, ...);     /* add item */
extern int func_0014DDF8(void *win, int a);                     /* run, returns the item or -1 */
extern void func_0014DC50(void *win);                           /* close */
extern const char *func_00146F08(const char *name, int a);
/* network library */
extern int func_001B32F0(int *ctl, int bufsize, int stack, int prio);   /* initialize */
extern void func_001B33C8(int *ctl);                                    /* terminate */
extern int func_001B3448(int *ctl, void *buf);
extern int func_001B3488(int *ctl, void *buf);
extern int func_001B31E8(int *ctl, void *buf, int a);
extern int func_001B3BC8(int *ctl, void *buf, const char *file, const char *name, int a);
extern int func_001B3880(int *ctl, void *buf, int *ids, int n, int *a, int b);
/* Insock */
extern int *func_001AFA78(void);                                /* errno location */
extern unsigned short func_001AF1A0(unsigned short v);          /* htons */
extern unsigned int func_001AF1B8(const char *host);            /* inet_addr */
extern int func_001B02C0(int domain, int type, int protocol);   /* socket */
extern int func_001B0408(int s, SockAddrIn *addr, int len);     /* bind */
extern int func_001B0500(int s, SockAddrIn *addr, int len);     /* connect */
extern int func_001B0850(int s, int backlog);                   /* listen */
extern int func_001B09D8(int s, SockAddrIn *addr, int *len);    /* accept */
extern long func_001B0F40(int s, void *buf, int len, int flags);    /* recv */
extern long func_001B0D90(int s, void *buf, int len, int flags);    /* send */
extern int func_001B1418(int s, int how);                       /* shutdown */
extern int func_001B01C8(int a);                                /* terminate */
extern int func_001B0028(int s, int a);                         /* abort */
void func_00143908(int ifid);
int func_00143AA0(void);
int func_00143C70(void *buf, int len);
int func_00143D20(void);
void func_00143FF0(void);

void func_001438C8(const char *func)
{
    func_001433A8("%s() sceInsockErrno:(%d)\n", func, *func_001AFA78());
}

void func_00143908(int ifid)
{
    my.ifid = ifid;
}

int func_00143918(void)
{
    return my.ifid;
}

/* Bring the interface up with configuration `name` of `file`. */
int func_00143928(const char *file, const char *name)
{
    int a[4];
    int ids[4];
    int ret;

    func_00192CA8(0);
    ret = func_001B32F0(my.ctl, 0x800, 0x2000, 0x20);
    if (ret < 0)
        return ret;
    ret = func_001B3448(my.ctl, my.rpcbuf);
    if (ret < 0)
        return ret;
    ret = func_001B3BC8(my.ctl, my.rpcbuf, file, name, 2);
    if (ret < 0)
        return ret;
    ret = func_001B3880(my.ctl, my.rpcbuf, ids, 1, a, 2);
    if (ret < 0)
        return ret;
    func_00143908(a[1]);
    return 0;
}

void func_001439E0(void)
{
    func_001B31E8(my.ctl, my.rpcbuf, 0);
    func_001B3488(my.ctl, my.rpcbuf);
    func_001B33C8(my.ctl);
}

void func_00143A28(void)
{
    func_001BD148(&my, 0, sizeof(my));
    my.sock = -1;
    my.conn = -1;
    my.rpcbuf = func_0014A790(0x40, 0x800);
}

void func_00143A78(void)
{
    func_001439E0();
    func_0014A530(my.rpcbuf);
}

int func_00143AA0(void)
{
    SockAddrIn addr;
    int len;

    len = sizeof(addr);
    my.conn = func_001B09D8(my.sock, &addr, &len);
    if (my.conn == -1)
        func_001438C8("InsockAccept");
    if (my.conn != -1)
        return 0;
    return -1;
}

int func_00143B10(int port)
{
    SockAddrIn addr;
    int ret;

    func_001BD148(&addr, 0, sizeof(addr));
    addr.sin_family = 2;
    addr.sin_addr = 0;
    addr.sin_port = func_001AF1A0(port);
    ret = func_001B0408(my.sock, &addr, sizeof(addr));
    if (ret == -1)
        func_001438C8("InsockBind");
    return ret;
}

int func_00143B90(const char *host, int port)
{
    SockAddrIn addr;
    int ret;

    func_001BD148(&addr, 0, sizeof(addr));
    addr.sin_addr = func_001AF1B8(host);
    addr.sin_family = 2;
    addr.sin_port = func_001AF1A0(port);
    ret = func_001B0500(my.sock, &addr, sizeof(addr));
    if (ret == -1)
        func_001438C8("InsockConnect");
    return ret;
}

int func_00143C20(void)
{
    int ret;

    ret = func_001B0850(my.sock, 1);
    if (ret == -1)
        func_001438C8("InsockListen");
    return ret;
}

int func_00143C70(void *buf, int len)
{
    int ret;

    ret = func_001B0F40(my.conn, buf, len, 0);
    if (ret == -1)
        func_001438C8("InsockRecv");
    return ret;
}

int func_00143CC8(void *buf, int len)
{
    int ret;

    ret = func_001B0D90(my.conn, buf, len, 0);
    if (ret == -1)
        func_001438C8("InsockSend");
    return ret;
}

int func_00143D20(void)
{
    int ret;

    ret = func_001B1418(my.conn, 2);
    my.conn = -1;
    if (ret == -1)
        func_001438C8("InsockShutdown");
    return ret;
}

int func_00143D80(void)
{
    my.sock = func_001B02C0(2, 1, 0);
    if (my.sock == -1)
        func_001438C8("InsockSocket");
    if (my.sock != -1)
        return 0;
    return -1;
}

int func_00143DE8(void)
{
    int ret;

    ret = func_001B1418(my.sock, 2);
    my.sock = -1;
    if (ret == -1)
        func_001438C8("InsockTerminate");
    ret = func_001B01C8(0);
    if (ret == -1)
        func_001438C8("InsockTerminate");
    return ret;
}

void func_00143E60(void)
{
    if (func_001B0028(my.sock, 0) == -1)
        func_001438C8("InsockAbort");
}

/* Network configuration: the memory card's, else a host address chosen in a menu. */
void func_00143EA8(void)
{
    char name[16];
    int type;
    int free;
    void *win;
    int i;
    int sel;

    func_00140B20(0);
    func_001410F0(&type, 0, &free);
    if (type == 2 && free == 1) {
        if (func_00140FD0("/BWNETCNF/BWNETCNF", 0, -1, 0) != 1)
            func_00144840();
        func_00143928("mc0:/BWNETCNF/BWNETCNF", "Combination4");
        return;
    }
    win = func_0014DAB0(0x4000, 0x4000, 8, 10, -1);
    func_0014E258(win, 4, 0);
    for (i = 210; i < 226; i++)
        func_0014DD50(win, "192.168.1.%d", i);
    sel = func_0014DDF8(win, 0);
    func_0014DC50(win);
    func_001BE248(name, "Combination%03d", sel + 210);
    func_00143928(func_00146F08("dev/NET.DB", 0), name);
}

/* Receive thread: each connection sends a size, then that many bytes. */
void func_00143FF0(void)
{
    int size;
    char *buf;
    char *p;
    int n;
    int ret;

    for (;;) {
        func_00143AA0();
        func_00143C70(&size, 4);
#line 48
        ASSERT(size>=0);
        buf = func_0014A420(size);
        p = buf;
        n = size;
        while (n > 0) {
            ret = func_00143C70(p, size);
            if (ret > 0) {
                p += ret;
                n -= ret;
            }
        }
        D_002C9FA8.func(buf, size);
        func_00143D20();
    }
}

void func_001440B0(void)
{
    D_002C9FA8.thread.entry = func_00143FF0;
    D_002C9FA8.thread.stack = func_0014A790(16, 0x2000);
    D_002C9FA8.thread.stackSize = 0x2000;
    D_002C9FA8.thread.gpReg = D_0021D770;
    D_002C9FA8.thread.initPriority = 0x20;
    D_002C9FA8.thread.option = 0;
    D_002C9FA8.tid = func_0019A0A0(&D_002C9FA8.thread);
    func_0019A0C0(D_002C9FA8.tid, NULL);
}

void func_00144128(void)
{
    if (D_002C9FA8.tid != -1) {
        func_0019A0F0(D_002C9FA8.tid);
        func_0019A0B0(D_002C9FA8.tid);
    }
    if (D_002C9FA8.thread.stack)
        func_0014A530(D_002C9FA8.thread.stack);
}

/* Start the receiver; `func` gets each block (and owns it). */
void func_00144188(void (*func)(void *buf, int size))
{
    func_001BD148(&D_002C9FA8, 0, sizeof(D_002C9FA8));
    D_002C9FA8.func = func;
    func_00143A28();
    func_00143EA8();
    func_00143D80();
    func_00143B10(9012);
    func_00143C20();
    func_001440B0();
}

void func_001441F0(void)
{
    func_00143E60();
    func_00144128();
    func_00143DE8();
    func_00143A78();
}
