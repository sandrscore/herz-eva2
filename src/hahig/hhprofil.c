#include "common.h"
#include "game_assert.h"
#include "hahig/hhobject.h"

/* Real-time profiler (after Steve Rabin's "Real-Time In-Game Profiling", Game Programming
 * Gems 1), timed with EE timer 0 and drawn on the debug print page "Profile". */
typedef struct ProfileSample {
    int bValid;                     /* +0x000 */
    unsigned int iProfileInstances; /* +0x004 */
    int iOpenProfiles;              /* +0x008 */
    char szName[256];               /* +0x00C */
    float fStartTime;               /* +0x10C */
    float fAccumulator;             /* +0x110 */
    float fChildrenSampleTime;      /* +0x114 */
    unsigned int iNumParents;       /* +0x118 */
} ProfileSample;

typedef struct ProfileSampleHistory {
    int bValid;                     /* +0x000 */
    char szName[256];               /* +0x004 */
    float fAve;                     /* +0x104 */
    float fMin;                     /* +0x108 */
    float fMax;                     /* +0x10C */
} ProfileSampleHistory;

#define NUM_PROFILE_SAMPLES 20
#define T0_COUNT ((volatile unsigned int *)0x10000000)
#define T0_MODE ((volatile unsigned int *)0x10000010)
#define D_STAT ((volatile unsigned int *)0x1000E010)

extern ProfileSample D_00330C60[NUM_PROFILE_SAMPLES];           /* g_samples */
extern ProfileSampleHistory D_00332290[NUM_PROFILE_SAMPLES];    /* g_history */
#define g_samples D_00330C60
#define g_history D_00332290
extern float D_001D81F8;                                        /* g_startProfile */
extern float D_001D81FC;                                        /* g_endProfile */
extern int D_00330D70;
extern int D_002C0280;                                          /* DMAC handler ID */
extern int D_002C0240, D_002C0244, D_002C0248;
extern HHObject *D_002C024C;                                    /* meter root */
extern HHObject *D_002C0250;                                    /* frame primitive */
extern HHObject *D_002C0258[4], *D_002C0268[4];                /* bar primitives */
extern HHObject *D_002C0278;                                    /* text */
extern int D_002C027C;                                          /* meter enabled */
extern unsigned char D_001D3914;
extern unsigned char D_001D8200[];

extern char *strcpy(char *dst, const char *src);
extern int strcmp(const char *a, const char *b);
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern int func_00199FB0(int ch, void *handler, int arg);       /* AddDmacHandler */
extern int func_00199FD0(int ch, int id);                       /* RemoveDmacHandler */
extern int func_0019AE50(int ch);                               /* DisableDmac */
extern int func_0019AEB8(int ch);                               /* EnableDmac */
extern void func_0012DF70();                                    /* DMAC handler */
extern void hhObjectDestroy(HHObject *obj);
extern HHObject *hhObjectCreate(void);
extern HHObject *hhPrimCreate(int prio);
extern void hhObjectGroupMasterSet(HHObject *self, HHObject *master);
extern void func_001214E0(HHObject *self, HHObject *parent);    /* parent set */
extern void func_00122A40(HHObject *self, int layer);
extern void func_001213D8(HHObject *obj, int show);
extern void *func_00113968(void);                               /* debug font */
extern HHObject *func_00132968(void *font, int cols, int rows, int prio); /* text create */
extern void hhDbgPrintBegin(const char *name);
extern char *func_00113638(void);                               /* current debug page name */
extern void func_001137C8(int a, int line, const char *fmt, ...); /* debug print at line */
extern void func_00113620(void);                                /* debug print end */
int func_0012E088(void);
void func_0012E820(void);
void func_0012EB78(void);
void func_0012F198(char *name, float percent);
void func_0012F380(char *name, float *ave, float *min, float *max);

void func_0012DFD0(void)
{
    D_00330D70 = 0;
    D_002C0280 = func_00199FB0(1, func_0012DF70, 0);
    func_001433A8("dmac_hid:%d\n", D_002C0280);
    *D_STAT = 0x3FF;
}

void func_0012E028(void)
{
    func_0019AE50(1);
    func_00199FD0(1, D_002C0280);
}

void func_0012E050(void)
{
    D_002C0244 = 0;
    D_002C0240 = *T0_COUNT;
}

void func_0012E070(void)
{
    D_002C0244 = *T0_COUNT;
}

int func_0012E088(void)
{
    return *T0_COUNT;
}

void func_0012E098(void)
{
    func_0012E070();
    *T0_COUNT = 0;
    strcpy(g_samples[0].szName, "DMA Total");
    g_samples[0].bValid = 1;
    g_samples[0].iProfileInstances = 1;
    g_samples[0].iOpenProfiles = 0;
    g_samples[0].fStartTime = func_0012E088();
    g_samples[0].fChildrenSampleTime = 0.0f;
    strcpy(g_samples[1].szName, "CPU Total");
    g_samples[1].bValid = 1;
    g_samples[1].iProfileInstances = 1;
    g_samples[1].iOpenProfiles = 0;
    g_samples[1].fAccumulator = 0.0f;
    g_samples[1].fStartTime = func_0012E088();
    g_samples[1].fChildrenSampleTime = 0.0f;
}

void func_0012E168(int dma)
{
    unsigned int i;

    for (i = 0; i < NUM_PROFILE_SAMPLES; i++) {
        g_samples[i].bValid = 0;
        g_history[i].bValid = 0;
    }
    D_001D81F8 = 0;
    *T0_MODE = 0x82;
    func_0012DFD0();
    if (dma)
        func_0019AEB8(1);
    D_002C027C = D_001D8200[D_001D3914];
}

static inline void hhProfilPosSet(HHObject *o, float x, float y)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->flags |= 0x440000;
}

#ifdef NON_MATCHING /* non-tail final call: the 1 argument is scheduled before the 30.0f load in the original (3 instructions) */
/* Create the on-screen meter: a frame, four pairs of bars and a text line. */
void func_0012E208(void)
{
    int i;

    D_002C024C = hhObjectCreate();
    func_00122A40(D_002C024C, 0x700);
    D_002C0250 = hhPrimCreate(1);
    hhObjectGroupMasterSet(D_002C0250, D_002C024C);
    func_001214E0(D_002C0250, D_002C024C);
    for (i = 0; i < 4; i++) {
        D_002C0258[i] = hhPrimCreate(1);
        D_002C0268[i] = hhPrimCreate(2);
        hhObjectGroupMasterSet(D_002C0258[i], D_002C024C);
        hhObjectGroupMasterSet(D_002C0268[i], D_002C024C);
        func_001214E0(D_002C0258[i], D_002C024C);
        func_001214E0(D_002C0268[i], D_002C024C);
    }
    D_002C0278 = func_00132968(func_00113968(), 40, 1, 1);
    hhObjectGroupMasterSet(D_002C0278, D_002C024C);
    func_001214E0(D_002C0278, D_002C024C);
    hhProfilPosSet(D_002C0278, 0.0f, 12.0f);
    hhObjectGroupMasterSet(D_002C0278, D_002C024C);
    do {
        hhProfilPosSet(D_002C024C, 30.0f, 20.0f);
        func_001213D8(D_002C024C, 1);   /* not a tail call in the original */
    } while (0);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprofil", func_0012E208);
#endif

void func_0012E3C0(void)
{
    func_0012E028();
}

void func_0012E3D8(void)
{
    hhObjectDestroy(D_002C024C);
    D_002C024C = 0;
    D_002C0250 = 0;
}

/* ProfileBegin */
void func_0012E410(char *name)
{
    unsigned int i = 0;

    while (i < NUM_PROFILE_SAMPLES && g_samples[i].bValid == 1) {
        if (strcmp(g_samples[i].szName, name) == 0) {
            g_samples[i].iOpenProfiles++;
            g_samples[i].iProfileInstances++;
            g_samples[i].fStartTime = func_0012E088();
#line 302
            ASSERT(g_samples[i].iOpenProfiles == 1);
            return;
        }
        i++;
    }
    if (i >= NUM_PROFILE_SAMPLES) {
#line 311
        ASSERT(!"Exceeded Max Available Profile Samples");
        return;
    }
    strcpy(g_samples[i].szName, name);
    g_samples[i].bValid = 1;
    g_samples[i].iOpenProfiles = 1;
    g_samples[i].iProfileInstances = 1;
    g_samples[i].fAccumulator = 0.0f;
    g_samples[i].fStartTime = func_0012E088();
    g_samples[i].fChildrenSampleTime = 0.0f;
}

/* ProfileEnd */
void func_0012E5E0(char *name)
{
    unsigned int i = 0;
    unsigned int numParents = 0;

    while (i < NUM_PROFILE_SAMPLES && g_samples[i].bValid == 1) {
        if (strcmp(g_samples[i].szName, name) == 0) {
            unsigned int inner = 0;
            int parent = -1;
            float fEndTime = func_0012E088();

            g_samples[i].iOpenProfiles--;
            while (g_samples[inner].bValid == 1) {
                if (g_samples[inner].iOpenProfiles > 0) {
                    numParents++;
                    if (parent < 0)
                        parent = inner;
                    else if (g_samples[inner].fStartTime >= g_samples[parent].fStartTime)
                        parent = inner;
                }
                inner++;
            }
            g_samples[i].iNumParents = numParents;
            if (parent >= 0)
                g_samples[parent].fChildrenSampleTime += fEndTime - g_samples[i].fStartTime;
            g_samples[i].fAccumulator += fEndTime - g_samples[i].fStartTime;
            return;
        }
        i++;
    }
}

#ifdef NON_MATCHING /* the original leaves the unsigned conversion's cvt.s.w out of the branch delay slot */
func_0012E7B0()
{
    g_samples[0].fAccumulator = D_002C0248;
    g_samples[1].fAccumulator = *T0_COUNT;
    func_0012E820();
    do {
        func_0012EB78();        /* not a tail call in the original */
    } while (0);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprofil", func_0012E7B0);
#endif

/* ProfileDumpOutputToBuffer, on the debug print page "Profile". */
void func_0012E820(void)
{
    unsigned int i = 0;
    char *page;

    hhDbgPrintBegin("Profile");
    page = func_00113638();
    if (page != 0 && strcmp(page, "Profile") == 0) {
        D_001D81FC = 9179.6865234375f;
        func_001137C8(1, 2, "  Ave :   Min :   Max :   # : Profile Name\n");
        func_001137C8(1, 3, "--------------------------------------------\n");
        while (i < NUM_PROFILE_SAMPLES && g_samples[i].bValid == 1) {
            unsigned int indent = 0;
            float sampleTime, percentTime, aveTime, minTime, maxTime;
            char line[256], name[256], indentedName[256];
            char ave[16], min[16], max[16], num[16];

            if (g_samples[i].iOpenProfiles < 0) {
#line 435
                ASSERT(!"ProfileEnd() called without a ProfileBegin()");
            } else if (g_samples[i].iOpenProfiles > 0) {
#line 438
                ASSERT(!"ProfileBegin() called without a ProfileEnd()");
            }
            sampleTime = g_samples[i].fAccumulator - g_samples[i].fChildrenSampleTime;
            percentTime = (sampleTime / (D_001D81FC - D_001D81F8)) * 100.0f;
            aveTime = minTime = maxTime = percentTime;
            func_0012F198(g_samples[i].szName, percentTime);
            func_0012F380(g_samples[i].szName, &aveTime, &minTime, &maxTime);
            func_001BE248(ave, "%3.1f", aveTime);
            func_001BE248(min, "%3.1f", minTime);
            func_001BE248(max, "%3.1f", maxTime);
            func_001BE248(num, "%3d", g_samples[i].iProfileInstances);
            strcpy(indentedName, g_samples[i].szName);
            for (indent = 0; indent < g_samples[i].iNumParents; indent++) {
                func_001BE248(name, "   %s", indentedName);
                strcpy(indentedName, name);
            }
            func_001BE248(line, "%5s : %5s : %5s : %3s : %s\n", ave, min, max, num, indentedName);
            func_001137C8(1, i + 4, line);
            i++;
        }
    }
    func_00113620();
    {
        unsigned int i;

        for (i = 0; i < NUM_PROFILE_SAMPLES; i++)
            g_samples[i].bValid = 0;
        D_001D81F8 = 0;
    }
}

#ifdef NON_MATCHING /* loop index and heap sum swap registers; float loads scheduled differently */
#include "hahig/hhmem.h"

typedef struct MemStat {
    unsigned int used, free, total;
    unsigned int maxfree;           /* +0x0C largest free block */
    unsigned int large;
    int count;
} MemStat;

typedef struct HHPfRect { short x0, y0, x1, y1; } HHPfRect;

extern HHPfRect D_001D8210, D_001D8218, D_001D8220;             /* CPU, GPU and memory bars */
extern HHPfRect D_001D8228;                                     /* background */
extern void func_0014AF30(MemStat *st);                         /* malloc heap statistics */
extern int func_0014AFD0(void);                                 /* malloc heap size */
extern int func_0014AFE0(void);                                 /* malloc bytes allocated */
extern void func_00119E48(HHMemStat *st);                       /* hh heap statistics */
extern int func_00119D68(void);                                 /* hh heap count */
extern void *func_00119DA0(int k);                              /* hh heap k */
extern int func_00119DE8(void *heap);                           /* heap size */
extern int func_00119DF0(void *heap);                           /* heap bytes used */
extern void func_0012B458(HHObject *prim);                      /* primitive reset */
extern void func_0012B7A0(HHObject *prim);                      /* primitive begin */
extern void func_0012B4A8(HHObject *prim);                      /* primitive end */
extern void hhPrimAddFRect(HHObject *prim, HHPfRect *rect, unsigned int col);
extern void hhTextCls(HHObject *self);
extern void hhTextPrintf(HHObject *self, const char *fmt, ...);

#define HHPF_CLAMP(r) ((r).x1 = (r).x1 > 200 ? 200 : (r).x1)

/* Meter: CPU and GPU time bars (200 pixels a frame, a block per extra frame), then memory: the
 * malloc heap used, and a used/size segment per hh heap. */
void func_0012EB78(void)
{
    MemStat ms;
    HHMemStat hs;
    HHPfRect r, r2, r3;
    int i, n, cpu, gpu, alloc, size, sum, nheap, m, v;

    if (D_002C024C == 0)
        return;
    func_0012B458(D_002C0250);
    for (i = 0; i < 4; i++) {
        func_0012B458(D_002C0258[i]);
        func_0012B458(D_002C0268[i]);
    }
    if (!D_002C027C)
        return;
    func_0014AF30(&ms);
    func_00119E48(&hs);
    D_001D81FC = 9179.6865f;
    cpu = (g_samples[0].fAccumulator - g_samples[0].fChildrenSampleTime) / (D_001D81FC - D_001D81F8) * 200.0f;
    gpu = (g_samples[1].fAccumulator - g_samples[1].fChildrenSampleTime) / (D_001D81FC - D_001D81F8) * 200.0f;
    alloc = func_0014AFE0() / 100;
    size = func_0014AFD0() / 100;
    nheap = func_00119D68();
    sum = 0;
    for (i = 0; i < nheap; i++)
        sum += func_00119DE8(func_00119DA0(i)) / 100;
    v = (alloc - sum) * 200 / (size - sum) * (size - sum) / size;

    func_0012B7A0(D_002C0250);
    hhPrimAddFRect(D_002C0250, &D_001D8210, 0xFF002000);
    r = D_001D8210;
    r.x1 = cpu;
    HHPF_CLAMP(r);
    n = cpu / 200;
    hhPrimAddFRect(D_002C0250, &r, 0xFF00FF00);
    r2 = D_001D8210;
    for (i = 0; i < n; i++) {
        r2.x0 = i * 15 + 203;
        r2.x1 = i * 15 + 215;
        hhPrimAddFRect(D_002C0250, &r2, 0xFF00FF00);
    }
    hhPrimAddFRect(D_002C0250, &D_001D8218, 0xFF400000);
    r = D_001D8218;
    r.x1 = gpu;
    HHPF_CLAMP(r);
    n = gpu / 200;
    hhPrimAddFRect(D_002C0250, &r, 0xFFFF4000);
    r3 = D_001D8218;
    for (i = 0; i < n; i++) {
        r3.x0 = i * 15 + 203;
        r3.x1 = i * 15 + 215;
        hhPrimAddFRect(D_002C0250, &r3, 0xFFFF4000);
    }
    r = D_001D8220;
    m = (size - sum) * 200 / size;
    r.x1 = m < 201 ? m : 200;
    hhPrimAddFRect(D_002C0250, &r, 0xFF000020);
    r.x1 = v;
    HHPF_CLAMP(r);
    hhPrimAddFRect(D_002C0250, &r, 0xFF0000FF);
    hhPrimAddFRect(D_002C0250, &D_001D8228, 0x40202020);
    func_0012B4A8(D_002C0250);

    r = D_001D8220;
    for (i = 0; i < nheap; i++) {
        void *h = func_00119DA0(i);
        int used = func_00119DF0(h) / 100;
        int hsize = func_00119DE8(h) / 100;

        r.x0 = m + 2;
        r.x1 = m + used * 200 / size;
        HHPF_CLAMP(r);
        func_0012B7A0(D_002C0258[i]);
        hhPrimAddFRect(D_002C0258[i], &r, 0xFF0000FF);
        func_0012B4A8(D_002C0258[i]);
        m += hsize * 200 / size;
        r.x1 = m;
        HHPF_CLAMP(r);
        if (i == nheap - 1)
            r.x1 = 200;
        func_0012B7A0(D_002C0268[i]);
        hhPrimAddFRect(D_002C0268[i], &r, 0xFF000020);
        func_0012B4A8(D_002C0268[i]);
    }
    hhTextCls(D_002C0278);
    hhTextPrintf(D_002C0278, "Ez %8d Hh %8d", ms.maxfree, hs.free.maxsize);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprofil", func_0012EB78);
#endif

/* StoreProfileInHistory */
void func_0012F198(char *name, float percent)
{
    unsigned int i = 0;
    float oldRatio;
    float newRatio = 0.005f;

    oldRatio = 0.995f;
    while (i < NUM_PROFILE_SAMPLES && g_history[i].bValid == 1) {
        if (strcmp(g_history[i].szName, name) == 0) {
            g_history[i].fAve = (g_history[i].fAve * oldRatio) + (percent * newRatio);
            if (percent < g_history[i].fMin)
                g_history[i].fMin = percent;
            else
                g_history[i].fMin = (g_history[i].fMin * oldRatio) + (percent * newRatio);
            if (g_history[i].fMin < 0.0f)
                g_history[i].fMin = 0.0f;
            if (percent > g_history[i].fMax)
                g_history[i].fMax = percent;
            else
                g_history[i].fMax = (g_history[i].fMax * oldRatio) + (percent * newRatio);
            return;
        }
        i++;
    }
    if (i < NUM_PROFILE_SAMPLES) {
        strcpy(g_history[i].szName, name);
        g_history[i].bValid = 1;
        g_history[i].fAve = g_history[i].fMin = g_history[i].fMax = percent;
    } else {
#line 686
        ASSERT(!"Exceeded Max Available Profile Samples!");
    }
}

/* GetProfileFromHistory */
void func_0012F380(char *name, float *ave, float *min, float *max)
{
    unsigned int i = 0;

    while (i < NUM_PROFILE_SAMPLES && g_history[i].bValid == 1) {
        if (strcmp(g_history[i].szName, name) == 0) {
            *ave = g_history[i].fAve;
            *min = g_history[i].fMin;
            *max = g_history[i].fMax;
            return;
        }
        i++;
    }
    *ave = *min = *max = 0.0f;
}

void func_0012F470(int on)
{
    D_002C027C = on;
}

int func_0012F480(void)
{
    return D_002C027C;
}
