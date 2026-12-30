/* Declared before everything else: where gcc keeps the name decides how func_free_01F1EAA8
 * addresses the table (notes/BUILD.md, cse hashes a symbol by its name's address). */
extern const char *D_free_01F7DB80[];
#include "common.h"
#include "im.h"
#ifdef EVA2_DESKTOP
#include "desktop_start.h"
#endif

/* The free part's state, and files received from a PC while it runs: a map, a person's
 * model or an object can be exchanged on the spot. */

typedef struct Received {
    int no;
    int file;                       /* what its archive holds */
} Received;

extern int D_001D7FE8;
extern int D_free_01FB6200;                 /* the mode to go to next */
extern FreeWork *D_free_01FB6204;
extern int D_free_01FB6208;
extern int D_free_01FB620C;                 /* a file came in */
extern int D_free_01FB6210;                 /* go on */
extern int D_free_01FB6214;
extern int D_free_01FB6218;                 /* the next angel does not count */
extern HHArchive *D_free_01FB621C;          /* the file received */
extern int D_free_01FB6220;                 /* its size */

void func_free_01F1E8B8(int arc);
void func_free_01F1E928(int arc);
void func_free_01F1EAA8(int arc);
void func_free_01F1EC48(int arc);

void (*D_free_01F7DAE0[4])(int arc) = {func_free_01F1E8B8, func_free_01F1E928, func_free_01F1EAA8, func_free_01F1EC48};
int D_free_01F7DAF0 = -1;
Received D_free_01F7DAF8[17] = {
    {1, 0x11001000}, {2, 0x11002000}, {3, 0x11003000}, {4, 0x11004000}, {5, 0x11005000}, {6, 0x11006000},
    {7, 0x11007000}, {7, 0x11011000}, {8, 0x11008000}, {9, 0x11009000}, {10, 0x1100A000}, {11, 0x1100B000},
    {12, 0x1100C000}, {13, 0x1100D000}, {14, 0x1100E000}, {15, 0x1100F000}, {16, 0x11010000}
};

void func_free_01F1E1C0(void)
{
    D_free_01FB6200 = 1;
    D_free_01FB6208 = 0;
    D_free_01FB620C = 0;
    D_free_01FB6214 = 0;
    D_free_01FB6210 = 1;
    D_free_01FB6218 = 0;
    if (D_001D3910 & 0x800) {
        int i, cid;

        for (cid = 1; cid < CP_MAX; cid++) {
            func_00180330(cid, 4, 0);
            func_00166BA0(cid, 1);
            func_001677E8(func_00159D20(), cid, 1);
        }
        func_00180330(func_00159D20(), 3, 100);
        func_00164C18(0xA0D, 1);
        func_00164C18(0xA0E, 1);
        func_00164C18(0xA0F, 1);
        func_00164C18(0xAB6, 1);
        func_00165A88(func_00159D20(), 3, 99);
        func_00165A88(func_00159D20(), 2, 99);
        func_00152EB0(CP_SHINJI, 2);
        func_00152EB0(CP_PENPEN, 2);
        func_00152EB0(CP_REI, 2);
        func_00152EB0(CP_ASUKA, 2);
        func_00152EB0(CP_HIKARI, 2);
        func_00152EB0(CP_MISATO, 2);
        func_00169BB0(4);
        fcAIStateTrapIgnore(func_00159D20(), -1);
        for (i = 1; i < CP_MAX; i++) {
            int n = func_00165C68(i);
            int j;

            for (j = 0; j < n; j++)
                func_00165EC8(i, 0);
        }
    } else {
        int done;

        if (D_001D3914 == 5 && (func_0012A390(0) & 4))
            return;
        done = func_00164CA0(0xA1A);
        func_00169BB0(4);
        if (!done) {
            func_00164C18(0xA1A, 1);
            func_00169BE0("AnnoHideakiFreeInit", 4, 48);
            func_free_01F3E370(func_0015C928());
            func_00169C48(4, 48);
            if (!D_free_01FB6210)
                func_free_01F1FBE0();
        }
    }
}

void func_free_01F1E430(void)
{
}

/* The main loop; afterwards everybody has slept, and the player is fit. */
int func_free_01F1E438(void)
{
    int i, j;

    while (D_free_01FB6210) {
        int key = func_0012A358(0) & 0x100;

        if (D_free_01FB620C)
            func_free_01F1E788();
        else if (key)
            D_free_01FB6210 = func_free_01F202B0();
#ifdef EVA2_DESKTOP
        if (!desktop_cheats_wait())
            D_free_01FB6210 = 0;
#endif
        func_0015AAF0();
        hhTaskTrans();
    }
    func_0017AD10();
    for (i = 1; i < CP_MAX; i++) {
        for (j = 1; j < 6; j++)
            func_00180330(i, j, func_00152690(4, 6) + (i + j) % 6 * 15 + 1);
    }
    for (j = 1; j < 6; j++)
        func_00180330(func_00159D20(), j, 100);
    return D_free_01FB6200;
}

void func_free_01F1E570(int mode)
{
    D_free_01FB6200 = mode;
}

void func_free_01F1E580(int mode)
{
    D_free_01FB6200 = mode;
    D_free_01FB6210 = 0;
    func_free_01F31058("AnnoHideakiFreeAbort");
    GM_NO_SIBCALL(mode);
}

int func_free_01F1E5B0(void)
{
    return D_free_01FB6210 == 0;
}

void func_free_01F1E5C0(FreeWork *work)
{
    D_free_01FB6204 = work;
    work->uid = 0;
    work->kind = 0;
}

void func_free_01F1E5D8(int uid, int kind)
{
    D_free_01FB6204->uid = uid;
    D_free_01FB6204->kind = kind;
}

/* Count the angel that comes. */
void func_free_01F1E5F0(void)
{
    int count = 1;
    int n;

    switch (D_free_01FB6204->uid) {
    case 6:
        if (D_free_01FB6204->kind != 5)
            break;
    case 15:
    case 30:
        count = 0;
        break;
    }
    if (D_free_01FB6218)
        count = 0;
    n = func_0017AE78();
    if (count) {
        n++;
        func_0017AE88(n);
    }
    D_free_01FB6204->count = n;
}

int func_free_01F1E6A8(void)
{
    int r = -1;

    if (D_free_01FB6204 && D_free_01FB6204->xD)
        r = D_free_01FB6204->x8;
    return r;
}

int func_free_01F1E6D0(FreeWork *work)
{
    if (work->uid < 38) {
        if (work->uid > 0)
            return 0;
    }
    return 1;
}

void func_free_01F1E6F8(void)
{
    D_free_01FB6218 = 1;
}

void func_free_01F1E708(HHArchive *buf, int size)
{
    if (D_free_01FB620C)
        func_0014A530(D_free_01FB621C);
    D_free_01FB621C = buf;
    D_free_01FB620C = 1;
    D_free_01FB6220 = size;
}

void func_free_01F1E788(void)
{
    int a = func_free_01F74AF8();
    int b = func_free_01F755E0();
    void (*func)(int arc);
    int arc, kind;

    func_free_01F31058("usb_recv_confirm");
    func_free_01F74AE8(0);
    func_free_01F755D0(0);
    D_free_01F7DAF0 = func_0014C5D0(10, 10, 20, 3, -1);
    func_0014C6B0(D_free_01F7DAF0, "データを受信しました。\nファイルサイズ：%d bytes\n何かキーを押して下さい。\n", D_free_01FB6220);
    func_0014C7A0(D_free_01F7DAF0);
    func_0014C610(D_free_01F7DAF0);
    func_00138580(100, 10);
    arc = hhFileArchiveSet(D_free_01FB621C, D_free_01FB6220);
    func_0015B928(arc);
    kind = func_free_01F1ED10(arc);
    func = D_free_01F7DAE0[kind];
    if (func)
        func(arc);
    func_free_01F74AE8(a);
    func_free_01F755D0(b);
    func_free_01F31100();
    func_00138648(100, 10);
    D_free_01FB620C = 0;
}

void func_free_01F1E8B8(int arc)
{
    int win = func_0014C5D0(10, 10, 20, 1, -1);

    func_0014C6B0(win, "無効なデータです。");
    func_0014C7A0(win);
    func_0014C610(win);
    func_00114F88(arc);
    GM_NO_SIBCALL(arc);
}

/* A map, and perhaps its attributes. */
void func_free_01F1E928(int arc)
{
    Vec4 pos;
    int head[2];
    int fh, map;

    fh = func_00114700(0x208FFFF);
    func_001143F0(fh, head, sizeof(head));
    hhFileClose(fh);
    map = head[0];
    fh = func_00114700(0x14000000);
    if (fh >= 0) {
        int size = hhFileSizeGet(fh);
        void *buf = func_0014A420(size);

        func_001143F0(fh, buf, size);
        func_free_01F6BD00(hhFileArchiveSet(buf, size));
        hhTaskTrans();
        hhFileClose(fh);
    }
    D_001D7FE8 = 0;
    func_free_01F59B30(0x100000 + (map << 12), map, arc);
    D_001D7FE8 = 0;
    hhTaskTrans();
    hhTaskTrans();
    hhTaskTrans();
    hhTaskTrans();
    func_00114F88(arc);
    func_free_01F43598(map);
    func_free_01F69250();
    func_free_01F686F8(map);
    func_free_01F30240(func_00159D20(), "usb_recv_map");
    func_free_01F43E30(func_00159D20(), map);
    func_free_01F415C8(map, &pos);
    fmCharaPosSet(func_00159D20(), &pos);
}

const char *D_free_01F7DB80[CP_MAX] = {
    "None", "シンジ", "アスカ", "レイ", "ミサト", "ゲンドウ", "冬月", "リツコ", "マヤ", "日向", "青葉", "加持", "ヒカリ", "トウジ", "ケンスケ", "カヲル", "ペンペン"
};
int D_free_01F7DBC4 = -1;

/* A person. */
void func_free_01F1EAA8(int arc)
{
    Vec4 pos;
    int cid = 0;
    int found = 0;
    int i;

    for (i = 0; i < 17; i++) {
        if (func_00115038(arc, D_free_01F7DAF8[i].file) && func_free_01F62730(D_free_01F7DAF8[i].no)) {
            cid = D_free_01F7DAF8[i].no;
            found = 1;
            break;
        }
    }
    if (found) {
        D_free_01F7DBC4 = func_0014C5D0(10, 10, 20, 1, -1);
        func_0014C6B0(D_free_01F7DBC4, "%sの変身(%d)\n", D_free_01F7DB80[cid], cid);
        func_0014C7A0(D_free_01F7DBC4);
        func_0014C610(D_free_01F7DBC4);
        fmCharaPosGet(cid, &pos);
        func_free_01F61CC0(cid);
        fvCharaDisperse(cid);
        hhTaskSleep(10);
        fvCharaSummonArchive(cid, arc, cid);
        func_free_01F66158(cid, 1);
        fmCharaPosSet(cid, &pos);
    } else {
        D_free_01F7DBC4 = func_0014C5D0(10, 10, 20, 1, -1);
        func_0014C6B0(D_free_01F7DBC4, "変身できません %d\n", cid);
        func_0014C7A0(D_free_01F7DBC4);
        func_0014C610(D_free_01F7DBC4);
        func_00114F88(arc);
    }
}

/* An object. */
void func_free_01F1EC48(int arc)
{
    int n = -1;
    int i;

    for (i = 1; i < 347; i++) {
        if (func_00115038(arc, 0x90000000 + func_free_01F6D868(i)->file)) {
            n = i;
            break;
        }
    }
    if (n >= 0) {
        int win = func_0014C5D0(10, 10, 20, 1, -1);

        func_0014C6B0(win, "入れ替えを行ないます。%d\n", n);
        func_0014C7A0(win);
        func_free_01F69D90(n, arc);
        func_0014C610(win);
    }
    GM_NO_SIBCALL(arc);
}

/* Which of D_free_01F7DAE0 takes it. */
int func_free_01F1ED10(int arc)
{
    int i, j;

    if (func_00115038(arc, 0x208FFFF))
        return 1;
    for (i = 0; i < 17; i++) {
        if (func_00115038(arc, D_free_01F7DAF8[i].file) && func_free_01F62730(D_free_01F7DAF8[i].no))
            return 2;
    }
    for (j = 1; j < 347; j++) {
        if (func_00115038(arc, 0x90000000 + func_free_01F6D868(j)->file))
            return 3;
    }
    return 0;
}
