#include "common.h"
#include "fmmap.h"

extern int D_free_01FD9A58;
extern int D_free_01F8B0F0[];

void func_free_01F5EFA8(void)
{
    if (!D_free_01FD9A58) {
        switch (func_free_01F59880()) {
        case 1: case 2: case 3: case 4: case 5: case 6: case 7:
            fvMapEffectMansionInit();
            break;
        case 9:
            func_free_01F60760();
            break;
        case 11:
            func_free_01F60770();
            break;
        case 19: case 20:
            func_free_01F60850();
            break;
        case 21:
            func_free_01F61120();
            break;
        case 23:
            func_free_01F61258();
            break;
        case 26:
            func_free_01F61640();
            break;
        }
        fvMapEffectCommonInit();
        D_free_01FD9A58 = 1;
    }
}

void func_free_01F5F078(void)
{
    if (D_free_01FD9A58) {
        func_free_01F5F380();
        switch (func_free_01F59880()) {
        case 1: case 2: case 3: case 4: case 5: case 6: case 7:
            func_free_01F5FE10();
            break;
        case 9:
            func_free_01F60768();
            break;
        case 11:
            func_free_01F60848();
            break;
        case 19: case 20:
            func_free_01F608C8();
            break;
        case 21:
            func_free_01F61160();
            break;
        case 23:
            func_free_01F612A8();
            break;
        case 26:
            func_free_01F61648();
            break;
        }
        D_free_01FD9A58 = 0;
    }
}

int func_free_01F5F148(int index)
{
    return D_free_01F8B0F0[index];
}

void func_free_01F5F160(int index, int value)
{
    D_free_01F8B0F0[index] = value;
}
