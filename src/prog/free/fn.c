#include "common.h"
#include "im.h"
#include "im_trace.h"
#include "code.h"

/* The free part's own script functions. */

extern void func_free_01F067D0(Im *im);
extern void func_free_01F08548(Im *im);
extern void func_free_01F08868(Im *im);
extern void func_free_01F08880(Im *im);
extern void func_free_01F088A0(Im *im);
extern void func_free_01F088B8(Im *im);
extern void func_free_01F088D0(Im *im);
extern void func_free_01F08C50(Im *im);
extern void func_free_01F08D18(Im *im);
extern void func_free_01F09118(Im *im);
extern void func_free_01F091E8(Im *im);
extern void func_free_01F09358(Im *im);
extern void func_free_01F09398(Im *im);
extern void func_free_01F09E70(Im *im);
extern void func_free_01F09EA0(Im *im);
extern void func_free_01F0A1A8(Im *im);
extern void func_free_01F0A1D0(Im *im);
extern void func_free_01F0A760(Im *im);
extern void func_free_01F0B0B0(Im *im);
extern void func_free_01F0B238(Im *im);
extern void func_free_01F0B2A0(Im *im);
extern void func_free_01F0B5B0(Im *im);
extern void func_free_01F0B798(Im *im);
extern void func_free_01F0BA30(Im *im);
extern void func_free_01F0BB38(Im *im);
extern void func_free_01F0BC90(Im *im);
extern void func_free_01F0BE48(Im *im);
extern void func_free_01F0C140(Im *im);
extern void func_free_01F0C190(Im *im);
extern void func_free_01F0C1A8(Im *im);
extern void func_free_01F0C1C0(Im *im);
extern void func_free_01F0C208(Im *im);
extern void func_free_01F0C248(Im *im);
extern void func_free_01F0C280(Im *im);
extern void func_free_01F0C2C0(Im *im);
extern void func_free_01F0C558(Im *im);
extern void func_free_01F0C8A8(Im *im);
extern void func_free_01F0C948(Im *im);
extern void func_free_01F0CD80(Im *im);
extern void func_free_01F0D2A0(Im *im);
extern void func_free_01F0D460(Im *im);
extern void func_free_01F0D4C0(Im *im);
extern void func_free_01F0D528(Im *im);
extern void func_free_01F0D5A8(Im *im);
extern void func_free_01F0D5C0(Im *im);
extern void func_free_01F0D678(Im *im);
extern void func_free_01F0D798(Im *im);
extern void func_free_01F0D848(Im *im);
extern void func_free_01F0DF38(Im *im);
extern void func_free_01F0E158(Im *im);
extern void func_free_01F0E278(Im *im);
extern void func_free_01F0E6A0(Im *im);
extern void func_free_01F0E6C8(Im *im);
extern void func_free_01F0E6E0(Im *im);
extern void func_free_01F0E6F8(Im *im);
extern void func_free_01F0E710(Im *im);
extern void func_free_01F0E940(Im *im);
extern void func_free_01F0E9B0(Im *im);
extern void func_free_01F0E9C8(Im *im);
extern void func_free_01F0EA28(Im *im);
extern void func_free_01F0EA70(Im *im);
extern void func_free_01F0EB50(Im *im);
extern void func_free_01F0EFD0(Im *im);
extern void func_free_01F0F028(Im *im);
extern void func_free_01F0F068(Im *im);
extern void func_free_01F0F108(Im *im);
extern void func_free_01F0F208(Im *im);
extern void func_free_01F0F230(Im *im);
extern void func_free_01F0F248(Im *im);
extern void func_free_01F0F260(Im *im);
extern void func_free_01F0F290(Im *im);
extern void func_free_01F0F2A8(Im *im);
extern void func_free_01F0F2C0(Im *im);
extern void func_free_01F0F3C0(Im *im);
extern void func_free_01F0F450(Im *im);
extern void func_free_01F0F920(Im *im);
extern void func_free_01F0FB60(Im *im);
extern void func_free_01F0FDB0(Im *im);
extern void func_free_01F10280(Im *im);
extern void func_free_01F102D0(Im *im);
extern void func_free_01F10358(Im *im);
extern void func_free_01F10388(Im *im);
extern void func_free_01F10500(Im *im);
extern void func_free_01F10550(Im *im);
extern void func_free_01F10580(Im *im);
extern void func_free_01F105B0(Im *im);
extern void func_free_01F105E0(Im *im);
extern void func_free_01F10960(Im *im);
extern void func_free_01F10978(Im *im);
extern void func_free_01F10990(Im *im);
extern void func_free_01F109A8(Im *im);
extern void func_free_01F109C0(Im *im);
extern void func_free_01F109D8(Im *im);
extern void func_free_01F109F0(Im *im);
extern void func_free_01F10B00(Im *im);
extern void func_free_01F10B48(Im *im);
extern void func_free_01F10B68(Im *im);
extern void func_free_01F10B80(Im *im);
extern void func_free_01F10BC8(Im *im);
extern void func_free_01F10CA8(Im *im);
extern void func_free_01F10CC0(Im *im);
extern void func_free_01F10CD8(Im *im);
extern void func_free_01F10CF0(Im *im);
extern void func_free_01F10D08(Im *im);
extern void func_free_01F10D20(Im *im);
extern void func_free_01F10D38(Im *im);
extern void func_free_01F10D50(Im *im);
extern void func_free_01F10E28(Im *im);
extern void func_free_01F10E40(Im *im);
extern void func_free_01F10E58(Im *im);
extern void func_free_01F10E70(Im *im);
extern void func_free_01F10E88(Im *im);
extern void func_free_01F10EA0(Im *im);
extern void func_free_01F10EB8(Im *im);
extern void func_free_01F10ED0(Im *im);
extern void func_free_01F10EE8(Im *im);
extern void func_free_01F10F08(Im *im);
extern void func_free_01F10F48(Im *im);
extern void func_free_01F10F88(Im *im);
extern void func_free_01F10FF0(Im *im);
extern void func_free_01F110A8(Im *im);
extern void func_free_01F11320(Im *im);
extern void func_free_01F11338(Im *im);
extern void func_free_01F11818(Im *im);
extern void func_free_01F11840(Im *im);
extern void func_free_01F11868(Im *im);
extern void func_free_01F11C78(Im *im);
extern void func_free_01F12258(Im *im);
extern void func_free_01F12718(Im *im);
extern void func_free_01F12828(Im *im);
extern void func_free_01F12908(Im *im);
extern void func_free_01F12950(Im *im);
extern void func_free_01F12970(Im *im);
extern void func_free_01F129C0(Im *im);
extern void func_free_01F12A38(Im *im);
extern void func_free_01F12CD0(Im *im);
extern void func_free_01F12E50(Im *im);
extern void func_free_01F13300(Im *im);
extern void func_free_01F13348(Im *im);
extern void func_free_01F13588(Im *im);
extern void func_free_01F136D0(Im *im);
extern void func_free_01F13BC0(Im *im);
extern void func_free_01F13DC0(Im *im);
extern void func_free_01F13DE8(Im *im);
extern void func_free_01F13E00(Im *im);
extern void func_free_01F13E18(Im *im);
extern void func_free_01F145F8(Im *im);
extern void func_free_01F14648(Im *im);
extern void func_free_01F146E8(Im *im);
extern void func_free_01F14BA0(Im *im);
extern void func_free_01F151D0(Im *im);
extern void func_free_01F15268(Im *im);
extern void func_free_01F157E8(Im *im);
extern void func_free_01F16288(Im *im);
extern void func_free_01F162D8(Im *im);
extern void func_free_01F16858(Im *im);
extern void func_free_01F16A30(Im *im);
extern void func_free_01F16DB8(Im *im);
extern void func_free_01F16E48(Im *im);
extern void func_free_01F16E60(Im *im);
extern void func_free_01F16E78(Im *im);
extern void func_free_01F17320(Im *im);
extern void func_free_01F17600(Im *im);
extern void func_free_01F17988(Im *im);
extern void func_free_01F179E8(Im *im);
extern void func_free_01F17A40(Im *im);
extern void func_free_01F17A58(Im *im);
extern void func_free_01F17A70(Im *im);
extern void func_free_01F17A88(Im *im);
extern void func_free_01F17AA8(Im *im);
extern void func_free_01F17B78(Im *im);
extern void func_free_01F17B90(Im *im);
extern void func_free_01F18080(Im *im);
extern void func_free_01F182D0(Im *im);
extern void func_free_01F18378(Im *im);
extern void func_free_01F183F0(Im *im);
extern void func_free_01F18438(Im *im);
extern void func_free_01F18758(Im *im);
extern void func_free_01F18980(Im *im);
extern void func_free_01F18AF0(Im *im);
extern void func_free_01F18FE0(Im *im);
extern void func_free_01F192C8(Im *im);
extern void func_free_01F19398(Im *im);
extern void func_free_01F19728(Im *im);
extern void func_free_01F19740(Im *im);
extern void func_free_01F19758(Im *im);
extern void func_free_01F19870(Im *im);
extern void func_free_01F19C58(Im *im);
extern void func_free_01F19CA8(Im *im);
extern void func_free_01F19CF8(Im *im);
extern void func_free_01F19D48(Im *im);
extern void func_free_01F19E60(Im *im);
extern void func_free_01F19E78(Im *im);
extern void func_free_01F19EC0(Im *im);
extern void func_free_01F1A658(Im *im);
extern void func_free_01F1AB28(Im *im);
extern void func_free_01F1AC38(Im *im);
extern void func_free_01F1AD38(Im *im);
extern void func_free_01F1ADA8(Im *im);
extern void func_free_01F1ADC8(Im *im);
extern void func_free_01F1AE20(Im *im);
extern void func_free_01F1AE40(Im *im);
extern void func_free_01F1AE58(Im *im);
extern void func_free_01F1AE80(Im *im);
extern void func_free_01F1AED8(Im *im);
extern void func_free_01F1AF30(Im *im);
extern void func_free_01F1AFD0(Im *im);
extern void func_free_01F1B2E0(Im *im);
extern void func_free_01F1B418(Im *im);
extern void func_free_01F1B5C0(Im *im);
extern void func_free_01F1B6C8(Im *im);
extern void func_free_01F1B7C8(Im *im);
extern void func_free_01F1B920(Im *im);
extern void func_free_01F1B938(Im *im);
extern void func_free_01F1BC10(Im *im);
extern void func_free_01F1BE60(Im *im);
extern void func_free_01F1C068(Im *im);
extern void func_free_01F1C090(Im *im);
extern void func_free_01F1C150(Im *im);
extern void func_free_01F1C168(Im *im);
extern void func_free_01F1C180(Im *im);
extern void func_free_01F1C198(Im *im);
extern void func_free_01F1C1B0(Im *im);
extern void func_free_01F1C1C8(Im *im);
extern void func_free_01F1C320(Im *im);
extern void func_free_01F1C820(Im *im);
extern void func_free_01F1CC60(Im *im);
extern void func_free_01F1D0B8(Im *im);
extern void func_free_01F1D5D8(Im *im);
extern void func_free_01F1DAD8(Im *im);
extern void func_free_01F1DC60(Im *im);
extern void func_free_01F1DDD8(Im *im);
extern void func_free_01F1DF68(Im *im);
extern void func_free_01F1E070(Im *im);
extern void func_free_01F1E0B0(Im *im);
extern void func_free_01F1E0C8(Im *im);
extern void func_free_01F1E100(Im *im);
extern void func_free_01F1E118(Im *im);

/* What each event does. */
void (*D_free_01F7DD30[1000])(Im *im) = {
    /*   0 */ func_free_01F067D0, func_free_01F08548, func_free_01F08868, func_free_01F08C50, 0, 0,
    /*   6 */ 0, 0, 0, 0, func_free_01F09118, 0,
    /*  12 */ func_free_01F08880, 0, 0, 0, 0, 0,
    /*  18 */ 0, 0, func_free_01F091E8, 0, 0, 0,
    /*  24 */ 0, 0, 0, 0, 0, 0,
    /*  30 */ func_free_01F09358, 0, 0, func_free_01F09398, 0, func_free_01F09E70,
    /*  36 */ func_free_01F0A1A8, 0, 0, 0, 0, 0,
    /*  42 */ func_free_01F0A1D0, 0, func_free_01F0A760, func_free_01F0B0B0, func_free_01F0B238, func_free_01F0B2A0,
    /*  48 */ 0, 0, func_free_01F0B5B0, 0, 0, 0,
    /*  54 */ func_free_01F0B798, 0, 0, 0, 0, 0,
    /*  60 */ 0, 0, 0, 0, 0, func_free_01F0BA30,
    /*  66 */ 0, 0, 0, 0, 0, 0,
    /*  72 */ 0, 0, 0, 0, 0, 0,
    /*  78 */ 0, 0, 0, 0, 0, 0,
    /*  84 */ 0, 0, 0, 0, 0, 0,
    /*  90 */ 0, func_free_01F0BB38, 0, 0, 0, 0,
    /*  96 */ func_free_01F0BC90, 0, 0, 0, 0, 0,
    /* 102 */ 0, 0, func_free_01F088A0, func_free_01F0BE48, 0, 0,
    /* 108 */ 0, 0, 0, 0, 0, 0,
    /* 114 */ 0, 0, 0, 0, 0, 0,
    /* 120 */ 0, 0, 0, 0, 0, 0,
    /* 126 */ 0, 0, 0, 0, 0, 0,
    /* 132 */ 0, 0, 0, 0, 0, 0,
    /* 138 */ 0, 0, 0, 0, 0, 0,
    /* 144 */ 0, 0, func_free_01F088B8, 0, 0, 0,
    /* 150 */ 0, 0, 0, 0, 0, 0,
    /* 156 */ 0, 0, 0, 0, 0, 0,
    /* 162 */ 0, 0, 0, 0, 0, 0,
    /* 168 */ 0, 0, 0, 0, 0, 0,
    /* 174 */ 0, 0, 0, 0, 0, 0,
    /* 180 */ 0, 0, 0, 0, 0, 0,
    /* 186 */ 0, 0, 0, 0, 0, 0,
    /* 192 */ 0, 0, 0, 0, 0, 0,
    /* 198 */ 0, 0, func_free_01F0C140, func_free_01F0C190, 0, 0,
    /* 204 */ 0, 0, 0, 0, 0, func_free_01F0C1C0,
    /* 210 */ 0, func_free_01F0C208, func_free_01F0C2C0, 0, 0, func_free_01F0C558,
    /* 216 */ func_free_01F0C8A8, func_free_01F0C248, func_free_01F0C280, 0, 0, func_free_01F0C948,
    /* 222 */ func_free_01F0CD80, func_free_01F0D2A0, func_free_01F1DF68, 0, func_free_01F0D460, func_free_01F0D4C0,
    /* 228 */ 0, func_free_01F0D528, func_free_01F0D5A8, func_free_01F0D5C0, 0, 0,
    /* 234 */ func_free_01F0D678, 0, func_free_01F0D798, func_free_01F0D848, func_free_01F0DF38, func_free_01F0E158,
    /* 240 */ 0, func_free_01F0E278, func_free_01F0E6A0, func_free_01F0E6C8, func_free_01F0E6E0, func_free_01F0E6F8,
    /* 246 */ func_free_01F0E710, 0, 0, 0, 0, 0,
    /* 252 */ func_free_01F09EA0, func_free_01F0E940, 0, 0, 0, func_free_01F0E9B0,
    /* 258 */ 0, 0, func_free_01F0E9C8, 0, func_free_01F0EB50, func_free_01F0EA28,
    /* 264 */ func_free_01F0EA70, 0, func_free_01F0EFD0, func_free_01F0F028, func_free_01F0F028, func_free_01F0F028,
    /* 270 */ func_free_01F0F028, func_free_01F0F028, func_free_01F0F028, 0, 0, 0,
    /* 276 */ 0, 0, func_free_01F12950, 0, 0, 0,
    /* 282 */ 0, 0, 0, 0, 0, 0,
    /* 288 */ 0, 0, func_free_01F12970, func_free_01F129C0, func_free_01F12A38, 0,
    /* 294 */ 0, 0, func_free_01F0F068, func_free_01F0F108, func_free_01F0F208, func_free_01F0F248,
    /* 300 */ 0, func_free_01F0F260, func_free_01F0F290, func_free_01F0F2A8, 0, func_free_01F0F2C0,
    /* 306 */ 0, 0, 0, 0, func_free_01F0F3C0, 0,
    /* 312 */ func_free_01F0F450, 0, 0, 0, 0, 0,
    /* 318 */ 0, 0, 0, 0, 0, 0,
    /* 324 */ 0, 0, 0, 0, 0, 0,
    /* 330 */ func_free_01F0F920, func_free_01F0FB60, 0, 0, 0, 0,
    /* 336 */ 0, 0, 0, 0, 0, func_free_01F0FDB0,
    /* 342 */ 0, 0, 0, func_free_01F10280, 0, func_free_01F102D0,
    /* 348 */ func_free_01F10358, 0, func_free_01F10388, func_free_01F10500, func_free_01F10550, func_free_01F10580,
    /* 354 */ func_free_01F105B0, func_free_01F105E0, 0, 0, 0, func_free_01F10960,
    /* 360 */ 0, func_free_01F10990, func_free_01F10978, 0, 0, 0,
    /* 366 */ 0, 0, 0, 0, 0, 0,
    /* 372 */ func_free_01F109A8, func_free_01F109C0, func_free_01F109D8, 0, 0, 0,
    /* 378 */ 0, 0, 0, 0, 0, 0,
    /* 384 */ 0, 0, 0, 0, 0, 0,
    /* 390 */ 0, 0, 0, 0, 0, 0,
    /* 396 */ func_free_01F109F0, 0, 0, 0, func_free_01F10B00, func_free_01F10B48,
    /* 402 */ func_free_01F10B68, 0, 0, func_free_01F10B80, func_free_01F10BC8, 0,
    /* 408 */ 0, 0, 0, 0, 0, 0,
    /* 414 */ 0, 0, 0, 0, 0, 0,
    /* 420 */ 0, 0, 0, 0, 0, func_free_01F10CA8,
    /* 426 */ 0, 0, func_free_01F10CC0, 0, 0, func_free_01F10CD8,
    /* 432 */ 0, 0, func_free_01F10CF0, 0, 0, func_free_01F10D08,
    /* 438 */ 0, 0, func_free_01F10D20, 0, 0, func_free_01F10D38,
    /* 444 */ 0, 0, func_free_01F10D50, 0, 0, func_free_01F10E28,
    /* 450 */ 0, 0, func_free_01F10E40, 0, 0, func_free_01F10E58,
    /* 456 */ 0, 0, func_free_01F10E70, 0, 0, func_free_01F10E88,
    /* 462 */ 0, 0, func_free_01F10EA0, 0, 0, func_free_01F10EB8,
    /* 468 */ 0, 0, func_free_01F10ED0, 0, 0, 0,
    /* 474 */ 0, 0, func_free_01F1B938, 0, 0, 0,
    /* 480 */ 0, func_free_01F10EE8, func_free_01F10F08, func_free_01F10F48, func_free_01F10F88, 0,
    /* 486 */ func_free_01F11320, 0, 0, func_free_01F11338, 0, 0,
    /* 492 */ func_free_01F11818, 0, 0, func_free_01F11840, 0, 0,
    /* 498 */ func_free_01F11868, 0, 0, func_free_01F11C78, 0, 0,
    /* 504 */ func_free_01F12258, 0, func_free_01F12828, func_free_01F12718, 0, func_free_01F10FF0,
    /* 510 */ 0, 0, 0, func_free_01F110A8, 0, 0,
    /* 516 */ 0, 0, 0, 0, 0, 0,
    /* 522 */ 0, 0, 0, 0, 0, func_free_01F0C1A8,
    /* 528 */ 0, 0, 0, 0, 0, 0,
    /* 534 */ 0, 0, 0, 0, 0, 0,
    /* 540 */ 0, 0, 0, 0, 0, 0,
    /* 546 */ 0, 0, 0, 0, 0, 0,
    /* 552 */ 0, 0, 0, 0, 0, 0,
    /* 558 */ 0, func_free_01F12908, 0, 0, 0, 0,
    /* 564 */ 0, 0, 0, 0, 0, 0,
    /* 570 */ 0, 0, 0, 0, 0, func_free_01F13DE8,
    /* 576 */ func_free_01F12CD0, 0, func_free_01F13E00, 0, 0, 0,
    /* 582 */ 0, func_free_01F12E50, func_free_01F13300, func_free_01F13348, func_free_01F13588, 0,
    /* 588 */ func_free_01F136D0, 0, 0, func_free_01F13BC0, func_free_01F13DC0, func_free_01F13E18,
    /* 594 */ 0, func_free_01F145F8, func_free_01F14648, func_free_01F146E8, func_free_01F14BA0, func_free_01F151D0,
    /* 600 */ func_free_01F157E8, func_free_01F16288, 0, func_free_01F16858, 0, func_free_01F16A30,
    /* 606 */ 0, func_free_01F16DB8, 0, 0, func_free_01F16E48, 0,
    /* 612 */ 0, func_free_01F16E60, func_free_01F16E78, 0, 0, 0,
    /* 618 */ 0, 0, 0, 0, 0, 0,
    /* 624 */ 0, 0, 0, func_free_01F17320, 0, 0,
    /* 630 */ 0, 0, 0, 0, func_free_01F17600, 0,
    /* 636 */ 0, 0, 0, 0, 0, func_free_01F17988,
    /* 642 */ 0, func_free_01F17A40, 0, 0, 0, func_free_01F179E8,
    /* 648 */ 0, 0, 0, func_free_01F17A58, 0, 0,
    /* 654 */ 0, 0, 0, 0, func_free_01F17A70, 0,
    /* 660 */ 0, 0, 0, 0, 0, 0,
    /* 666 */ 0, 0, 0, 0, 0, 0,
    /* 672 */ func_free_01F17A88, func_free_01F17AA8, 0, 0, 0, func_free_01F17B90,
    /* 678 */ 0, 0, 0, 0, 0, 0,
    /* 684 */ 0, 0, 0, func_free_01F18080, 0, 0,
    /* 690 */ 0, 0, 0, 0, 0, 0,
    /* 696 */ 0, 0, 0, 0, func_free_01F182D0, 0,
    /* 702 */ 0, 0, 0, 0, 0, 0,
    /* 708 */ 0, 0, 0, 0, 0, 0,
    /* 714 */ 0, 0, 0, 0, 0, 0,
    /* 720 */ 0, 0, 0, 0, 0, func_free_01F18378,
    /* 726 */ 0, 0, 0, 0, 0, 0,
    /* 732 */ 0, 0, 0, 0, 0, func_free_01F183F0,
    /* 738 */ func_free_01F18438, 0, func_free_01F18758, func_free_01F18980, 0, func_free_01F18AF0,
    /* 744 */ func_free_01F0F230, func_free_01F18FE0, func_free_01F19398, func_free_01F192C8, 0, 0,
    /* 750 */ 0, 0, 0, 0, 0, 0,
    /* 756 */ 0, 0, 0, 0, 0, 0,
    /* 762 */ 0, 0, 0, func_free_01F19728, func_free_01F19740, func_free_01F19758,
    /* 768 */ func_free_01F19870, func_free_01F19C58, func_free_01F19CA8, func_free_01F19CF8, func_free_01F19D48, func_free_01F19E60,
    /* 774 */ func_free_01F19E78, func_free_01F19EC0, func_free_01F1A658, func_free_01F1AB28, func_free_01F1AC38, 0,
    /* 780 */ func_free_01F1AD38, 0, 0, 0, func_free_01F1ADA8, 0,
    /* 786 */ 0, 0, 0, 0, 0, 0,
    /* 792 */ func_free_01F1ADC8, func_free_01F1AE20, func_free_01F1AE40, 0, func_free_01F1AE58, 0,
    /* 798 */ (void (*)(Im *))func_free_01F1AE78, 0, 0, func_free_01F1AE80, 0, func_free_01F1AED8,
    /* 804 */ 0, func_free_01F1AF30, 0, 0, 0, func_free_01F1AFD0,
    /* 810 */ 0, func_free_01F1B2E0, 0, 0, 0, 0,
    /* 816 */ 0, 0, 0, 0, 0, 0,
    /* 822 */ 0, 0, 0, 0, 0, 0,
    /* 828 */ 0, 0, 0, 0, 0, 0,
    /* 834 */ 0, 0, 0, 0, 0, 0,
    /* 840 */ 0, 0, 0, 0, 0, 0,
    /* 846 */ 0, 0, 0, 0, 0, 0,
    /* 852 */ 0, 0, 0, 0, 0, 0,
    /* 858 */ 0, 0, 0, 0, 0, 0,
    /* 864 */ 0, 0, func_free_01F1B418, 0, 0, 0,
    /* 870 */ func_free_01F1B5C0, 0, 0, 0, 0, func_free_01F1B7C8,
    /* 876 */ 0, 0, func_free_01F1BC10, 0, 0, 0,
    /* 882 */ 0, func_free_01F1BE60, func_free_01F1C068, func_free_01F1C090, 0, 0,
    /* 888 */ 0, 0, func_free_01F1C150, func_free_01F1C180, func_free_01F1C168, 0,
    /* 894 */ func_free_01F1C198, 0, 0, 0, 0, 0,
    /* 900 */ 0, func_free_01F088D0, func_free_01F08D18, 0, 0, func_free_01F17B78,
    /* 906 */ func_free_01F1C1B0, func_free_01F1C1C8, 0, func_free_01F1C320, 0, func_free_01F1C820,
    /* 912 */ func_free_01F1CC60, func_free_01F1D0B8, func_free_01F1D5D8, func_free_01F1DAD8, 0, func_free_01F1DC60,
    /* 918 */ func_free_01F1DDD8, func_free_01F162D8, func_free_01F15268, func_free_01F1E070, func_free_01F1E0B0, func_free_01F1E0C8,
    /* 924 */ func_free_01F1E100, func_free_01F1E118, 0, func_free_01F1B6C8, func_free_01F1B920, 0,
};

/* talk(person, line, face, to) */
void func_free_01F1EE20(CodeState *st)
{
    unsigned short *a = (unsigned short *)st->buf;

    im_trace(st->flag, "fn_talk", "%d,%d,%d,%d", a[0], a[1], a[2], a[3]);
    func_free_01F02C38(st->user, a[0], a[1], a[2], a[3]);
}

void func_free_01F1EE88(CodeState *st)
{
    im_trace(st->flag, "fn_face", "");
}

void func_free_01F1EEB0(CodeState *st)
{
    im_trace(st->flag, "fn_faceoff", "");
    func_free_01F01F80(st->user);
}

void func_free_01F1EEF0(CodeState *st)
{
    Im *im = st->user;

    im_trace(st->flag, "fn_look", "");
    func_free_01F02488(im);
}

void func_free_01F1EF30(CodeState *st)
{
    Im *im = st->user;
    short *a = st->buf;

    im_trace(st->flag, "fn_move", "%d", a[0]);
    func_free_01F4DFB8(im->act, im->pas, a[0]);
    func_free_01F02488(im);
    func_free_01F01FA8(im, func_00159588(im->act, im->pas));
}

void func_free_01F1EFA8(CodeState *st)
{
    int mot[2];
    Im *im;

    im_trace(st->flag, "fn_motion", "");
    im = st->user;
    func_free_01F05320(im->number, mot);
    if (im->act && mot[0])
        func_free_01F4B708(im->act, mot[0], "fn_motion");
    if (im->pas && mot[1])
        func_free_01F4B708(im->pas, mot[1], "fn_motion");
}

void func_free_01F1F040(CodeState *st)
{
    im_trace(st->flag, "fn_effect", "");
    imEffect(st->user);
}

void func_free_01F1F080(CodeState *st)
{
    unsigned short *a = (unsigned short *)st->buf;

    im_trace(st->flag, "fn_charlook", "%d,%d", a[0], a[1]);
    func_free_01F02430(a[0], a[1]);
}

void func_free_01F1F0C8(CodeState *st)
{
    struct {
        unsigned short who, to;
        short how;
    } *a = (void *)st->buf;

    im_trace(st->flag, "fn_charmove", "%d,%d,%d", a->who, a->to, a->how);
    func_free_01F4DFB8(a->who, a->to, a->how);
}

void func_free_01F1F118(CodeState *st)
{
    Im *im;
    void (*func)(Im *im);

    im_trace(st->flag, "fn_func", "");
    im = st->user;
    func = D_free_01F7DD30[im->number];
    func_001433A8("fn_func(%d) adr:%p\n", im->number, func);
    if (func)
        func(im);
}

void func_free_01F1F190(CodeState *st)
{
    Im *im = st->user;

    im_trace(st->flag, "fn_getimprev", "%d", (unsigned short)st->buf[0]);
    func_001487B0(st->id, *st->args, im->pad2);
}

void func_free_01F1F1E8(CodeState *st)
{
    unsigned short *a = (unsigned short *)st->buf;

    im_trace(st->flag, "fn_time", "%d", a[0]);
    func_free_01F3B170(st->user, a[0]);
}

void func_free_01F1F238(CodeState *st)
{
    Im *im = st->user;
    unsigned short *a = (unsigned short *)st->buf;

    im_trace(st->flag, "fn_wait", "%d", a[0]);
    func_free_01F02098(im, a[0]);
}

void func_free_01F1F290(CodeState *st)
{
    im_trace(st->flag, "fn_hold", "");
    func_free_01F025F8(st->user);
}

void func_free_01F1F2D0(CodeState *st)
{
    im_trace(st->flag, "fn_holdoff", "");
    func_free_01F028E8(st->user);
}

void func_free_01F1F310(CodeState *st)
{
    imFadeIn(st->user);
}

void func_free_01F1F328(CodeState *st)
{
    func_free_01F04358(st->user);
}

void func_free_01F1F340(CodeState *st)
{
    imBodyEffect(st->user);
}

void func_free_01F1F358(CodeState *st)
{
    func_free_01F037D0(st->user);
}

void func_free_01F1F370(CodeState *st)
{
    func_free_01F037F8(st->user);
}

void func_free_01F1F388(CodeState *st)
{
    Im *im = st->user;
    unsigned short *a = (unsigned short *)st->buf;

    im_trace(st->flag, "fn_faceswap", "%d", a[0]);
    im->face.expr = a[0];
    func_free_01F01FD8(im);
}
