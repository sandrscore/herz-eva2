#include "game_assert.h"
typedef unsigned char u8;

#define PID_BEGIN 1
#define PID_MAX   17
typedef struct { char pad0[10]; signed char v; char pad1[5]; } CpConst;
extern CpConst D_001DBC80[];
int cpconst_001583a0(int cid)
{
#line 48
    ASSERT(cid >= PID_BEGIN && cid < PID_MAX);
    return D_001DBC80[cid].v;
}

extern char *FUN_001596f8(int id);
char *cpmoney_00165780(int id)
{
    char *person = FUN_001596f8(id);
#line 33
    ASSERT(person);
    return person + 108;
}

extern void FUN_0015f840(char *src, u8 *dst, int a, int b);
int cpget_00152de0(int id, int rank)
{
    u8 buf[32];
#line 129
    ASSERT(rank>0);
    FUN_0015f840(FUN_001596f8(id) + 500, buf, 1, 1);
    return buf[rank];
}
