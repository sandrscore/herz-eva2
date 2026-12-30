#include "common.h"
#include "hahig/hhobject.h"
#include "prog.h"
#ifdef EVA2_DESKTOP
#include "desktop_notice.h"
#endif

/* Ending mode (PROG/ENDING.BIN): plays the chosen ending's event, then the staff roll, and offers to
 * save the cleared game. */

#define GM_NO_SIBCALL(v) { void *no_sibcall_ = &(v); }

/* The chosen ending (src/ending.c). */
typedef struct GmEnding {
    int kind;                       /* +0x0 */
    int on;                         /* +0x4 */
    int bgm;                        /* +0x8 */
    int sub;                        /* +0xC */
} GmEnding;

typedef struct Event {
    int type;                       /* +0x00 */
    int id;                         /* +0x04 */
    int unk8;
    void *msg;                      /* +0x0C */
    int sub;                        /* +0x10 */
    int unk14;
    int bgm;                        /* +0x18 */
    int unk1C[22];
} Event;

typedef struct EvRes {
    int v[7];
} EvRes;

extern GmEnding D_0038DAB8;

extern void func_0011A0D0(int v);
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_0015C928(void);                                 /* game mode */
extern int func_00165630(int i);
extern void func_00169D78(void);
extern int func_0016FDE8(Event *ev, EvRes *res);                /* run an event */
extern void func_0017F630(void);                                /* save the cleared game */
extern int func_0017F688(void);                                 /* kind of the loaded save */

void func_ending_01F00050(GmEnding *e);
#ifdef EVA2_DESKTOP
int func_ending_01F00100(int kind);
#endif
void func_ending_01F00160(GmEnding *e);
extern void func_ending_01F001B0(void);                         /* staff roll */

int func_ending_01F00000(void)
{
    GmEnding *e = &D_0038DAB8;

    func_0011A0D0(2);
    func_ending_01F00050(e);
#ifdef EVA2_DESKTOP
    notice_ending(e->kind, func_ending_01F00100(e->kind));
#endif
    func_ending_01F001B0();
    func_ending_01F00160(e);
    func_00169D78();
    return 1;
}

void func_ending_01F00050(GmEnding *e)
{
    Event ev;
    char msg[0x4C];
    EvRes res;
    int kind = e->kind;

    if (kind != 0 && kind < 5) {
        func_001BD148(&ev, 0, sizeof(ev));
        func_001BD148(msg, 0, sizeof(msg));
        func_001BD148(&res, 0, sizeof(res));
        ev.msg = msg;
        ev.id = kind;
        ev.type = 8;
        ev.bgm = e->bgm;
        ev.sub = e->sub;
        func_0016FDE8(&ev, &res);
    }
}

/* Does this ending count as clearing the game? */
int func_ending_01F00100(int kind)
{
    if (func_0015C928() == 1) {
        if (func_00165630(10))
            return 1;
    } else if (kind >= 2) {
        return 1;
    }
    return 0;
}

void func_ending_01F00160(GmEnding *e)
{
    if (func_0017F688() != 3 && func_ending_01F00100(e->kind))
        func_0017F630();
}
