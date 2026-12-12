#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
/* The pad module: read a port, sticks to steps and buttons, button repeat, the stick-as-button
 * switches and the actuators. */
#include "common.h"
#include "hh_assert.h"
#include "game/pad.h"

/* Guard words around the pad work (set in func_00105790). */
#define pad_dummy1 D_0021580C
#define pad_dummy2 D_00215806
#define pad_dummy3 D_0021580E
#define pad_dummy4 D_00215820

extern unsigned short D_00215806;
extern unsigned short D_0021580C;
extern unsigned short D_0021580E;
extern unsigned short D_00215820;
extern int D_001D3A30;                                          /* stick: low edge of the dead zone */
extern int D_001D3A34;                                          /* stick: high edge */
extern float D_001D39B0[32];                                    /* stick distance scale by angle */

extern int scePadRead(int port, int slot, unsigned char *data); /* scePadRead */
extern int scePadSetActDirect(int port, int slot, const unsigned char *data); /* scePadSetActDirect */
extern int func_00194B90(int port, int slot);
extern float sqrtf(float x);
extern float func_001B5378(float y, float x);                   /* atan2f */

void func_001060C0(PadStick *s, unsigned char x, unsigned char y);
int func_001061E8(int v);
void func_00106268(PadState *p);


/* Read a port: buttons, sticks (type 7), repeat and the actuators. Returns the type. */
int PaddataRead(PadState *p)
{
    unsigned char data[32];
    int id;

    if (scePadRead(p->port, p->slot, data) == 0) {
        return 0;
    }
    if (data[0] != 0) {
        return 0;
    }
    id = data[1] >> 4;
    if (id == 7) {
        func_001060C0(&p->l, data[6], data[7]);
        func_001060C0(&p->r, data[4], data[5]);
    }
    p->held = ~(data[3] | (data[2] << 8));
#line 439
    HH_ASSERTMSG(pad_dummy1 == 0x1234, ("メモリ破壊チェック"));
    HH_ASSERTMSG(pad_dummy2 == 0x2345, ("メモリ破壊チェック"));
    HH_ASSERTMSG(pad_dummy3 == 0x3456, ("メモリ破壊チェック"));
    HH_ASSERTMSG(pad_dummy4 == 0x4567, ("メモリ破壊チェック"));
    if (p->cfg & 1) {
        if (p->l.y < 0x20) p->held |= 0x1000;
        if (p->l.y > 0xE0) p->held |= 0x4000;
        if (p->l.x < 0x20) p->held |= 0x8000;
        if (p->l.x > 0xE0) p->held |= 0x2000;
    }
    if (p->cfg & 2) {
        if (p->r.y < 0x20) p->held |= 0x10;
        if (p->r.y > 0xE0) p->held |= 0x40;
        if (p->r.x < 0x20) p->held |= 0x80;
        if (p->r.x > 0xE0) p->held |= 0x20;
    }
    if (p->cfg & 4) {
        if (p->l.y < 0x20) p->held |= 0x10;
        if (p->l.y > 0xE0) p->held |= 0x40;
        if (p->l.x < 0x20) p->held |= 0x80;
        if (p->l.x > 0xE0) p->held |= 0x20;
    }
    if (p->cfg & 8) {
        if (p->r.y < 0x20) p->held |= 0x1000;
        if (p->r.y > 0xE0) p->held |= 0x4000;
        if (p->r.x < 0x20) p->held |= 0x8000;
        if (p->r.x > 0xE0) p->held |= 0x2000;
    }
    p->trig = p->held & ~p->old;
    p->rel = p->old & ~p->held;
    func_00106268(p);
    p->old = p->held;
    if (p->actreq) {
        if (id == 7) {
            scePadSetActDirect(p->port, p->slot, p->act);
        }
        p->actreq = 0;
    }
    return id;
}

/* Set a stick: steps, distance and angle (the distance scaled by the angle's table entry). */
void func_001060C0(PadStick *s, unsigned char x, unsigned char y)
{
    int dx, dy;
    unsigned short a;

    s->x = x;
    s->y = y;
    s->ax = func_001061E8(s->x);
    s->ay = func_001061E8(s->y);
    dx = s->x - 0x80;
    dy = s->y - 0x80;
    s->dist = sqrtf(dx * dx + dy * dy);
    s->angle = func_001B5378(dy, dx);
    a = (int)(s->angle * 32768.0f / 3.14159256f);
    s->dist = s->dist * D_001D39B0[((a - 256) / 512) & 31];
}

/* A stick axis (0..255) as a step: -7..-1, 0 in the dead zone, 1..7. */
int func_001061E8(int v)
{
    if (v >= D_001D3A30 && v < D_001D3A34) {
        return 0;
    }
    if (v < D_001D3A30) {
        return v * 7 / D_001D3A30 - 7;
    }
    return (v - D_001D3A34) * 7 / D_001D3A30 + 1;
}

/* Button repeat: after 15 frames held, every 4th frame. */
void func_00106268(PadState *p)
{
    int i;
    unsigned short bit;

    p->rep = 0;
    for (bit = 1, i = 0; i < 16; i++, bit <<= 1) {
        p->rep |= p->trig & bit;
        if ((p->held & bit) && (p->old & bit)) {
            if (p->press[i] < 15) {
                p->press[i]++;
            } else if (p->level[i] < 3) {
                p->level[i]++;
            } else {
                p->level[i] = 0;
                p->rep |= p->held & bit;
            }
        } else {
            p->press[i] = 0;
            p->level[i] = 0;
        }
    }
}

/* Sticks as buttons on both ports: bit 1 left stick as the d-pad, 2 right stick as the
 * shapes, 4 left stick as the shapes, 8 right stick as the d-pad. */
void func_00106330(int mode)
{
    int i;

    for (i = 0; i < PAD_MAX; i++) {
        if (mode & 1) D_00215BC0[i].cfg |= 1; else D_00215BC0[i].cfg &= ~1;
        if (mode & 2) D_00215BC0[i].cfg |= 2; else D_00215BC0[i].cfg &= ~2;
        if (mode & 4) D_00215BC0[i].cfg |= 4; else D_00215BC0[i].cfg &= ~4;
        if (mode & 8) D_00215BC0[i].cfg |= 8; else D_00215BC0[i].cfg &= ~8;
    }
}

short func_001063E8(void)
{
    return D_00215BC0[0].cfg;
}

void func_001063F8(short cfg)
{
    D_00215BC0[0].cfg = cfg;
}

int func_00106408(void)
{
    return D_00215BC0[0].state;
}

int func_00106418(void)
{
    return func_00194B90(D_00215BC0[0].port, D_00215BC0[0].slot);
}

/* Set an actuator: 0 the small motor (0 or 1), 1 the large one (0..255). */
void PadActSet(int padno, int actno, int data)
{
#line 741
    HH_ASSERTMSG(padno < PAD_MAX, ("無効なPAD番号%dを指定しました。", padno));
    HH_ASSERTMSG(actno < 2, ("無効なアクチェータ番号%dを指定しました。", actno));
    HH_ASSERTMSG((actno != 0 || data < 2), ("アクチェータ%dに無効なデータ%dを指定しました。", actno, data));
    HH_ASSERTMSG((actno != 1 || data < 256), ("アクチェータ%dに無効なデータ%dを指定しました。", actno, data));
    D_00215BC0[padno].act[actno] = data;
    D_00215BC0[padno].actreq = 1;
}
