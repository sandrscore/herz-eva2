/* GS texture slots: the area at 0xD0000 is 0x60 slots of 2 KB (gsmem.c's D_00282218). Textures
 * claim a run of slots from a rover; slots locked this frame (D_00282518) are not reclaimed.
 * Also here: rand() scaled to a range and the fixed-point sine and arctangent tables. */
#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"
#include "game_assert.h"
#include "game/texture.h"

#define NULL 0
#define TEXBLK 2048                     /* bytes in a slot */
#define TEXSIZE (0x60 * TEXBLK)         /* the slot area */

typedef struct CdClock {
    unsigned char stat;
    unsigned char second;
    unsigned char minute;
    unsigned char hour;
    unsigned char pad;
    unsigned char day;
    unsigned char month;
    unsigned char year;
} CdClock;

extern TexSlot D_00282218[0x60];
extern int D_00282210;                  /* rover */
extern TexSlot *D_00282518[0x60];       /* slots locked this frame */
extern int D_00282698;
extern short D_002826A0[0x401];         /* sin, quarter wave, 4096 = 1.0 */
extern short D_00282EA8[0x401];         /* atan(i / 1024), 4096 = one turn */

extern void func_001051D0(const char *file, int line, const char *expr);
extern int func_001BDCE0(void);                         /* rand */
extern void func_001BDCC8(unsigned int seed);           /* srand */
extern float func_001B51E8(float x);                    /* sinf */
extern float func_001B5378(float y, float x);           /* atan2f */
extern int sceCdReadClock(CdClock *clock);               /* sceCdReadClock */

#ifdef NON_MATCHING /* registers only: the slot count, run and start counters are assigned t2/t0/t1 instead of t0/t1/t2 */
/* Puts tex in GS slots, returns 0 if it is already there, 1 if loaded, 2 if loaded after the rover wrapped
 * or for a large texture; *addr gets the GS address. */
int func_0010C8C8(TexInfo *tex, int *addr)
{
    TexSlot *s;
    TexSlot *p;
    int n;
    int size;
    int i;
    int cnt;
    int fit;
    int run;
    int start;
    int sum;
    int rem;
    int ret;
    int at;

    if (tex->stat & 0x80) {
        s = tex->slot;
        if (s->lock == 0) {
            s->lock = 1;
            D_00282518[D_00282698++] = s;
        }
        return 0;
    }
    n = tex->gsize / TEXBLK;
    size = n * TEXBLK;
#line 122
    ASSERT(size<=TEXSIZE);
    fit = -1;
    i = D_00282210;
    run = -1;
    start = -1;
    sum = 0;
    cnt = 0;
    while (1) {
        if (D_00282218[i].n >= n && D_00282218[i].tex == NULL) {
            fit = i;
            break;
        }
        if (run == -1 && (D_00282218[i].lock == 0 || D_00282218[i].tex == NULL)) {
            if (start == -1) {
                start = i;
                sum = 0;
            }
            sum += D_00282218[i].n;
            if (sum >= n) {
                run = start;
                break;
            }
        } else {
            start = -1;
        }
        cnt += D_00282218[i].n;
        i += D_00282218[i].n;
        if (i >= 0x60) {
            i = 0;
            start = -1;
        }
        if (cnt >= 0x60) {
            break;
        }
    }
    if (fit != -1) {
        s = &D_00282218[fit];
        at = fit;
        if (s->n != n) {
            D_00282218[at + n].n = s->n - n;
            D_00282218[at + n].tex = NULL;
        }
        ret = 1;
    } else {
        if (run == -1) {
            run = 0;
            ret = 2;
        } else {
            ret = 1;
        }
        s = &D_00282218[run];
        at = run;
        for (rem = n; rem > 0; ) {
            p = &D_00282218[run];
            rem -= p->n;
            if (p->tex != NULL) {
                p->tex->stat &= ~0x80;
            }
            run += p->n;
            p->tex = NULL;
        }
        if (rem < 0) {
            D_00282218[run + rem].n = -rem;
            D_00282218[run + rem].tex = NULL;
        }
    }
    if (ret == 1 && tex->size > 0x7FFF0) {
        ret = 2;
    }
    *addr = 0xD0000 + (at << 11);
    s->tex = tex;
    s->n = n;
    D_00282210 = at + n;
    if (D_00282210 >= 0x60) {
        D_00282210 = 0;
    }
    for (i = 0; i < D_00282698; i++) {
        D_00282518[i]->lock = 0;
    }
    D_00282698 = 0;
    s->lock = 1;
    D_00282518[D_00282698++] = s;
    tex->slot = s;
    tex->stat |= 0x80;
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/gsbuf", func_0010C8C8);
#endif

/* A random number in [0, n). */
int func_0010CC00(int n)
{
    return ((long)func_001BDCE0() * n) >> 31;
}

void func_0010CC48(void)
{
    CdClock clock;
    int i;

    for (i = 0; i <= 0x400; i++) {
        D_002826A0[i] = func_001B51E8(i * 1.5707963f / 1024.0f) * 4096.0f + 0.5f;
    }
    for (i = 0; i <= 0x400; i++) {
        D_00282EA8[i] = func_001B5378(i, 1024.0f) * 4096.0f / 6.2831853f + 0.5f;
    }
    sceCdReadClock(&clock);
    func_001BDCC8(clock.second + clock.minute + 1);
}

/* Fixed-point sine: 4096 = one turn and 1.0 (misc.c's func_0010CF90). */
static inline int isin(int a)
{
    int i;

    i = a & 0x3FF;
    if (a & 0x400) {
        i = 0x400 - i;
    }
    if (a & 0x800) {
        return -D_002826A0[i];
    }
    return D_002826A0[i];
}

/* Fixed-point cosine. */
int func_0010CD80(int a)
{
    return isin(a + 0x400);
}