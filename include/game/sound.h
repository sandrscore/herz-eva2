/* Sound banks and the sound-kit command wrappers (sound.c), used by soundbgm.c and soundse.c. */
#ifndef GAME_SOUND_H
#define GAME_SOUND_H

/* A loaded sound bank: SPU wave data (bd), IOP header (hd) and sequence (sq). */
typedef struct SdInfo {                 /* 0x4C */
    int bd_addr;
    int bd_size;
    int hd_addr;
    int hd_size;
    int sq_addr;
    int sq_size;
    int sq_id;                          /* +0x18 */
    int hdbd_id;
    int track_id;
    int track;                          /* +0x24 */
    int type;                           /* +0x28 sequence type: 0/1 midi, 2 sesq, 10 song */
    signed char vol;                    /* +0x2C */
    signed char pan;
    signed char state;
    char pad2F;
    void *buf;                          /* +0x30 */
    int rsv_bd_addr;                    /* +0x34 reserved areas, -1 if none */
    int rsv_bd_size;
    int rsv_hd_addr;
    int rsv_hd_size;
    int rsv_sq_addr;
    int rsv_sq_size;
} SdInfo;

typedef struct SdCmd SdCmd;

extern void func_0010F070(int err, const char *file, int line);     /* prints a libsk error */
#define SK_CHECK(r) func_0010F070((r), __FILE__, __LINE__)

extern int func_0010E5E0(SdCmd *c);                                 /* waits for a command */
extern SdCmd *func_0010E778(int track, int a1);                     /* play */
extern SdCmd *func_0010E818(int track);                             /* stop */
extern SdCmd *func_0010E860(int track, int vol);                    /* volume */
extern SdCmd *func_0010E8B8(int track, int w1);                     /* status */

#endif
