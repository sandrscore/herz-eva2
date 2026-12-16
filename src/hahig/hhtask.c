#include "common.h"

extern HHObject *hhObjectCreate(void);
extern void *hhMemPoolAlloc(void *pool);
extern void hhMemPoolFree(void *pool, void *p);
extern void func_00122820(HHObject *obj, void *draw);           /* draw callback set */
extern void hhObjectUpdatePrioSet(HHObject *obj, int prio);
extern HHObject *func_001214A8(HHObject *self, int id);         /* object by ID */
extern void func_00127490(HHObject *obj, int id);               /* motion set */
extern void func_0011E130(HHObject *obj, int node, HHObject *target);
extern void func_0011F1A0(HHObject *obj, int v);
void func_001354C0();
void func_001356C8();
void func_001359C0(void);
void func_001359C8();
HHObject *func_00135A08(void);
void func_00135B10(HHObject *self, int id);
#include "hahig/hhobject.h"
#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

/* Statement form: a constant condition still emits its strings (the ?: form folds them away). */
#define HH_ASSERTMSG_STMT(e, msg)                                                                 \
    if (!(e)) {                                                                                   \
        D_00215848 = #e;                                                                          \
        D_00215844 = __FUNCTION__;                                                                \
        D_0021583C = __FILE__;                                                                    \
        D_00215840 = __LINE__;                                                                    \
        func_00134B58 msg;                                                                        \
    }

extern void *D_002C06D0;                                        /* MotionLink work pool */
extern HHObject *hhObjectGetByID(int id);
extern void hhObjectDestroy(HHObject *obj);
extern void func_001213D8(HHObject *obj, int show);
extern void func_001214E0(HHObject *self, HHObject *parent);    /* parent set */
extern void func_00123280(HHObject *self, int on);
extern void func_00127648(HHObject *self);
extern void func_00127710(HHObject *self);
extern HHObject *func_00122A38(HHObject *self);                 /* next in group ring */
extern void func_00120FF8(int type, void *msg, void *lookup);   /* register object class */
extern void *func_00119868(int a, int size);                    /* create work pool */
extern void func_00119C70(void *pool, const char *name);
extern void func_00119CB8(void *pool);
int func_001357F8(HHObject *self, int msg, unsigned short *param);
void *func_00135970(int msg);

/* MotionLink ("ML"): an object that carries another object (by ID) as its child. */
typedef struct HHMotionLink {
    HHObject *obj;              /* +0 */
    int id;                     /* +4 */
} HHMotionLink;

void func_001354B8(void) {
}

typedef union HHTaskKeyCursor { short *s; void *v; } HHTaskKeyCursor;

/* Track: play (0), stop (1) or follow (2) another object's motion, by ID; every key at the
 * current frame applies. A MotionLink stands for the object it carries. */
void func_001354C0(HHObject *self, int track, short **keyp)
{
    HHTaskKeyCursor *cursor = (HHTaskKeyCursor *)keyp;
    register short *key __asm__("$6") = cursor->s;
    register HHMotionData *m __asm__("$7") = self->motion;
    int frame = ((short *)&m->frame)[1];
    short *q, *p;
    int next, f;
    unsigned int i;
    short *dispatch;

    q = key;
    if (frame < key[0]) {
        do {
            p = q - 4;
            *keyp = p;
            q = p;
        } while (((short *)&m->frame)[1] < p[0]);
        __asm__("" : "+r"(p));
        key = p;
    }
    {
        short *t;
        register int nextFrame __asm__("$4");
        short nx;
        int limit;
        register HHMotionClip *clip __asm__("$3");

        dispatch = key;
        next = key[4];
        f = m->frame.part.whole;
        if (f >= next) {
            clip = m->clip;
            if (next != clip->end) {
                /* The forward loop reuses the key and motion registers. */
                register HHMotionClip *last __asm__("$6");
                register int whole __asm__("$7");

                whole = f;
                last = clip;
                do {
                    nx = dispatch[8];
                    t = dispatch + 4;
                    nextFrame = nx;
                    /* Keep the advancing cursor separate from the store source. */
                    __asm__("" : "=r"(dispatch) : "0"(t));
                    *keyp = t;
                    if (whole < nextFrame)
                        break;
                    limit = last->end;
                    __asm__("nop");  /* EE short-loop padding */
                } while (nextFrame != limit);
                key = t;
            } else {
                goto ready;
            }
        }
    }
    dispatch = key;
ready:
    i = 0;
    __asm__ volatile("" : "+r"(i));
    do {
        HHObject *obj, *target;
        int id;
        HHObject *owner;

        /* Set up the lookup argument before copying the unaligned ID. */
        __asm__ volatile("");
        owner = self;
        __asm__ volatile("" : "+r"(owner) : : "memory");
        __builtin_memcpy(&id, (void *)(i + (int)dispatch + 4), 4);
        obj = func_001214A8(owner, id);
        if (obj != NULL && obj->objtype == 0x4C4D)
            target = ((HHMotionLink *)obj->work)->obj;
        else
            target = obj;
        if (obj != NULL) {
            switch (*(short *)(i + (int)*keyp + 2)) {
            case 0:
                if (!(target->flags & 1))
                    func_00127648(target);
                break;
            case 1:
                if (target->flags & 1)
                    func_00127710(target);
                break;
            case 2:
                if (target->flags & 1) {
                    if (self->flags & 1)
                        self->flags &= ~1;
                } else if (!(self->flags & 1))
                    self->flags |= 1;
                break;
            }
        }
        dispatch = *keyp;
        i += 8;
    } while (*(short *)(i + (int)dispatch) == dispatch[0]);
}

extern int func_00127708(HHObject *self);                       /* motion flags */

/* Motion-ID key: frame, then the motion ID (unaligned). */
typedef struct HHLinkKey {
    short frame;
    unsigned char id[4];
} HHLinkKey;
typedef union HHLinkKeyCursor { HHLinkKey *k; void *v; } HHLinkKeyCursor;

/* Track: the carried object's motion by ID (set again when the key's ID changes). */
void func_001356C8(HHObject *self, int track, HHLinkKey **keyp)
{
    HHLinkKeyCursor *cursor = (HHLinkKeyCursor *)keyp;
    HHLinkKey *k = cursor->k;
    HHMotionData *m = self->motion;
    HHMotionLink *w = self->work;
    HHLinkKey *p, *q;
    int next, f;
    short nx;
    int id;
    long one = 1;

    q = k;
    if (((short *)&m->frame)[1] < k->frame) {
        do {
            p = q - (int)one;
            q = p;
            *keyp = p;
            w->id = -1;
        } while (((short *)&m->frame)[1] < p->frame);
        k = p;
    }
    {
        HHLinkKey *s = k, *t;   /* the forward loop's own key copy, made before the tests */

        next = k[1].frame;
        f = m->frame.part.whole;
        if (f >= next) {
            if (next != m->clip->end) {
                do {
                    w->id = -1;
                    t = s + (int)one;
                    nx = t[(int)one].frame;
                    next = nx;
                    s = t;
                    do {        /* the empty loop orders the cursor store after the key copy */
                        *keyp = t;
                    } while (0);
                } while (((short *)&m->frame)[1] >= next && next != m->clip->end);
                k = t;
            }
        }
    }
    __builtin_memcpy(&id, k->id, 4);
    if (w->id != id) {
        func_00127490(w->obj, id);
        w->id = id;
        if (func_00127708(self) & 1)
            func_00127648(w->obj);
    }
}

/* Class messages. */
int func_001357F8(HHObject *self, int msg, unsigned short *param)
{
    int ret = 0;
    HHObject *obj;

    switch (msg) {
    case 0x10001:
        ret = (int)func_00135A08();
        break;
    case 0x31:
        func_00135B10(self, param[0] | (param[1] << 16));
        break;
    case 0x32:
        if (((HHMotionLink *)self->work)->obj != NULL)
            func_00127490(((HHMotionLink *)self->work)->obj, param[0] | (param[1] << 16));
        break;
    case 0x39:
        if (((HHMotionLink *)self->work)->obj != NULL) {
            if (param[1] == 0 && param[2] == 0) {
                func_0011E130(((HHMotionLink *)self->work)->obj, param[0], NULL);
            } else {
                obj = func_001214A8(self, param[1] | (param[2] << 16));
                if (obj != NULL)
                    func_0011E130(((HHMotionLink *)self->work)->obj, param[0], obj);
            }
        }
        break;
    case 0x40:
        if (((HHMotionLink *)self->work)->obj != NULL)
            func_0011F1A0(((HHMotionLink *)self->work)->obj, (short)param[0]);
        break;
    }
    return ret;
}

void *func_00135970(int msg)
{
    if (msg == 0x32)
        return func_001356C8;
    if (msg == 0x33)
        return func_001354C0;
    if (msg == 0x39)
        return func_001354B8;
    return NULL;
}

void func_001359C0(void) {
}

void func_001359C8(HHObject *self, HHMotionLink *ml)
{
    if (ml->obj != NULL)
        hhObjectDestroy(ml->obj);
    hhMemPoolFree(D_002C06D0, ml);
}

HHObject *func_00135A08(void)
{
    HHObject *self = hhObjectCreate();
    HHMotionLink *ml;

    self->objtype = 0x4C4D;
    ml = hhMemPoolAlloc(D_002C06D0);
    ml->id = -1;
    self->work = ml;
    self->free_func = func_001359C8;
    ml->obj = NULL;
    func_00122820(self, func_001359C0);
    hhObjectUpdatePrioSet(self, 1);
    func_001213D8(self, 1);
    return self;
}

void func_00135A90(void)
{
    func_00120FF8(0x4C4D, func_001357F8, func_00135970);
    D_002C06D0 = func_00119868(0, sizeof(HHMotionLink));
    func_00119C70(D_002C06D0, "MotionLink");
}

void func_00135AE0(void)
{
    func_00119CB8(D_002C06D0);
}

void func_00135B00(HHObject *self, HHObject *obj)
{
    ((HHMotionLink *)self->work)->obj = obj;
}

void func_00135B10(HHObject *self, int id)
{
    HHMotionLink *ml = self->work;

    if (ml->obj != NULL)
        hhObjectDestroy(ml->obj);
    ml->obj = hhObjectGetByID(id);
    func_001214E0(ml->obj, self);
    ml->id = id;
}

void func_00135B78(HHObject *self, int show)
{
    HHMotionLink *ml = self->work;

    if (ml->obj != NULL)
        func_001213D8(ml->obj, show);
}

void func_00135BB0(HHObject *self, int on)
{
    HHMotionLink *ml = self->work;

    if (ml->obj != NULL) {
        func_00123280(ml->obj, on);
        func_001213D8(ml->obj, on);
    }
}

void func_00135C10(HHObject *self)
{
    HHMotionLink *ml = self->work;

    if (ml->obj != NULL)
        func_00127648(ml->obj);
}

void func_00135C48(HHObject *self)
{
    HHMotionLink *ml = self->work;

    if (ml->obj != NULL)
        func_00127710(ml->obj);
}

/* Set flag 0x1000 on the linked object's group and on the link itself. */
void func_00135C80(HHObject *self, int on)
{
    HHObject *obj;

    if (((HHMotionLink *)self->work)->obj != NULL) {
        obj = ((HHMotionLink *)self->work)->obj;
        do {
            obj->flags = (obj->flags & ~0x1000) | ((on & 1) << 12);
            obj = func_00122A38(obj);
        } while (obj != ((HHMotionLink *)self->work)->obj);
    }
    self->flags = (self->flags & ~0x1000) | ((on & 1) << 12);
}

/* Inflate (deflate decoder): func_00135E80 decodes one block, func_00136410 builds a Huffman
 * table, func_00136A40 decodes literal/length codes. Input is read 16 bits at a time. */
typedef struct InfState {
    unsigned long *bb;          /* bit buffer */
    int *bk;                    /* bits in the buffer */
    int *n;
    unsigned short **in;
    char **out;
} InfState;

extern unsigned long D_002C1048;                                /* bit buffer */
extern int D_002C1050;                                          /* bits in the buffer */
extern char *D_002C1054;                                        /* output */
extern unsigned short *D_002C1058;                              /* input */
extern char *D_002C105C;                                        /* table heap */
extern char D_002C1060[];
extern int D_001D8384;
extern int D_001D8388;                                          /* tables built in this block */
extern struct HHTask *D_001D838C;                               /* current task */
int func_00135E80(void);
int func_00136A28(void *t);
int func_00136EB0(InfState *st);
void hhTaskTrans(void);

int func_00135D28(unsigned short *src, char *dst)
{
    D_002C1048 = 0;
    D_002C1050 = 0;
    D_001D8384 = 0;
    D_001D8388 = 0;
    D_002C105C = D_002C1060;
    D_002C1058 = src;
    D_002C1054 = dst;
    while (!func_00135E80())
        D_001D8388 = 0;
    return D_002C1054 - dst + D_001D8384;
}

int func_00135DC8(unsigned short *src, char *dst)
{
    InfState st;
    unsigned long bb;
    int bk;
    int n;
    char *out;
    unsigned short *in;

    st.bb = &bb;
    st.bk = &bk;
    st.n = &n;
    st.out = &out;
    st.in = &in;
    in = src;
    bb = 0;
    bk = 0;
    n = 0;
    out = dst;
    if (D_001D838C)
        hhTaskTrans();
    while (!func_00136EB0(&st)) {
        if (D_001D838C)
            hhTaskTrans();
    }
    return out - dst + n;
}

typedef struct Huft {
    unsigned char e;            /* extra bits or operation */
    unsigned char b;            /* bits in this code */
    union {
        unsigned short n;       /* literal, length base or distance base */
        struct Huft *t;         /* next table */
    } v;
} Huft;

extern unsigned int D_002C06D8[];                               /* code lengths */
extern const unsigned char D_001D8240[];                        /* border: code length order */
extern const unsigned short D_001D8258[];                       /* cplens */
extern const unsigned short D_001D8298[];                       /* cplext */
extern const unsigned short D_001D82D8[];                       /* cpdist */
extern const unsigned short D_001D8318[];                       /* cpdext */
extern const unsigned short D_001D8358[];                       /* mask_bits */
extern int D_001D837C;                                          /* lbits */
extern int D_001D8380;                                          /* dbits */
int func_00136410(unsigned int *b, unsigned int n, unsigned int s, const unsigned short *d,
                  const unsigned short *e, Huft **t, int *m);
int func_00136A40(Huft *tl, Huft *td, int bl, int bd);

#define NEEDBITS(n) { if (k < (n)) { b |= ((unsigned long)*D_002C1058++) << k; k += 16; } }
#define DUMPBITS(n) { b >>= (n); k -= (n); }

/* One block: the last-block bit, a (dynamic) block type, the code length code, the literal and
 * distance code lengths, then the data. Returns the last-block bit. */
int func_00135E80(void)
{
    int i;
    unsigned int j;
    unsigned int l;
    unsigned int m;
    unsigned int n;
    Huft *tl;
    Huft *td;
    int bl;
    int bd;
    unsigned int nb;
    unsigned int nl;
    unsigned int nd;
    unsigned long b;
    unsigned int k;
    int e;

    b = D_002C1048;
    k = D_002C1050;
    NEEDBITS(1)
    e = b & 1;
    DUMPBITS(1)
    NEEDBITS(2)
    DUMPBITS(2)
    NEEDBITS(5)
    nl = 257 + ((unsigned int)b & 0x1f);
    DUMPBITS(5)
    NEEDBITS(5)
    nd = 1 + ((unsigned int)b & 0x1f);
    DUMPBITS(5)
    NEEDBITS(4)
    nb = 4 + ((unsigned int)b & 0xf);
    DUMPBITS(4)
    for (j = 0; j < nb; j++) {
        NEEDBITS(3)
        D_002C06D8[D_001D8240[j]] = (unsigned int)b & 7;
        DUMPBITS(3)
    }
    for (; j < 19; j++)
        D_002C06D8[D_001D8240[j]] = 0;
    bl = 7;
    func_00136410(D_002C06D8, 19, 19, NULL, NULL, &tl, &bl);
    n = nl + nd;
    m = D_001D8358[bl];
    i = l = 0;
    while ((unsigned int)i < n) {
        NEEDBITS((unsigned int)bl)
        j = (td = tl + ((unsigned int)b & m))->b;
        DUMPBITS(j)
        j = td->v.n;
        if (j < 16) {
            D_002C06D8[i++] = l = j;
        } else if (j == 16) {
            NEEDBITS(2)
            j = 3 + ((unsigned int)b & 3);
            DUMPBITS(2)
            while (j--)
                D_002C06D8[i++] = l;
        } else if (j == 17) {
            NEEDBITS(3)
            j = 3 + ((unsigned int)b & 7);
            DUMPBITS(3)
            while (j--)
                D_002C06D8[i++] = 0;
            l = 0;
        } else {
            NEEDBITS(7)
            j = 11 + ((unsigned int)b & 0x7f);
            DUMPBITS(7)
            while (j--)
                D_002C06D8[i++] = 0;
            l = 0;
        }
    }
    func_00136A28(tl);
    D_002C1048 = b;
    D_002C1050 = k;
    bl = D_001D837C;
    func_00136410(D_002C06D8, nl, 257, D_001D8258, D_001D8298, &tl, &bl);
    bd = D_001D8380;
    func_00136410(D_002C06D8 + nl, nd, 0, D_001D82D8, D_001D8318, &td, &bd);
    func_00136A40(tl, td, bl, bd);
    func_00136A28(tl);
    func_00136A28(td);
    return e;
}

#define BMAX 16                 /* maximum bit length of any code */
#define N_MAX 288               /* maximum number of codes in any set */
extern unsigned int D_002C0BC8[N_MAX];                         /* values in order of bit length */

static inline void memzero(void *dst, int size)
{
    unsigned int *q = dst;
    int n = size / 4;

    do {
        *q++ = 0;
    } while (--n);
}

static inline Huft *huft_alloc(unsigned int n)
{
    Huft *p = (Huft *)D_002C105C;

    D_002C105C = (char *)(p + n);
    return p;
}

/* Builds the decoding tables for the n code lengths b[] (gzip's huft_build; tables come from the
 * heap at D_002C105C and there are no error returns). Returns 1 for an incomplete code. */
int func_00136410(unsigned int *b, unsigned int n, unsigned int s, const unsigned short *d,
                  const unsigned short *e, Huft **t, int *m)
{
    unsigned int x[BMAX + 1];   /* bit offsets, then code stack */
    unsigned int c[BMAX + 1];   /* bit length count table */
    Huft r;                     /* table entry for structure assignment */
    Huft *u[BMAX];              /* table stack */
    unsigned int a;             /* counter for codes of length k */
    unsigned int f;             /* i repeats in table every f entries */
    int g;                      /* maximum code length */
    int h;                      /* table level */
    unsigned int i;             /* counter, current code */
    unsigned int j;             /* counter */
    int k;                      /* number of bits in current code */
    int l;                      /* bits per table (returned in m) */
    unsigned int *p;            /* pointer into c[], b[], or v[] */
    Huft *q;                    /* points to current table */
    int w;                      /* bits before this table == (l * h) */
    unsigned int *xp;           /* pointer into x */
    int y;                      /* number of dummy codes added */
    unsigned int z;             /* number of entries in current table */

    memzero(c, sizeof(c));
    p = b;
    i = n;
    do {
        c[*p]++;
        p++;
    } while (--i);
    if (c[0] == n) {
        *t = NULL;
        *m = 0;
        return 0;
    }

    l = *m;
    for (j = 1; j <= BMAX; j++)
        if (c[j])
            break;
    k = j;
    if ((unsigned int)l < j)
        l = j;
    for (i = BMAX; i; i--)
        if (c[i])
            break;
    g = i;
    if ((unsigned int)l > i)
        l = i;
    *m = l;

    for (y = 1 << j; j < i; j++, y <<= 1)
        y -= c[j];
    y -= c[i];
    c[i] += y;

    x[1] = j = 0;
    p = c + 1;
    xp = x + 2;
    while (--i)
        *xp++ = (j += *p++);

    p = b;
    i = 0;
    do {
        if ((j = *p++) != 0)
            D_002C0BC8[x[j]++] = i;
    } while (++i < n);

    x[0] = i = 0;
    p = D_002C0BC8;
    h = -1;
    w = -l;
    u[0] = NULL;
    q = NULL;
    z = 0;

    for (; k <= g; k++) {
        a = c[k];
        while (a--) {
            while (k > w + l) {
                h++;
                w += l;
                z = (z = g - w) > (unsigned int)l ? l : z;
                if ((f = 1 << (j = k - w)) > a + 1) {
                    f -= a + 1;
                    xp = c + k;
                    while (++j < z) {
                        if ((f <<= 1) <= *++xp)
                            break;
                        f -= *xp;
                    }
                }
                z = 1 << j;

                q = huft_alloc(z + 1);
                D_001D8388 += z + 1;
                *t = q + 1;
                *(t = &(q->v.t)) = NULL;
                u[h] = ++q;

                if (h) {
                    x[h] = i;
                    r.b = (unsigned char)l;
                    r.e = (unsigned char)(16 + j);
                    r.v.t = q;
                    j = i >> (w - l);
                    u[h - 1][j] = r;
                }
            }

            r.b = (unsigned char)(k - w);
            if (p >= D_002C0BC8 + n) {
                r.e = 99;
            } else if (*p < s) {
                r.e = (unsigned char)(*p < 256 ? 16 : 15);
                r.v.n = (unsigned short)(*p);
                p++;
            } else {
                r.e = (unsigned char)e[*p - s];
                r.v.n = d[*p++ - s];
            }

            f = 1 << (k - w);
            for (j = i >> w; j < z; j += f)
                q[j] = r;

            for (j = 1 << (k - 1); i & j; j >>= 1)
                i ^= j;
            i ^= j;

            while ((i & ((1 << w) - 1)) != x[h]) {
                h--;
                w -= l;
            }
        }
    }
    return y != 0 && g != 1;
}

int func_00136A28(void *t)
{
    D_002C105C = D_002C1060;
    return 0;
}

#define WSIZE 0x8000

/* The output is linear: a full window moves the output pointer on, so a copy from before the
 * window start reads the previous window. */
static inline void flush_output(unsigned int w)
{
    D_001D8384 = w;
    D_002C1054 += w;
}

static inline void inf_copy(char *dst, char *src, unsigned int n)
{
    while (n) {
        *dst++ = *src++;
        n--;
    }
}

/* Decodes literals and length/distance pairs until the end-of-block code (gzip's
 * inflate_codes without the invalid-code checks). */
int func_00136A40(Huft *tl, Huft *td, int bl, int bd)
{
    unsigned int e;             /* table entry flag/number of extra bits */
    unsigned int n, d;          /* length and index for copy */
    unsigned int w;             /* current window position */
    Huft *t;                    /* pointer to table entry */
    unsigned int ml, md;        /* masks for bl and bd bits */
    unsigned long b;            /* bit buffer */
    unsigned int k;             /* number of bits in bit buffer */

    b = D_002C1048;
    k = D_002C1050;
    w = D_001D8384;
    ml = D_001D8358[bl];
    md = D_001D8358[bd];
    for (;;) {
        NEEDBITS((unsigned int)bl)
        if ((e = (t = tl + ((unsigned int)b & ml))->e) > 16)
            do {
                DUMPBITS(t->b)
                e -= 16;
                NEEDBITS(e)
            } while ((e = (t = t->v.t + ((unsigned int)b & D_001D8358[e]))->e) > 16);
        DUMPBITS(t->b)
        if (e == 16) {
            D_002C1054[w++] = (unsigned char)t->v.n;
            if (w == WSIZE) {
                flush_output(w);
                w = 0;
            }
        } else {
            if (e == 15)
                break;
            NEEDBITS(e)
            n = t->v.n + ((unsigned int)b & D_001D8358[e]);
            DUMPBITS(e)
            NEEDBITS((unsigned int)bd)
            if ((e = (t = td + ((unsigned int)b & md))->e) > 16)
                do {
                    DUMPBITS(t->b)
                    e -= 16;
                    NEEDBITS(e)
                } while ((e = (t = t->v.t + ((unsigned int)b & D_001D8358[e]))->e) > 16);
            DUMPBITS(t->b)
            NEEDBITS(e)
            d = w - t->v.n - ((unsigned int)b & D_001D8358[e]);
            DUMPBITS(e)
            do {
                n -= (e = (e = WSIZE - ((d &= WSIZE - 1) > w ? d : w)) > n ? n : e);
                if (w - d >= e) {
                    if ((int)(w - d) >= 0)
                        inf_copy(D_002C1054 + w, D_002C1054 + d, e);
                    else
                        inf_copy(D_002C1054 + w, D_002C1054 + d - WSIZE, e);
                    w += e;
                    d += e;
                } else {
                    do {
                        D_002C1054[w++] = D_002C1054[d++];
                    } while (--e);
                }
                if (w == WSIZE) {
                    flush_output(w);
                    w = 0;
                }
            } while (n);
        }
    }
    D_001D8384 = w;
    D_002C1048 = b;
    D_002C1050 = k;
    return 0;
}

int func_00136EB0(InfState *st)
{
    int r;

    D_002C1048 = *st->bb;
    D_002C1050 = *st->bk;
    D_001D8384 = *st->n;
    D_002C1058 = *st->in;
    D_002C1054 = *st->out;
    D_001D8388 = 0;
    D_002C105C = D_002C1060;
    r = func_00135E80();
    *st->bb = D_002C1048;
    *st->bk = D_002C1050;
    *st->n = D_001D8384;
    *st->in = D_002C1058;
    *st->out = D_002C1054;
    return r;
}

/* Cooperative tasks: each has a saved context (func_0013C0D4/func_0013C18C, setjmp and longjmp),
 * its own stack with a check word at the top, a priority and a sleep count. */
#define HHTASK_PRIO_HI 0
#define HHTASK_PRIO_LOW 0xFFFF
#define USHRT_MAX 0xFFFF
#define STACK_CHK_DATA 0xDDDDDDDD
#define HHTASK_STACK 16*1024     /* unparenthesized: idx * 16 folds into the exact division */
#define HHTASK_NUM 32
typedef unsigned int uint32;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct HHTask {
    char ctx[0x90];             /* +0x000 saved registers */
    char *sp;                   /* +0x090 */
    char pad94[0xC];
    void (*entry)(void);        /* +0x0A0 return address slot: where the task starts */
    char padA4[0x130 - 0xA4];
    struct HHTask *next;        /* +0x130 run list (by priority) or free list */
    unsigned short prio;        /* +0x134 */
    unsigned short sleep;       /* +0x136 frames to sleep; 0xFFFF: suspended */
    void *stktop;               /* +0x138 lowest stack address (holds the check word) */
    int pad13C;
    u_long ra;                  /* +0x140 caller of the last hhTaskTrans */
    int user;                   /* +0x148 */
    char *sp_saved;             /* +0x14C */
    char name[16];              /* +0x150 */
} HHTask;

extern HHTask D_002C3060[HHTASK_NUM];                           /* tasks */
extern char *D_002C5C60;                                        /* task stacks */
extern char *D_002C5C64;                                        /* large task stack */
extern HHTask D_002C5C70;                                       /* idle task: head of the run list */
extern HHTask *D_002C5DA0;
extern HHTask *D_002C5DD0;                                      /* free list */
extern int D_002C5DD4;                                          /* task count */
extern HHTask *D_001D838C;                                      /* current task */
#define tasknow D_001D838C
extern int func_0013C0D4(HHTask *t);                            /* save context (setjmp) */
extern void func_0013C18C(HHTask *t, int v);                    /* restore context (longjmp) */
extern void FlushCache(int mode);                            /* FlushCache */
extern char *func_001BED68(char *d, const char *s, int n);      /* strncpy */
extern int func_001BEBB0(const char *a, const char *b, int n);  /* strncmp */
extern void hhDbgPrintBegin(const char *name);
extern void func_001137C8(int x, int y, const char *fmt, ...);  /* debug print line */
extern void func_00113620(void);                                /* debug print end */
void hhTaskTrans(void);
void hhTaskKill(HHTask *t);
void hh_task_set_stack(HHTask *t, void *stack, int size);
char *func_00137680(HHTask *t);
void func_001376E0(void);

static inline HHTask *hh_task_free_get(void)
{
    HHTask *t = D_002C5DD0;

#line 144
    HH_ASSERTMSG(t!=NULL, ("フリーワークがありません。"));
    D_002C5DD0 = t->next;
    return t;
}

void func_00136FB8(void)
{
    FlushCache(2);
}





void hh_task_set_stack(HHTask *t, void *stack, int size)
{
#line 167
    HH_ASSERTMSG((size&0xf)==0, (""));
    t->stktop = stack;
    t->sp = (char *)stack + size;
    *(u_long128 *)stack = STACK_CHK_DATA;
}

int func_00137078(void)
{
    return D_002C5DD4;
}

char *func_00137088(HHTask *t)
{
    return t->sp_saved;
}


/* Switch to the next runnable task (in priority order), counting down sleepers. */
void hhTaskTrans(void)
{
    u_long ra;

    __asm__ volatile("move %0, $31" : "=r"(ra));
    tasknow->ra = ra;
    func_00136FB8();
    if (func_0013C0D4(tasknow) != 0) {
        func_00136FB8();
#line 264
        HH_ASSERTMSG(tasknow->stktop == NULL || *(uint32 *)(tasknow->stktop) == STACK_CHK_DATA, ("スタックが破壊されました。"));
        if (tasknow->sleep == 0)
            return;
    }
    for (tasknow = tasknow->next; tasknow != NULL; tasknow = tasknow->next) {
        if (tasknow->sleep != 0xFFFF && tasknow->sleep != 0)
            tasknow->sleep--;
        if (tasknow->sleep == 0)
            break;
    }
    if (tasknow == NULL)
        tasknow = &D_002C5C70;
    func_00136FB8();
    func_0013C18C(tasknow, 1);
    do {
        func_00136FB8();
    } while (0);
}

void func_001371E8(HHTask *t)
{
    t->sleep = 0xFFFF;
}

void hhTaskSleep(unsigned short count)
{
#line 300
    HH_ASSERTMSG_STMT(count<=USHRT_MAX, (""));
    tasknow->sleep = count;
    hhTaskTrans();
}

void func_00137218(HHTask *t, int v)
{
    t->user = v;
}

void func_00137220(char *stacks)
{
    D_002C5C60 = stacks;
    D_002C5C64 = stacks + HHTASK_NUM * HHTASK_STACK;
    tasknow = NULL;
}

void func_00137248(HHTask *t)
{
    t->sleep = 0;
}

void func_00137250(void)
{
    func_001376E0();
    tasknow = &D_002C5C70;
    hhTaskTrans();
    tasknow = NULL;
}

HHTask *func_00137290(void (*func)(void), int prio)
{
    HHTask *t = hhTaskMake(func, prio);

    hh_task_set_stack(t, D_002C5C64, 0x10000);
    return t;
}

HHTask *hhTaskMake(void (*func)(void), int prio)
{
    HHTask *t;
    HHTask *prev, *n;

#line 427
    HH_ASSERTMSG(prio>=HHTASK_PRIO_HI, (""));
#line 429
    HH_ASSERTMSG(prio<=HHTASK_PRIO_LOW, (""));
    t = hh_task_free_get();
    func_0013C0D4(t);
    t->entry = func;
    hh_task_set_stack(t, D_002C5C60 + (t - D_002C3060) * HHTASK_STACK, HHTASK_STACK);
    t->prio = prio;
    t->name[0] = 0;
    t->sleep = 0;
    t->user = 0;
    prev = NULL;
    for (n = D_002C5C70.next; n != NULL && n->prio <= prio; n = n->next)
        prev = n;
    t->next = n;
    if (prev != NULL)
        prev->next = t;
    else
        D_002C5C70.next = t;
    D_002C5DD4++;
    return t;
}

void hhTaskKill(HHTask *t)
{
    HHTask *prev = NULL;
    HHTask *n;

    for (n = D_002C5C70.next; n != NULL; n = n->next) {
        if (n == t) {
            if (prev != NULL)
                prev->next = n->next;
            else
                D_002C5C70.next = n->next;
            n->next = D_002C5DD0;
            D_002C5DD0 = n;
            D_002C5DD4--;
            return;
        }
        prev = n;
    }
#line 524
    HH_ASSERTMSG_STMT(0, (""));
}

void func_001375A0(void)
{
    HHTask *t;
    int i;

    D_002C5DA0 = NULL;
    tasknow = NULL;
    D_002C5DD4 = 0;
    D_002C5DD0 = NULL;
    for (i = 0; i < HHTASK_NUM; i++) {
        t = &D_002C3060[i];
        t->next = D_002C5DD0;
        D_002C5DD0 = t;
    }
}

int func_00137600(HHTask *t)
{
    return t->user;
}

/* Reserve size bytes at the top of the task's stack. */
char *func_00137608(HHTask *t, int size)
{
    t->sp_saved = t->sp;
    t->sp = t->sp - ((size + 15) & ~15);
    return t->sp_saved;
}

void func_00137628(void) {
}

/* End the current task. */
void func_00137630(void)
{
    hhTaskKill(tasknow);
    hhTaskTrans();
}

void func_00137658(HHTask *t, const char *name)
{
    func_001BED68(t->name, name, 15);
}

u_long func_00137678(HHTask *t)
{
    return t->ra;
}

char *func_00137680(HHTask *t)
{
    return t->sp;
}

/* Stack bytes in use. */
long func_00137688(HHTask *t)
{
    int ofs = (t - D_002C3060 + 1) * HHTASK_STACK;
    char *top = D_002C5C60 + ofs;

    return (long)top - (long)func_00137680(t);
}

typedef struct HHTaskCount {
    char *name;
    int count;
} HHTaskCount;

/* Debug page: running tasks grouped by name. */
void func_001376E0(void)
{
    HHTaskCount ent[30];
    HHTaskCount *e;
    HHTask *t;
    int n = 0;
    int other = 0;
    int i, y;

    for (t = D_002C5DA0; t != NULL; t = t->next) {
        if (t->name[0] != 0) {
            e = ent;
            for (i = 0; i < n; i++, e++) {
                if (func_001BEBB0(e->name, t->name, 15) == 0)
                    goto found;
            }
            if (n < 30) {
                e->name = t->name;
                e->count = 1;
                n++;
            } else
                other++;
            continue;
        found:
            e->count++;
        } else
            other++;
    }
    hhDbgPrintBegin("TaskMan");
    func_001137C8(1, 2, "##+---Name-----------------");
    y = 3;
    for (i = 0, e = ent; i < n; i++, e++)
        func_001137C8(1, y++, "%2d %s", e->count, e->name);
    if (other)
        func_001137C8(1, y++, "%2d Other", other);
    func_001137C8(1, y++, "---------------------------");
    func_001137C8(1, y, "Total:%d", D_002C5DD4);
    func_00113620();
}
