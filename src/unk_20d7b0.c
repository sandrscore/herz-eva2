/* Two gauges in the game state (skill points from the battle clock and points spent on
 * the five skills, and a second one spent on random events), fed by a periodic task. */
#include "common.h"

typedef struct Gauge {
    int val;                        /* +0x0 */
    int rate;                       /* +0x4 */
    int acc;                        /* +0x8 hundredths */
} Gauge;

typedef struct Gauges {
    Gauge a;                        /* +0x00 */
    Gauge b;                        /* +0x0C */
} Gauges;

extern int D_001DE408[5];                                       /* skill IDs */

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern int hhObjectDrawPrioSet(HHObject *obj, int prio);
extern Gauges *func_0015CA08(void);
extern int func_0015B198(void (*fn)(void), unsigned int period, unsigned int start, unsigned int mask);
extern int func_0015CFF0(int uid);
extern int func_0015D170(int uid);
extern int func_0015D150(int uid);
extern void func_0015D1E0(int uid, int n);
extern int func_0017F890(void);
extern void func_0017F840(int n);
extern int func_0010CC00(int n);                                /* random below n */
extern void func_0016D068(void);

/* Model-set priority callback (window.c). */
void func_0016CCB0(HHObject *obj, int *arg)
{
    int prio = *arg;

    func_001433A8("%d\n", prio);
    hhObjectDrawPrioSet(obj, prio);
    do { } while (0);
}

int func_0016CCF8(void)
{
    return func_0015CA08()->a.val;
}

void func_0016CD18(int v)
{
    func_0015CA08()->a.val += v;
}

void func_0016CD48(int v)
{
    Gauges *g = func_0015CA08();
    int n = g->a.val - v;

    if (n < 0)
        n = 0;
    g->a.val = n;
}

int func_0016CD80(void)
{
    return func_0015CA08()->b.val;
}

void func_0016CDA0(void)
{
    func_0015B198(func_0016D068, 0x5A0, 0, 1);
}

void func_0016CDC8(void)
{
}

void func_0016CDD0(int v)
{
    func_0015CA08()->b.val += v;
}

void func_0016CE00(int v)
{
    Gauges *g = func_0015CA08();
    int n = g->b.val - v;

    if (n < 0)
        n = 0;
    g->b.val = n;
}

int func_0016CE38(void)
{
    Gauges *g = func_0015CA08();
    int n;

    g->a.acc += g->a.rate;
    n = g->a.acc / 100;
    g->a.acc %= 100;
    return n;
}

int func_0016CE88(void)
{
    Gauges *g = func_0015CA08();
    int n;

    g->b.acc += g->b.rate;
    n = g->b.acc / 100;
    g->b.acc %= 100;
    return n;
}

/* Spends gauge a on the skills that are still below their limit. */
void func_0016CED8(void)
{
    int n = func_0016CE38();
    int k, i;

    for (k = 0; k < n; k++) {
        for (i = 0; i < 5; i++) {
            if (func_0016CCF8() >= 100) {
                int uid = D_001DE408[i];

                if (func_0015CFF0(uid) && func_0015D170(uid) < func_0015D150(uid)) {
                    func_0015D1E0(uid, 1);
                    func_0016CD48(100);
                }
            }
        }
    }
}

/* Spends gauge b on a random event, more likely the fuller the gauge. */
void func_0016CFC8(void)
{
    int n = func_0016CE88();
    int i;

    for (i = 0; i < n; i++) {
        int v = func_0016CD80();

        if (v >= 100) {
            int m = func_0017F890();

            if (m > 0 && func_0010CC00(m * 100) < v) {
                func_0017F840(1);
                func_0016CE00(100);
            }
        }
    }
}
