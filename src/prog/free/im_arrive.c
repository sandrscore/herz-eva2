#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F0EA70(Im *im)
{
    if (im->kind) {
        func_free_01F04358(im);
        func_free_01F02098(im, 60);
        imFadeIn(im);
        func_free_01F052E8(im->act, 0x5A0);
        func_free_01F052E8(im->act, 0x20005A0);
    } else {
        Place *p = func_free_01F3D058(4);

        func_free_01F4C498(im->act, p->map, &p->pos, 0);
        func_free_01F052E8(im->act, 0x1A0);
        func_free_01F0E9C8(im);
    }
}

void func_free_01F0EB10(Im *im)
{
    func_free_01F03938(im);
    func_free_01F02C38(im, im->act, 1, im->act, im->pas);
    func_free_01F03968(im);
}

void func_free_01F0EB50(Im *im)
{
    func_free_01F185C0(im, fmCharaMapChangeDestGet(im->act), 20, func_free_01F0EB10);
}

int func_free_01F0EB90(int cid, int b, int c)
{
    switch (cid) {
    case CP_SHINJI:
    case CP_ASUKA:
    case CP_MISATO:
        return func_free_01F18540(cid, c, b);
    }
    return 0;
}

void func_free_01F0EBE0(int cid, int b, int c)
{
    if (func_free_01F0EB90(cid, b, c) && cid != func_00159D20())
        fcIMFlowExecWithScriptBackup(cid, 0, 262);
}
