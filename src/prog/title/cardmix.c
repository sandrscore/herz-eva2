#include "common.h"

/* Hidden pad codes on the title screen: twelve directions open one scenario each, sixteen open all. */

#define U 0x1000
#define D 0x4000
#define L 0x8000
#define R 0x2000

#define HISTORY 16

typedef struct PadCode {
    int scenario;
    int key[12];
} PadCode;

extern int D_title_01F056E8[HISTORY];                           /* the last presses, newest last */
extern unsigned short D_00215814;                               /* pad: repeat */

extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void func_00148FD0(int id);
extern void func_0017F710(int bit);                             /* open a scenario */
extern int func_0017F730(int bit);                              /* is it open? */

void func_title_01F03688(void)
{
    func_001BD148(D_title_01F056E8, 0, sizeof(D_title_01F056E8));
}

void func_title_01F036B0(void)
{
    func_001BD148(D_title_01F056E8, 0, sizeof(D_title_01F056E8));
}

PadCode D_title_01F03C60[28] = {
    {0},
    {1},
    {2, {U, D, L, R, U, L, R, D, U, D, R, L}},
    {3, {U, D, L, R, U, L, R, D, D, U, R, L}},
    {4, {U, D, L, R, U, L, R, D, L, U, R, D}},
    {5, {U, D, L, R, D, L, R, U, U, L, D, R}},
    {6, {U, D, L, R, D, L, R, U, D, L, U, R}},
    {7, {U, D, L, R, D, L, R, U, L, D, U, R}},
    {8, {U, D, L, R, D, L, R, U, R, D, U, L}},
    {9, {U, D, L, R, L, D, R, U, U, R, D, L}},
    {10, {U, D, L, R, L, D, R, U, D, R, U, L}},
    {11, {U, D, L, R, L, D, R, U, L, R, U, D}},
    {12, {U, D, L, R, R, D, L, U, U, D, R, L}},
    {13, {U, D, L, R, R, D, L, U, U, L, D, R}},
    {14, {U, D, L, R, R, D, L, U, U, R, D, L}},
    {15, {U, D, L, R, R, D, L, U, U, R, L, D}},
    {16, {U, D, L, R, R, D, L, U, D, U, R, L}},
    {17, {U, D, L, R, R, D, L, U, D, L, U, R}},
    {18, {U, D, L, R, R, D, L, U, D, R, U, L}},
    {19, {U, D, L, R, R, D, L, U, D, R, L, U}},
    {20, {U, D, L, R, R, D, L, U, L, U, R, D}},
    {21, {U, D, L, R, R, D, L, U, L, D, U, R}},
    {22, {U, D, L, R, R, D, L, U, L, R, U, D}},
    {23, {U, D, L, R, R, D, L, U, L, R, D, U}},
    {24, {U, D, L, R, R, D, L, U, R, U, L, D}},
    {25, {U, D, L, R, R, D, L, U, R, D, U, L}},
    {26, {U, D, L, R, R, D, L, U, R, L, U, D}},
    {27, {U, D, L, R, R, D, L, U, R, L, D, U}},
};

int func_title_01F036D8(int *key, int n)
{
    int i, k;

    for (i = 1; i < 28; i++) {
        for (k = 0; k < n; k++)
            if (key[k] != D_title_01F03C60[i].key[k])
                break;
        if (k == n && !func_0017F730(D_title_01F03C60[i].scenario)) {
            func_0017F710(1);
            func_0017F710(D_title_01F03C60[i].scenario);
            func_00148FD0(0x4C);
            return 1;
        }
    }
    return 0;
}

int D_title_01F04210[HISTORY] = {
    U, D, L, R, D, U, L, R, L, U, D, R, R, U, D, L,
};

void func_title_01F037E0(int *key, int n)
{
    int i, k;

    for (k = 0; k < n; k++)
        if (key[k] != D_title_01F04210[k])
            break;
    if (k == n && !func_0017F730(0)) {
        for (i = 0; i < 28; i++)
            func_0017F710(i);
        func_00148FD0(0x4C);
    }
}

/* Once a frame; returns 1 when a code opened a scenario. */
int func_title_01F03898(void)
{
    int r = 0;
    int i;

    if (D_00215814) {
        for (i = 0; i < HISTORY - 1; i++)
            D_title_01F056E8[i] = D_title_01F056E8[i + 1];
        D_title_01F056E8[HISTORY - 1] = D_00215814;
        func_title_01F037E0(D_title_01F056E8, HISTORY);
        r = func_title_01F036D8(&D_title_01F056E8[4], 12);
    }
    return r;
}
