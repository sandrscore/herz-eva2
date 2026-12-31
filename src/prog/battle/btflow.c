#include "common.h"
#include "battle.h"
#ifdef EVA2_DESKTOP
#include "desktop_notice.h"
#endif

void func_battle_01F00828(BtWork *work)
{
    int n;
    int n2;

#ifdef EVA2_DESKTOP
    notice_battle(work);
#endif
    if ((func_battle_01F44AB0() != 0) || (func_battle_01F44AF0() != 0)) {
        func_battle_01F010E8(work);
        return;
    }
    if (func_battle_01F44BA8() != 0) {
        func_battle_01F01188(work);
        return;
    }
    if (func_battle_01F449A0() == 0x1E) {
        func_battle_01F01298(work);
        return;
    }
    if (func_battle_01F449A0() == 0xF) {
        if (func_00159D20() == 4) {
            func_battle_01F01528(work);
            return;
        }
        func_battle_01F012C0(work);
        return;
    }
    if ((func_battle_01F44C50() != 0) && (func_00159D20() == 1)) {
        func_battle_01F01368(work);
        return;
    }
    func_battle_01F4E110(work);
    func_battle_01F2BF10(work);
    if (work->xD4 != 0) {
        func_battle_01F00CE8(work);
        return;
    }
    func_battle_01F00A90(work);
    if (work->xD4 != 0) {
        func_battle_01F00CE8(work);
        return;
    }
    func_battle_01F01428();
    n = func_battle_01F449A0();
    switch (n) {
    default:
        func_001051D0("btflow.c", 0x8D, "0");
    case 23:
    case 24:
    case 25:
    case 27:
    case 28:
    case 29:
    case 30:
        func_battle_01F00E70(work, 0);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        n2 = func_00159D20();
        switch (n2) {
        case 4:
            func_battle_01F00FC8(work, 0);
            break;
        case 5:
            func_battle_01F01098(work, 0);
            break;
        default:
            if (func_001680F8(func_00159D20()) != 0) {
                func_battle_01F00EE8(work, 0);
            } else {
                func_battle_01F00E70(work, 0);
            }
            break;
        }
        break;
    }
    func_battle_01F014C0((BtFlowInfo *) work);
    func_battle_01F00CE8(work);
}

static inline void btDone(void)
{
    if (func_00182C08(func_00159D20()) != 0) {
        func_00182BB0(func_00159D20());
    } else if (func_battle_01F572C8(func_00159D20()) != 0) {
        func_battle_01F57310(func_00159D20());
    }
}
void func_battle_01F00A90(BtWork *arg0)
{
    int r;
    if (func_battle_01F01598() != 0) {
        return;
    }
    if (func_00159D20() == 4) {
        if (func_00182C08(func_00159D20()) != 0) {
            btFlagOn((char *) arg0, 15);
            func_001382D8();
            r = func_battle_01F2CD80(arg0);
            func_battle_01F58840();
            if (r != 0) {
                btFlagOn((char *) arg0, 24);
                func_00182BB0(func_00159D20());
            }
        }
        return;
    }
    if (func_001680F8(func_00159D20()) == 0) {
        return;
    }
    if (func_0015CFF0(func_0015CD38(func_00159D20())) == 0) {
        return;
    }
    if (func_00159D20() == 0xD && func_battle_01F44C78() != 0) {
        return;
    }
    if (func_00166C40(func_00159D20()) != 0) {
        btFlagOn((char *) arg0, 14);
        func_001382D8();
        r = func_battle_01F2CD18(arg0);
        func_battle_01F58840();
    } else if (func_00182C08(func_00159D20()) != 0) {
        btFlagOn((char *) arg0, 15);
        func_001382D8();
        r = func_battle_01F2CD80(arg0);
        func_battle_01F58840();
    } else if (func_battle_01F572C8(func_00159D20()) != 0) {
        btFlagOn((char *) arg0, 16);
        func_001382D8();
        r = func_battle_01F2CD80(arg0);
        func_battle_01F58840();
        if (r == 0) {
            arg0->xD4 = 4;
        }
    } else {
        return;
    }
    if (r != 0) {
        btFlagOn((char *) arg0, 0);
        btFlagOn((char *) arg0, 24);
        btDone();
    } else {
        btFlagOn((char *) arg0, 1);
    }
}

void func_battle_01F00CE8(BtWork *work)
{
    switch (work->xD4) {
    default:
        func_001051D0("btflow.c", 0x12B, "0");
    case 1:
        if (func_battle_01F449A0() != 15) {
#ifdef EVA2_DESKTOP
            notice_victory(func_battle_01F449A0(), work);
#endif
            func_00165670(func_battle_01F449A0());
            func_battle_01F29570(work);
            func_battle_01F0B218(work);
            func_battle_01F58B18();
            func_00181C38();
            btFlagOn(&work->x2, 9);
            work->xD8 = 2;
            if (func_battle_01F44CC8() != 0) {
                func_battle_01F57250(9);
            }
            break;
        }
    case 2:
#ifdef EVA2_DESKTOP
        notice_victory(func_battle_01F449A0(), work);
#endif
        func_00165670(func_battle_01F449A0());
        if (D_001D3914 == 1) {
            func_battle_01F41F58("オールクリア・エンディング");
        }
        work->xD8 = 4;
        break;
    case 3:
        func_001382D8();
        if (D_001D3914 == 1) {
            func_battle_01F41F58("ゲームオーバー・エンディング");
        }
        work->xD8 = 4;
        break;
    case 4:
#ifdef EVA2_DESKTOP
        desktop_notice(NOTICE_DEED, DEED_QUIT);
#endif
        func_0017FFA0();
        if (D_001D3914 == 1) {
            func_battle_01F41F58("パイロット辞めたエンディング");
        }
        work->xD8 = 4;
        break;
    }
#ifdef EVA2_DESKTOP
    notice_battle(0);
#endif
    GM_NO_SIBCALL(work);
}

void func_battle_01F00E70(BtWork *work, int b)
{
    switch (b) {
    case 1:
        break;
    default:
        func_001051D0("btflow.c", 0x177, "0");
    case 0:
    case 2:
        func_battle_01F085C8(work);
        break;
    }
    func_battle_01F07AE0(work);
}

void func_battle_01F00EE8(BtWork *work, int b)
{
    switch (b) {
    default:
        func_001051D0("btflow.c", 0x190, "0");
    case 0:
        break;
    case 2:
    case 3:
        goto run;
    }
loop:
    func_battle_01F0A6E8(work);
    if (func_battle_01F452E0(work, func_00159D20()) < 0) {
        func_battle_01F00E70(work, 1);
        return;
    }
    if (!btFlagGet(&work->x3, 0) && func_battle_01F05FE0(work) != 0) {
        goto loop;
    }
run:
    func_battle_01F2F4E0(work);
    func_battle_01F06DA8(work);
    func_battle_01F065F0();
    func_battle_01F06378(D_battle_01F63440, work);
    func_battle_01F06670();
    func_battle_01F06F10();
}

void func_battle_01F00FC8(BtWork *work2, int b)
{
    func_001433A8("btFlow_Misato(work:%p,from:%d)\n", work2, b);
    if (b != 0) {
        func_001051D0("btflow.c", 0x1C1, "from==FROM_BEGIN");
    }
    if (func_00182C08(func_00159D20()) != 0) {
        func_battle_01F00E70(work2, 2);
        return;
    }
    if (btFlagGet(&work2->x3, 0)) {
        func_battle_01F0A6E8(work2);
    } else {
        do {
            func_battle_01F04E68(work2);
        } while (func_battle_01F06120(work2) != 0);
    }
    func_battle_01F00EE8(work2, 2);
}

void func_battle_01F01098(BtWork *work, int b)
{
    if (b != 0) {
        func_001051D0("btflow.c", 0x1E4, "from==FROM_BEGIN");
    }
    func_battle_01F0A6E8(work);
    func_battle_01F00EE8(work, 3);
}

void func_battle_01F010E8(BtWork *work)
{
    int n;
    func_battle_01F4E110(work);
    func_battle_01F44EF8(work);
    func_battle_01F44F58(work, 1);
    func_battle_01F090A8(work);
    func_battle_01F0A458(work);
    work->x64 = work->x2C[0].x0;
    n = work->x2C[0].x2 - 0x97;
    if (n < 2) {
        n = 2;
    }
    work->x66 = n;
    func_battle_01F06DA8(work);
    func_battle_01F065F0();
    func_battle_01F06378(D_battle_01F63440, work);
    func_battle_01F06670();
    func_battle_01F06F10();
    func_battle_01F00CE8(work);
}

void func_battle_01F01188(BtWork *work)
{
    int y;
    func_battle_01F4E110(work);
    func_battle_01F44EF8(work);
    func_battle_01F44F58(work, 1);
    func_battle_01F090A8(work);
    func_battle_01F0A458(work);
    work->x20[0] = 4;
    y = work->x2C[0].x2 - 0x188;
    work->x64 = work->x2C[0].x0;
    if (y < 2) {
        y = 2;
    }
    work->x66 = y;
    func_battle_01F2BF10(work);
    func_battle_01F06DA8(work);
loop:
    func_battle_01F065F0();
    func_battle_01F06378(D_battle_01F63440, work);
    func_battle_01F06670();
    if (D_battle_01F63440->x1 == 9) {
        func_battle_01F01260(work);
        goto loop;
    }
    func_battle_01F06F10();
    func_battle_01F0C510();
}

void func_battle_01F01260(BtWork *work)
{
    BtCity *city;

    city = &work->xE0;
    func_battle_01F43360(city);
    func_battle_01F43228(city, 0);
    func_battle_01F4CF38(0);
}

void func_battle_01F01298(BtWork *work)
{
    work->xD4 = 1;
    func_battle_01F2B038(work);
    func_battle_01F296D0();
    func_battle_01F0C540();
}

void func_battle_01F012C0(BtWork *work)
{
    func_battle_01F4E110(work);
    func_battle_01F00A90(work);
    switch (func_00159D20()) {
    case 4:
        func_battle_01F01098(work, 0);
        break;
    case 5:
        func_battle_01F01098(work, 0);
        break;
    default:
        if (func_001680F8(func_00159D20()) != 0) {
            func_battle_01F00EE8(work, 0);
        } else {
            func_battle_01F00E70(work, 0);
        }
        break;
    }
    func_battle_01F00CE8(work);
}

void func_battle_01F01368(BtWork *work)
{
    int n;

    func_battle_01F44EF8(work);
    func_battle_01F44F58(work, 1);
    func_battle_01F4E110(work);
    func_battle_01F2BF10(work);
    func_battle_01F01428();
    func_battle_01F06DA8(work);
    func_battle_01F065F0();
    n = func_battle_01F11640((int) D_battle_01F63440, (int) work);
    switch (n) {
    case 0:
        work->xD4 = 1;
        break;
    case 1:
        work->xD4 = n;
        break;
    case 2:
        work->xD4 = 3;
        break;
    default:
        work->xD4 = 0;
        break;
    }
    func_battle_01F06670();
    func_battle_01F06F10();
    func_battle_01F00CE8(work);
}

void func_battle_01F01428(void)
{
    if (func_00164CA0(0xA07) != 0) {
        switch (func_battle_01F449A0()) {
        case 11:
        case 15:
        case 27:
        case 29:
            break;
        default:
            if (func_battle_01F08AE0(NULL) != 0) {
                return;
            }
            break;
        }
        if (func_battle_01F04F68(1) == 6) {
            func_battle_01F58B18();
            func_battle_01F20120();
            func_battle_01F29CF0();
        }
    }
}

void func_battle_01F014C0(BtFlowInfo *self)
{
    if ((func_battle_01F44C78() != 0) && (self->xD4 == 1)) {
        func_battle_01F57260(0xD);
        func_0015CF78(4);
        if (func_00159D20() == 0xD) {
            self->xD4 = 3;
        }
    }
}

void func_battle_01F01528(BtWork *work)
{
    func_battle_01F4E110(work);
    func_battle_01F00A90(work);
    func_battle_01F0A6E8(work);
    func_battle_01F2F4E0(work);
    func_battle_01F06DA8(work);
    func_battle_01F065F0();
    func_battle_01F06378(D_battle_01F63440, work);
    func_battle_01F06670();
    func_battle_01F06F10();
    func_battle_01F00CE8(work);
}

static inline int talk(void)
{
    return func_00166C40(func_00159D20());
}
static inline int out(void)
{
    return func_00182C08(func_00159D20());
}
int func_battle_01F01598(void)
{
    int s;
    if (func_001680F8(func_00159D20()) == 0) {
        goto no;
    }
    s = func_battle_01F449A0();
    switch (s) {
    case 0x17:
    case 0x18:
        if (func_00159D20() == 2) {
            return 0;
        }
        if (func_00166C40(func_00159D20())) {
            return 1;
        }
        if (func_00182C08(func_00159D20())) {
            return 1;
        }
        break;

    case 0x1D:
        if (func_00159D20() == 1) {
            return 0;
        }
        if (func_00166C40(func_00159D20())) {
            return 1;
        }
        if (func_00182C08(func_00159D20()) == 0) {
            goto no;
        }
        goto yes;

    }
    no:
    return 0;
yes:
    return 1;

}
