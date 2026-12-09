/* The Angel's arrival time, the event camera preset and the event flags byte. */
#include "common.h"

/* A date, as the save stores it (gmsave.c). */
typedef struct GmDate {
    int year;                       /* +0x00 */
    int month;                      /* +0x04 */
    int day;                        /* +0x08 */
    int hour;                       /* +0x0C */
    int min;                        /* +0x10 */
    int wday;                       /* +0x14 */
} GmDate;

typedef struct EvCamera {
    float v[16];
} EvCamera;

typedef struct EvMark {
    int v[3];
} EvMark;

typedef struct GmGame {
    char unk0[0x5868C];
    int angel_days;                 /* +0x5868C days left */
    int angel_hour;                 /* +0x58690 */
    int angel_time;                 /* +0x58694 game minutes */
    char unk58698[0x88];
    unsigned short angel_min;       /* +0x58720 */
    char unk58722[3];
    unsigned char flags;            /* +0x58725 1 camera set */
    char unk58726[0x181A];
    EvCamera camera;                /* +0x59F40 */
    EvMark mark;                    /* +0x59F80 */
} GmGame;

extern GmGame D_00333A30;
extern unsigned char D_0038C156;

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern unsigned int func_0015ABD0(void);                        /* now */
extern void func_0015ACB0(GmDate *d, unsigned int t);
extern int func_0017B048(void);
void func_0017B2F8(EvCamera *cam);

/* Sets the Angel's arrival to game minute t. */
void func_0017B058(int t)
{
    GmDate d;
    int now = func_0015ABD0();

    D_00333A30.angel_time = t;
    func_0015ACB0(&d, t);
    {
        int days = t / 1440 - now / 1440;

        D_00333A30.angel_min = d.min;
        D_00333A30.angel_hour = d.hour;
        D_00333A30.angel_days = days;
    }
    func_001433A8("☆使徒出現時間を設定！ [%02d日後 %02d:%02d  残り %d 分]\n",
                  D_00333A30.angel_days, d.hour, D_00333A30.angel_min, t - now);
}

void func_0017B120(int n)
{
    func_0017B058(func_0017B048() + n);
}

void func_0017B148(EvCamera *out)
{
    if (!(D_00333A30.flags & 1)) {
        EvCamera cam;

        cam.v[0] = 3.2f;
        cam.v[1] = 10.0f;
        cam.v[2] = 3.0f;
        cam.v[3] = 35.0f;
        cam.v[4] = 3.2f;
        cam.v[5] = -25.0f;
        cam.v[6] = 30.0f;
        cam.v[7] = 120.0f;
        func_0017B2F8(&cam);
    }
    *out = D_00333A30.camera;
}

void func_0017B2F8(EvCamera *cam)
{
    D_00333A30.camera = *cam;
    D_00333A30.flags |= 1;
}

unsigned char func_0017B428(void)
{
    return D_0038C156;
}

void func_0017B438(unsigned char v)
{
    D_0038C156 = v;
}

void func_0017B448(EvMark *out)
{
    *out = D_00333A30.mark;
}

void func_0017B488(EvMark *in)
{
    D_00333A30.mark = *in;
}
