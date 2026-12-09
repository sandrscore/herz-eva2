/* unk_20c970: names (who calls whom), damage and pilot status texts, and screen fade levels.
 * The name tables and their strings are still data; the functions return their entries. */
#include "common.h"

#define NULL 0

extern const char *const *D_001DE1B0[17];                       /* name tables by speaker */
extern const char *D_001DE1F8[];
extern signed char D_001DE260[];
extern const char *D_001DE280[];
extern unsigned char D_001DE290[][4];
extern char D_0031CC28[0x80];                                   /* status line */
extern int D_0031CCA8[0x100];                                   /* fade levels */
extern const char D_0020CBF0[], D_0020CE48[], D_0020CE98[], D_0020CF00[], D_0020CF08[];

extern int func_0010CC00(int n);                                /* random below n */
extern int func_00164CA0(int id);                               /* event flag */
extern int func_001680F8(int cid);
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void func_00138758(int id, int lev, unsigned int color);
extern void hhFadeStart(int id, int lev, int time);
extern void func_001386E0(int id);
const char *func_00169920(int why);
const char *func_00169968(int why);
const char *func_001699C0(int why);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CA28);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CA30);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CA40);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CA50);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CA60);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CA70);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CA80);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CA90);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CAA0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CAB0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CAC0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CAD0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CAE0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CAF0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB00);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB10);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB20);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB30);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB38);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB40);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB48);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB50);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB58);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB60);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB70);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB78);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB88);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB90);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CB98);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CBA0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CBA8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CBB0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CBB8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CBC0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CBC8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CBD8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CBE0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CBE8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CBF0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CBF8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CC10);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CC20);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CC30);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CC48);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CC58);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CC68);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CC78);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CC90);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CCA8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CCB8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CCC8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CCD8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CCE8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CD00);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CD18);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CD28);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CD30);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CD40);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CD50);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CD60);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CD70);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CD80);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CD90);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CD98);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CDA8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CDB0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CDB8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CDD0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CDE0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CDE8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CDF0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CDF8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CE00);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CE10);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CE18);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CE28);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CE38);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CE48);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CE58);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CE68);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CE78);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CE88);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CE98);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CEA8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CEB0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CEC0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CEC8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CED0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CED8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CEE0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CEE8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CEF8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CF00);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CF08);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CF18);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CF28);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CF30);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CF38);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CF40);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CF50);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CF58);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CF68);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CF78);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CF88);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CF98);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CFB0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CFC8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CFD8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020CFF0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D000);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D010);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D020);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D030);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D038);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D048);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D050);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D060);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D070);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D088);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D098);


/* What speaker who calls person whom: the name table, with a few pairs that depend on a coin
 * flip or the story ("" when there is no entry). */
const char *func_001695D8(int who, int whom)
{
    const char *name;

    if (who >= 17 || whom >= 17)
        return "";
    name = D_001DE1B0[who][whom];
    if (name != NULL)
        return name;
    if (whom == 1) {
        switch (who) {
        case 4:
            if (func_0010CC00(2))
                return D_0020CF08;                              /* シンジくん */
            return "シンちゃん";
        case 13:
        case 14:
            if (func_0010CC00(2))
                return D_0020CF00;                              /* 碇 */
            return D_0020CBF0;                                  /* シンジ */
        }
    }
    if (whom == 4) {
        switch (who) {
        case 3:
        case 5:
        case 6:
            if (func_00164CA0(0xA01))
                return "葛城三佐";
            return "葛城一尉";
        }
    }
    if (whom == 7) {
        if (who == 6) {
            if (func_0010CC00(2))
                return D_0020CE98;                              /* 赤木博士 */
            return "赤木君";
        }
    }
    if (whom == 13) {
        switch (who) {
        case 4:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            if (func_001680F8(13))
                return "トウジくん";
            return D_0020CE48;                                  /* 鈴原くん */
        }
    }
    return "";
}

/* What person 0 calls whom. */
const char *func_001697A8(int whom)
{
    return func_001695D8(0, whom);
}

const char *func_001697C8(int who, int whom)
{
    return func_001695D8(who, whom);
}

/* The damage report for a damage level. */
const char *func_001697E0(int level)
{
    switch (level) {
    default:
        return "被害は？？";
    case 1:
        return "被害は軽微";
    case 2:
        return "被害は中規模";
    case 3:
        return "被害は甚大";
    case 4:
        return "被害は壊滅的";
    }
}

/* A pilot's status line: waiting, sortied, or out with the reason. */
const char *func_00169850(int state, int why)
{
    switch (state) {
    default:
        return "？？？";
    case 0:
        return "登場待ち";
    case 1:
        return "登場";
    case 2:
        func_001BE248(D_0031CC28, "出場停止(%s)", func_00169920(why));
        return D_0031CC28;
    case 3:
        func_001BE248(D_0031CC28, "退場(%s)", func_00169968(why));
        return D_0031CC28;
    case 4:
        func_001BE248(D_0031CC28, "死亡(%s)", func_001699C0(why));
        return D_0031CC28;
    }
}


/* Why a pilot cannot sortie. */
const char *func_00169920(int why)
{
    switch (why) {
    case 0:
    default:
        return "無効";
    case 1:
        return "入院";
    case 2:
        return "１日休み";
    }
}

/* Why a pilot left. */
const char *func_00169968(int why)
{
    switch (why) {
    case 0:
    default:
        return "無効";
    case 1:
        return "疎開";
    case 2:
        return "辞職";
    case 3:
        return "家出";
    }
}

/* How a pilot died. */
const char *func_001699C0(int why)
{
    switch (why) {
    case 0:
    default:
        return "無効";
    case 1:
        return "戦死";
    case 2:
        return "暗殺";
    }
}

const char *func_00169A08(int n)
{
    return D_001DE1F8[n];
}

__asm__(".align 3");             /* old-as bug: keeps a lui below from becoming lb */
int func_00169A20(int n)
{
    return D_001DE260[n];
}

const char *func_00169A38(int n)
{
    return D_001DE280[n];
}

int func_00169A50(int a, int b)
{
    return D_001DE290[a][b];
}

void func_00169A70(void)
{
    func_001BD148(D_0031CCA8, 0, sizeof(D_0031CCA8));
}

void func_00169A98(void)
{
    func_001BD148(D_0031CCA8, 0, sizeof(D_0031CCA8));
}

/* Sets fade id to level lev (0..128) at once. */
void func_00169AC0(int id, int lev)
{
    D_0031CCA8[id] = lev;
    func_00138758(id, lev * 255 / 128, 0);
}

/* Fades id from level from to level to over time frames. */
void func_00169B08(int id, int time, int from, int to)
{
    func_00138758(id, from * 255 / 128, 0);
    hhFadeStart(id, to * 255 / 128, time);
    D_0031CCA8[id] = to;
}

void func_00169B98(int id)
{
    func_001386E0(id);
}

void func_00169BB0(int id)
{
    func_00169AC0(id, 0x80);
}

void func_00169BC8(int id)
{
    func_00169AC0(id, 0);
}

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D200);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D210);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D220);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D230);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D248);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D260);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D270);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D280);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D290);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D298);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D2A0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D2A8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D2B8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D2C0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D2D0);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D2E8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D2F8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D308);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D320);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D330);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D340);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D348);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D360);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D370);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D380);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D388);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D398);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D3A8);

INCLUDE_RODATA("asm/nonmatchings/unk_20c970", D_0020D3B8);
