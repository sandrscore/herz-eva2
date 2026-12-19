#include "common.h"
#include "im.h"
#include "im_trace.h"
#include "code.h"

/* The functions of the event scripts. */

extern void func_001487D8(CodeState *st);
extern void func_00148818(CodeState *st);
extern void func_00148858(CodeState *st);
extern void func_001488A8(CodeState *st);
extern void func_00148900(CodeState *st);
extern void func_free_01F1EE20(CodeState *st);
extern void func_free_01F1EE88(CodeState *st);
extern void func_free_01F1EEB0(CodeState *st);
extern void func_free_01F1EEF0(CodeState *st);
extern void func_free_01F1EF30(CodeState *st);
extern void func_free_01F1EFA8(CodeState *st);
extern void func_free_01F1F040(CodeState *st);
extern void func_free_01F1F080(CodeState *st);
extern void func_free_01F1F0C8(CodeState *st);
extern void func_free_01F1F118(CodeState *st);
extern void func_free_01F1F310(CodeState *st);
extern void func_free_01F1F328(CodeState *st);
extern void func_free_01F1F190(CodeState *st);
extern void func_free_01F1F1E8(CodeState *st);
extern void func_free_01F1F238(CodeState *st);
extern void func_free_01F1F290(CodeState *st);
extern void func_free_01F1F2D0(CodeState *st);
extern void func_00148940(CodeState *st);
extern void func_00164D58(CodeState *st);
extern void func_00164DD8(CodeState *st);
extern void func_00148A68(CodeState *st);
extern void func_free_01F1F340(CodeState *st);
extern void func_free_01F1F358(CodeState *st);
extern void func_free_01F1F370(CodeState *st);
extern void func_free_01F1F388(CodeState *st);

CodeFunc D_free_01F7DBC8[30] = {
    {0, 0, func_001487D8, "null"},
    {0, 0, func_00148818, "exit"},
    {1, 1, func_00148858, "goto"},
    {1, 1, func_001488A8, "call"},
    {0, 0, func_00148900, "return"},
    {4, 0, func_free_01F1EE20, "talk"},
    {0, 0, func_free_01F1EE88, "face"},
    {0, 0, func_free_01F1EEB0, "faceoff"},
    {0, 0, func_free_01F1EEF0, "look"},
    {1, 0, func_free_01F1EF30, "move"},
    {0, 0, func_free_01F1EFA8, "motion"},
    {0, 0, func_free_01F1F040, "effect"},
    {2, 0, func_free_01F1F080, "charlook"},
    {3, 0, func_free_01F1F0C8, "charmove"},
    {0, 0, func_free_01F1F118, "func"},
    {0, 0, func_free_01F1F310, "fadein"},
    {0, 0, func_free_01F1F328, "fadeout"},
    {1, 0, func_free_01F1F190, "getimprev"},
    {1, 0, func_free_01F1F1E8, "time"},
    {1, 0, func_free_01F1F238, "wait"},
    {0, 0, func_free_01F1F290, "hold"},
    {0, 0, func_free_01F1F2D0, "holdoff"},
    {4, 8, func_00148940, "ifcall"},
    {3, 0, func_00164D58, "getemotionrate"},
    {3, 0, func_00164DD8, "getlove"},
    {4, 8, func_00148A68, "ifgoto"},
    {0, 0, func_free_01F1F340, "body"},
    {0, 0, func_free_01F1F358, "head"},
    {0, 0, func_free_01F1F370, "headoff"},
    {1, 0, func_free_01F1F388, "faceswap"},
};

void func_free_01F1EDE0(void)
{
    func_00148650(D_free_01F7DBC8, 30);
}

void func_free_01F1EE00(void)
{
    func_00148650(0, 0);
}
