#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 239 to 241: sitting down at a desk and getting up. */

Zone D_free_01F7D068 = {10, {0, 8, {
    {10, 137, 1}, {-45, 95, 0}, {-55, 105, 0}, {-55, 170, 0}, {-45, 180, 0},
    {65, 180, 0}, {75, 170, 0}, {75, 105, 0}, {65, 95, 0},
}}};
Zone D_free_01F7D0B8 = {12, {0, 8, {
    {0, 200, 1}, {-55, 145, 0}, {-65, 155, 0}, {-65, 245, 0}, {-55, 255, 0},
    {55, 255, 0}, {65, 245, 0}, {65, 155, 0}, {55, 145, 0},
}}};

/* Motions by place: sit down, sit, work, get up, stop working. */
int func_free_01F0DF60(int cid)
{
    switch (func_free_01F4D128(cid)) {
    case 10:
    case 12:
    case 27:
        return 0x590;
    case 9:
        return 0x330;
    }
    return 0x310;
}

int func_free_01F0DFB8(int cid)
{
    switch (func_free_01F4D128(cid)) {
    case 10:
    case 12:
    case 27:
        return 0x1000590;
    case 9:
        return 0x1000330;
    }
    return 0x1000310;
}

int func_free_01F0E020(int cid)
{
    switch (func_free_01F4D128(cid)) {
    case 10:
    case 12:
    case 27:
        return 0x1000620;
    case 9:
        return 0x1000530;
    }
    return 0x1000340;
}

int func_free_01F0E088(int cid)
{
    switch (func_free_01F4D128(cid)) {
    case 10:
    case 12:
    case 27:
        return 0x4000590;
    case 9:
        return 0x4000330;
    }
    return 0x4000310;
}

int func_free_01F0E0F0(int cid)
{
    switch (func_free_01F4D128(cid)) {
    case 10:
    case 12:
    case 27:
        return 0x3000620;
    case 9:
        return 0x3000530;
    }
    return 0x3000340;
}

void func_free_01F0E158(Im *im)
{
    int cid = im->act;
    Zone *zone;

    if (func_free_01F4D128(cid) == 27) {
        func_001433A8("%sが裏部屋の椅子に座った。\n", func_001697A8(cid));
        if (cid != CP_MISATO)
            func_001051D0("../im/im0239.c", 0xAC, "cid==chr_ミサト");
    }
    if (!func_free_01F3BFE8(cid, im->number)) {
        func_001433A8("☆ IM-0239 座席を確保できないのであきらめますた…\n");
        return;
    }
    func_free_01F3C6B8(cid);
    zone = func_free_01F0E3E0(im);
    if (im->number == 239 && zone != NULL) {
        fmCharaHitcheckExtentionSet(im->act, zone);
        func_free_01F0C620(im, zone);
    }
    fcAIStateModeSet(cid, 3);
    func_free_01F052E8(cid, func_free_01F0DF60(cid));
    fmCharaHitcheckExtentionReset(im->act);
}

void func_free_01F0E278(Im *im)
{
    func_free_01F0E2E8(im);
}

void func_free_01F0E290(int cid, float *pos)
{
    int map = func_free_01F4D128(cid);

    if (map == 10 || map == 27)
        pos[2] += 0.14f;
}

void func_free_01F0E2E8(Im *im)
{
    int cid = im->act;
    Zone *zone = func_free_01F0E3E0(im);
    int mot;

    if (im->number == 241 && zone != NULL) {
        fmCharaHitcheckExtentionSet(im->act, zone);
        func_free_01F0C620(im, zone);
    }
    mot = func_free_01F0E088(cid);
    func_free_01F052E8(cid, mot);
    if (mot == 0x4000590)
        func_free_01F50640(func_free_01F4A8F8(46, cid), 0.0f);
    if (func_free_01F4D128(cid) == 9)
        fcLocateFree(cid);
    else
        func_free_01F10088(im->act, func_free_01F0E290);
    fcAIStateModeSet(cid, 0);
    fmCharaHitcheckExtentionReset(im->act);
    GM_NO_SIBCALL(im);
}

Zone *func_free_01F0E3E0(Im *im)
{
    switch (func_free_01F4D128(im->act)) {
    case 10:
        return &D_free_01F7D068;
    case 27:
        return &D_free_01F7D068;
    case 12:
        return &D_free_01F7D0B8;
    }
    return NULL;
}
