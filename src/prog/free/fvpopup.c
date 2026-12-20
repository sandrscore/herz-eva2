#include "common.h"
#include "fmmap.h"

void func_free_01F72D90(const char *message)
{
    func_free_01F4AEC0();
    func_free_01F4B708(func_00159D20(), 0x600, "PopupMessage");
    func_0014FC38(message);
    func_free_01F4AEF0();
}

void func_free_01F72DD8(void)
{
    char message[64];
    func_001BE248(message, "%sは、ショックから立ち直った。", func_001697A8(func_00159D20()));
    func_free_01F72D90(message);
}

void func_free_01F72E18(void)
{
    char message[64];
    func_001BE248(message, "%sの浮かれた気持ちは治まった。", func_001697A8(func_00159D20()));
    func_free_01F72D90(message);
}
