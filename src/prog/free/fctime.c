#include "common.h"
#include "im.h"
#include "shell.h"

struct TimeForward {
    int alone;                      /* only the player's part: the others go on */
};

/* The event takes some minutes. */
void func_free_01F3B170(Im *im, int minutes)
{
    int end;
    static TimeForward opt = { 0 };

    fcTimeForwardEx(im, minutes, &opt);
    GM_NO_SIBCALL(end);
}

void fcTimeForwardEx(Im *im, int minutes, TimeForward *opt)
{
    unsigned char status[CP_MAX];
    int i, start, resume;

    if (im->kind) {
        resume = im->pas == 0 && im->trd == 0;
        if (opt->alone)
            resume = 0;
        if (resume) {
            for (i = CP_SHINJI; i < CP_MAX; i++) {
                status[i] = fcAIStateSuspendStatusGet(i);
                if (status[i])
                    fcAIStateResume(i);
            }
            func_free_01F31658();
            func_free_01F49358();
        }
        while (minutes > 0) {
            func_0015AB40(1);
            minutes--;
            hhTaskTrans();
        }
        if (resume) {
            func_free_01F31668();
            fmOnInterpolateEnd();
            for (i = CP_SHINJI; i < CP_MAX; i++) {
                if (status[i]) {
                    fcAIStateSuspend(i);
                    _fmCharaMovePause(__FUNCTION__, i, 0);
                }
            }
        }
    } else {
        start = func_0015ABD0();
        while (im->x52 == -1) {
            hhTaskTrans();
            if ((int)(func_0015ABD0() - start) >= minutes)
                break;
        }
    }
}

/* The clock stands still while the player is in an event. */
void func_free_01F3B300(void)
{
    func_0015AAD0(1);
}

void func_free_01F3B318(void)
{
    func_0015AAD0(0);
}
