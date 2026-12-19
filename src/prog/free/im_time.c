#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Letting game time pass during an event. */

void func_free_01F03AD8(Im *im, int minutes)
{
    fcAIStateTrapIgnore(im->act, 0);
    fcAIStateTrapIgnore(im->pas, 0);
    fcAIStateTrapIgnore(im->trd, 0);
    if (im->kind) {
        func_001433A8("imTimeForward start.\n");
        func_free_01F3D808();
    }
    func_free_01F3B170(im, minutes);
    if (im->kind) {
        func_free_01F3D818();
        func_001433A8("imTimeForward end.\n");
    }
    fcAIStateTrapIgnore(im->act, -1);
    fcAIStateTrapIgnore(im->pas, -1);
    fcAIStateTrapIgnore(im->trd, -1);
}

int func_free_01F03B98(Im *im)
{
    return func_00169050(im->number);
}

void func_free_01F03BB0(Im *im)
{
    func_free_01F03AD8(im, func_free_01F03B98(im));
}
