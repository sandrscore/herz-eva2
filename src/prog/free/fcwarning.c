#include "common.h"
#include "im.h"

/* "It is hopeless": warns when the player has neglected a need for long. */
typedef struct Warning {
    int level;                      /* 2: give up, 1: in danger */
    int low;                        /* how often a need was below 10 */
    int half;                       /* below 30 */
} Warning;

extern Warning D_free_01FD3450;
#define my D_free_01FD3450

void func_free_01F40038(void)
{
    int i = 1;
    int cid = func_00159D20();

    while (1) {
        if (i >= 6)
            break;
        if (func_00180300(cid, i) < 10) {
            my.low++;
            break;
        }
        i++;
    }
    if (i == 6)
        my.low = 0;
    i = 1;
    while (1) {
        if (i >= 6)
            break;
        if (func_00180300(cid, i) < 30) {
            my.half++;
            break;
        }
        i++;
    }
    if (i == 6)
        my.half = 0;
    my.level = 0;
    if (my.low >= 8)
        my.level = 2;
    if (my.half >= 16 && my.level == 0)
        my.level = 1;
}

void func_free_01F40158(void)
{
    if (func_free_01F4AEA0())
        func_free_01F40038();
}

void func_free_01F40180(void)
{
    func_001BD148(&my, 0, sizeof(my));
}

void func_free_01F401A8(void)
{
}

int func_free_01F401B0(void)
{
    return my.level;
}

void func_free_01F401C0(void)
{
    my.level = 0;
    my.low = 0;
    my.half = 0;
}

int func_free_01F401D8(int cid)
{
    int end;

    fcIMFlowExecWithScriptBackup(cid, 0, 0xDF);
    GM_NO_SIBCALL(end);
}
