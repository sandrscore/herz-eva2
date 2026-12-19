#include "common.h"
#include "im.h"
#include "shell.h"

/* Before and after an event of any number. */
void func_free_01F3AEC8(Im *im)
{
    if (im->kind && im->number >= 2)
        func_free_01F3B300();
    imInit(im);
    func_free_01F1F890(im);
}

#define PERSONS(im, do_) { \
    if ((im)->act) \
        do_((im)->act); \
    if ((im)->pas) \
        do_((im)->pas); \
    if ((im)->x57) \
        do_((im)->x57); \
    if ((im)->trd) \
        do_((im)->trd); \
}
#define RELAX(cid) if (!fcAIStateNextReserveGet(cid)) func_free_01F4A610(cid)
#define TRAPOFF(cid) fcAIStateTrapWaitEnableSet(cid, 0)

void func_free_01F3AF18(Im *im)
{
    int end;

    if (im->xB8)
        func_free_01F00608(im);
    imExit(im);
    if (im->kind) {
        func_free_01F3B318();
        fcAIStateTrapIgnore(func_00159D20(), 2);
    }
    PERSONS(im, fmCharaGimmickRewriteClear);
    PERSONS(im, RELAX);
    fcAIStateRelease(im->act);
    fcAIStateRelease(im->pas);
    fcAIStateRelease(im->x57);
    fcAIStateRelease(im->trd);
    GM_NO_SIBCALL(end);
}

#ifdef NON_MATCHING /* the first act is loaded into v1 (diff 3) */
/* The event becomes another one. */
int func_free_01F3B080(Im *im)
{
    imSwap(im);
    func_free_01F1F890(im);
    PERSONS(im, func_free_01F31778);
    PERSONS(im, TRAPOFF);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/imflow", func_free_01F3B080);
#endif

void func_free_01F3B150(Im *im)
{
    int end;

    imTrap(im);
    GM_NO_SIBCALL(end);
}
