#include "common.h"
#include "desktop_place.h"
#include "fmmap.h"
#include "dbgprim.h"
#include "desktop_pointer.h"

struct StatusXY {
    int x, y;
};

/* Main ELF newlib character class table, indexed from the first byte after EOF. */
#ifdef EVA2_DESKTOP
extern const unsigned char D_00215280[];
#define STATUS_CTYPE (D_00215280 + 1)
#else
#define STATUS_CTYPE ((const unsigned char *)0x00215281)
#endif
extern struct StatusXY D_free_01F8E8D8[];
extern int D_free_01F8E9E0[][2], D_free_01F8E968[];
extern int D_free_01FE9ED4[];
extern const char *D_free_01F8E900[][5];

extern struct StatusXY D_free_01F8E8B0[];
extern int D_free_01FE9EE8[];
extern struct StatusXY D_free_01F8E798[];
extern struct {
    int cid, archive;
    int sprites[35];
    int gauges[5], labels[5];
} D_free_01FE9E40;

void func_free_01F76380(int source, int part, int index)
{
    D_free_01FE9E40.sprites[index] = func_0014BB88(D_free_01FE9E40.sprites[source], part, D_free_01F8E798[index].x, D_free_01F8E798[index].y, 48);
    func_0014B410(D_free_01FE9E40.sprites[index]);
    func_0014B6C8(D_free_01FE9E40.sprites[index], 0);
}

void func_free_01F76400(int index, const char *text)
{
    D_free_01FE9EE8[index] = func_0014CFB0(D_free_01F8E8B0[index].x, D_free_01F8E8B0[index].y, 12, 1, -1);
    func_0014D1F8(D_free_01FE9EE8[index], text);
    func_0014D358(D_free_01FE9EE8[index], 0);
}

void func_free_01F76480(int i, int level)
{
    RectDesc d;
    unsigned char alpha = level * 8;
    d.type = 5;
    d.pri = 49;
    func_00149118(d.col[0], 255, 0, 0, alpha);
    func_00149118(d.col[1], 255, 0, 0, alpha);
    func_00149118(d.col[2], 255, 0, 0, alpha);
    func_00149118(d.col[3], 255, 0, 0, alpha);
    func_001490B8(&d.r, D_free_01F8E8D8[i].x, D_free_01F8E8D8[i].y, 318, 26);
    D_free_01FE9ED4[i] = func_00146000((DbgDesc *)&d);
    func_001462F0(D_free_01FE9ED4[i], 0);
}

void func_free_01F76570(void)
{
    int i;
    for (i = 0; i < 5; i++) {
        int level = func_0016ABA8(func_00180300(D_free_01FE9E40.cid, D_free_01F8E9E0[i][0]));
        func_free_01F76400(D_free_01F8E9E0[i][1], D_free_01F8E900[i][level]);
        func_free_01F76480(i, level);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5318);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5330);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5340);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5358);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5370);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5380);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5398);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB53A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB53B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB53C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB53E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB53F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5408);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5418);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5430);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5448);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5458);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5468);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5488);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB5498);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB54B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2status", D_free_01FB54D0);

void func_free_01F76628(void)
{
    char name[16];
    func_001BE248(name, "stface%02d", D_free_01FE9E40.cid);
    D_free_01FE9E40.sprites[34] = func_0014B898(name, D_free_01F8E798[34].x, D_free_01F8E798[34].y, 48);
    func_0014B410(D_free_01FE9E40.sprites[34]);
    func_0014B6C8(D_free_01FE9E40.sprites[34], 0);
}

void func_free_01F76698(int skill, int index)
{
    char text[16];
    int i;
    func_001BE248(text, "%02d", func_0014FBD0(func_00165A38(D_free_01FE9E40.cid, skill), 0, 99));
    for (i = 0; i < 2; i++)
        func_free_01F76380(1, text[i] - 34, index + i);
}

void func_free_01F76728(void)
{
    char text[16];
    int i;
    func_001BE248(text, "%8d", func_0014FBD0(func_001657F0(D_free_01FE9E40.cid), 0, 99999999));
    for (i = 0; i < 8; i++) {
        int index = 19 + i;
        D_free_01FE9E40.sprites[index] = -1;
        if (STATUS_CTYPE[text[i]] & 4)
            func_free_01F76380(1, text[i] - 34, index);
    }
}

void func_free_01F767E0(void)
{
    char name[16];

    func_001BE248(name, "sash%02d", D_free_01FE9E40.cid);
    D_free_01FE9E40.sprites[33] = func_0014B898(name, D_free_01F8E798[33].x, D_free_01F8E798[33].y, 48);
}

void func_free_01F76838(void)
{
    D_free_01FE9E40.archive = func_001509E0("free/status.har");
    D_free_01FE9E40.sprites[1] = func_0014B898("status01", 0, 0, 48);
    PLACE(BAR);
    D_free_01FE9E40.sprites[0] = func_0014B898("nervback", 0x4000, 0x4000, 52);
    PLACE(MIDDLE);
    func_free_01F76380(1, 24, 2);
    func_free_01F76380(1, 24, 3);
    func_free_01F76380(1, 24, 4);
    func_free_01F76380(1, 24, 5);
    func_free_01F76380(1, 1, 6);
    func_free_01F76380(1, 2, 7);
    func_free_01F76380(1, 3, 8);
    func_free_01F76380(1, 4, 9);
    func_free_01F76380(1, 5, 10);
    func_free_01F76380(1, 6, 11);
    func_free_01F76380(1, 7, 12);
    func_free_01F76380(1, 8, 13);
    func_free_01F76380(1, 9, 14);
    func_free_01F76380(1, 10, 15);
    func_free_01F76380(1, 11, 16);
    func_free_01F76380(1, 12, 17);
    func_free_01F76380(1, 13, 18);
    func_free_01F767E0();
    func_free_01F76570();
    func_free_01F76728();
    func_free_01F76698(3, 27);
    func_free_01F76698(2, 29);
    func_free_01F76698(4, 31);
    func_free_01F76628();
}

void func_free_01F769F0(void)
{
    int i;
    for (i = 0; i < 5; i++)
        func_00146130(D_free_01FE9E40.gauges[i]);
    for (i = 1; i < 35; i++)
        func_0014B988(D_free_01FE9E40.sprites[i]);
    for (i = 0; i < 5; i++)
        func_0014D0A0(D_free_01FE9E40.labels[i]);
    func_0014B988(D_free_01FE9E40.sprites[0]);
    func_00150A50(D_free_01FE9E40.archive);
}

void func_free_01F76AA8(void)
{
    func_0016A3D8(D_free_01FE9E40.sprites[33], 1, 2, D_free_01FE9E40.sprites[0], 48);
    func_0016A9D8();
}

void func_free_01F76AE0(void)
{
    func_0016AA48();
    func_0016A4C8();
}

void func_free_01F76B00(void)
{
    int frame, i;
    int duration = 24, limit = duration + 6;
    for (frame = 1; frame <= limit; frame++) {
        for (i = 0; i < 4; i++) {
            int start = i * 2, end_frame = start + duration;
            if (frame >= start && frame <= end_frame) {
                int elapsed = frame - start;
                int end = D_free_01F8E798[i + 2].x;
                int x = func_0014FAF8(end - func_0014B9D8(D_free_01FE9E40.sprites[i + 2]), end, elapsed, duration);
                func_0014B6C8(D_free_01FE9E40.sprites[i + 2], 128);
                func_0014B5A0(D_free_01FE9E40.sprites[i + 2], x, 0x8000);
            }
        }
        hhTaskTrans();
    }
    hhTaskTrans();
}

void func_free_01F76C08(void)
{
    int frame, i;
    for (frame = 1; frame <= 32; frame++) {
        int alpha = func_0014FAA0(0, 128, frame, 32);
        for (i = 0; i < 5; i++)
            func_001462F0(D_free_01FE9E40.gauges[i], alpha);
        for (i = 0; i < 29; i++)
            func_0014B6C8(D_free_01FE9E40.sprites[D_free_01F8E968[i]], alpha);
        for (i = 0; i < 5; i++)
            func_0014D358(D_free_01FE9E40.labels[i], alpha);
        func_free_01F72E68(D_free_01FE9E40.cid, alpha);
        hhTaskTrans();
    }
    hhTaskTrans();
}

void func_free_01F76D40(void)
{
    int frame, i;
    for (frame = 1; frame <= 32; frame++) {
        int alpha = func_0014FAA0(128, 0, frame, 32);
        for (i = 0; i < 5; i++)
            func_001462F0(D_free_01FE9E40.gauges[i], alpha);
        for (i = 0; i < 4; i++)
            func_0014B6C8(D_free_01FE9E40.sprites[i + 2], alpha);
        for (i = 0; i < 29; i++)
            func_0014B6C8(D_free_01FE9E40.sprites[D_free_01F8E968[i]], alpha);
        for (i = 0; i < 5; i++)
            func_0014D358(D_free_01FE9E40.labels[i], alpha);
        func_free_01F72E68(D_free_01FE9E40.cid, alpha);
        hhTaskTrans();
    }
    hhTaskTrans();
}

void func_free_01F76E90(void)
{
    func_free_01F73028(D_free_01FE9E40.cid, 70, 60, 48);
    func_free_01F72E68(D_free_01FE9E40.cid, 0);
    func_free_01F76838();
    func_free_01F76AA8();
    func_free_01F76B00();
    func_free_01F76C08();
}

void func_free_01F76EF0(void)
{
    func_free_01F76D40();
    func_free_01F76AE0();
    func_free_01F769F0();
    func_free_01F73040(D_free_01FE9E40.cid);
}

void func_free_01F76F28(void)
{
    D_free_01FE9E40.cid = func_00159D20();
    func_free_01F76E90();
    func_001433A8("%s:(%d)\n", "f2status.c", 737);
    do {
        hhTaskTrans();
        DESKTOP_NEXT();
    } while (!(D_00215804 & 0xFF));
    func_free_01F76EF0();
}
