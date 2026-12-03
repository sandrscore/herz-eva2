#include "common.h"

/* Debug snapshot: holding START for a second saves the screen as a BMP on the host
 * (gsenv.c reads the frame back and converts it). Enabled by bit 0 of D_001D3910. */
typedef struct HHTask HHTask;
typedef struct SnapShot {
    int request;                    /* +0x00 1: save at the next frame end */
    HHTask *task;                   /* +0x04 START watcher */
    unsigned char *image;           /* +0x08 RGBA readback (devkit memory) */
    unsigned char *bmp;             /* +0x0C BMP file image */
} SnapShot;
typedef struct SceCdClock {         /* sceCdCLOCK: BCD */
    unsigned char stat, second, minute, hour, pad, day, month, year;
} SceCdClock;

extern SnapShot D_002C77D8;
extern int D_001D3910;                                          /* debug flags */
extern char D_001D3918[];                                       /* host directory */
extern unsigned short D_00215808;                               /* pad 1 buttons held */
extern int func_001969A8(SceCdClock *clock);                    /* sceCdReadClock */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern int func_0019DF00(const char *name, int flags);          /* sceOpen */
extern int func_0019E7A0(int fd, const void *buf, int n);       /* sceWrite */
extern int func_0019E188(int fd);                               /* sceClose */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern HHTask *hhTaskMake(void (*func)(void), int prio);
extern void hhTaskKill(HHTask *t);
extern void func_00137658(HHTask *t, const char *name);         /* task name set */
extern void hhTaskTrans(void);
extern void func_0013FEA0(void);                                /* gsenv.c: read the frame back */
extern void func_0013FF00(void);                                /* BMP header */
extern void func_0013FFC8(void);                                /* BMP pixels */

/* Write the BMP as host:<dir>/../temp/pic/MMDD-hhmmss.bmp. */
void func_00140048(void)
{
    char name[128];
    SceCdClock clock;
    int fd;

    func_001969A8(&clock);
    func_001BE248(name, "host:%s/../temp/pic/%d%d%d%d-%d%d%d%d%d%d.bmp", D_001D3918,
                  clock.month >> 4, clock.month & 0xF, clock.day >> 4, clock.day & 0xF,
                  clock.hour >> 4, clock.hour & 0xF, clock.minute >> 4, clock.minute & 0xF,
                  clock.second >> 4, clock.second & 0xF);
    fd = func_0019DF00(name, 0x602);
    if (fd >= 0) {
        func_0019E7A0(fd, D_002C77D8.bmp, 0xA8036);
        func_0019E188(fd);
        func_001433A8("SaveScreen:[%s]\n", name);
    }
}

/* Task: request a snapshot after START has been held for 60 frames. */
void func_00140118(void)
{
    int n = 0;

    for (;;) {
        hhTaskTrans();
        if (D_00215808 & 0x800) {
            if (++n >= 60) {
                D_002C77D8.request = 1;
                n = 0;
            }
        } else {
            n = 0;
        }
    }
}

void func_00140178(void)
{
    D_002C77D8.request = 1;
}

/* Frame end: save a requested snapshot. */
void func_00140188(void)
{
    SnapShot *ss;

    if (D_001D3910 & 1) {
        ss = &D_002C77D8;
        if (ss->request == 1) {
            func_0013FEA0();
            func_0013FF00();
            func_0013FFC8();
            func_00140048();
            ss->request = 0;
        }
    }
}

void func_001401F0(void)
{
    if (D_001D3910 & 1) {
        func_001BD148(&D_002C77D8, 0, sizeof(SnapShot));
        D_002C77D8.image = (unsigned char *)0x4000000;
        D_002C77D8.bmp = (unsigned char *)0x4100000;
        D_002C77D8.task = hhTaskMake(func_00140118, 1);
        func_00137658(D_002C77D8.task, "SnapShot");
    }
}

void func_00140278(void)
{
    if (D_001D3910 & 1) {
        hhTaskKill(D_002C77D8.task);
        func_001BD148(&D_002C77D8, 0, sizeof(SnapShot));
    }
}
