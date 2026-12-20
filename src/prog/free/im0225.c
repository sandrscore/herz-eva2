#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Watching television. */

int D_free_01F7D058[2] = {3, 4};

void func_free_01F0D4C0(Im *im)
{
    func_free_01F4A370(5, D_free_01F7D058[func_0010CC00(2)], im->act);
    func_free_01F052E8(im->act, 0x1000370);
    func_001433A8("テレビの表示を切替える\n");
}
