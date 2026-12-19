#include "common.h"
#include "im.h"
#include "im_trace.h"

/* The answer to the question asked in im_ask.c. */

/* By the strongest emotion. */
int func_free_01F08D30(Im *im)
{
    int cid = im->act;
    int emo;

    if (func_001582A8(cid, 1) >= 60)
        return 1;
    if (func_001582A8(cid, 2) >= 60)
        return 2;
    if (func_001582A8(cid, 4) >= 60)
        return 3;
    if (func_001582A8(cid, 3) >= 60)
        return 4;
    if (func_001582A8(cid, 5) >= 60)
        return 5;
    if (func_001582A8(cid, 6) >= 60)
        return 6;
    if (func_001582A8(cid, 7) >= 60)
        return 7;
    emo = func_001582F0(cid);
    if (emo == 1 && func_001582A8(cid, 1) >= 40)
        return 8;
    if (emo == 2 && func_001582A8(cid, 2) >= 40)
        return 9;
    if (emo == 4 && func_001582A8(cid, 4) >= 40)
        return 10;
    if (emo == 3 && func_001582A8(cid, 3) >= 40)
        return 11;
    if (emo == 5 && func_001582A8(cid, 5) >= 40)
        return 12;
    if (emo == 6 && func_001582A8(cid, 6) >= 40)
        return 13;
    if (emo == 7 && func_001582A8(cid, 7) >= 40)
        return 14;
    return 15;
}

/* What the actor thinks of the person asked about: liking by the person's confidence. */
int func_free_01F08F10(Im *im)
{
    int who = im->about;
    int rel = func_00152CB0(im->act, who);
    int at = func_00152BC8(who);
    int nerv = who == CP_GENDO || who == CP_FUYUTSUKI;
    int kind, n;

    if (rel <= 0) {
        kind = 2;
        at -= 10;
    } else if (rel <= 500) {
        kind = 0;
        at = nerv ? at + 50 : at - 10;
    } else if (rel <= 1000) {
        kind = 1;
        at = nerv ? at + 50 : at + 5;
    } else if (rel <= 1900) {
        kind = 1;
        at = nerv ? at + 50 : at + 10;
    } else {
        kind = 1;
    }
    if (at < 0)
        at = 0;
    if (at > 100)
        at = 100;
    if (at <= 20)
        n = 0;
    else if (at <= 40)
        n = 1;
    else if (at <= 60)
        n = 2;
    else if (at <= 80)
        n = 3;
    else
        n = 4;
    return kind * 5 + n + 16;
}

int func_free_01F09020(Im *im)
{
    int cid = im->act;
    char key[17] = {-1, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34};

    func_00155B40(cid);
    return key[func_00152DE0(cid, 1)];
}

/* The least satisfied need. */
int func_free_01F09090(Im *im)
{
    int r = 0x24;
    int cid = im->act;
    int i = func_001805D8(cid);
    char key[6] = {-1, 0x1F, 0x20, 0x22, 0x21, 0x23};

    if (func_00180300(cid, i) < 30)
        r = key[i];
    return r;
}

void func_free_01F09118(Im *im)
{
    int key = -1;

    if (im->kind == 0)
        return;
    switch (im->topic) {
    case 0:
        key = func_free_01F09020(im);
        break;
    case 1:
        key = func_free_01F08F10(im);
        break;
    case 2:
        key = func_free_01F09090(im);
        break;
    case 3:
        key = func_free_01F08D30(im);
        break;
    }
    im->answer = key;
    func_free_01F02C38(im, im->act, key, im->act, im->pas);
}
