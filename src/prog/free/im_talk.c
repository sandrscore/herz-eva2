#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Choosing between small talk, foreshadowing and school talk. */

typedef enum TalkKind {
    TALK_NORMAL,
    TALK_NONE,
    TALK_HINT
} TalkKind;

void func_free_01F08648(void)
{
    Im im;

    func_001BD148(&im, 0, sizeof(im));
    im.number = im.kind = 1;
    im.act = func_00159D20();
    func_00168950(&im);
    imInit(&im);
    func_001689A8(&im);
    imExit(&im);
    func_00168978(&im);
}

/* Draw one of the hints that can be told now; returns its event number. */
int func_free_01F086A8(void)
{
    int list[4];
    int i, n;

    func_001683C8(0);
    n = func_free_01F3DF80(list, 3);
    if (n > 0)
        for (i = 0; i < n; i++) {
            int no = list[i];

            if (func_free_01F3E608(no))
                func_00168410(no + 1000, 1);
        }
    return func_001684A8(0);
}

char *func_free_01F08738(Im *im, int number)
{
    func_free_01F03A48(im, number);
    return func_free_01F03AA8(im, 1, im->act, im->pas);
}

void func_free_01F08770(Im *im, int again)
{
    int number, kind;

    if (im->kind == 0)
        return;
    func_00152CB0(im->act, im->pas);
    number = func_free_01F086A8();
    func_001683C8(0);
    func_00168410(TALK_NORMAL, 1);
    if (number >= 1000)
        func_00168410(TALK_HINT, 1);
    kind = func_001684A8(0);
    switch (kind) {
    case TALK_NORMAL:
    default:
        func_001433A8("会話タイプ：通常会話\n");
        func_free_01F088E8(im, 1, again ? 2 : 1);
        break;
    case TALK_HINT:
        func_001433A8("会話タイプ：伏線会話 (%d)\n", number);
        func_free_01F03A48(im, number);
        func_free_01F02C38(im, im->act, 1, im->act, im->pas);
        break;
    }
}

void func_free_01F08868(Im *im)
{
    func_free_01F08770(im, 1);
}

void func_free_01F08880(Im *im)
{
    func_free_01F088E8(im, 1, 2);
}

void func_free_01F088A0(Im *im)
{
    func_free_01F08770(im, 0);
}

void func_free_01F088B8(Im *im)
{
    func_free_01F08770(im, 1);
}

void func_free_01F088D0(Im *im)
{
    func_free_01F08770(im, 1);
}

/* One of two messages, by whether the school is open. */
void func_free_01F088E8(Im *im, int open, int closed)
{
    int act = im->act;
    int pas = im->pas;
    int school = func_free_01F032F0();

    func_001433A8("学校チェック会話[%s](%d,%d)\n", school ? "学校あり" : "学校無し", open, closed);
    func_free_01F02C38(im, act, school ? open : closed, act, pas);
}
