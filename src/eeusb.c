#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"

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
extern void func_0019C5A8(int mode);                            /* sceSifInitRpc */
extern int func_0019CCE8(void *cd, int id, int mode);           /* sceSifBindRpc */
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
    func_0019C5A8(0);
    if (func_0019CCE8(&D_002C7800, 0xA1FA000, 0) < 0) {
        func_001433A8("[EEUSB] RPC bind error.\n");
        return -1;
    }
    if (func_00140768())
        func_001407E0(D_002C7800.rbuf, 0x1000);
    return 0;
}

#ifdef NON_MATCHING /* scheduling: the -1 return value and the message address swap around the status test */
int func_00140350(void)
{
    func_0019CEB8(&D_002C7800, 0, 0, D_002C7800.sbuf, 0x10, D_002C7800.rbuf, 0x10, NULL, NULL);
    if (D_002C7800.rbuf[0] != 3)
        return -1;
    func_001433A8("[EEUSB] device open successes.\n");
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/eeusb", func_00140350);
#endif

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

INCLUDE_ASM("asm/nonmatchings/eeusb", func_001408B0);

INCLUDE_ASM("asm/nonmatchings/eeusb", func_00140928);

INCLUDE_ASM("asm/nonmatchings/eeusb", func_00140990);

INCLUDE_ASM("asm/nonmatchings/eeusb", func_001409C8);

INCLUDE_ASM("asm/nonmatchings/eeusb", func_00140A40);

INCLUDE_ASM("asm/nonmatchings/eeusb", func_00140A78);

INCLUDE_ASM("asm/nonmatchings/eeusb", func_00140AB8);

INCLUDE_ASM("asm/nonmatchings/eeusb", func_00140B10);

INCLUDE_ASM("asm/nonmatchings/eeusb", func_00140B20);

INCLUDE_ASM("asm/nonmatchings/eeusb", func_00140B30);

INCLUDE_ASM("asm/nonmatchings/eeusb", func_00140B40);

INCLUDE_ASM("asm/nonmatchings/eeusb", func_00140B50);

INCLUDE_ASM("asm/nonmatchings/eeusb", func_00140B60);
