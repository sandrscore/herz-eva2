#include "common.h"
#include "im.h"

static int warning_motion[] = { 0, 0x160, 0x180, 0x150, 0x190, 0x170 };

int func_free_01F4AD58(void)
{
    if (func_free_01F401B0()) {
        func_free_01F40038();
        if (func_free_01F401B0())
            return 1;
    }
    return 0;
}

void fmWarningPopup(void)
{
    int warning, type;

    func_free_01F4AEC0();
    warning = func_free_01F401B0();
    type = func_001805D8(func_00159D20());
    if (!fcAIStateModeGet(func_00159D20()))
        func_free_01F4B708(func_00159D20(), warning_motion[type], __FUNCTION__);
    func_free_01F70DF0(warning, type);
    func_free_01F401C0();
    func_free_01F4AEF0();
}

int func_free_01F4AE30(int cid)
{
    int map;
    if (fcAIStateTrapIgnoreGet(cid) || fcAIStateActionGet(cid) != 1)
        return 0;
    map = func_free_01F4D128(cid);
    if (map < 33) {
        if (map >= 31)
            return 0;
    }
    return 1;
}

int func_free_01F4AEA0(void)
{
    return func_free_01F4AE30(func_00159D20());
}
