#ifndef PROG_H
#define PROG_H
/* Main ELF services used by the mode overlays (src/prog). Include hahig/hhobject.h first. */

#ifndef NULL
#define NULL 0
#endif

extern float cosf(float x);
extern float func_001B51E8(float x);            /* sinf */
extern HHObject *hhObjectCreate(void);
extern void hhObjectDestroy(HHObject *self);
extern int hhObjectDrawPrioSet(HHObject *self, int prio);
extern HHObject *hhPrimCreate(int prio);
extern void func_0012B458(HHObject *self);      /* begin */
extern void func_0012B7A0(HHObject *self);      /* alpha blending */
extern void func_0012B4A8(HHObject *self);      /* end */
extern void func_0012C528(HHObject *self, void *pts, int *col, int n);
extern void func_00122820(HHObject *self, void (*on)(HHObject *, void *));
extern void func_001214E0(HHObject *self, HHObject *parent);
extern void func_00122A40(HHObject *self, int layer);
extern void func_001236D8(HHObject *self, const char *name);
extern void func_001213D8(HHObject *self, int on);
extern void *func_0014A420(unsigned int n);     /* malloc */
extern void func_0014A530(void *p);             /* free */
extern void hhTaskTrans(void);
extern void hhTaskSleep(unsigned short count);
extern int func_00145498(void (*func)(void *), void *arg);      /* per-frame callback */
extern void func_00145530(int i);
extern int func_0012A358(int port);             /* pad: pressed buttons */
extern int func_0010FBB0(int se);               /* SePlay */
extern int func_0014FAA0(int from, int to, int t, int n);       /* ease */
extern int func_0014B898(const char *name, int x, int y, int prio);     /* sprite from archive */
extern int func_0014BB88(int src, int part, int x, int y, int prio);    /* sprite from a sheet */
extern void func_0014B988(int no);              /* free */
extern void func_0014BCF8(int no);              /* free a sheet part */
extern void func_0014B410(int no);              /* show */
extern void func_0014B458(int no);              /* hide */
extern void func_0014B4A0(int no, int x);
extern void func_0014B5A0(int no, int x, int y);
extern void func_0014B6C8(int no, int v);       /* alpha */
extern void func_0014B738(int no, int frames);  /* fade in */
extern void func_0014B7B8(int no, int frames);  /* fade out */
extern void func_0014BA90(int no, float s);     /* scale */
extern int func_0014C5D0(int x, int y, int cols, int rows, int color);  /* text window */
extern void func_0014C610(int win);
extern void func_0014C6B0(int win, const char *fmt, ...);
extern void func_0014C760(int win);
extern int func_0014DAB0(int x, int y, int cols, int rows, int color);  /* selector */
extern void func_0014DC50(int sno);
extern void func_0014DD50(int sno, const char *fmt, ...);
extern int func_0014DDF8(int sno, int start);
extern void func_00169BB0(int id);              /* fades */
extern void func_00169BC8(int id);
extern void func_00169BE0(const char *by, int id, int time);
extern void func_00169C48(int id, int time);
extern int func_00110600(int no);               /* BGM */
extern void func_00110708(void);
extern void func_00110780(void);
extern void func_001109B0(int vol);
extern void func_00110A88(int frames);
#endif
