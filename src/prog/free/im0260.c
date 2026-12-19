#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 259 to 262: meeting in front of the house; looking for something. */

void func_free_01F0E9B0(Im *im)
{
    func_free_01F02468(im);
}

void func_free_01F0E9C8(Im *im)
{
    func_free_01F4DFB8(im->act, im->pas, 2);
    func_free_01F02448(im);
    func_free_01F4B708(im->act, 0x30, "im0260");
    func_free_01F01FA8(im, func_00159588(im->act, im->pas));
}

const char *D_free_01F7D150[5] = {"つまようじ", "台布巾", "ちり紙", "つめ切り", "テレビのリモコン"};

void func_free_01F0EA28(Im *im)
{
    int n = func_0010CC00(5);

    func_free_01F03A20(im, "$o", D_free_01F7D150[n]);
}
