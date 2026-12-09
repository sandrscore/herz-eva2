#include "common.h"

/* unk_20c3e0: game counters (D_0038C088). */

typedef struct GameCount {
    int x0;
    int n[1];
} GameCount;

extern GameCount D_0038C088;

GameCount *func_00167EC0(void)
{
    return &D_0038C088;
}

void func_00167ED0(void)
{
}

void func_00167ED8(void)
{
}

int func_00167EE0(void)
{
    return func_00167EC0()->x0;
}

void func_00167F00(int v)
{
    func_00167EC0()->x0 = v;
}

int func_00167F28(int k)
{
    return func_00167EC0()->n[k];
}

void func_00167F58(int k, int v)
{
    func_00167EC0()->n[k] += v;
}
