#include "common.h"
#include "battle.h"

void func_battle_01F2F4E0(BtWork *work)
{
    int buf[4];
    int n;
    int n2;

    if (func_battle_01F42AA0((int) work) == 0) {
        func_battle_01F58B18();
        n2 = func_battle_01F452E0(work, func_00159D20());
        if (n2 < 0) {
            n2 = func_0010CC00((int) work->x4);
        }
        buf[0] = work->x8[n2];
        func_battle_01F29190(buf);
        n = func_battle_01F293D0(work, (int) work->x2C[n2].x2);
        func_battle_01F2F580(buf[0], n, func_battle_01F28F60());
    }
}

void func_battle_01F2F580(int a2, int b2, int c)
{
    struct { int a[16]; int b[8]; } s;
    s.a[0] = 0x14;
    s.a[6] = b2;
    s.a[3] = a2;
    s.a[4] = 0;
    s.a[5] = 0;
    s.a[9] = 0;
    s.a[10] = 0;
    s.a[1] = 0;
    s.a[2] = 0;
    s.a[11] = c;
    s.b[1] = a2;
    s.b[4] = c;
    s.b[2] = 0;
    s.b[0] = 0;
    func_battle_01F285F8((BtDemoInfo3 *) s.b);
    func_battle_01F58858();
    func_battle_01F50768();
    func_battle_01F26C30(s.a);
    while (func_battle_01F28358() != 0) {
        hhTaskTrans();
        if (func_battle_01F3E848() != 0) {
            func_battle_01F28A40();
            break;
        }
    }
    func_battle_01F259B8();
    func_battle_01F507A8();
    hhTaskSleep(4);
    func_battle_01F28910();
}

void func_battle_01F2F648(void)
{
    int *ptr;
    int i;
    int j;
    int n;

    ptr = D_battle_01F61550;
    n = 0;
    while (1) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 2; i += 1) {
                func_battle_01F2F580(*ptr, D_battle_01F61568[j], D_battle_01F61570[i]);
            }
        }
        n += 1;
        ptr += 1;
        if (n >= 6) {
            break;
        }
    }
}
