#include "common.h"
#include "im.h"

/* Motions of two persons who stay close (embrace). They differ by the partner's height. */

/* Height class by person: 0 adults of medium height, 1 small, 2 tall. */
unsigned char D_free_01F7AA58[CP_MAX] = {0, 0, 0, 0, 1, 2, 2, 1, 1, 2, 2, 2, 0, 0, 0, 0, 0};

int func_free_01F02510(int cid)
{
    return D_free_01F7AA58[cid];
}

void func_free_01F02528(int cid, int mot)
{
    imMotionAuto(cid, mot);
}

void func_free_01F02540(int cid, int mot)
{
    func_free_01F052D0(cid, mot);
}

void func_free_01F02558(Im *im)
{
    im->pose.who[0] = im->act;
    im->pose.who[1] = im->pas;
    im->pose.enter[0] = 0;
    im->pose.enter[1] = 0;
    im->pose.leave[0] = 0;
    im->pose.leave[1] = 0;
}

void func_free_01F02580(Im *im)
{
    func_001BD148(&im->pose, 0, sizeof(im->pose));
}

/* Already in a pose? */
int func_free_01F025A0(Im *im, int cid)
{
    int i;

    for (i = 0; i < 2; i++)
        if (cid == im->pose.who[i] && im->pose.enter[i] != 0)
            return 1;
    return 0;
}

int func_free_01F025E8(Im *im, int cid)
{
    return im->pose.who[0] != cid;
}

void func_free_01F025F8(Im *im)
{
    int b = im->pas;
    int a = im->act;
    int size = func_free_01F02510(b);
    int i, j;

    if (func_free_01F025A0(im, b)) {
        i = func_free_01F025E8(im, a);
        if (size == 0) {
            im->pose.enter[i] = 0x230;
            im->pose.leave[i] = 0x02000230;
        }
        if (size == 1) {
            im->pose.enter[i] = 0x220;
            im->pose.leave[i] = 0x02000220;
        }
        if (size == 2) {
            im->pose.enter[i] = 0x210;
            im->pose.leave[i] = 0x02000210;
        }
        func_free_01F02528(a, im->pose.enter[i]);
        func_free_01F02540(a, im->pose.enter[i]);
    } else {
        i = func_free_01F025E8(im, a);
        j = func_free_01F025E8(im, b);
        im->pose.partner[i] = b;
        im->pose.partner[j] = a;
        size = func_free_01F02510(b);
        if (size == 0) {
            im->pose.enter[i] = 0x200;
            im->pose.leave[i] = 0x02000200;
        }
        if (size == 1) {
            im->pose.enter[i] = 0x1F0;
            im->pose.leave[i] = 0x020001F0;
        }
        if (size == 2) {
            im->pose.enter[i] = 0x1E0;
            im->pose.leave[i] = 0x020001E0;
        }
        size = func_free_01F02510(a);
        if (size == 0) {
            im->pose.enter[j] = 0x01000250;
            im->pose.leave[j] = 0x02000250;
        }
        if (size == 1) {
            im->pose.enter[j] = 0x01000250;
            im->pose.leave[j] = 0x02000250;
        }
        if (size == 2) {
            im->pose.enter[j] = 0x01000240;
            im->pose.leave[j] = 0x02000240;
        }
        func_free_01F02528(a, im->pose.enter[i]);
        func_free_01F02528(b, im->pose.enter[j]);
        func_free_01F02540(a, im->pose.enter[i]);
        func_free_01F02540(b, im->pose.enter[j]);
    }
}

/* Let go. */
void func_free_01F028E8(Im *im)
{
    int a = im->act, b = im->pas;
    int mota = im->pose.leave[func_free_01F025E8(im, a)];
    int motb = im->pose.leave[func_free_01F025E8(im, b)];

    if (mota > 0)
        func_free_01F02528(a, mota);
    if (motb > 0)
        func_free_01F02528(b, motb);
    if (mota > 0)
        func_free_01F02540(a, mota);
}
