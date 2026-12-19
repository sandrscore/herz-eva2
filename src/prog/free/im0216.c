#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 216: too needy to do anything; the text names the least satisfied need. */

const char *D_free_01F7CF98[2][6] = {
    {NULL, "そんな事より、\n空腹で倒れそうだ…。", "そんな事より、\n喉が渇いて死にそうだ…。",
     "そんな事より、\n眠くて何も考えられない…。", "そんな事より、\nトイレの事しか考えられない…。",
     "そんな事より、シャワーでも浴びて\n清潔にならないと…。"},
    {NULL, "そんな事より、\n空腹でやる気が起きない…。", "そんな事より、\n喉が渇いて、頭が回らない…。",
     "そんな事より、\n眠くて意欲が湧かない…。", "そんな事より、\nトイレに行かないと…。",
     "そんな事より、\n不潔で落ちつかない…。"},
};
int D_free_01F7CFC8[6] = {0, 0x160, 0x180, 0x150, 0x190, 0x170};

void func_free_01F0C8A8(Im *im)
{
    int need = func_001805D8(im->act);
    int mild = func_00180300(im->act, need) >= 10;

    if (!func_free_01F31600(im->act))
        func_free_01F4B708(im->act, D_free_01F7CFC8[need], "im0216");
    func_00161CF8(0, D_free_01F7CF98[mild][need]);
}
