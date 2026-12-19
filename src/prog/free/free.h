#ifndef FREE_H
#define FREE_H
/* Free-roaming mode (PROG/FREE.BIN). Include after common.h. */
#include "hahig/hhobject.h"
#include "game_assert.h"
typedef __builtin_va_list hh_va_list;
typedef unsigned long u_long;
#include "protos.h"

#ifndef NULL
#define NULL 0
#endif

#define PI 3.1415926f
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* A position or direction in metres. */
typedef struct Vec4 { float x, y, z, w; } __attribute__((aligned(16))) Vec4;

/* A memory. */
struct Mem {
    unsigned int time;
    unsigned int who;               /* person bits */
    unsigned int what;              /* person bits */
    unsigned char type;
    unsigned char sub;              /* place */
    unsigned short tag;             /* action */
    unsigned char kind;
    unsigned char rate;
    unsigned short power;
};

/* Handed over by the main ELF (GmModeWork). */
struct FreeWork {
    int prev;                       /* the mode before */
    union {
        int arg[16];                /* +0x04 */
        struct {
            int x4;
            int x8;
            char xC;
            unsigned char xD;
        };
    };
    int uid;                        /* +0x44 the angel to fight */
    int kind;                       /* +0x48 */
    int count;                      /* +0x4C how many have come */
};

extern int D_001D3910;                      /* debug switches */
extern unsigned int D_001D3A38;                      /* frame counter */
extern unsigned short D_00215804;           /* pad: pressed */
extern unsigned short D_00215808;           /* pad: held */
extern unsigned char D_001D3914;             /* whose debug output */
extern unsigned short D_00215814;           /* pad: pressed or repeated */

extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern unsigned int func_0015CAD8(void);             /* the minutes since the start */
extern unsigned int func_0015CAF8(void);
extern char *func_001BEF78(const char *s, const char *sub);     /* strstr */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern char *func_001BED68(char *d, const char *s, int n);      /* strncpy */
extern float floorf(float x);
extern float sqrtf(float x);
extern float func_001B51E8(float x);                            /* sinf */
extern float func_001B5378(float y, float x);                   /* atan2f */

/* The last call was not a tail call: some address of a local was taken. */
#define GM_NO_SIBCALL(v) { void *no_sibcall_ = &(v); }

extern void func_00133E10(void *mat, int u, int v, int w, int h);

/* Asserts that name the original's file and line. */
#define ASSERT_AT(file, line, e) ((e) ? (void)0 : func_001051D0(file, line, #e))

extern char *func_0016DA78(void);                               /* message buffer */
extern void func_0016DA90(char *buf);
extern void func_0014CC18(int win, int mode);                   /* window wait; ignores mode */
extern long func_00137680(struct HHTask *t);                    /* the thread's stack pointer */
extern int hhFileArchiveSet(struct HHArchive *har, int size);   /* the size is ignored */
extern int func_00159588(int cid, int other);                   /* the second argument is ignored */

/* Cast members. */
typedef enum Pid {
    CP_NONE, PID_None = CP_NONE, CP_SHINJI, CP_ASUKA, CP_REI, CP_MISATO, CP_GENDO, CP_FUYUTSUKI, CP_RITSUKO, CP_MAYA,
    CP_HYUGA, CP_AOBA, CP_KAJI, CP_HIKARI, CP_TOJI, CP_KENSUKE, CP_KAWORU, CP_PENPEN, CP_MAX,
    PID_BEGIN = CP_SHINJI, PID_MAX = CP_MAX, PID_LAST = CP_PENPEN
} Pid;

#endif
