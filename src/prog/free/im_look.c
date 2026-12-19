#include "common.h"
#include "im.h"

/* Turning towards each other. */

extern void func_free_01F4D1E8(int cid, float *pos);

void func_free_01F02140(int cid, int at)
{
    func_free_01F4EE20(cid, at, 0);
    func_free_01F4EF60(cid);
}

/* Both turn at once; whoever is done first starts its motion and waits for the other. */
void imLookDouble(int a, int b, int mota, int motb)
{
    int t;

    func_free_01F4EE20(a, b, 0);
    func_free_01F4EE20(b, a, 0);
    for (t = 0; t < 120; t++) {
        if (func_free_01F4C018(a)) {
            func_free_01F4B708(a, mota, __FUNCTION__);
            func_free_01F4EF60(b);
            func_free_01F4B708(b, motb, __FUNCTION__);
            break;
        }
        if (func_free_01F4C018(b)) {
            func_free_01F4B708(b, motb, __FUNCTION__);
            func_free_01F4EF60(a);
            func_free_01F4B708(a, mota, __FUNCTION__);
            break;
        }
        hhTaskTrans();
    }
    if (t == 120) {
        func_free_01F4B708(a, mota, __FUNCTION__);
        func_free_01F4B708(b, motb, __FUNCTION__);
    }
}

static inline void vec_mid(float *d, const float *a, const float *b)
{
    d[0] = (a[0] - b[0]) * 0.5f + b[0];
    d[1] = (a[1] - b[1]) * 0.5f + b[1];
    d[2] = (a[2] - b[2]) * 0.5f + b[2];
}

/* A point between three persons. */
void func_free_01F022D0(int a, int b, int c, float *out)
{
    float pa[4], pb[4], pc[4], m[4];

    func_free_01F4D1E8(a, pa);
    func_free_01F4D1E8(b, pb);
    func_free_01F4D1E8(c, pc);
    vec_mid(m, pa, pb);
    vec_mid(out, pc, m);
}

void func_free_01F023A8(int a, int b, int c)
{
    float pos[4];

    func_free_01F022D0(a, b, c, pos);
    func_free_01F4EEC8(a, pos, 0);
    func_free_01F4EEC8(b, pos, 0);
    func_free_01F4EEC8(c, pos, 0);
    func_free_01F4EF60(a);
    func_free_01F4EF60(b);
    func_free_01F4EF60(c);
}

void func_free_01F02430(int cid, int at)
{
    func_free_01F02140(cid, at);
}

void func_free_01F02448(Im *im)
{
    func_free_01F02140(im->act, im->pas);
}

void func_free_01F02468(Im *im)
{
    func_free_01F02140(im->pas, im->act);
}

void func_free_01F02488(Im *im)
{
    int mot[2];

    func_free_01F05320(im->number, mot);
    if (mot[0] == 0)
        mot[0] = 0x600;
    if (mot[1] == 0)
        mot[1] = 0x600;
    imLookDouble(im->act, im->pas, mot[0], mot[1]);
}

void func_free_01F024E8(Im *im)
{
    func_free_01F023A8(im->act, im->pas, im->trd);
}
