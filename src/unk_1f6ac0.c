/* Debug programs (the D_001D2928 table) and the game's main task. */
#include "common.h"

typedef struct DbgVec { float v[4]; } DbgVec;                  /* word-aligned copy */
typedef struct DbgSizes {
    struct { const char *name; int size; } e[4];
} DbgSizes;
typedef struct DbgPoints { sceVu0FVECTOR v[16]; } DbgPoints;
typedef struct GmDate { int year, month, day, hour, min, wday; } GmDate;
typedef struct HHScene HHScene;

extern DbgVec D_001D2960, D_001D2970;                          /* model and camera positions */
extern DbgSizes D_001F6CA0;
extern DbgPoints D_001F6D60;

extern int hhFileArchiveLoad(const char *name);
extern void func_00114F88(int arc);                             /* archive free */
extern HHObject *hhObjectGetByID(int id);
extern HHObject *hhObjectCreate(void);
extern void hhObjectDestroy(HHObject *obj);
extern HHObject *func_00112B20(void);                           /* camera create */
extern void func_00112DA0(HHObject *camera, HHObject *target);  /* camera target */
extern HHScene *func_00139138(void);                            /* current scene */
extern void func_00139158(HHScene *scene, HHObject *camera);    /* scene camera set */
extern void func_001213D8(HHObject *obj, int show);
extern int func_0012A358(int port);                             /* pad trigger bits */
extern void hhTaskTrans(void);
extern void hhTaskSleep(int frames);
extern int func_0014C5D0(int x, int y, int cols, int rows, int prio); /* window create */
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern void func_0015AA50(void);
extern void func_0015AE90(GmDate *d);                           /* clock read */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void func_00159D40(const char *name);
extern void func_0015DB88(int n);
extern int func_0014B898(const char *name, int x, int y, int prio);
extern void func_0014B410(int no);                              /* show */
extern void func_0014A910(void);
extern void *func_00113968(void);                               /* debug font */
extern HHObject *func_00132968(void *font, int cols, int rows, int prio); /* text create */
extern void func_00132BC8(HHObject *self, int v);
extern void hhTextPrintf(HHObject *self, const char *fmt, ...);
extern void sceVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1); /* sceVu0ApplyMatrix */
static inline void hhVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1) { sceVu0ApplyMatrix(v0, m, v1); }
extern void func_0015D960(void);
extern void func_00169C48(int id, int time);
extern void func_00101B28(void);
extern void func_00103CE8(void);
extern void func_001026C8(void);
extern void func_00102FF0(void);
extern void func_00103460(void);
extern void func_00102B80(void);
extern void func_00103888(void);

static inline void dbg_pos_set(HHObject *obj, DbgVec *pos)
{
    *(DbgVec *)obj->pos = *pos;
    obj->flags |= 0x440000;
}

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6B78);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6B80);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6B88);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6B90);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6B98);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6BA8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6BC0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6BD8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6BE0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6BF0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6C00);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6C18);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6C30);

/* Debug program: a map model with the camera following it; circle reloads. */
void func_001014C8(void)
{
    int arc;
    HHObject *model, *camera;

    for (;;) {
        hhFileArchiveLoad("map/camera.har");
        arc = hhFileArchiveLoad("chara/palette.har");
        model = hhObjectGetByID(0x200000);
        func_001213D8(model, 1);
        dbg_pos_set(model, &D_001D2960);
        hhObjectCreate();
        camera = func_00112B20();
        func_00139158(func_00139138(), camera);
        dbg_pos_set(camera, &D_001D2970);
        func_00112DA0(camera, model);
        do {
            hhTaskTrans();
        } while (!(unsigned char)func_0012A358(0));
        hhObjectDestroy(camera);
        hhObjectDestroy(model);
        func_00114F88(arc);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6C78);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6C80);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6C88);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6C90);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6CA0);

/* Debug program "sizeof": lists some work structure sizes. */
void func_00101600(void)
{
    DbgSizes t = D_001F6CA0;
    int win, i;

    win = func_0014C5D0(0x4000, 0x4000, 20, 4, -1);
    for (i = 0; i < 4; i++)
        func_0014C6B0(win, "%31s:%8d\n", t.e[i].name, t.e[i].size);
    for (;;)
        hhTaskTrans();
}

void func_001016D0(void) {
}

/* Debug program "time test": prints the clock. */
void func_001016D8(void)
{
    GmDate d;

    func_0015AA50();
    func_0015AE90(&d);
    func_001433A8("%d 年 %d 月 %d 日 %d 時 %d 分\n", d.year, d.month, d.day, d.hour, d.min);
}

void func_00101720(void)
{
    GmDate d;                       /* unused; keeps the frame */

    func_00159D40("game/s001.dat");
    func_0015DB88(2);
}

/* Debug program: four buttons. */
void func_00101748(void)
{
    func_0014B410(func_0014B898("button01", 100, 0x4000, 10));
    func_0014B410(func_0014B898("button02", 200, 0x4000, 10));
    func_0014B410(func_0014B898("button03", 300, 0x4000, 10));
    func_0014B410(func_0014B898("button04", 400, 0x4000, 10));
    for (;;)
        hhTaskTrans();
}

/* Debug program: a text object that comes and goes. */
void func_001017E0(void)
{
    HHObject *text;

    for (;;) {
        hhTaskSleep(40);
        func_0014A910();
        hhTaskSleep(40);
        func_0014A910();
        text = func_00132968(func_00113968(), 30, 22, 5);
        func_00132BC8(text, -1);
        func_001213D8(text, 1);
        text->pos[0] = 40.0f;
        text->pos[1] = 60.0f;
        text->flags |= 0x440000;
        hhTextPrintf(text, "This is a tiny test.");
        hhTaskSleep(40);
        hhObjectDestroy(text);
        hhTaskSleep(40);
        func_0014A910();
    }
}

void func_001018B8(void) {
}

void func_001018C0(void) {
}

__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n"); /* a vector table */
INCLUDE_RODATA("asm/nonmatchings/unk_1f6ac0", D_001F6D60);

/* Debug program "map model": transforms sixteen points by a fixed matrix and prints them. */
void func_001018C8(void)
{
    DbgPoints p = D_001F6D60;
    sceVu0FVECTOR out;
    sceVu0FMATRIX m;
    sceVu0FMATRIX unused;
    int i;
#ifdef __R5900__
    register int off __asm__("$16");
#else
    int off;
#endif
    float *x, *y, *z;

    m[0][0] = -0.892856970429f;
    m[0][1] = -0.0f;
    m[0][2] = -1.19999999271e-7f;
    m[0][3] = 0.0f;
    m[1][0] = 1.49999994647e-7f;
    m[1][1] = 0.278524465859f;
    m[1][2] = -0.960429027677f;
    m[1][3] = 0.0f;
    m[2][0] = 4.00000006451e-8f;
    m[2][1] = -0.857525900006f;
    m[2][2] = -0.248682532459f;
    m[2][3] = 0.0f;
    m[3][0] = 3.67909985781f;
    m[3][1] = 1.65000000596f;
    m[3][2] = -3.10499984026f;
    m[3][3] = 1.0f;
    i = 0;
    y = &p.v[0][1];
    z = &p.v[0][2];
    for (; i < 16; i++) {
        off = i * sizeof(sceVu0FVECTOR);
#ifdef __R5900__
        x = (float *)(off + (int)p.v);
        /* Keep the byte offset for the other two components across the calls. */
        __asm__("" : "+r"(off) : "r"(y), "r"(z));
#else
        x = p.v[i];
#endif
        hhVu0ApplyMatrix(out, m, x);
        func_001433A8("[%2d] <%9.6f, %9.6f, %9.6f> <%9.6f, %9.6f, %9.6f>\n", i, out[0], out[1], out[2],
                      x[0], *(float *)((char *)y + off), *(float *)((char *)z + off));
    }
    for (;;)
        hhTaskTrans();
}
/* The game's main task. */
void func_00101AC8(void)
{
    func_0015D960();
    func_00169C48(4, 1);
    func_00101B28();
    for (;;) {
        func_00103CE8();
        func_001026C8();
        func_00102FF0();
        func_00103460();
        func_00102B80();
        func_00103888();
    }
}
