/* BGM: play, stop, volume and fades of the sequenced BGM bank (D_00288370). The status is
 * 0 none, 1 stopped, 2 playing, 3 paused?, 4 fading; volumes are 16.16 fixed point. */
#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"
#include "game/sound.h"

extern SdInfo D_00288370;
#define bgm D_00288370
extern signed char D_002883BC;
#define bgm_stat D_002883BC
enum BgmStat { BGM_NONE, BGM_STOP, BGM_PLAY, BGM_PAUSE, BGM_FADE };
extern int D_002883C4;                  /* volume */
extern int D_002883C8;                  /* fade target */
extern int D_002883CC;                  /* fade step */

extern int func_001433A8(const char *fmt, ...);
extern int func_00105160(const char *fmt, ...);
extern void hhTaskTrans(void);

void func_001108E8(int play);
int func_00110B78(void);
void func_00110AC8(int vol, int frames);

void func_00110780(void)
{
    int ret;

    switch (bgm_stat) {
    case 0:
    default:
        func_001433A8("BgmPlay:Status is INVALID\n");
        break;
    case 1:
    case 3:
        ret = func_0010E5E0(func_0010E778(bgm.track_id, 0));
        if (ret != 0) {
            func_001433A8("bgm_stat:%d\n", bgm_stat);
        }
#line 203
        SK_CHECK(ret);
        func_001108E8(1);
        bgm_stat = 2;
        break;
    case 2:
        break;
    }
}

void func_00110848(void)
{
    switch (bgm_stat) {
    case 0:
    default:
        func_00105160("BgmStop:Status is INVALID\n");
        break;
    case 1:
        break;
    case 2:
    case 3:
#line 251
        SK_CHECK(func_0010E5E0(func_0010E818(bgm.track_id)));
        func_001108E8(0);
        bgm_stat = 1;
        break;
    }
}
/* Waits until the BGM has started (play) or stopped. */
void func_001108E8(int play)
{
    int ret;

    while (1) {
        ret = func_0010E5E0(func_0010E8B8(bgm.track_id, 0));
#line 269
        SK_CHECK(ret);
        if (play) {
            if (ret > 0) {
                return;
            }
            func_001433A8("bgm wait for play\n");
        } else {
            if (ret == 0) {
                return;
            }
            func_001433A8("bgm wait for stop\n");
        }
        hhTaskTrans();
    }
}

void func_001109B0(int vol)
{
    if (vol < 0) {
        vol = 0;
    }
    if (vol >= 0x80) {
        vol = 0x7F;
    }
    switch (bgm_stat) {
    case 0:
        func_001433A8("BgmPlay:Status is INVALID\n");
        break;
    case 1:
    case 2:
    case 3:
        func_0010E860(bgm.track_id, vol);
        D_002883C4 = vol << 16;
    case 4:
        break;
    }
}
/* Fades in over the given frames and waits. */
void func_00110A30(int frames)
{
    func_001109B0(0);
    func_00110AC8(0x7F, frames);
    while (func_00110B78() == 0) {
        hhTaskTrans();
    }
}

/* Fades out over the given frames and waits. */
void func_00110A88(int frames)
{
    func_00110AC8(0, frames);
    while (func_00110B78() == 0) {
        hhTaskTrans();
    }
}

void func_00110AC8(int vol, int frames)
{
    if (vol < 0) {
        vol = 0;
    }
    if (vol >= 0x80) {
        vol = 0x7F;
    }
    switch (bgm_stat) {
    case 0:
        break;
    case 1:
    case 3:
        func_00110780();
    case 2:
    case 4:
        vol <<= 16;
        D_002883C8 = vol;
        D_002883CC = (vol - D_002883C4) / frames;
        bgm_stat = 4;
        break;
    }
}

/* Nonzero when no fade is running. */
int func_00110B78(void)
{
    return bgm_stat != 4;
}

#ifdef NON_MATCHING /* registers only: the status pointer and the %hi of the volume are swapped (a2/a3) */
/* Steps the fade; stops the BGM when it reaches silence. */
void func_00110B90(void)
{
    int going;
    int tgt;
    signed char *st = (signed char *)&bgm_stat;

    if (*st == 4) {
        int *lv = &D_002883C4;

        *lv += D_002883CC;
        if (D_002883CC >= 0) {
            tgt = D_002883C8;
            going = D_002883C4 < tgt;
        } else {
            tgt = D_002883C8;
            going = tgt < D_002883C4;
        }
        if (!going) {
            *lv = tgt;
            *st = 2;
        }
        if (D_002883C4 == 0) {
            func_00110848();
        } else {
            func_0010E860(bgm.track_id, D_002883C4 >> 16);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/soundbgm", func_00110B90);
#endif
/* Nonzero if the BGM number is out of range or a streamed piece. */
int func_00110C38(int no)
{
    if ((unsigned int)(no - 1) >= 0x20) {
        func_001433A8("BGM番号(%d)が異常です\n", no);
        return 1;
    }
    switch (no) {
    case 1:
    case 0x13:
    case 0x15:
        func_001433A8("このBGM(%d)曲はストリーム曲です\n", no);
        return 1;
    }
    return 0;
}

/* The stream index of a streamed BGM number, 0 if it is sequenced. */
int func_00110CB8(int no)
{
    switch (no) {
    case 1:
        return 1;
    case 0x13:
        return 2;
    case 0x15:
        return 3;
    }
    return 0;
}

int func_00110CF8(void)
{
    return bgm_stat;
}
