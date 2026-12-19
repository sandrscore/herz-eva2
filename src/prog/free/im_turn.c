#include "common.h"
#include "im.h"

/* Turning the two persons towards each other, for scripts (side 1: the one acted on). */

struct Pair {
    int cid, other;
};

void func_free_01F03740(Im *im)
{
}

void func_free_01F03748(Im *im)
{
    func_free_01F037F8(im);
}

void func_free_01F03760(Im *im)
{
    func_free_01F4ED58(im->act, im->pas, 0);
    func_free_01F4ED58(im->pas, im->act, 0);
}

void func_free_01F037A0(Im *im)
{
    func_free_01F4EDF0(im->act);
    func_free_01F4EDF0(im->pas);
}

void func_free_01F037D0(Im *im)
{
    func_free_01F03760(im);
    func_free_01F037A0(im);
}

void func_free_01F037F8(Im *im)
{
    func_free_01F4EE08(im->act);
    func_free_01F4EE08(im->pas);
}

void func_free_01F03828(Im *im, Pair *p, int side)
{
    if (!side) {
        p->cid = im->act;
        p->other = im->pas;
    } else {
        p->cid = im->pas;
        p->other = im->act;
    }
}

void func_free_01F03858(Im *im, int side)
{
    Pair p;

    func_free_01F03828(im, &p, side);
    func_free_01F4ED58(p.cid, p.other, 0);
}

void func_free_01F03888(Im *im, int side)
{
    Pair p;

    func_free_01F03828(im, &p, side);
    func_free_01F4EDF0(p.cid);
}

void func_free_01F038B0(Im *im, int side)
{
    Pair p;

    func_free_01F03828(im, &p, side);
    func_free_01F4ED58(p.cid, p.other, 0);
    func_free_01F4EDF0(p.cid);
}

void func_free_01F038E8(Im *im, int side)
{
    Pair p;

    func_free_01F03828(im, &p, side);
    func_free_01F4EE08(p.cid);
}
