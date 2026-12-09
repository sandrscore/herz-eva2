/* Characters around the player: leaving home, hospital stays, and day events. */
#include "common.h"
#include "game_assert.h"

typedef struct GmEvent {
    int type;                       /* +0x00 */
    int id;                         /* +0x04 */
    int unk8;
    void *cb;                       /* +0x0C */
    int partner;                    /* +0x10 */
    int pilot;                      /* +0x14 */
    char unk18[0x5C];
} GmEvent;

typedef struct GmEventArg {
    int unk0;
    char unk4[0x48];
} GmEventArg;

/* A sprite bobbing up and down. */
typedef struct GmBob {
    int x, y;
    int dir;                        /* +0x08 10: bob the other way */
    int unkC;
    int count;                      /* +0x10 */
    int spr;                        /* +0x14 */
} GmBob;

typedef struct GmAround {
    char unk0[0x180];
    int used[16];                   /* +0x180 */
} GmAround;

extern GmAround D_0031F6A8;
extern unsigned char D_00392914[];
extern signed char D_001F1458[40];

extern const char *func_001697A8(int cid);                      /* name */
extern void func_001433A8(const char *fmt, ...);                /* debug print */
extern int func_00166B80(int cid);
extern void func_00166BA0(int cid, int v);
extern int func_00166BC8(int cid);
extern void func_00166BE8(int cid, int v);
extern int func_00166DF0(int cid);                              /* hospital days */
extern void func_00166E10(int cid, int v);
extern void func_00166F48(int cid);
extern int func_00167FA0(int cid);
extern void func_00164C18(int id, int v);                       /* game flag */
extern void func_00159BA0(void);
extern int func_0016FDE8(GmEvent *ev, void *a);
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_00141A40(int index);
extern int func_00141AD0(int index);
extern void func_00141D58(void);
extern void func_00141E40(void);
extern int func_00141E98(int index);
extern void func_0014B5A0(int spr, int x, int y);               /* move */

int func_00182C08(int cid);
void func_00182C60(int cid);
void func_00182D48(int cid, int day);
void func_00182DE0(int cid);
void func_00182E20(int type, int cid);
void func_00182E78(GmEventArg *p, int v);

#define __CharaIsLeaveHome func_00182C08

#line 213
void func_00182BB0(int cid)
{
    ASSERT(__CharaIsLeaveHome(cid));
    func_00166BA0(cid, 1);
    func_00166BE8(cid, 0);
}

/* __CharaIsLeaveHome */
int func_00182C08(int cid)
{
    return func_00166B80(cid) == 3 && func_00166BC8(cid) == 3;
}

/* __CHaraHospitalOut */
void func_00182C60(int cid)
{
    if (func_00166DF0(cid))
        func_001433A8("__CHaraHospitalOut(%s)入院日数が%d残っています\n", func_001697A8(cid), func_00166DF0(cid));
    func_00166E10(cid, 0);
    func_00166BA0(cid, 1);
    func_00166F48(cid);
}

#line 254
void func_00182CD8(int cid)
{
    if (cid != 3) {
        func_001051D0(__FILE__, __LINE__, "cid==chr_レイ");
    }
    func_00166E10(cid, 0);
    func_00182D48(cid, 3);
    func_00164C18(0xA2E, 1);
    func_00166F48(cid);
    func_00159BA0();
}

#line 278
void func_00182D48(int cid, int day)
{
    ASSERT(day>0);
    func_00166E10(cid, day + func_00166DF0(cid));
    func_00166BA0(cid, 2);
    func_00166BE8(cid, 1);
}

int func_00182DB8(int cid)
{
    return func_00166B80(cid) == 4;
}

void func_00182DE0(int cid)
{
    func_00182E20(2, cid);
}

void func_00182E00(int cid)
{
    func_00182E20(1, cid);
}

void func_00182E20(int type, int cid)
{
    GmEvent ev;
    char a[0x20];
    GmEventArg arg;

    ev.type = 1;
    ev.id = type;
    func_00182E78(&arg, 0);
    ev.cb = &arg;
    ev.pilot = cid;
    func_0016FDE8(&ev, a);
}

void func_00182E78(GmEventArg *p, int v)
{
    func_001BD148(p, 0, sizeof(*p));
    p->unk0 = v;
}

void func_00182EB8(int cid)
{
    if (func_00167FA0(cid)) {
        func_00166BA0(cid, 3);
        func_00166BE8(cid, 1);
    }
}

void func_00182F08(int cid)
{
    func_00182C60(cid);
    func_00182DE0(cid);
}

void func_00182F30(int i)
{
    if (func_00141AD0(i))
        D_00392914[i]++;
}

void func_00182F78(void)
{
    func_00141D58();
}

int func_00182F90(int i)
{
    return func_00141A40(i);
}

void func_00182FA8(void)
{
    func_00141E40();
}

int func_00182FC0(int i)
{
    return func_00141E98(i);
}

int func_00182FD8(void)
{
    int i;

    for (i = 0; i < 16; i++)
        if (D_0031F6A8.used[i] == 0)
            return i;
    return -1;
}

__asm__(".align 3");             /* old-as bug: keeps the lui below from becoming lb */
void func_00183020(GmBob *p)
{
    int t = p->count++ % 40;
    int d;

    if (p->dir == 10)
        d = -D_001F1458[t];
    else
        d = D_001F1458[t];
    func_0014B5A0(p->spr, p->x, p->y + d);
}
