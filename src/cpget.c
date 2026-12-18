#include "common.h"

#include "game_assert.h"

/* cpget.c is a unity build: cpget.c, cpparams.c, cprel.c, cpdesire.c, cpconst.c and gmchara.c
 * share one string pool. #line gives each part its own __FILE__. */
#ifndef NULL
#define NULL 0
#endif

#define PID_BEGIN 1
#define PID_MAX 17

typedef struct Mem {
    unsigned int time;              /* +0x00 */
    int who;                        /* +0x04 */
    int what;                       /* +0x08 */
    unsigned char type;             /* +0x0C */
    unsigned char sub;              /* +0x0D */
    unsigned short tag;             /* +0x0E */
    unsigned char kind;             /* +0x10 */
    unsigned char rate;             /* +0x11 */
    unsigned short power;           /* +0x12 */
} Mem;

typedef struct RelVal {
    int a, b, c;
} RelVal;

typedef struct Chara {
    unsigned char stat[0x20];       /* +0x000 */
    unsigned char hist[10];         /* +0x020 last ten events */
    unsigned char epos;             /* +0x02A next stat slot (emotion ring) */
    unsigned char nhist;            /* +0x02B */
    unsigned char b2C;              /* +0x02C */
    char pad2D[0x60 - 0x2D];
    struct { int v[3]; } x60;       /* +0x060 kept by func_00159BA0 */
    int x6C;                        /* +0x06C kept */
    char pad70[0x84 - 0x70];
    struct { int v[5]; } x84;       /* +0x084 kept by func_00159BA0 */
    char pad98[0x124 - 0x98];
    RelVal rel[17];                 /* +0x124 toward each character */
    unsigned char param0;           /* +0x1F0 */
    unsigned char param1;           /* +0x1F1 */
    short last;                     /* +0x1F2 */
    int desire[17];                 /* +0x1F4 1..16 (cpdesire.c) */
    char pad238[2];
    short bonus;                    /* +0x23A */
    Mem *mem;                       /* +0x23C */
} Chara;

/* A parameter: the score of the newest memories, weighted by age, power and kind. */
typedef struct CpHead {
    int total;                      /* +0x00 weighted sum of all memories */
    int sum;                        /* +0x04 */
    int count;                      /* +0x08 memories scored */
    int n;                          /* +0x0C memories found */
    int pct;                        /* +0x10 share of them to score */
    int x14[3];                     /* +0x14 */
} CpHead;

typedef struct CpWork {
    CpHead head;                    /* +0x0000 */
    int cid;                        /* +0x0020 */
    int a;                          /* +0x0024 */
    int b;                          /* +0x0028 age weight row */
    int (*func)(int cid);           /* +0x002C divisor */
    Mem *list[0x820];               /* +0x0030 */
    int key[0x820];                 /* +0x20B0 */
} CpWork;

typedef struct CpBonus {
    unsigned short param;           /* +0x0 */
    unsigned short lo;              /* +0x2 */
    unsigned short hi;              /* +0x4 */
    unsigned short pad;
    int add;                        /* +0x8 */
} CpBonus;

extern CpHead D_00314FD0[PID_MAX];                              /* parameter 0 per person */
extern int D_001DA368[8];                                       /* age limits */
extern int *D_001DA470[];                                       /* age weight rows */
extern signed char D_001DA488[];                                /* kind weights */
extern CpBonus D_001DA660[19];
extern int D_00316D50[300];

/* A relation record: seven signed tables of 17 (one per character), the tables grouped by
 * sign ({-10, 0, +10} defaults), and for each group a pointer to its zero table so that
 * link[k][-1..1] selects by sign. */
typedef struct Rel {
    signed char **link[3];          /* +0x00 */
    signed char *set[3][3];         /* +0x0C */
    signed char p0[17];             /* +0x30 default +10 */
    signed char n0[17];             /* +0x41 default -10 */
    signed char p1[17];             /* +0x52 */
    signed char n1[17];             /* +0x63 */
    signed char p2[17];             /* +0x74 */
    signed char n2[17];             /* +0x85 */
    signed char zero[17];           /* +0x96 */
} Rel;

/* A character's relations to the others, derived from memories (cprel.c). */
typedef struct RelOut {
    int n;                          /* +0x000 memories found */
    RelVal x4[PID_MAX];             /* +0x004 */
    int lim[PID_MAX][3];            /* +0x0D0 memories counted per character */
} RelOut;

typedef struct RelWork {
    int key[0x820];                 /* +0x0000 */
    Mem *list[0x820];               /* +0x2080 */
    int cid;                        /* +0x4100 */
    RelOut out;                     /* +0x4104 */
} RelWork;

extern Chara *func_001596F8(int cid);                           /* gmchara.c */
extern void func_0015F840(void *src, void *dst, int a, int b);
extern void *func_0014A740(int n, int size);                    /* calloc */
extern void func_0014A530(void *p);                             /* free */
extern void func_001527F8(int *key, int n, Mem **val);          /* sort */
extern int func_001523D8(int v, int lo, int hi);                /* clamp */
/* relation scales, in percent: [0] same team, [1] other team */
extern int D_001DA648[2];
extern int D_001DA650[2];
extern int D_001DA658[2];
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_00167AF8(unsigned int i);                       /* cpreport.c */
extern unsigned int func_0015ABD0(void);                        /* now */
extern int func_001586C8(int cid);
extern int func_00159880(int cid);
extern int func_001598F8(int cid);
extern int func_00159970(int cid);
extern int func_001599E8(int cid);
extern int func_00159A60(int cid);
extern double pow(double x, double y);
extern void (*D_001DA760[])(int cid, Rel *r);                   /* per scene */
extern signed char D_001DA748[];                                /* relation adjustments */
extern int D_001DA758;
extern signed char D_001DA752, D_001DA753, D_001DA754;           /* D_001DA748[10..12] */
extern RelOut D_003151F0[PID_MAX];
extern int func_00167EE0(void);                                 /* scene */
extern int func_001583A0(int cid);
extern int *func_00158C08(int cid, int k);
extern int func_00158D50(void);
extern int func_001586B0(int cid);
extern int func_00159D20(void);
extern int func_00158BC8(int cid, int *id, int a, int b);
void func_001591C0(int cid);
extern int (*D_001DBBE0[17])(int cid, int v);                   /* desire updates */
extern short D_001DA958[16][8];                                 /* desire scale by status */
extern int func_00159538(int cid);                              /* place */
extern int func_00165570(int place);
extern int func_00165528(int flag);
extern int func_00159560(int place, int *id);         /* who is here */
extern int func_0015C590(void);
int func_001576A8(int v, int desire, int k);
extern int func_00159A60(int cid);
extern int func_001657F0(int cid);                              /* money */
extern int func_00167E10(int cid);
extern int func_00165598(int cid, int other);
extern int func_001674F8(int cid);
extern int func_001677A8(int cid);
extern int func_00165F58(int cid, int k);
extern int func_0015C830(void);
extern int func_00167928(int cid);
extern int func_0015C8A0(void);
extern int func_0015AF80(void);
unsigned char func_00152E90(int cid);

#define GM_PERSON_DESIRE_MAX 17

/* A desire factor: when parameter `param` is within lo..hi, scale `desire` by pct/1000. */
typedef struct DesireRule {
    unsigned short param;           /* +0x0 */
    unsigned short lo;              /* +0x2 */
    unsigned short hi;              /* +0x4 */
    unsigned short desire;          /* +0x6 */
    int pct;                        /* +0x8 */
} DesireRule;

extern DesireRule D_001DAA68[299];
extern void (*D_001DBC28[])(int cid);                           /* desire hooks by scene */
extern int func_001660D0(int cid, int desire);
typedef struct DesireInfo {        /* a character's base desires */
    short d1, d2, d3, d6, d7, d14;
} DesireInfo;
extern DesireInfo D_001DA790[];
DesireInfo *func_00157688(int cid);
extern int func_00165588(int tag);
extern float sqrtf(float x);
extern unsigned short *D_001DA910[];                            /* adjust factors by desire */
extern DesireRule D_001DB870[73];                               /* relation rules */
extern short D_001DBC58[], D_001DBC68[], D_001DBC78[];          /* power scale by status */
extern Mem *func_00151380(void *p, unsigned int time, unsigned char sub, int who, int what,
                          unsigned short tag, unsigned char kind, int power);
extern void func_00151B18(void *p);
extern void func_00151B68(void *p);
extern void func_00151F18(void *p);
extern void func_00151F30(void *p);
extern int func_00159618(int id);
int func_00158178(int cid);
extern void hhFileLoadByName(const char *name, void *dst);
extern void func_001523B0(Mem *m, int pct, int rate);
extern signed char D_001DA4C8[], D_001DA508[], D_001DA548[];    /* kind weights */
extern signed char D_001DA588[], D_001DA5C8[], D_001DA608[];

/* cpconst.c: per-character constants. */
typedef struct CpConst {
    short x0;                       /* +0x0 */
    signed char team;               /* +0x2 */
    signed char b3;                 /* +0x3 */
    short kind;                     /* +0x4 */
    short mem_s;                    /* +0x6 short-term memory capacity */
    short mem_m;                    /* +0x8 middle-term */
    short mem_l;                    /* +0xA long-term */
    short xC;                       /* +0xC */
    short xE;                       /* +0xE */
} CpConst;

extern CpConst D_001DBC88[];
int func_001584F8(void);
int func_00158500(void);
int func_00158508(void);
int func_00158510(void);
int func_00158518(void);
int func_00158520(void);
extern int (*D_001DBD98[])(int a, int b);
extern int func_00165700(void);
extern int func_00164CA0(int flag);
extern int func_00166C10(int cid);
extern int func_00158AB8(int cid, int *id, int n);
int func_001585A8(int cid);
int func_00158600(int cid);
int func_00158658(int cid);
extern int func_00168090(int cid);
extern int func_001682D0(int x, int cid);
extern int func_00166B80(int cid);
extern int D_00317688[17];                                       /* list buffer */
extern int D_003176CC;                                          /* its count */
typedef int (*CpCmp)(Chara *c, int a, int b);
extern CpCmp D_001DBDC0[];                                      /* list orders */
int func_00158928(int unused, int *out);
void func_00158AF8(int cid, int *id, int n, int k);
void func_00158B18(int *id, int n);
int func_00158CA8(int cid, int *out);
void func_00158D60(int cid, int *id, int n, CpCmp cmp);
void func_00158E40(int cid, int *id, int n, int k);
extern int abs(int x);

/* gmchara.c */
#define GM_MEMORY_AREA_MAX 16000

typedef struct HHObject HHObject;
typedef struct GmHooks {
    int (*f0)(int cid);
    int (*place)(int cid);                      /* where a character is */
    int (*here)(int place, int *id);            /* who is at a place */
    void (*fC)(void);
} GmHooks;

extern GmHooks D_00333A20;
extern int D_00314F88[PID_MAX];                 /* [0] magic, [cid] memory offset */
extern HHObject *D_003176D0;                    /* tick task */
extern int D_001DBDE4, D_001DBDE8;
extern unsigned int D_001D3A38;                 /* frame */
extern void (*D_001DBDF0[3])(int cid);
extern HHObject *func_001171F8(void (*func)(HHObject *, void *), void (*free_func)(HHObject *, void *), void *work);
extern void func_001172A0(HHObject *self);
extern void hhTaskTrans(void);
extern int func_0015D928(unsigned int frame);
extern int func_001672B0(int cid);
extern void func_00180330(int cid, int k, int v);
extern void func_0015DB78(Mem *mem, int x, int cid);
void func_001594D8(void);
void func_00159128(void);
void func_00159230(void);
int func_00159518(int cid);
int func_00159520(int cid);
int func_00159528(int place, int *id);
void func_00159530(void);

#define _memory_offset_table D_00314F88

/* The character records and the memory area they share. */
typedef struct GmArea {
    Chara chara[PID_MAX];                       /* [cid - 1] */
    Mem mem[GM_MEMORY_AREA_MAX];                /* +0x2640 */
} GmArea;

extern GmArea D_00333E78;
/* The saved record of character 3; the union makes it 8-aligned (its copy needs no
 * alignment test). */
typedef union CharaSave {
    Chara c;
    long long align;
} CharaSave;

extern CharaSave D_00336278;
extern int func_00167848(int cid);
extern void func_00167868(int cid, int v);
extern int func_00180300(int cid, int k);
extern void func_00180388(int cid, int k, int v);
extern void func_001803D8(int cid, int k, int v);
void func_00153D80(int cid);
void func_00153F60(RelWork *w);
void func_00154850(RelWork *w);
void func_00154DA8(RelWork *w);
extern int func_0015B8C0(void);
extern void func_0015B8E8(int v);
void func_001556E0(Rel *r);
void func_00155B38(int cid);
void func_00155C10(int cid);
void func_001560F8(int cid);
void func_00156300(int cid);
void func_00157140(int cid);
void func_001571D8(int cid);
void func_00157548(int cid);
void func_00157338(int cid);
void func_001575D0(int cid);

void func_00152ED8(int cid);
void func_00153148(CpWork *w);
void func_001538F0(CpWork *w);
int func_00153918(CpWork *w);
int func_00153A88(int cid);
int func_00153B50(int cid);
void func_00153F60(RelWork *w);
void func_00154850(RelWork *w);
void func_00154DA8(RelWork *w);
extern int func_0015B8C0(void);
extern void func_0015B8E8(int v);

int func_00152BC8(int id)
{
    return func_001596F8(id)->param0;
}

int func_00152BE8(int id)
{
    return func_001596F8(id)->param1;
}

int func_00152C08(int id, int i)
{
    return func_001596F8(id)->rel[i].a;
}

int func_00152C40(int id, int i)
{
    return func_001596F8(id)->rel[i].b;
}

int func_00152C78(int id, int i)
{
    return func_001596F8(id)->rel[i].c;
}

int func_00152CB0(int id, int i)
{
    Chara *p = func_001596F8(id);

    return p->rel[i].a + p->rel[i].b + p->rel[i].c;
}

void func_00152D08(int id, int *dst)
{
    Chara *c = func_001596F8(id);

    __builtin_memcpy(dst, c->desire, sizeof(c->desire));
}

unsigned char func_00152DE0(int cid, int rank)
{
    unsigned char buf[32];

#line 129
    ASSERT(rank>0);
    func_0015F840(func_001596F8(cid)->desire, buf, 1, 1);
    return buf[rank];
}

int func_00152E50(int id, int i)
{
    return func_00152CB0(id, i);
}

void func_00152E68(int cid)
{
    func_00152ED8(cid);
    func_00153D80(cid);
}

unsigned char func_00152E90(int cid)
{
    return func_001596F8(cid)->b2C;
}

void func_00152EB0(int cid, int v)
{
    func_001596F8(cid)->b2C = v;
}

void func_00152ED8(int cid)
{
    Chara *c;
    CpWork *w;

#line 55 "cpparams.c"
    ASSERT(cid >= PID_BEGIN && cid < PID_MAX);
    c = func_001596F8(cid);
    c->param0 = 0;
    w = func_0014A740(sizeof(CpWork), 1);
    w->cid = cid;
    w->func = func_00153A88;
    w->a = 0;
    w->b = 0;
    func_00153148(w);
    func_001538F0(w);
    c->param0 = func_00153918(w);
    D_00314FD0[cid] = w->head;
    {
        void (*f)(void *) = func_0014A530;  /* a direct call here becomes a tail call */

        f(w);
    }
}

void func_00153010(int cid)
{
    Chara *c;
    CpWork *w;

#line 92
    ASSERT(cid >= PID_BEGIN && cid < PID_MAX);
    c = func_001596F8(cid);
    c->param1 = 0;
    w = func_0014A740(sizeof(CpWork), 1);
    w->a = 3;
    w->b = 3;
    w->func = func_00153B50;
    w->cid = cid;
    func_00153148(w);
    func_001538F0(w);
    c->param1 = func_00153918(w);
    D_00314FD0[cid] = w->head;
    {
        void (*f)(void *) = func_0014A530;  /* a direct call here becomes a tail call */

        f(w);
    }
}

/* The age band of a memory: the first limit it is under (8 when older than all). */
static __inline__ int cp_rank(int age)
{
    int k;

    for (k = 0; k < 8; k++) {
        if (age < D_001DA368[k])
            break;
    }
    return k;
}

/* Add one memory to the list, weighted by its age and power. */
#define CP_GATHER(w, m, now)                                                                \
    do {                                                                                    \
        if ((m)->type != 0) {                                                               \
            int set = (w)->a;                                                               \
            int rank = cp_rank((now) - (m)->time);                                          \
            int power = (m)->power;                                                         \
            int total, weight;                                                              \
            v = power * D_001DA470[set][rank];                                              \
            (w)->key[(w)->head.n] = v;                                                      \
            total = (w)->head.total;                                                        \
            (w)->list[(w)->head.n] = (m);                                                   \
            weight = D_001DA488[(m)->kind];                                                 \
            (w)->head.n++;                                                                  \
            v *= weight;                                                                    \
            (w)->head.total = total + v;                                                    \
        }                                                                                   \
    } while (0)

/* Gather a person's memories, eight slots at a time, and set the share of them to score. */
void func_00153148(CpWork *w)
{
    Chara *c;
    unsigned int now;
    int n;
    int i;
    Mem *m[8];
    int v;

    c = func_001596F8(w->cid);
    now = func_0015ABD0();
    w->head.total = 0;
    w->head.n = 0;
    n = func_00158108(w->cid);
    for (i = 0; i < n; i += 8) {
        m[0] = &c->mem[i + 0];
        m[1] = &c->mem[i + 1];
        m[2] = &c->mem[i + 2];
        m[3] = &c->mem[i + 3];
        m[4] = &c->mem[i + 4];
        m[5] = &c->mem[i + 5];
        m[6] = &c->mem[i + 6];
        m[7] = &c->mem[i + 7];
        CP_GATHER(w, m[0], now);
        CP_GATHER(w, m[1], now);
        CP_GATHER(w, m[2], now);
        CP_GATHER(w, m[3], now);
        CP_GATHER(w, m[4], now);
        CP_GATHER(w, m[5], now);
        CP_GATHER(w, m[6], now);
        CP_GATHER(w, m[7], now);
    }
    if (w->head.n > 0)
        w->head.pct = w->head.total / w->head.n / w->func(w->cid);
    w->head.pct = func_001523D8(w->head.pct, 10, 90) / 2 + 30;
}

void func_001538F0(CpWork *w)
{
    void (*f)(int *, int, Mem **) = func_001527F8; /* a direct call becomes a tail call */

    f(w->key, w->head.n, w->list);
}

int func_00153918(CpWork *w)
{
    unsigned int now;
    int i;
    int k;
    int age;
    Mem *m;
    int ret;
    int last;

    w->head.count = w->head.n * w->head.pct / 100;
    w->head.sum = 0;
    now = func_0015ABD0();
    last = w->head.n - 1;
    for (i = 0; i < w->head.count; i++) {
        m = w->list[last - i];
        age = now - m->time;
        for (k = 0; k < 8; k++) {
            if (age < D_001DA368[k])
                break;
        }
        w->head.sum += m->power * D_001DA470[w->b][k] * D_001DA488[m->kind];
    }
    ret = 0;
    if (w->head.count > 0)
        ret = func_001523D8(w->head.sum / w->head.count / w->func(w->cid), 0, 100);
    return ret;
}

int func_00153A88(int cid)
{
    int v[5];
    int r;
    int i;
    CpBonus *t;

    r = func_00153B50(cid);
    v[0] = func_00159880(cid);
    v[1] = func_001598F8(cid);
    v[2] = func_00159970(cid);
    v[3] = func_001599E8(cid);
    v[4] = func_00159A60(cid);
    for (i = 0, t = D_001DA660; i < 19; i++, t++) {
        if (v[t->param] >= t->lo && v[t->param] <= t->hi)
            r += t->add;
    }
    if (r < 2)
        r = 1;
    return r;
}

int func_00153B50(int cid)
{
    Chara *c = func_001596F8(cid);
    int v = func_001586C8(cid) + c->bonus;

    if (v < 2)
        v = 1;
    return v;
}

void func_00153BA0(int cid, int v)
{
    Chara *c = func_001596F8(cid);

    c->bonus = v - func_001586C8(cid);
}

void func_00153BF0(int cid)
{
    func_001596F8(cid)->bonus = 0;
}

void func_00153C10(int cid, int v)
{
    func_001596F8(cid)->bonus += v;
}

CpHead *func_00153C40(int cid)
{
#line 367
    ASSERT(cid >= PID_BEGIN && cid < PID_MAX);
    return &D_00314FD0[cid];
}

unsigned char func_00153C98(int cid, int v)
{
    Chara *c = func_001596F8(cid);
    unsigned char old = c->param0;

    c->param0 = v;
    return old;
}

void func_00153CC8(void)
{
    int i;

    for (i = 0; i < 300; i++)
        D_00316D50[i] = pow((i + 50) * 0.8f, -2.0) * 80000.0 * 0.5;
}

/* Derive a character's relations from its memories. */
void func_00153D80(int cid)
{
    int save;
    RelWork *w;

#line 128 "cprel.c"
    ASSERT(cid >= PID_BEGIN && cid < PID_MAX);
    save = func_0015B8C0();
    w = func_0014A740(sizeof(RelWork), 1);
    w->cid = cid;
    func_00153F60(w);
    func_001527F8(w->key, w->out.n, w->list);
    switch (D_001DA758) {
    case 0:
        func_00154850(w);
        break;
    case 1:
        func_00154DA8(w);
        break;
    default:
        func_00154850(w);
        break;
    }
    D_003151F0[cid] = w->out;
    func_0014A530(w);
    do {                        /* the original does not tail-call */
        func_0015B8E8(save);
    } while (0);
}

/* Add a memory to the relation work list, keyed by its power plus the power curve. */
#define REL_GATHER(w, m)                                                \
    do {                                                                \
        if ((m)->type) {                                                \
            unsigned int p = (m)->power;                                \
                                                                        \
            w->list[w->out.n] = (m);                                    \
            w->key[w->out.n] = p;                                       \
            if (p < 300)                                                \
                w->key[w->out.n] += D_00316D50[p];                      \
            w->out.n++;                                                 \
        }                                                               \
    } while (0)

/* Count a memory naming character j toward the j's per-kind totals. */
#define REL_COUNT(x, m, bit)                                            \
    do {                                                                \
        if ((m)->type && (((m)->who | (m)->what) & (bit))) {            \
            int k = (m)->kind;                                          \
                                                                        \
            (x)->a += D_001DA4C8[k] != 0;                               \
            (x)->b += D_001DA508[k] != 0;                               \
            (x)->c += D_001DA548[k] != 0;                               \
        }                                                               \
    } while (0)

#ifdef NON_MATCHING /* register allocation in the gather loop and the count and limit table bases */
/* Gather a person's memories eight slots at a time, count them per character and
 * kind, and set from the counts how many each relation may use. */
void func_00153F60(RelWork *w)
{
    RelVal *counts = w->out.x4;
    RelVal *limits = w->out.lim;
    Chara *c;
    int n;
    int i;
    int j;
    int k;
    Mem *m[8];
    int lo;
    int hi;
    int div;
    int mul;

    c = func_001596F8(w->cid);
    n = func_00158108(w->cid);
    for (i = 0; i < n; i += 8) {
        m[0] = &c->mem[i + 0];
        m[1] = &c->mem[i + 1];
        m[2] = &c->mem[i + 2];
        m[3] = &c->mem[i + 3];
        m[4] = &c->mem[i + 4];
        m[5] = &c->mem[i + 5];
        m[6] = &c->mem[i + 6];
        m[7] = &c->mem[i + 7];
        REL_GATHER(w, m[0]);
        REL_GATHER(w, m[1]);
        REL_GATHER(w, m[2]);
        REL_GATHER(w, m[3]);
        REL_GATHER(w, m[4]);
        REL_GATHER(w, m[5]);
        REL_GATHER(w, m[6]);
        REL_GATHER(w, m[7]);
        for (j = 1; j < PID_MAX; j++) {
            int bit = 1 << j;
            RelVal *x = &w->out.x4[j];

            REL_COUNT(x, m[0], bit);
            REL_COUNT(x, m[1], bit);
            REL_COUNT(x, m[2], bit);
            REL_COUNT(x, m[3], bit);
            REL_COUNT(x, m[4], bit);
            REL_COUNT(x, m[5], bit);
            REL_COUNT(x, m[6], bit);
            REL_COUNT(x, m[7], bit);
        }
    }
    lo = func_00167AF8(0);
    hi = func_00167AF8(1);
    div = func_00167AF8(2);
    mul = func_00167AF8(3);
    j = PID_BEGIN;
limits_for_person:
    {
        const char *count = (const char *)&counts[j];
        char *limit = (char *)&limits[j];

        k = 2;
    limits_for_kind:
        {
            int cap = func_001523D8(*(const int *)count / div * mul, lo, hi);
            int value = *(const int *)count;

            count += sizeof(int);
            *(int *)limit = value * (100 - cap) / 100;
            limit += sizeof(int);
        }
        if (--k >= 0)
            goto limits_for_kind;
    }
    if (++j < PID_MAX)
        goto limits_for_person;
}
#else
INCLUDE_ASM("asm/nonmatchings/cpget", func_00153F60);
#endif

static __inline__ int cp_age_weight(int set, int age)
{
    return D_001DA470[set][cp_rank(age)];
}

/* Add one memory to column `column` of the relation toward everyone it names. */
#define REL_ACCUMULATE(field, column, weights)                                  \
    do {                                                                        \
        if (weights[k]) {                                                       \
            for (j = 1; j < PID_MAX; j++) {                                     \
                int n = column;                                                 \
                int bit = 1 << j;                                               \
                if (((m->who | m->what) & bit) && cnt[j][n] < w->out.lim[j][n]) { \
                    weight = weights[k];                                        \
                    rel = &c->rel[j];                                           \
                    rel->field += v * r.link[column][weight][j] / 10;           \
                    cnt[j][n]++;                                                \
                }                                                               \
            }                                                                   \
        }                                                                       \
    } while (0)

/* Relations from memories: each memory moves the relation to everyone it names,
 * up to the per-character limit, then each total is averaged and scaled. */
void func_00154850(RelWork *w)
{
    int cnt[PID_MAX][3];
    Rel r;
    Chara *c;
    unsigned int now;
    int i;
    int j;
    Mem *m;
    int k;
    int v;
    int weight;
    RelVal *rel;
    int x;

    func_00155680(w->cid, &r);
    c = func_001596F8(w->cid);
    now = func_0015ABD0();
    func_001BD148(c->rel, 0, sizeof(c->rel));
    func_001BD148(cnt, 0, sizeof(cnt));
    for (i = w->out.n - 1; i >= 0; i--) {
        m = w->list[i];
        v = m->power * cp_age_weight(2, now - m->time);
        k = m->kind;
        REL_ACCUMULATE(a, 0, D_001DA4C8);
        REL_ACCUMULATE(b, 1, D_001DA508);
        REL_ACCUMULATE(c, 2, D_001DA548);
    }
    for (j = 1; j < PID_MAX; j++) {
        rel = &c->rel[j];
        x = func_001583A0(w->cid) ^ func_001583A0(j);
        if (w->out.lim[j][0] > 0)
            rel->a /= w->out.lim[j][0];
        rel->a /= 10;
        rel->a = rel->a * D_001DA648[x] / 100;
        rel->a = func_001523D8(rel->a, -1000, 1000);
        if (w->out.lim[j][1] > 0)
            rel->b /= w->out.lim[j][1];
        rel->b /= 10;
        rel->b = rel->b * D_001DA650[x] / 100;
        rel->b = func_001523D8(rel->b, -1000, 1000);
        if (w->out.lim[j][2] > 0)
            rel->c /= w->out.lim[j][2];
        rel->c /= 10;
        rel->c = rel->c * D_001DA658[x] / 100;
        rel->c = func_001523D8(rel->c, -1000, 1000);
    }
}
#undef REL_ACCUMULATE

extern unsigned char D_001D3914;                                /* scenario */

/* Add one memory to column `column` of the totals for everyone it names. Weights are -1, 0
 * or 1; the counts are kept per character, column and sign. */
#define REL_COLLECT(field, column, weights)                                     \
    do {                                                                        \
        if (weights[k]) {                                                       \
            for (j = 1; j < PID_MAX; j++) {                                     \
                int n = column;                                                 \
                int bit = 1 << j;                                               \
                if ((m->who | m->what) & bit) {                                 \
                    int at = (j * 3 + n) * 3;                                   \
                    used = cnt[at] + cnt[at + 1] + cnt[at + 2];                 \
                    weight = weights[k];                                        \
                    if (used < w->out.lim[j][n]) {                              \
                        RelVal *signs = sum[0] + weight;                        \
                        total = signs + j * 3 + 1;                              \
                        link = r.link[column][weight][j];                       \
                        total->field += v * link / 10;                          \
                        cnt[at + weight + 1]++;                                 \
                    }                                                           \
                    all[at + weight + 1]++;                                     \
                }                                                               \
            }                                                                   \
        }                                                                       \
    } while (0)

/* Set a relation value from its negative and positive totals, each averaged over at least
 * five memories, plus a bonus of up to 300 from the number of memories of each sign. */
#define REL_SETTLE(field, column, scales)                                       \
    {                                                                           \
        row = j * 3 + column;                                                   \
        bonus = 0;                                                              \
        if (cnt[row * 3] > 0) {                                                 \
            count = cnt[row * 3];                                               \
            if (count < 5)                                                      \
                count = 5;                                                      \
            bonus = all[row * 3] * -7;                                          \
            rel->field += sum[j][0].field / count;                              \
        }                                                                       \
        if (cnt[row * 3 + 2] > 0) {                                             \
            count = cnt[row * 3 + 2];                                           \
            if (count < 5)                                                      \
                count = 5;                                                      \
            bonus += all[row * 3 + 2] * 7;                                      \
            rel->field += sum[j][2].field / count;                              \
        }                                                                       \
        rel->field /= 10;                                                       \
        rel->field = rel->field * scales[x] / 100;                              \
        rel->field += func_001523D8(bonus, -300, 300);                          \
        rel->field = func_001523D8(rel->field, -1000, 1000);                    \
    }

/* Relations from memories (second rule set): each kind adds to a total by sign, up to the
 * per-character limit, and the totals are then averaged and scaled. */
void func_00154DA8(RelWork *w)
{
    RelVal sum[PID_MAX][3];
    int cnt[PID_MAX * 3 * 3];
    int all[PID_MAX * 3 * 3];
    Rel r;
    Chara *c;
    unsigned int now;
    int i;
    int j;
    Mem *m;
    int k;
    int v;
    int x;
    int weight;
    RelVal *total;
    int used;
    int link;
    int row;
    int count;
    int bonus;
    RelVal *rel;

    func_00155680(w->cid, &r);
    c = func_001596F8(w->cid);
    now = func_0015ABD0();
    func_001BD148(c->rel, 0, sizeof(c->rel));
    func_001BD148(sum, 0, sizeof(sum));
    func_001BD148(cnt, 0, sizeof(cnt));
    func_001BD148(all, 0, sizeof(all));
    for (i = w->out.n - 1; i >= 0; i--) {
        m = w->list[i];
        v = w->key[i] * cp_age_weight(2, now - m->time);
        k = m->kind;
        REL_COLLECT(a, 0, D_001DA4C8);
        REL_COLLECT(b, 1, D_001DA508);
        REL_COLLECT(c, 2, D_001DA548);
    }
    for (j = 1; j < PID_MAX; j++) {
        rel = &c->rel[j];
        x = func_001583A0(w->cid) ^ func_001583A0(j);
        REL_SETTLE(a, 0, D_001DA648);
        REL_SETTLE(b, 1, D_001DA650);
        REL_SETTLE(c, 2, D_001DA658);
        if (D_001D3914 == 5) {
            rel->a = 1000;
            rel->b = 1000;
            rel->c = 1000;
        }
    }
}
#undef REL_COLLECT
#undef REL_SETTLE

__asm__(".align 3");             /* old-as bug: keeps the lui below from becoming lw */

/* Reset a relation record, then let the current scene adjust it. */
void func_00155680(int cid, Rel *r)
{
    void (*f)(int cid, Rel *r);
    int scene;

    func_001556E0(r);
    scene = func_00167EE0();
    f = D_001DA760[scene];
    if (f != NULL)
        f(cid, r);
}

void func_001556E0(Rel *r)
{
    int i;

    for (i = 1; i < PID_MAX; i++) {
        r->p0[i] = 10;
        r->n0[i] = -10;
        r->p1[i] = 10;
        r->n1[i] = -10;
        r->p2[i] = 10;
        r->n2[i] = -10;
        r->zero[i] = 0;
    }
    r->set[0][0] = r->n0;
    r->set[0][1] = r->zero;
    r->set[0][2] = r->p0;
    r->set[1][0] = r->n1;
    r->set[1][1] = r->zero;
    r->set[1][2] = r->p1;
    r->set[2][0] = r->n2;
    r->set[2][1] = r->zero;
    r->set[2][2] = r->p2;
    r->link[0] = &r->set[0][1];
    r->link[1] = &r->set[1][1];
    r->link[2] = &r->set[2][1];
}

void func_001557B0(int cid, Rel *r)
{
    int t;
    int i;

    t = func_001583A0(cid);
    for (i = 1; i < PID_MAX; i++) {
        if (t != func_001583A0(i))
            r->p0[i] = D_001DA748[0];
    }
}

void func_00155820(int cid, Rel *r)
{
    int *p = func_00158C08(cid, 5);

    if (func_00158D50())
        r->p0[*p] = D_001DA748[1];
}

void func_00155870(int cid, Rel *r)
{
    int i;

    if (func_001586B0(cid)) {
        for (i = 1; i < PID_MAX; i++) {
            if (func_001586B0(i)) {
                r->p0[i] = D_001DA748[2];
                r->p2[i] = D_001DA748[3];
            }
        }
    }
}

void func_001558E8(int cid, Rel *r)
{
    switch (cid) {
    case 3:
        r->p2[1] = D_001DA748[4];
        r->p1[5] = D_001DA748[5];
        break;
    case 7:
        r->p2[1] = D_001DA748[6];
        r->p1[5] = D_001DA748[7];
        break;
    }
}

void func_00155940(int cid, Rel *r)
{
    if (cid != func_00159D20()) {
        r->p1[func_00159D20()] = D_001DA748[8];
        r->p2[func_00159D20()] = D_001DA748[9];
    }
}

void func_001559A0(int cid, Rel *r)
{
    int id[20];
    int n;
    int k;

    n = func_00158BC8(cid, id, 7, 0);
    if (n > 0) {
        k = id[0];
        r->p0[k] = D_001DA748[10];
    }
    if (n >= 2) {
        k = id[1];
        r->p0[k] = D_001DA748[11];
    }
    if (n >= 3) {
        k = id[2];
        r->p0[k] = D_001DA748[12];
    }
}

void func_00155A28(int cid, Rel *r)
{
    if (cid != func_00159D20())
        r->p2[func_00159D20()] = D_001DA748[13];
}

RelOut *func_00155A78(int cid)
{
#line 805
    ASSERT(cid >= PID_BEGIN && cid < PID_MAX);
    return &D_003151F0[cid];
}

void func_00155AD0(int v)
{
    D_001DA758 = v;
}

int func_00155AE0(void)
{
    return D_001DA758;
}

typedef struct { int v[16]; int next_head; } CpRelRow;   /* 68 bytes; table symbol points at v[0] */
typedef struct { int head; int v[16]; } CpRel;
extern CpRelRow D_00317204[];

void func_00155AF0(int idx, CpRel *out)
{
    int i;
    for (i = 0; i < 16; i++)
        out->v[i] = D_00317204[idx].v[i];
}

void func_00155B38(int cid)
{
}

/* Rebuild everything derived for a character. */
void func_00155B40(int cid)
{
    func_001591C0(cid);
    func_00152ED8(cid);
    func_00153D80(cid);
    func_00155C10(cid);
    func_001560F8(cid);
    func_00156300(cid);
    func_00157140(cid);
    func_001571D8(cid);
    func_00157548(cid);
    func_00157338(cid);
    func_001575D0(cid);
    do {                        /* the original does not tail-call */
        func_00155B38(cid);
    } while (0);
}

void func_00155BC0(int cid, int v)
{
    Chara *c = func_001596F8(cid);

    c->hist[c->nhist % 10] = v;
    c->nhist++;
}

/* Set the desires from the base table, the parameters and the memories. */
void func_00155C10(int cid)
{
    Chara *c;
    DesireInfo *d;
    int id[20];
    int score;
    int neg_sum;
    int cnt;
    int neg_cnt;
    int pos_sum;
    int pos_cnt;
    int a_sum;
    int b_sum;
    int maxpos;
    int a_cnt;
    int b_cnt;
    unsigned int now;
    int n;
    int i;
    Mem *m;
    int k;
    unsigned short pw;
    int v;

    c = func_001596F8(cid);
    d = func_00157688(cid);
    c->desire[1] = d->d1;
    c->desire[2] = d->d2;
    c->desire[3] = d->d3;
    c->desire[6] = d->d6;
    c->desire[7] = d->d7;
    c->desire[8] = func_00152BC8(cid);
    c->desire[14] = d->d14;
    v = func_00159880(cid);
    v += func_001598F8(cid);
    v += func_00159970(cid);
    v += func_001599E8(cid);
    v += func_00159A60(cid);
    c->desire[13] = 500 - v;
    c->desire[12] = func_00158B68(cid, id, 1, 1) > 0 ? func_00152C40(cid, id[0]) : 0;
    c->desire[15] = func_00158B68(cid, id, 1, 0) > 0 ? func_00152C08(cid, id[0]) : 0;
    c->desire[16] = func_00158B68(cid, id, 1, 2) > 0 ? func_00152C78(cid, id[0]) : 0;

    neg_sum = 0;
    now = func_0015ABD0();
    n = func_00158108(cid);
    neg_cnt = 0;
    pos_sum = 0;
    pos_cnt = 0;
    score = 0;
    cnt = 0;
    a_sum = 0;
    a_cnt = 0;
    b_sum = 0;
    b_cnt = 0;
    maxpos = 0;
    for (i = 0; i < n; i++) {
        m = &c->mem[i];
        k = m->kind;
        pw = m->power;
        if (D_001DA488[k] < 0) {
            neg_sum += pw;
            neg_cnt++;
        }
        if (func_00165588(m->tag)) {
            if (D_001DA488[k] < 0) {
                int rank = cp_rank(now - m->time);
                cnt++;
                score += pw * D_001DA470[1][rank];
            } else if (maxpos < pw) {
                maxpos = pw;
            }
        }
        if (D_001DA588[k]) {
            pos_cnt++;
            pos_sum += pw >> 1;
        }
        if (D_001DA5C8[k]) {
            a_cnt++;
            a_sum += pw;
        }
        if (D_001DA608[k]) {
            b_cnt++;
            b_sum += pw;
        }
    }
    if (cnt > 0) {
        score /= cnt * 10;
        score = score * ((int)sqrtf(cnt) + 3) / 4;
        if (score < maxpos)
            score = 0;
    }
    c->desire[9] = score;
    c->desire[4] = neg_cnt > 0 ? neg_sum / neg_cnt : 0;
    c->desire[5] = pos_cnt > 0 ? pos_sum / pos_cnt : 1;
    c->desire[10] = a_cnt > 0 ? a_sum / a_cnt : 0;
    c->desire[11] = b_cnt > 0 ? b_sum / b_cnt : 0;
    for (i = 0; i < 16; i++)
        D_00317204[cid].v[i] = c->desire[i + 1];
}

/* Feed the recent memories into the desires. */
void func_001560F8(int cid)
{
    unsigned int who = 0;
    int bad = 0;
    int other = 0;
    int neg = 0;
    int pos = 0;
    int all = 0;
    Chara *c;
    unsigned int now;
    int *p;
    int n;
    int i;
    Mem *m;
    int w;
    int pw;
    int bits;
    int nid;
    int kind;
    int hit;
    int id[20];

    c = func_001596F8(cid);
    now = func_0015ABD0();
    p = func_00158C08(cid, 1);
    if (func_00158D50() > 0)
        other = *p;
    func_00158C08(cid, 0);
    func_00158D50();
    n = func_00158108(cid);
    for (i = 0; i < n; i++) {
        m = &c->mem[i];
        pw = m->power;
        kind = m->kind;
        if (now - m->time < 31) {
            w = D_001DA488[kind];
            if (w < 0) {
                neg += pw;
                who |= m->who | m->what;
            }
            pos += (D_001DA588[kind] > 0) * pw;
            if (other > 0) {
                bits = (m->who | m->what) & (1 << other);
                if (bits) {
                    hit = -bits;    /* a second, redundant test (if-converted into movn) */
                    if (hit)
                        bad += w * pw;
                    all += w * pw;
                }
            }
        }
    }
    nid = func_00159560(func_00159538(cid), id);
    for (i = 0; i < nid; i++) {
        if (cid == id[i])
            continue;
        if (who & (1 << id[i])) {
            c->desire[4] += neg;
            break;
        }
    }
    c->desire[5] += pos;
    c->desire[12] += all;
    c->desire[15] += bad;
}

/* Run each desire's update. */
void func_00156300(int cid)
{
    Chara *c = func_001596F8(cid);
    int i;

    for (i = 1; i < PID_MAX; i++)
        c->desire[i] = D_001DBBE0[i](cid, c->desire[i]);
}

int func_00156380(int cid, int v)
{
    int place = func_00159538(cid);

    if (place == 11)
        v = func_001576A8(v, 1, 5);
    if (func_00165570(place))
        v = func_001576A8(v, 1, 6);
    if (func_00165528(0x800))
        v = func_001576A8(v, 1, 7);
    return v;
}

int func_00156420(int cid, int v)
{
    int place = func_00159538(cid);

    if (place == 14 || place == 15)
        v = func_001576A8(v, 2, 1);
    if (func_00165570(place))
        v = func_001576A8(v, 2, 2);
    if (func_00165528(0x801))
        v = func_001576A8(v, 2, 3);
    return v;
}

int func_001564B8(int cid, int v)
{
    int place = func_00159538(cid);

    if (func_00159560(place, 0) == 1)
        v = func_001576A8(v, 3, 7);
    if (place == 9)
        v = func_001576A8(v, 3, 8);
    if (func_0015C590() == 3)
        v = func_001576A8(v, 3, 9);
    return v;
}

int func_00156560(int cid, int v)
{
    int id[20];
    int n;
    int i;
    int r;
    int x;
    long zero = 0;              /* (permuter) a long zero is hoisted into s5, as in the original */

    n = func_00159560(func_00159538(cid), id);
    r = 0;
    for (i = 0; i < n; i++) {
        if (id[i] != cid) {
            func_00152C08(cid, id[i]);
            func_00152C40(cid, id[i]);
            r = func_00152C78(cid, id[i]);
            if (r > (int)zero)
                r = 0;
        }
    }
    v -= r;
    for (i = 0; i < n; i++) {
        x = func_00159A60(id[i]);
        if (cid != id[i] && x < 40) {
            v = func_001576A8(v, 4, 3);
            break;
        }
    }
    n = func_00159560(func_00159538(cid), id);
    for (i = 0; i < n; i++) {
        x = func_00159A60(id[i]);
        if (cid != id[i] && x < 10) {
            v = func_001576A8(v, 4, 4);
            break;
        }
    }
    return v;
}

int func_001566D8(int cid, int v)
{
    int id[20];
    int n;
    int i;
    int team;

    n = func_00159560(func_00159538(cid), id);
    if (func_0015C590() == 3)
        v = func_001576A8(v, 5, 5);
    team = func_001583A0(cid);
    for (i = 0; i < n; i++) {
        if (team != func_001583A0(id[i])) {
            v = func_001576A8(v, 5, 6);
            break;
        }
    }
    for (i = 0; i < n; i++) {
        if (cid != id[i] && team == func_001583A0(id[i])) {
            v = func_001576A8(v, 5, 7);
            break;
        }
    }
    return v;
}

int func_001567F8(int cid, int v)
{
    int money;
    int max;

    if (func_00165528(0x802))
        v = func_001576A8(v, 6, 1);
    if (func_00159538(cid) == 23)
        v = func_001576A8(v, 6, 2);
    money = func_001657F0(cid);
    max = func_00167E10(cid);
    if (max < money)
        v = func_001576A8(v, 6, 3);
    if (max > 0) {
        if (money * 100 / max < 51)
            v = func_001576A8(v, 6, 4);
    }
    return v;
}

int func_00156900(int cid, int v)
{
    int money;
    int max;
    int pct;

    money = func_001657F0(cid);
    max = func_00167E10(cid);
    if (max < money)
        v = func_001576A8(v, 7, 1);
    if (max > 0) {
        pct = money * 100 / max;
        if (pct < 41)
            v = func_001576A8(v, 7, 2);
        if (pct < 11)
            v = func_001576A8(v, 7, 3);
    }
    return v;
}

int func_001569D8(int cid, int v)
{
    int id[20];
    int n;
    int i;
    int a;
    int d;

    n = func_00159560(func_00159538(cid), id);
    a = func_00152BC8(cid);
    for (i = 0; i < n; i++) {
        if (cid != id[i] && func_00165598(cid, id[i])) {
            d = a - func_00152BC8(cid);         /* sic: id[i] intended */
            if (d >= -20 && d <= 20) {
                v = func_001576A8(v, 8, 1);
                break;
            }
        }
    }
    return v;
}

int func_00156AB8(int cid, int v)
{
    int adjust;
    int n;
    int i;

    if (func_001674F8(cid))
        v = func_001576A8(v, 9, 1);
    adjust = func_001677A8(cid) != 0;
    if (adjust)
        v = func_001576A8(v, 9, 2);
    n = func_00165F58(cid, 6);
    for (i = 0; i < n; i++)
        v = v * 12 / 10;
    return v;
}

int func_00156B70(int cid, int v)
{
    int id[20];
    int n;
    int i;
    int best;
    int x;

    n = func_00159560(func_00159538(cid), id);
    if (n >= 3) {
        best = -1000;
        for (i = 0; i < n; i++) {
            if (id[i] != cid) {
                x = func_00152CB0(id[i], cid);
                if (best < x)
                    best = x;
            }
        }
        v -= best / 3;
    }
    if (n == 1)
        v = func_001576A8(v, 10, 2);
    return v;
}

int func_00156C58(int cid, int v)
{
    int t;

    if (func_0015C590() == 3)
        v = func_001576A8(v, 11, 1);
    t = func_0015C830();
    if (t == 2)
        v = func_001576A8(v, 11, 2);
    if (t == 3)
        v = func_001576A8(v, 11, 3);
    if (t == 4)
        v = func_001576A8(v, 11, 4);
    if (t == 5)
        v = func_001576A8(v, 11, 5);
    if (func_00167928(cid) > 0)
        v = func_001576A8(v, 11, 6);
    if (cid == 4) {
        if (func_0015C8A0() > 0)
            v = func_001576A8(v, 11, 7);
    }
    return v;
}

int func_00156D88(int cid, int v)
{
    int *p;
    int id[20];
    int n;
    int i;
    int other;
    int place;

    p = func_00158C08(cid, 1);
    if (func_00158D50() > 0) {
        other = *p;
        place = func_00159538(cid);
        if (place == func_00159538(other) && func_00152C40(cid, other) >= 300)
            v = func_001576A8(v, 12, 3);
        n = func_00159560(place, id);
        for (i = 0; i < n; i++) {
            if (id[i] == cid || id[i] == other) {
                v = func_001576A8(v, 12, 4);
                break;
            }
        }
    }
    return v;
}

int func_00156E88(int cid, int v)
{
    return v;
}

int func_00156E90(int cid, int v)
{
    if (func_0015C590() == 3)
        v = func_001576A8(v, 14, 1);
    return v;
}

int func_00156ED8(int cid, int v)
{
    int *p;
    int other;
    int place;
    int oplace;
    int x;

    p = func_00158C08(cid, 1);
    if (func_00158D50() > 0) {
        other = *p;
        place = func_00159538(cid);
        oplace = func_00159538(other);
        x = func_00152C08(cid, other);
        if (place == oplace && x >= 300)
            v = func_001576A8(v, 15, 3);
        x = func_00152BC8(other);
        if (place == oplace && x < 31)
            v = func_001576A8(v, 15, 4);
        x = func_00152BC8(other);
        if (place == oplace && x < 11)
            v = func_001576A8(v, 15, 5);
    }
    return v;
}

int func_00156FD8(int cid, int v)
{
    int *p;
    int id[20];
    int n;
    int i;
    int other;
    int place;
    int oplace;
    int x;

    p = func_00158C08(cid, 1);
    if (func_00158D50() > 0) {
        other = *p;
        place = func_00159538(cid);
        oplace = func_00159538(other);
        x = func_00152C08(cid, other);
        if (place == oplace && x >= 300)
            v = func_001576A8(v, 16, 1);
        n = func_00159560(place, id);
        for (i = 0; i < n; i++) {
            if (id[i] == cid || id[i] == other) {
                v = func_001576A8(v, 16, 2);
                break;
            }
        }
        x = func_00152BC8(other);
        if (place == oplace && x < 31)
            v = func_001576A8(v, 16, 3);
        x = func_00152BC8(other);
        if (place == oplace && x < 11)
            v = func_001576A8(v, 16, 4);
    }
    return v;
}

/* Scale the desires by each status byte. */
void func_00157140(int cid)
{
    Chara *c = func_001596F8(cid);
    int j;
    int i;
    int k;

    for (j = 0; j < 32; j++) {
        k = c->stat[j];
        for (i = 1; i < PID_MAX; i++)
            c->desire[i] = c->desire[i] * D_001DA958[i - 1][k] / 100;
    }
}


/* Scale the desires by the parameter rules. */
void func_001571D8(int cid)
{
    int v[8];
    Chara *c;
    DesireRule *e;
    int i;
    int x;
    int desire;

    c = func_001596F8(cid);
    v[0] = func_00159880(cid);
    v[1] = func_001598F8(cid);
    v[2] = func_00159970(cid);
    v[3] = func_001599E8(cid);
    v[4] = func_00159A60(cid);
    v[5] = func_0015AF80();
    v[6] = func_00152BC8(cid);
    v[7] = func_00152E90(cid);
    for (i = 0, e = D_001DAA68; i < 299; i++, e++) {
        x = v[e->param];
        if (x >= e->lo && x <= e->hi) {
            desire = e->desire;
#line 1217 "cpdesire.c"
            ASSERT(desire > 0 && desire < GM_PERSON_DESIRE_MAX);
            c->desire[desire] = c->desire[desire] * e->pct / 1000;
        }
    }
}

void func_00157338(int cid)
{
    int k = func_00167EE0();
    void (*f)(int) = D_001DBC28[k];

    if (f != NULL)
        f(cid);
}

void func_00157380(int cid)
{
    Chara *c;

    if (func_001583A0(cid) != func_001583A0(func_00159D20())) {
        c = func_001596F8(cid);
        c->desire[12] *= 2;
    }
}

void func_001573D8(int cid)
{
    int *p = func_00158C08(cid, 5);
    Chara *c;

    if (func_00158D50() && cid == *p) {
        c = func_001596F8(cid);
        c->desire[9] *= 2;
    }
}

void func_00157438(int cid)
{
    int r = func_001586B0(cid);
    Chara *c = func_001596F8(cid);

    if (r)
        c->desire[5] /= 2;
    else if (cid != 8 && cid != 6)
        c->desire[5] = c->desire[5] * 15 / 10;
}

void func_001574C8(int cid)
{
    Chara *c = func_001596F8(cid);

    c->desire[4] /= 2;
}

void func_001574F8(int cid)
{
    Chara *c = func_001596F8(cid);

    c->desire[15] *= 2;
}

void func_00157520(int cid)
{
    Chara *c = func_001596F8(cid);

    c->desire[16] *= 2;
}

void func_00157548(int cid)
{
    Chara *c = func_001596F8(cid);
    int i;

    for (i = 1; i < PID_MAX; i++)
        c->desire[i] = c->desire[i] * func_001660D0(cid, i) / 100;
}

/* Divide each desire by how many history entries name it. */
void func_001575D0(int cid)
{
    int cnt[PID_MAX];
    Chara *c;
    int i;
    unsigned char *s;

    for (i = 1; i < PID_MAX; i++)
        cnt[i] = 1;
    c = func_001596F8(cid);
    s = c->hist;
    for (i = 0; i < 10; i++)
        cnt[*s++]++;
    for (i = 1; i < PID_MAX; i++)
        c->desire[i] /= cnt[i];
}

DesireInfo *func_00157688(int cid)
{
    return &D_001DA790[cid];
}

/* Scale v by factor k (1-based) of the desire, in thousandths. */
int func_001576A8(int v, int desire, int k)
{
    return v * D_001DA910[desire][k - 1] / 1000;
}

/* Scale a relation's desires by the relation rules. */
void func_001576E8(int cid, int other, int *desire)
{
    int v[3];
    DesireRule *param;
    int i;
    int x;

    if (cid < PID_MAX && other < PID_MAX) {
        v[0] = func_00152C08(cid, other);
        v[1] = func_00152C40(cid, other);
        v[2] = func_00152C78(cid, other);
        for (i = 0, param = D_001DB870; i < 73; i++, param++) {
            x = v[param->param];
            if (x >= param->lo && x <= param->hi) {
#line 1546 "cpdesire.c"
                ASSERT(param->desire > 0 && param->desire < GM_PERSON_DESIRE_MAX);
                desire[param->desire] = desire[param->desire] * param->pct / 1000;
            }
        }
    }
}

/* Record a memory, its power scaled by the status bytes. */
Mem *func_00157820(int cid, unsigned int time, unsigned char sub, int who, int what,
                   unsigned short tag, unsigned char kind, int power)
{
    Chara *c;
    short *tbl;
    Mem *m;
    int i;

    c = func_001596F8(cid);
    if (time == -1)
        time = func_0015ABD0();
    if (sub == 0)
        sub = func_00159538(cid);
    tbl = D_001DBC78;
    if (D_001DA488[kind] != 0) {
        if (D_001DA488[kind] < 0)
            tbl = D_001DBC68;
        else
            tbl = D_001DBC58;
    }
    power *= 100;
    for (i = 0; i < 32; i++)
        power = power * tbl[c->stat[i]] / 100;
    m = func_00151380(c, time, sub, who, what, tag, kind, power / 100);
    func_00152ED8(cid);
    func_00153D80(cid);
    return m;
}

Mem *func_001579A8(int cid, unsigned int time, unsigned char sub, int who, int what,
                   unsigned short tag, unsigned char kind, int power)
{
    return func_00157820(cid, time, sub, who, what, tag, kind, power);
}

Mem *func_001579C8(int cid, unsigned int time, unsigned char sub, int who, int what,
                   unsigned short tag, unsigned char kind, int power)
{
    return func_001579A8(cid, time, sub, func_00159618(who), func_00159618(what), tag, kind, power);
}

Mem *func_00157A70(int cid, unsigned int time, unsigned char sub, int who, int what,
                   unsigned short tag, int unused, unsigned char kind, int power)
{
    return func_00157820(cid, time, sub, func_00159618(who), func_00159618(what), tag, kind, power);
}

void func_00157B18(int cid)
{
    do {
        func_00151B18(func_001596F8(cid));
    } while (0);
}

void func_00157B40(int cid)
{
    do {
        func_00151B68(func_001596F8(cid));
    } while (0);
}

void func_00157B68(int cid)
{
    do {
        func_00151F18(func_001596F8(cid));
    } while (0);
}

void func_00157B90(int cid)
{
    do {
        func_00151F30(func_001596F8(cid));
    } while (0);
}

void func_00157BB8(int cid, const char *name)
{
    do {
        hhFileLoadByName(name, func_001596F8(cid)->mem);
    } while (0);
}

void func_00157BE8(int cid, void *src, int size)
{
    int max = func_00158178(cid);
    Chara *c;

    if (max < size)
        size = max;
    c = func_001596F8(cid);
    do {
        func_001BCF94(c->mem, src, size);
    } while (0);
}

/* Call f on each used memory. */
void func_00157C48(int cid, int who, void (*f)(Mem *m, int who))
{
    Chara *c = func_001596F8(cid);
    int id = func_00159618(who);
    int n = func_00158108(cid);
    int i;
    Mem *m;

    for (i = 0; i < n; i++) {
        m = &c->mem[i];
        if (m->type != 0)
            f(m, id);
    }
    func_00152ED8(cid);
}

void func_00157CF8(Mem *m, int id)
{
    if ((m->who | m->what) & id) {
        if (D_001DA4C8[m->kind] + D_001DA508[m->kind] + D_001DA548[m->kind] < 0)
            func_001523B0(m, 90, 2);
    }
}

void func_00157D68(int cid, int who)
{
    func_00157C48(cid, who, func_00157CF8);
}

void func_00157D88(Mem *m)
{
    if ((m->type == 1 || m->type == 2) && D_001DA488[m->kind] < 0) {
        if (m->type == 1)
            func_001523B0(m, 70, 3);
        if (m->type == 2)
            do {
                func_001523B0(m, 90, 3);
            } while (0);
    }
}

void func_00157E10(int cid)
{
    func_00157C48(cid, 0, (void *)func_00157D88);
}

void func_00157E30(Mem *m)
{
    if (m->tag >= 931 && m->tag <= 955 && D_001DA488[m->kind] < 0)
        func_001523B0(m, 120, 4);
}

void func_00157E88(int cid)
{
    func_00157C48(cid, 0, (void *)func_00157E30);
}

/* Old as needs both directives to preserve the lui at 0x157EB4. */
__asm__(".align 3\n.align 3");
void func_00157EA8(Mem *m)
{
    if (D_001DA5C8[m->kind] > 0)
        func_001523B0(m, 120, 5);
}

void func_00157EE0(int cid)
{
    func_00157C48(cid, 0, (void *)func_00157EA8);
}

void func_00157F00(Mem *m)
{
    if (D_001DA608[m->kind] > 0)
        func_001523B0(m, 120, 6);
}

void func_00157F38(int cid)
{
    func_00157C48(cid, 0, (void *)func_00157F00);
}

void func_00157F58(int cid, int pct)
{
    Chara *c = func_001596F8(cid);
    int n = func_00158108(cid);
    int i;
    Mem *m;


    for (i = 0; i < n; i++) {
        m = &c->mem[i];
        if (m->type != 0 && D_001DA488[m->kind] > 0)
            func_001523B0(m, pct + 100, 8);
    }
    func_00152ED8(cid);
}

void func_00158018(void)
{
    Chara *c = func_001596F8(3);
    int n = func_00158108(3);
    int i;
    Mem *m;


    for (i = 0; i < n; i++) {
        m = &c->mem[i];
        if (m->type != 3)
            m->type = 0;
    }
    func_00152ED8(3);
}

/* Count the memories of a type. */
int func_00158088(int cid, int type)
{
    int cnt = 0;
    Chara *c = func_001596F8(cid);
    int n = func_00158108(cid);
    int i;

    for (i = 0; i < n; i++) {
        if (c->mem[i].type == type)
            cnt++;
    }
    return cnt;
}

/* Memory slots, rounded up to 32. */
int func_00158108(int cid)
{
    int n = func_001585A8(cid) + func_00158600(cid) + func_00158658(cid);

    return (n + 31) / 32 * 32;
}

int func_00158178(int cid)
{
    return func_00158108(cid) * sizeof(Mem);
}

void func_001581A0(int cid)
{
    do {
        func_001581C0(cid, 1, 1);
    } while (0);
}

/* Push an emotion n times into the status ring. */
void func_001581C0(int cid, int emo, int n)
{
    Chara *c;
    int i;

    if (emo < 1 || emo > 7) {
        func_001433A8("[ERROR] 感情番号 %d は無茶な値です。「普通」に差し替えます\n", emo);
        emo = 1;
    }
    c = func_001596F8(cid);
    for (i = 0; i < n; i++) {
        c->stat[c->epos] = emo;
        c->epos = (c->epos + 1) & 31;
    }
}

int func_00158250(int cid, int emo)
{
    Chara *c = func_001596F8(cid);
    int cnt = 0;
    int i;

    for (i = 0; i < 32; i++) {
        if (c->stat[i] == emo)
            cnt++;
    }
    return cnt;
}

int func_001582A8(int cid, int emo)
{
    return func_00158250(cid, emo) * 100 / 32;
}

/* The most frequent emotion. */
int func_001582F0(int cid)
{
    int cnt[8];
    Chara *c;
    int i;
    int best;

    for (i = 0; i < 8; i++)
        cnt[i] = 0;
    c = func_001596F8(cid);
    for (i = 0; i < 32; i++)
        cnt[c->stat[i]]++;
    best = 1;
    for (i = 2; i < 8; i++) {
        if (cnt[best] < cnt[i])
            best = i;
    }
    return best;
}

int func_001583A0(int cid)
{
#line 48 "cpconst.c"
    ASSERT(cid >= PID_BEGIN && cid < PID_MAX);
    return D_001DBC88[cid].team;
}

int func_001583F8(int cid)
{
#line 61 "cpconst.c"
    ASSERT(cid >= PID_BEGIN && cid < PID_MAX);
    return D_001DBC88[cid].x0;
}

/* The character's kind, by its kind function. */
int func_00158450(int cid)
{
    int (*kind[6])(void) = {
        func_001584F8, func_00158500, func_00158508,
        func_00158510, func_00158518, func_00158520,
    };

#line 85 "cpconst.c"
    ASSERT(cid >= PID_BEGIN && cid < PID_MAX);
    return kind[D_001DBC88[cid].kind]();
}

/* Two strings no code uses follow the table (0x206A28). */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.asciz \"%dlist\\n\"\n.asciz \"%2d:%s\\n\"\n# EVA2-ASM-END\n");

int func_001584F8(void)
{
    return 0;
}

int func_00158500(void)
{
    return 1;
}

int func_00158508(void)
{
    return 2;
}

int func_00158510(void)
{
    return 3;
}

int func_00158518(void)
{
    return 4;
}

int func_00158520(void)
{
    return func_00164CA0(0xA09) ? 1 : 4;
}

int func_00158550(int cid)
{
    return func_001585A8(cid) + func_00158600(cid) + func_00158658(cid);
}

int func_001585A8(int cid)
{
#line 187 "cpconst.c"
    ASSERT(cid >= PID_BEGIN && cid < PID_MAX);
    return D_001DBC88[cid].mem_s;
}

int func_00158600(int cid)
{
#line 199 "cpconst.c"
    ASSERT(cid >= PID_BEGIN && cid < PID_MAX);
    return D_001DBC88[cid].mem_m;
}

int func_00158658(int cid)
{
#line 211 "cpconst.c"
    ASSERT(cid >= PID_BEGIN && cid < PID_MAX);
    return D_001DBC88[cid].mem_l;
}

int func_001586B0(int cid)
{
    return D_001DBC88[cid].b3;
}

int func_001586C8(int cid)
{
    return D_001DBC88[cid].xC;
}

int func_001586E0(int cid)
{
    int v = D_001DBC88[cid].xE;

    if (cid == 1) {
        if (func_00165700() == 0)
            v = 3;
    }
    return func_0015C830() < 4 ? v : 34;
}

int func_00158740(int a, int b, int k)
{
    return D_001DBD98[k](a, b);
}

/* List the characters present; returns the count. */
int func_00158770(int unused, int *id)
{
    int cid;
    int n = 0;

    for (cid = 1; cid < PID_MAX; cid++) {
        if (func_00166C10(cid)) {
            *id++ = cid;
            n++;
        }
    }
    return n;
}

int func_001587D8(int cid, int *id)
{
    return func_00158AB8(cid, id, func_00158770(cid, id));
}

int func_00158818(int cid, int *id)
{
    int n = func_00158770(cid, id);

    return func_00158AB8(func_00159D20(), id, n);
}

int func_00158858(int cid, int *id)
{
    int n = func_00158AB8(cid, id, func_00158770(cid, id));

    return func_00158AB8(func_00159D20(), id, n);
}

int func_001588B0(int unused, int *out)
{
    int id;
    int n = 0;

    for (id = 1; id < PID_MAX; id++) {
        if (func_00166C10(id) && func_00168090(id)) {
            *out++ = id;
            n++;
        }
    }
    return n;
}

extern int func_00166C10(int id);
extern int func_001680F8(int id);

int func_00158928(int unused, int *out)
{
    int id, n = 0;
    for (id = 1; id < 17; id++) {
        if (func_00166C10(id) && func_001680F8(id)) {
            *out++ = id;
            n++;
        }
    }
    return n;
}

int func_001589A0(int cid, int *id)
{
    return func_00158AB8(cid, id, func_00158928(cid, id));
}

int func_001589E0(int x, int *out)
{
    int id;
    int n = 0;

    for (id = 1; id < PID_MAX; id++) {
        if (func_00166C10(id) && func_001682D0(x, id)) {
            *out++ = id;
            n++;
        }
    }
    return n;
}

int func_00158A68(int cid, int *id)
{
    return func_00158AB8(16, id, func_00158AB8(cid, id, func_00158770(cid, id)));
}

/* Drop cid from the list; returns the new count. */
int func_00158AB8(int cid, int *id, int n)
{
    int *s = id;
    int k = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (s[i] != cid)
            id[k++] = s[i];
    }
    return k;
}

void func_00158AF8(int cid, int *id, int n, int k)
{
    do {
        func_00158E40(cid, id, n, k);
    } while (0);
}

/* Reverse the list. */
void func_00158B18(int *id, int n)
{
    int i;
    int t;

    for (i = 0; i < n / 2; i++) {
        t = id[i];
        id[i] = id[n - 1 - i];
        id[n - 1 - i] = t;
    }
}

int func_00158B68(int cid, int *id, int sel, int k)
{
    int n = func_00158740(cid, (int)id, sel);

    func_00158AF8(cid, id, n, k);
    return n;
}

int func_00158BC8(int cid, int *id, int sel, int k)
{
    int n = func_00158B68(cid, id, sel, k);

    func_00158B18(id, n);
    return n;
}

int *func_00158C08(int cid, int k)
{
    func_00158AF8(cid, D_00317688, func_00158CA8(cid, D_00317688), k);
    return D_00317688;
}

int *func_00158C68(int cid, int k)
{
    func_00158C08(cid, k);
    func_00158B18(D_00317688, func_00158D50());
    return D_00317688;
}

int func_00158CA8(int cid, int *out)
{
    int id;

    D_003176CC = 0;
    for (id = 1; id < PID_MAX; id++) {
        if (id != cid && func_00166B80(cid) == 1) {
            out[D_003176CC] = id;
            D_003176CC++;
        }
    }
    return D_003176CC;
}

int func_00158D50(void)
{
    return D_003176CC;
}

/* Sort the list: swap whenever cmp says the pair is out of order. */
void func_00158D60(int cid, int *id, int n, CpCmp cmp)
{
    Chara *c = func_001596F8(cid);
    int i;
    int j;
    int t;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (cmp(c, id[i], id[j])) {
                t = id[i];
                id[i] = id[j];
                id[j] = t;
            }
        }
    }
}

__asm__(".align 3");             /* old-as bug: keeps the lui below from becoming lw */
void func_00158E40(int cid, int *id, int n, int k)
{
    func_00158D60(cid, id, n, D_001DBDC0[k]);
}

int func_00158E68(Chara *c, int a, int b)
{
    return c->rel[a].a < c->rel[b].a;
}

int func_00158EA0(Chara *c, int a, int b)
{
    return c->rel[a].b < c->rel[b].b;
}

int func_00158ED8(Chara *c, int a, int b)
{
    return c->rel[a].c < c->rel[b].c;
}

int func_00158F10(Chara *c, int a, int b)
{
    RelVal *p = &c->rel[a];
    RelVal *q = &c->rel[b];

    return p->a + p->b + p->c < q->a + q->b + q->c;
}

int func_00158F68(Chara *c, int a, int b)
{
    return func_00152BC8(a) < func_00152BC8(b);
}

int func_00158FA8(Chara *c, int a, int b)
{
    return func_001596F8(a)->desire[9] < func_001596F8(b)->desire[9];
}

int func_00158FF0(Chara *c, int a, int b)
{
    RelVal *p = &c->rel[a];
    RelVal *q = &c->rel[b];

    return abs(p->a) + abs(p->b) + abs(p->c) < abs(q->a) + abs(q->b) + abs(q->c);
}

int func_00159078(Chara *c, int a, int b)
{
    return func_001672B0(a) < func_001672B0(b);
}

int func_001590B8(Chara *c, int a, int b)
{
    int x = func_001596F8(a)->desire[9] * func_001672B0(a);

    return x < func_001596F8(b)->desire[9] * func_001672B0(b);
}

void func_00159128(void)
{
    if (D_003176D0 == NULL) {
        D_001DBDE4 = 0;
        D_001DBDE8 = 0;
        D_003176D0 = func_001171F8((void *)func_00159230, NULL, NULL);
    }
}

void func_00159180(void)
{
    if (D_003176D0 != NULL) {
        func_001172A0(D_003176D0);
        D_003176D0 = NULL;
    }
}

/* Wait for this character's frame slot. */
void func_001591C0(int cid)
{
    while (D_001D3A38 % PID_MAX != cid && func_0015D928(D_001D3A38) == 0)
        hhTaskTrans();
}

void func_00159230(void)
{
    D_001DBDE4++;
    if (D_001DBDE8 < D_001DBDE4) {
        D_001DBDE4 = 0;
        D_001DBDE8 = 0;
    }
}



/* Lay out each character's memory area. */
void func_00159268(void)
{
    int cid;
    int offset = 0;

    func_001594D8();
    func_00159128();
    for (cid = 1; cid < PID_MAX; cid++) {
        D_00314F88[cid] = offset;
        func_001433A8("offset[%d] = %d\n", cid, offset);
        offset += func_00158108(cid);
#line 352 "gmchara.c"
        ASSERT(offset <= GM_MEMORY_AREA_MAX);
    }
    D_00314F88[0] = 0xA1FA;
    func_001433A8("Tail: %d\n", offset);
}

void func_00159340(void)
{
    func_00159180();
    func_001594D8();
}




void func_00159360(int cid, int x)
{
    Chara *c = func_001596F8(cid);
    int i;

    func_00180330(cid, 1, 100);
    func_00180330(cid, 2, 100);
    func_00180330(cid, 3, 100);
    func_00180330(cid, 4, 100);
    func_00180330(cid, 5, 100);
    func_0015DB78(c->mem, x, cid);
    func_001433A8("-------------------------\n");
    for (i = 0; i < 3; i++)
        D_001DBDF0[i](cid);
    do {
        func_001433A8("-------------------------\n");
    } while (0);
}

/* Install the hooks; missing ones get the defaults. */
void func_00159448(void *hooks)
{
    __builtin_memcpy(&D_00333A20, hooks, sizeof(GmHooks));
    if (D_00333A20.f0 == NULL)
        D_00333A20.f0 = func_00159518;
    if (D_00333A20.place == NULL)
        D_00333A20.place = func_00159520;
    if (D_00333A20.here == NULL)
        D_00333A20.here = func_00159528;
}

void func_001594C0(void)
{
    func_001594D8();
}

void func_001594D8(void)
{
    D_00333A20.f0 = func_00159518;
    D_00333A20.place = func_00159520;
    D_00333A20.here = func_00159528;
    D_00333A20.fC = func_00159530;
}

int func_00159518(int cid)
{
    return -1;
}

int func_00159520(int cid)
{
    return 0;
}

int func_00159528(int place, int *id)
{
    return 0;
}

void func_00159530(void) {
}

int func_00159538(int cid)
{
    return D_00333A20.place(cid);
}

int func_00159560(int place, int *id)
{
    return D_00333A20.here(place, id);
}

int func_00159588(int cid)
{
    return D_00333A20.f0(cid);
}

/* A who/what bit mask back to an id. */
int func_001595B0(unsigned int bits)
{
    int i;

    if (bits & 0xFFFFFF) {
        for (i = 1; i < PID_MAX; i++) {
            if (bits & (1 << i))
                return i;
        }
    }
    if (bits & 0xFF000000)
        return (bits >> 24) + 16;
    return 0;
}

/* An id to its who/what bit mask. */
int func_00159618(int id)
{
    int bits = 0;

    if (id >= PID_BEGIN && id < PID_MAX)
        bits = 1 << id;
    else if (id >= PID_MAX)
        bits = (id - 16) << 24;
    return bits;
}

int func_00159650(int kind)
{
    return D_001DA488[kind];
}

__asm__(".align 3");             /* old-as bug: keeps a lui below from becoming lb */
int func_00159668(int kind)
{
    return D_001DA4C8[kind];
}

int func_00159680(int kind)
{
    return D_001DA508[kind];
}

int func_00159698(int kind)
{
    return D_001DA548[kind];
}

int func_001596B0(int kind)
{
    return D_001DA588[kind];
}

__asm__(".align 3");             /* old-as bug: keeps a lui below from becoming lb */
int func_001596C8(int kind)
{
    return D_001DA5C8[kind];
}

int func_001596E0(int kind)
{
    return D_001DA608[kind];
}

/* The character record, with its memory area attached. */
Chara *func_001596F8(int cid)
{
    Chara *c;

#line 720 "gmchara.c"
    ASSERT(cid >= PID_BEGIN && cid < PID_MAX);
    ASSERT(_memory_offset_table[ 0 ] == 0xa1fa);
    c = &D_00333E78.chara[cid - 1];
    c->mem = &D_00333E78.mem[_memory_offset_table[cid]];
    return c;
}

int func_001597B8(Chara *c)
{
    return c - D_00333E78.chara + 1;
}

/* Dump the memories (the format has one %d too many). */
void func_001597E0(int cid)
{
    Chara *c = func_001596F8(cid);
    int n = func_00158108(cid);
    int i;
    Mem *m;

    for (i = 0; i < n; i++) {
        m = &c->mem[i];
        if (m->type != 0)
            func_001433A8("%d\t%d\t%d\t%d\n", m->time, m->power, func_00159650(m->kind));
    }
}

int func_00159880(int cid)
{
    return func_00180300(cid, 1);
}

void func_00159898(int cid, int v)
{
    func_00180330(cid, 1, v);
}

void func_001598B8(int cid, int v)
{
    func_00180388(cid, 1, v);
}

void func_001598D8(int cid, int v)
{
    func_001803D8(cid, 1, v);
}

int func_001598F8(int cid)
{
    return func_00180300(cid, 2);
}

void func_00159910(int cid, int v)
{
    func_00180330(cid, 2, v);
}

void func_00159930(int cid, int v)
{
    func_00180388(cid, 2, v);
}

void func_00159950(int cid, int v)
{
    func_001803D8(cid, 2, v);
}

int func_00159970(int cid)
{
    return func_00180300(cid, 3);
}

void func_00159988(int cid, int v)
{
    func_00180330(cid, 3, v);
}

void func_001599A8(int cid, int v)
{
    func_00180388(cid, 3, v);
}

void func_001599C8(int cid, int v)
{
    func_001803D8(cid, 3, v);
}

int func_001599E8(int cid)
{
    return func_00180300(cid, 4);
}

void func_00159A00(int cid, int v)
{
    func_00180330(cid, 4, v);
}

void func_00159A20(int cid, int v)
{
    func_00180388(cid, 4, v);
}

void func_00159A40(int cid, int v)
{
    func_001803D8(cid, 4, v);
}

int func_00159A60(int cid)
{
    return func_00180300(cid, 5);
}

void func_00159A78(int cid, int v)
{
    func_00180330(cid, 5, v);
}

void func_00159A98(int cid, int v)
{
    func_00180388(cid, 5, v);
}

void func_00159AB8(int cid, int v)
{
    func_001803D8(cid, 5, v);
}

void func_00159AD8(void)
{
    Chara *c = func_001596F8(3);

    D_00336278.c = *c;
}

/* Restore character 3's saved record, keeping two blocks of the current one. */
void func_00159BA0(void)
{
    CharaSave tmp;
    Chara *c;
    int k;

    k = func_00167848(3);
    c = func_001596F8(3);
    tmp = D_00336278;
    tmp.c.x60 = c->x60;
    tmp.c.x6C = c->x6C;
    tmp.c.x84 = c->x84;
    *c = tmp.c;
    func_00158018();
    func_00167868(3, k);
}
