#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F4AEC0(void)
{
    fcAIStateTrapIgnore(func_00159D20(), -1);
    func_free_01F747F0();
    func_free_01F3B300();
}

void func_free_01F4AEF0(void)
{
    func_free_01F3B318();
    func_free_01F747C0();
    fcAIStateTrapIgnore(func_00159D20(), 0);
}

void func_free_01F4AF28(void)
{
    fcAIStateTrapIgnore(func_00159D20(), -1);
    func_free_01F3B300();
    fcAIStateNPCPauseStart();
}

void func_free_01F4AF58(void)
{
    func_free_01F31218();
    func_free_01F3B318();
    fcAIStateTrapIgnore(func_00159D20(), 0);
}
