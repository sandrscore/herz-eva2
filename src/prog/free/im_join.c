#include "common.h"
#include "im.h"
#include "im_trace.h"
#ifdef EVA2_DESKTOP
#include "desktop_notice.h"
#endif

/* The player joining or leaving a running event, and its side effects. */

void func_free_01F02B70(Im *im, int join)
{
    if (!join) {
        func_free_01F3B318();
        fcAIStateRelease(im->pas);
        im->pas = 0;
        im->kind &= ~2;
        func_free_01F747C0();
    } else {
        func_free_01F747F0();
        im->pas = func_00159D20();
        im->kind |= 2;
        fcAIStateInterruptAccept(im->pas, im);
        func_free_01F3B300();
    }
}

void func_free_01F02BF8(Im *im)
{
    fmCharaDisp(im->act, 1);
}

void func_free_01F02C18(Im *im)
{
    fmCharaDisp(im->act, 0);
}

void func_free_01F02C38(Im *im, int on, int a, int b, int c)
{
    if (im->kind)
        func_00168CC8(im, on, func_00168CA8(on, a, b, c));
}

void func_free_01F02CA8(Im *im, int on, int a, int b, int c)
{
    int key = func_00168CA8(on, a, b, c);

    im->face.chara = on;
    func_00168CC8(im, on, key);
}

void func_free_01F02CF8(Im *im)
{
    int i;

    if (im->kind) {
        func_free_01F41428(0);
        for (i = 1; i < CP_MAX; i++)
            fmCharaDisp(i, 0);
    }
}

/* Those present remember having met. */
void func_free_01F02D48(Im *im)
{
    if (im->number == 741)
        return;
    if (im->pas == 0)
        return;
    func_00167588(im->act, im->pas);
    func_001676A0(im->act, im->pas);
    if (im->trd == 0)
        return;
    func_00167588(im->act, im->trd);
    func_001676A0(im->act, im->trd);
    func_00167588(im->pas, im->trd);
    func_001676A0(im->pas, im->trd);
}

void func_free_01F02DE8(Im *im, int cid)
{
    if (cid == func_00159D20()) {
        im->kind |= 2;
        func_free_01F747F0();
    }
    im->pas = cid;
    fcAIStateInterruptAccept(im->pas, im);
    func_free_01F3AEC8(im);
}

void func_free_01F02E48(Im *im)
{
    if (im->kind) {
        if (im->act == func_00159D20()) {
            if (im->pas) {
                func_free_01F72FE0(im->pas, 1);
                im->state |= 2;
            }
            if (im->number == 576 || im->number == 605) {
                func_free_01F74830();
                im->state |= 1;
            }
        }
        if (im->pas == func_00159D20()) {
            func_free_01F72FE0(im->act, 1);
            im->state |= 2;
        }
    }
}

void func_free_01F02F00(Im *im)
{
    if (im->state & 2) {
        func_free_01F72FF8();
        im->state &= ~2;
    }
    if (im->state & 1) {
        func_free_01F748D0();
        im->state &= ~1;
    }
}

/* Bystanders who witness it. */
int func_free_01F02F70(Im *im)
{
    int i, n = 0;

    for (i = 1; i < CP_MAX; i++)
        if (i != im->act && i != im->pas && func_00167FA0(i) && func_00168300(im->act, im->pas, i))
            n++;
    return n;
}

void func_free_01F03000(Im *im)
{
    fcAIStateTrapIgnore(im->act, 0);
    fcAIStateTrapWaitEnableSet(im->act, 1);
}

void func_free_01F03038(int cid, int ino)
{
    int model = func_001653F8(ino);

    if (model != 0x1F) {
        fmCharaGimmickRewriteClear(cid);
        fmCharaGimmickRewriteSet(cid, 0x1F, model);
    }
}

void func_free_01F030A8(Im *im, int what)
{
    func_free_01F3CD80(im->act, what);
    im->rider = im->act;
}

void func_free_01F030D8(Im *im)
{
    if (im->rider)
        func_free_01F3CD98(im->rider);
}

/* Clerical skill training. */
int func_free_01F03108(Im *im, int cid)
{
    int n = func_free_01F03158(im, cid);

    func_free_01F031B8(im, cid, n);
    return n;
}

int func_free_01F03158(Im *im, int cid)
{
    int n = 0;

    if (func_00165B10(cid, 2))
        n = func_00165AA0(cid, 2, func_0010CC00(3) + 1);
    return n;
}

void func_free_01F031B8(Im *im, int cid, int n)
{
    if (n > 0 && im->kind) {
        char *buf = func_00150308();

        func_001507C8(buf, "事務技能が%D上がった！", n);
        func_00161CF8(0, buf);
        func_00150350(buf);
    }
}

void func_free_01F03238(Im *im)
{
    switch (im->number) {
    case 222:
        func_0017FF50();
        break;
    case 35:
    case 252:
        func_0017FFE8();
        break;
    case 359:
    case 362:
#ifdef EVA2_DESKTOP
        desktop_notice(NOTICE_DEED, DEED_QUIT);
#endif
        func_0017FFA0();
        break;
    default:
        func_0017FFA0();
        break;
    }
    func_free_01F06598(im);
    func_free_01F1E580(4);
    hhTaskTrans();
}

int func_free_01F032F0(void)
{
    if (!func_00164CA0(0xA0D))
        return 0;
    return func_001655D8(0x5F) == 0;
}
