#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Start and end of an event ("../im/init.c"). */

#define IM_PRINT(im, name) \
    if ((im)->kind) \
        func_001433A8(">> %s IM-%04d (%d,%d,%d)\n", name, (im)->number, (im)->act, (im)->pas, (im)->trd)

void imInit(Im *im)
{
    func_free_01F02078(im);
    func_free_01F01E70(im);
    func_free_01F02558(im);
    func_free_01F03740(im);
    func_free_01F065B0(im);
    func_free_01F02D48(im);
    func_free_01F05430(im);
    func_free_01F06440(im);
    func_free_01F02E48(im);
    func_001433A8("imInit(%d,%d,%d,)\n", im->number, im->act, im->pas);
    IM_PRINT(im, "imInit");
}

/* Nobody may keep a place reserved. */
void func_free_01F00270(Im *im)
{
    int who[3];
    int i, place;

    who[0] = im->act;
    who[1] = im->pas;
    who[2] = im->trd;
    for (i = 0; i < 3; i++) {
        if (who[i] && !func_free_01F311B8(who[i]) && !func_free_01F31600(who[i])) {
            place = func_free_01F3CAB8(who[i]);
            if (place != 0)
                func_001501B0("place==0", "../im/init.c", 93,
                              "cid:(%d) imnow:(%d) id:(%d)\n"
                              "act:(%d) pas:(%d) int:(%d)\n"
                              "%03d,%03d,%03d,%03d,%03d,%03d,%03d,%03d\n"
                              "%03d,%03d,%03d,%03d,%03d,%03d,%03d,%03d\n"
                              "%03d,%03d,%03d,%03d,%03d,%03d,%03d,%03d\n"
                              "%03d,%03d,%03d,%03d,%03d,%03d,%03d,%03d\n",
                              who[i], im->number, place, who[0], who[1], who[2],
                              im->list[0], im->list[1], im->list[2], im->list[3],
                              im->list[4], im->list[5], im->list[6], im->list[7],
                              im->list[8], im->list[9], im->list[10], im->list[11],
                              im->list[12], im->list[13], im->list[14], im->list[15],
                              im->list[16], im->list[17], im->list[18], im->list[19],
                              im->list[20], im->list[21], im->list[22], im->list[23],
                              im->list[24], im->list[25], im->list[26], im->list[27],
                              im->list[28], im->list[29], im->list[30], im->list[31]);
        }
    }
}

void imExit(Im *im)
{
    func_free_01F02088(im);
    func_free_01F01F30(im);
    func_free_01F02580(im);
    func_free_01F03748(im);
    func_free_01F065E8(im);
    func_free_01F06518(im);
    func_free_01F02F00(im);
    func_free_01F00270(im);
    IM_PRINT(im, "imExit");
}

void imSwap(Im *im)
{
    imMotionSet(im);
    IM_PRINT(im, "imSwap");
}

void imTrap(Im *im)
{
    func_free_01F02D48(im);
    func_free_01F02B48(im);
    IM_PRINT(im, "imTrap");
}

void func_free_01F00608(Im *im)
{
    int who[3];
    int i;

    who[0] = im->act;
    who[1] = im->pas;
    who[2] = im->trd;
    for (i = 0; i < 3; i++)
        if (func_free_01F3CAB8(who[i]))
            func_free_01F3C218(who[i]);
    func_free_01F030D8(im);
}
