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

typedef struct Chara {
    char pad0[0x20];
    unsigned char hist[10];         /* +0x020 last ten events */
    char pad2A;
    unsigned char nhist;            /* +0x02B */
    unsigned char b2C;              /* +0x02C */
    char pad2D[0x1F0 - 0x2D];
    unsigned char param0;           /* +0x1F0 */
    unsigned char param1;           /* +0x1F1 */
    short last;                     /* +0x1F2 */
    unsigned char rank[0x44];       /* +0x1F4 */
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
    char pad4[0x19C - 4];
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
extern int func_00152CB0(int id, int i);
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
extern void func_001591C0(void);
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

unsigned char func_00152DE0(int cid, int rank)
{
    unsigned char buf[32];

#line 129
    ASSERT(rank>0);
    func_0015F840(func_001596F8(cid)->rank, buf, 1, 1);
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
#define CP_GATHER(w, m, now)                                                                  \
    do {                                                                                      \
        if ((m)->type != 0) {                                                                 \
            v = (m)->power * D_001DA470[(w)->a][cp_rank((now) - (m)->time)];                  \
            (w)->key[(w)->head.n] = v;                                                        \
            (w)->list[(w)->head.n++] = (m);                                                   \
            (w)->head.total += v * D_001DA488[(m)->kind];                                     \
        }                                                                                     \
    } while (0)

#ifdef NON_MATCHING /* registers: the original keeps head.n in memory and the rank loop in other registers */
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
#else
INCLUDE_ASM("asm/nonmatchings/cpget", func_00153148);
#endif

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

#ifdef NON_MATCHING /* the original leaves the call delay slots after li.d and a nop unfilled */
void func_00153CC8(void)
{
    int i;

    for (i = 0; i < 300; i++)
        D_00316D50[i] = pow((i + 50) * 0.8f, -2.0) * 80000.0 * 0.5;
}
#else
INCLUDE_ASM("asm/nonmatchings/cpget", func_00153CC8);
#endif

/* The double 80000.0 is 8-aligned after the C strings. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 8\n# EVA2-ASM-END\n");
INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206930);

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

INCLUDE_ASM("asm/nonmatchings/cpget", func_00153F60);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00154850);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00154DA8);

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

#ifdef NON_MATCHING /* registers: the original loads the id into v1 and the table address into v0 */
void func_001559A0(int cid, Rel *r)
{
    int id[20];
    int n;

    n = func_00158BC8(cid, id, 7, 0);
    if (n > 0)
        r->p0[id[0]] = D_001DA748[10];
    if (n >= 2)
        r->p0[id[1]] = D_001DA748[11];
    if (n >= 3)
        r->p0[id[2]] = D_001DA748[12];
}
#else
INCLUDE_ASM("asm/nonmatchings/cpget", func_001559A0);
#endif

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
    func_001591C0();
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

INCLUDE_ASM("asm/nonmatchings/cpget", func_00155C10);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001560F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156300);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156380);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156420);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001564B8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156560);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001566D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001567F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156900);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001569D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156AB8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156B70);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156C58);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156D88);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156E88);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156E90);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156ED8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00156FD8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157140);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206940);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001571D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157338);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157380);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001573D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157438);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001574C8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001574F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157520);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157548);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001575D0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157688);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001576A8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001576E8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157820);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001579A8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001579C8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157A70);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157B18);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157B40);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157B68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157B90);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157BB8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157BE8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157C48);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157CF8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157D68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157D88);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157E10);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157E30);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157E88);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157EA8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157EE0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157F00);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157F38);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00157F58);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158018);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158088);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158108);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158178);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001581A0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001581C0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158250);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001582A8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001582F0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001583A0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001583F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158450);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001584F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158500);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158508);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158510);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158518);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158520);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158550);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001585A8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158600);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158658);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001586B0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001586C8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001586E0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158740);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158770);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001587D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158818);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158858);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001588B0);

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

INCLUDE_ASM("asm/nonmatchings/cpget", func_001589A0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001589E0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158A68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158AB8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158AF8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158B18);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158B68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158BC8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158C08);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158C68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158CA8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158D50);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158D60);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158E40);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158E68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158EA0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158ED8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158F10);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158F68);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158FA8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00158FF0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159078);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001590B8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159128);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159180);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001591C0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159230);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206A00);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206A10);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159268);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159340);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206A50);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206A60);

INCLUDE_RODATA("asm/nonmatchings/cpget", D_00206A80);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159360);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159448);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001594C0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001594D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159518);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159520);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159528);

void func_00159530(void) {
}

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159538);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159560);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159588);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001595B0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159618);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159650);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159668);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159680);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159698);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001596B0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001596C8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001596E0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001596F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001597B8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001597E0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159880);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159898);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001598B8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001598D8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001598F8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159910);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159930);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159950);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159970);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159988);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001599A8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001599C8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_001599E8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159A00);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159A20);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159A40);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159A60);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159A78);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159A98);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159AB8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159AD8);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159BA0);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159D20);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159D30);

INCLUDE_ASM("asm/nonmatchings/cpget", func_00159D40);
