/* unk_20c8b0: memory strengths for the inner-monologue events (im.c). The callbacks
 * here are entries of im.c's memory table D_001DD6D8. */
#include "common.h"

#define NULL 0

/* The fields of im.c's Im that a memory callback reads. */
typedef struct ImEv {
    unsigned short number;          /* +0x00 */
    char pad2[0x52];
    unsigned char act;              /* +0x54 the acting person */
    unsigned char pas;              /* +0x55 the person acted on */
    unsigned char x56, x57;         /* +0x56 */
} ImEv;

typedef struct ImInfo {
    char pad0[0x2C];
    int bits;                       /* +0x2C */
} ImInfo;

/* Parameters of a skill or status memory. */
typedef struct ImScaleParam {
    unsigned char sel;              /* skill number, or status getter in D_001DD6F8 */
    unsigned char kind;             /* memory kind */
    short scale;
} ImScaleParam;

extern double pow(double x, double y);
extern float sqrtf(float x);
extern int func_00165A38(int id, int sno);                     /* skill level */
extern void func_001579A8(int id, int a, int b, int act, int what, int number, int kind, int power); /* add a memory */
extern ImInfo *func_00168FB8(int n);
extern int (*D_001DD6F8[])(int cid);                            /* status getters */

/* Damps a relation value: v - |(v * 0.00085)^7 * 1000|. */
int func_00169300(int v)
{
    double p = pow(v * 0.00085f, 7.0);
    double d = v;
    double m = p * 1000.0;

    if (m < 0)
        m = -m;
    return d - m;
}

/* A memory as strong as a skill of the actor, scaled by percent. */
void func_001693D8(int a, int b, ImEv *im, ImScaleParam *p)
{
    int power = func_00165A38(a, p->sel) * p->scale / 100;
    int what = 0;
    int b1 = im->pas;
    int b2 = im->x56;
    int b3 = im->x57;

    if (b1)
        what = 1 << b1;
    if (b2)
        what |= 1 << b2;
    if (b3)
        what |= 1 << b3;
    func_001579A8(a, -1, 0, 1 << im->act, what, im->number, p->kind, power);
    do { } while (0);
}

/* A memory as strong as the square root of a status's shortfall from 100. */
void func_00169498(int a, int b, ImEv *im, ImScaleParam *p)
{
    int power = 0;
    int (*get)(int) = D_001DD6F8[p->sel];
    int what;
    int b1, b2, b3;

    if (get != NULL)
        power = (int)sqrtf(100 - get(a)) * p->scale / 2;
    what = 0;
    b1 = im->pas;
    b2 = im->x56;
    b3 = im->x57;
    if (b1)
        what = 1 << b1;
    if (b2)
        what |= 1 << b2;
    if (b3)
        what |= 1 << b3;
    func_001579A8(a, -1, 0, 1 << im->act, what, im->number, p->kind, power);
    do { } while (0);
}

/* Event number n has not yet set bit k. */
int func_001695A0(int k, int n)
{
    return ((func_00168FB8(n)->bits >> k) ^ 1) & 1;
}
