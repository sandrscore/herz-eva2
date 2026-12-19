#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Asking how someone is, what they want, or what they think of a third person. */

typedef enum AskTopic {
    ASK_MOOD, ASK_PERSON, ASK_HEALTH, ASK_WISH
} AskTopic;

const char *D_free_01F7CA80[4] = {"今、何を\nしたい気分", "○○って\nどんな人？", "体調はどう？", "今の気分"};

int func_free_01F08998(int bystanders)
{
    int r;

    func_00161070();
    func_00161198(-1, ASK_MOOD, D_free_01F7CA80[ASK_MOOD]);
    func_00161198(-1, ASK_HEALTH, D_free_01F7CA80[ASK_HEALTH]);
    func_00161198(-1, ASK_WISH, D_free_01F7CA80[ASK_WISH]);
    if (bystanders > 0)
        func_00161198(-1, ASK_PERSON, D_free_01F7CA80[ASK_PERSON]);
    r = func_00161348();
    func_001614C8();
    return r;
}

int func_free_01F08A28(int a, int b)
{
    return func_free_01F05540(a, b, "誰について\n尋ねますか？");
}

int func_free_01F08A48(int bystanders)
{
    func_001683C8(0);
    func_00168410(ASK_MOOD, 1);
    func_00168410(ASK_WISH, 1);
    func_00168410(ASK_HEALTH, 1);
    if (bystanders > 0)
        func_00168410(ASK_PERSON, 1);
    return func_001684A8(0);
}

/* Someone on cid's mind whom the other knows too. */
int func_free_01F08AB0(int cid, int other)
{
    int id[20];
    int n, i, w = 0;

    n = func_00158B68(cid, id, 7, 6);
    func_001683C8(0);
    for (i = 0; i < n; i++) {
        if (cid == id[i])
            continue;
        if (other == id[i])
            continue;
        if (func_001682D0(other, id[i]))
            func_00168410(id[i], 1 << w++);
    }
    return func_001684A8(0);
}

void func_free_01F08B78(Im *im)
{
    int topic, who = 0;
    int bystanders = func_free_01F02F70(im);

    do {
        topic = func_free_01F08998(bystanders);
        if (topic != ASK_PERSON)
            break;
        who = func_free_01F08A28(im->act, im->pas);
    } while (who < 0);
    im->topic = topic;
    im->about = who;
}

void func_free_01F08C00(Im *im)
{
    im->topic = func_free_01F08A48(func_free_01F02F70(im));
    if (im->topic == ASK_PERSON)
        im->about = func_free_01F08AB0(im->act, im->pas);
}

void func_free_01F08C50(Im *im)
{
    char face[4] = {7, 3, 6, 5};

    if (im->act == func_00159D20())
        func_free_01F08B78(im);
    else
        func_free_01F08C00(im);
    func_free_01F03910(im, "$0", face[im->topic]);
    if (im->topic == ASK_PERSON) {
        int who = im->act == CP_PENPEN ? 0 : im->act;

        func_free_01F03A20(im, "$o", func_001695D8(who, im->about));
    }
}

void func_free_01F08D18(Im *im)
{
    func_free_01F08C50(im);
}
