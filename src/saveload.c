#include "common.h"

/* Save and load: the memory card screens, the save file (icon files and the game data), and
 * the slot list. */

typedef struct WinRect {
    int x, y, w, h;
} WinRect;

/* The caption of one save slot. */
typedef struct SaveInfo {
    char unk0[0x10];
    int kind;                       /* +0x10 1 playing, 2 episode cleared, 3 scenario cleared */
    int episode;                    /* +0x14 */
    int day;                        /* +0x18 */
    int time;                       /* +0x1C minutes of the day */
} SaveInfo;

/* A memory card directory entry (sceMcTblGetDir). */
typedef struct McDir {
    char created[8];                /* +0x00 */
    char modified[8];               /* +0x08 */
    unsigned int size;              /* +0x10 bytes */
    unsigned short attr;            /* +0x14 */
    unsigned short reserve1;
    unsigned int reserve2;
    unsigned int apl;
    char name[32];                  /* +0x20 */
} McDir;

typedef struct SaveWork {
    char unk0[0x2C0];
    McDir dir[8];                   /* +0x2C0 the save's files */
    char unk4C0[0x8EC - 0x4C0];
    int free;                       /* +0x8EC free space, KB */
    char unk8F0[0x90C - 0x8F0];
    char *buf;                      /* +0x90C message buffer */
    char unk910[0x95C - 0x910];
    int win;                        /* +0x95C banner window */
    int spr;                        /* +0x960 banner sprite */
} SaveWork;

extern SaveWork D_0031E7C0;
extern int D_0031F0B8;
extern int D_0031F0E4;
extern int D_0031F0A4;                                          /* 1 saving, 0 loading */
extern char D_002101A0[];                                       /* "save01" */

typedef struct GmGame {
    char unk0[0xC];
    int flags;                      /* +0xC */
} GmGame;
extern GmGame D_00333A30;

extern char *func_001507C8(char *d, const char *fmt, ...);      /* sprintf, returns the end */
extern int func_0014FBD0(int v, int lo, int hi);                /* clamp */
extern void func_0014FC38(const char *msg);                     /* message box */
extern void func_0014FCB8(const char *s, int se, int mask);
extern void func_00147E38(WinRect *r, const char *s);           /* text extent */
extern int func_0014BF30(const char *name);
extern int func_0014BB88(int sheet, int part, int x, int y, int prio);
extern void func_0014B410(int spr);
extern void func_0014B988(int sheet);
extern void func_0014BCF8(int no);
extern int func_0014C5D0(int x, int y, int cols, int rows, int color);  /* window create */
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern void func_0014C670(int win, const char *s);
extern int func_0014C9F8(int win, int a, int b);                /* yes/no: 0 is yes */
extern void func_0014C610(int win);                             /* window delete */
extern void hhTaskTrans(void);
extern int func_0015CAF8(void);
extern unsigned int func_0015CAD8(void);
extern void func_0015AC18(int *hm, unsigned int t);
extern void func_0015ABE8(int *hm);
int func_0017F688(void);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_0020FDB8);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_0020FDC0);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_0020FDC8);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_0020FEA0);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_0020FF60);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210000);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210020);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210028);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_002100D8);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_002100F8);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210110);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210128);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210148);

void func_0017C610(char *s, SaveInfo *info)
{
    char ep[16];

    switch (info->kind) {
    case 1:
        {
            int day = func_0014FBD0(info->day, 1, 99);
            int hour = func_0014FBD0(info->time / 60, 0, 23);
            int min = func_0014FBD0(info->time % 60, 0, 59);

            func_001507C8(ep, "第%D話", info->episode);
            func_001507C8(s, "\n\n\n%8s %-2D日目 %2D：%02D", ep, day, hour, min);
        }
        break;
    case 2:
        func_001507C8(ep, "第%D話", info->episode - 1);
        func_001507C8(s, "\n\n\n%8s　終了", ep);
        break;
    case 3:
        func_001507C8(s, "\n\n\nシナリオ　終了");
        break;
    default:
        *s = 0;
        break;
    }
}

/* Days since the game started, counting from 1. */
int func_0017C780(void)
{
    int hm[2];
    int start = func_0015CAF8();
    int now = func_0015CAD8();

    func_0015AC18(hm, start);
    return (now - start + hm[0] * 60 + hm[1]) / 1440 + 1;
}

int func_0017C800(void)
{
    int hm[2];

    func_0015ABE8(hm);
    return hm[0] * 60 + hm[1];
}

INCLUDE_RODATA("asm/nonmatchings/saveload", D_002101A0);

void func_0017C838(const char *msg)
{
    WinRect r;
    int sheet;

    func_00147E38(&r, msg);
    sheet = func_0014BF30(D_002101A0);
    D_0031E7C0.spr = func_0014BB88(sheet, 0xD, 0x4000, r.y, 0x30);
    func_0014B410(D_0031E7C0.spr);
    func_0014B988(sheet);
    D_0031E7C0.win = func_0014C5D0(r.x, r.y, r.w, r.h + 3, 0x31);
    func_0014C6B0(D_0031E7C0.win, "\n\n\n%s", msg);
    hhTaskTrans();
}

void func_0017C8F8(void)
{
    func_0014C610(D_0031E7C0.win);
    func_0014BCF8(D_0031E7C0.spr);
}

/* Asks whether to go on without saving; 1 when the answer is no. */
int func_0017C928(void)
{
    int win, r;

    if (func_0017F688() != 1) {
        win = func_0014C5D0(0x4000, 0x4000, 0x14, 4, 0x30);
        func_0014C670(win, "データをセーブせずにゲームを進めます。\nよろしいですか？");
        r = func_0014C9F8(win, 0, 1);
        func_0014C610(win);
        if (r)
            return 1;
    }
    return 0;
}

void func_0017C9B8(void)
{
    if (D_0031F0B8)
        func_0014FC38("ここでデータをセーブすることによって、\nタイトル画面に新たなシナリオが追加されます。");
}

void func_0017C9F0(void)
{
    D_0031F0E4 = D_00333A30.flags;
}

void func_0017CA08(void)
{
    D_00333A30.flags |= D_0031F0E4;
}

int func_0017CA28(void)
{
    return 0x2BB;
}

/* Nonzero when the n files of the save do not add up to the save's size. */
int func_0017CA30(int n)
{
    int i, sum = 0;

    for (i = 0; i < n; i++)
        sum += D_0031E7C0.dir[i].size;
    return sum != 0xACED8;
}

/* Whether the card has room for the save's n files. */
int func_0017CA78(int n)
{
    int i;
    int need = func_0017CA28();
    int kb = D_0031E7C0.free + (n + 1) / 2 + 2;

    for (i = 0; i < n; i++)
        kb += (D_0031E7C0.dir[i].size + 1023) >> 10;
    return kb >= need;
}

/* Shows the message for a memory card result. */
void func_0017CAF8(int code)
{
    const char *msg = 0;
    int se = 0x4D;

    switch (code) {
    case 1:
        msg = "メモリーカード（ＰＳ２）が差されていません。";
        se = 0x4D;
        break;
    case 2:
        msg = "メモリーカード（ＰＳ２）がフォーマットされていません。";
        se = 0x4D;
        break;
    case 3:
        func_001507C8(D_0031E7C0.buf, "メモリーカード（ＰＳ２）の空き容量が不足しています。\n新世紀エヴァンゲリオン２のデータをセーブするには\n%DＫＢ以上の空き容量が必要です。", func_0017CA28());
        msg = D_0031E7C0.buf;
        se = 0x4D;
        break;
    case 4:
        msg = "新世紀エヴァンゲリオン２のデータがありません。";
        se = 0x4D;
        break;
    case 5:
        msg = "メモリーカード（ＰＳ２）が抜かれました。";
        se = 0x4D;
        break;
    case 6:
        msg = "メモリーカード（ＰＳ２）の読み込みに失敗しました。";
        se = 0x4D;
        break;
    case 7:
        msg = "ロードに失敗しました。";
        se = 0x4D;
        break;
    case 8:
        msg = "セーブに失敗しました。";
        se = 0x4D;
        break;
    case 9:
        msg = "メモリーカード（ＰＳ２）が抜かれました。\nデータが壊れている可能性があります。";
        se = 0x4D;
        break;
    case 10:
        func_001507C8(D_0031E7C0.buf, "セーブに失敗しました。\nメモリーカード（ＰＳ２）の空き容量が不足しています。\n新世紀エヴァンゲリオン２のデータをセーブするには\n%DＫＢ以上の空き容量が必要です。", func_0017CA28());
        msg = D_0031E7C0.buf;
        se = 0x4D;
        break;
    case 11:
    case 12:
        msg = "データが壊れています。";
        se = 0x4D;
        break;
    case 13:
        msg = "フォーマットしました。";
        se = 0x4C;
        break;
    case 0:
        if (!D_0031F0A4)
            msg = "ロードが完了しました。";
        else
            msg = "セーブが完了しました。";
        se = 0x4C;
        break;
    }
    if (msg)
        func_0014FCB8(msg, se, 0xFF);
}

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017CC70);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017CD38);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017CD68);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017CDD0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017CE30);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017CEE0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017CF40);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017CFC0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017CFE8);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D010);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D068);














/* The original starts this function's jump table on a 16-byte boundary. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n");
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D0A8);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D180);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D208);

void func_0017D258(void) {
}

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D260);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D2A8);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D2E8);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D328);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D368);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D388);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D6A0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D720);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D7A8);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_002105C0);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_002105C8);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_002105D0);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210600);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210630);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D828);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D8A8);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D938);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D978);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D9C0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017DBB0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017DD70);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017DEC8);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017DF38);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017DFB0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E028);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E0D0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E160);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E210);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E3D0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E410);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E450);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E488);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E508);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E590);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E5D0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E600);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E680);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E950);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210888);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_002108A0);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_002108B0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017EA40);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210900);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017EBD8);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210960);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017ED10);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017EF98);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F0C0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F158);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F1B0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F2D0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F400);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F410);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F420);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F5C0);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F610);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F630);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F688);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F698);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F700);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F710);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F730);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F748);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F758);

INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F800);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210A68);
