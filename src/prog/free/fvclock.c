#include "common.h"
#include "desktop_place.h"
#include "fmmap.h"

extern struct {
    int active, update;
    int sprite[7];
    int digit[5];
} D_free_01FE9D58;
extern struct { short x, y; } D_free_01F8E3F8[7];

void func_free_01F741A0(void *arg)
{
    func_free_01F744D8(func_0015AF80());
    D_free_01FE9D58.digit[2] = D_001D3A38 % 120 < 60 ? 10 : 11;
    func_0014BCB8(D_free_01FE9D58.sprite[2], D_free_01FE9D58.digit[0]);
    func_0014BCB8(D_free_01FE9D58.sprite[3], D_free_01FE9D58.digit[1]);
    func_0014BCB8(D_free_01FE9D58.sprite[4], D_free_01FE9D58.digit[2]);
    func_0014BCB8(D_free_01FE9D58.sprite[5], D_free_01FE9D58.digit[3]);
    func_0014BCB8(D_free_01FE9D58.sprite[6], D_free_01FE9D58.digit[4]);
}

void func_free_01F74238(void)
{
    func_001BD148(&D_free_01FE9D58, 0, sizeof(D_free_01FE9D58));
}

void func_free_01F74260(void)
{
    if (D_free_01FE9D58.active == 1)
        func_free_01F743C0();
}

void func_free_01F74298(void)
{
    D_free_01FE9D58.active = 1;
    PLACE(HUD_RIGHT);
    D_free_01FE9D58.sprite[0] = func_0014B898("time_bar", D_free_01F8E3F8[0].x, D_free_01F8E3F8[0].y, 64);
    D_free_01FE9D58.sprite[1] = func_0014B898("time_num", D_free_01F8E3F8[1].x, D_free_01F8E3F8[1].y, 64);
    D_free_01FE9D58.sprite[2] = func_0014BB88(D_free_01FE9D58.sprite[1], 2, D_free_01F8E3F8[2].x, D_free_01F8E3F8[2].y, 64);
    D_free_01FE9D58.sprite[3] = func_0014BB88(D_free_01FE9D58.sprite[1], 3, D_free_01F8E3F8[3].x, D_free_01F8E3F8[3].y, 64);
    D_free_01FE9D58.sprite[4] = func_0014BB88(D_free_01FE9D58.sprite[1], 10, D_free_01F8E3F8[4].x, D_free_01F8E3F8[4].y, 64);
    D_free_01FE9D58.sprite[5] = func_0014BB88(D_free_01FE9D58.sprite[1], 5, D_free_01F8E3F8[5].x, D_free_01F8E3F8[5].y, 64);
    D_free_01FE9D58.sprite[6] = func_0014BB88(D_free_01FE9D58.sprite[1], 9, D_free_01F8E3F8[6].x, D_free_01F8E3F8[6].y, 64);
    PLACE(MIDDLE);
    func_free_01F744D8(585);
    func_free_01F74428();
    D_free_01FE9D58.update = func_00145498(func_free_01F741A0, NULL);
}

void func_free_01F743C0(void)
{
    func_00145530(D_free_01FE9D58.update);
    func_0014BCF8(D_free_01FE9D58.sprite[2]);
    func_0014BCF8(D_free_01FE9D58.sprite[3]);
    func_0014BCF8(D_free_01FE9D58.sprite[4]);
    func_0014BCF8(D_free_01FE9D58.sprite[5]);
    func_0014BCF8(D_free_01FE9D58.sprite[6]);
    func_0014B988(D_free_01FE9D58.sprite[0]);
    func_0014B988(D_free_01FE9D58.sprite[1]);
    D_free_01FE9D58.active = 0;
}

void func_free_01F74428(void)
{
    int i;
    for (i = 0; i < 7; i++)
        func_0014B410(D_free_01FE9D58.sprite[i]);
    func_0014B458(D_free_01FE9D58.sprite[1]);
}

void func_free_01F74488(void)
{
    int i;
    for (i = 0; i < 7; i++)
        func_0014B458(D_free_01FE9D58.sprite[i]);
}

void func_free_01F744D8(int minutes)
{
    char time[16];
    minutes %= 1440;
    func_001BE248(time, "%02d:%02d", minutes / 60, minutes % 60);
    D_free_01FE9D58.digit[0] = time[0] - '0';
    D_free_01FE9D58.digit[1] = time[1] - '0';
    D_free_01FE9D58.digit[3] = time[3] - '0';
    D_free_01FE9D58.digit[4] = time[4] - '0';
    if (!D_free_01FE9D58.digit[0])
        D_free_01FE9D58.digit[0] = 11;
}

void func_free_01F74570(int t, int n)
{
    int i;
    int offset = func_0014FB68(0, 268, t, n);
    for (i = 0; i < 7; i++)
        func_0014B5A0(D_free_01FE9D58.sprite[i], D_free_01F8E3F8[i].x + offset, D_free_01F8E3F8[i].y);
}
