/* The character viewer's motion sequence: a list of (blend frames, motion, repeats) entries
 * that the model's motion-end note plays in a loop, and the debug menus that edit it. */
#include "common.h"
#include "game/viewer.h"

#ifdef NON_MATCHING
#define SEQ_FORMAT "%3dv→%2d×%2d"
#else
extern const char D_00212340[];
#define SEQ_FORMAT D_00212340
#endif

/* An entry editor's number-input callback argument. */
typedef struct SeqArg {
    int *field;                     /* the entry field being edited */
    int win;                        /* the entry's info window */
    ViewSeq *seq;
} SeqArg;

extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern int func_0014C5D0(int x, int y, int cols, int rows, int prio); /* window create */
extern void func_0014C610(int win);                             /* window delete */
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern void func_0014C760(int win);                             /* window clear */
extern int func_0014DAB0(int x, int y, int cols, int rows, int color); /* menu create */
extern void func_0014DC50(int menu);                            /* menu delete */
extern void func_0014DD50(int menu, const char *fmt, ...);      /* menu item add (printf) */
extern int func_0014DDF8(int menu, int start);                  /* menu run: item or < 0 */
extern void func_0014E300(int menu, int v);
extern void func_0014E3C0(int menu);                            /* menu clear */
/* Number input: x, y, value, min, max, prio, change callback and its argument. */
extern int func_0014F9D8(int x, int y, int value, int min, int max, int prio, void (*func)(int, void *), void *arg);
extern void func_001229B8(HHObject *self, int mask, int f);
extern void func_00127490(HHObject *self, int id);              /* motion set */
extern void func_00127648(HHObject *self);                      /* motion play */
extern void func_00127828(HHObject *self, float speed);         /* motion speed */
extern int hhObjectMotionLoadByIDWithIP(HHObject *self, int id, int frames);
extern void func_00186480(HHObject *self, Viewer *c, int mask, void *arg); /* key note */

void func_00189510(ViewSeq *seq, Viewer *c);
void func_00189610(int value, SeqArg *a);
void func_00189650(HHObject *self, Viewer *c, int mask, void *arg);
void func_001897F8(Viewer *c);

/* Installs a note callback on an object, warning when it replaces one. */
static inline void view_note_set(HHObject *obj, void *func, void *param, int mask)
{
    obj->userparam = param;
    eva2_event_callback_warn(obj->note_func);
    obj->note_func = func;
    obj->notemask |= mask;
}

/* Starts the sequence player on the viewer's model. */
void func_001892A0(Viewer *c)
{
    HHObject *obj;

    c->i34 = 0;
    obj = c->model;
    c->i38 = 0;
    c->i3C = 0;
    view_note_set(obj, func_00189650, c, 9);
}

/* Unused debug stub. */
void func_00189308(void) {
}

#ifdef NON_MATCHING /* The compiler hoists the sequence count address out of the menu loop. */
/* The sequence menu: clear, add, delete, play, then one line per entry to edit it. */
void func_00189310(Viewer *c)
{
    int menu, sel, i;
    ViewSeq *seq;

    c->i30 = 1;
    c->i38 = 0;
    c->i3C = 0;
    sel = 0;
    for (;;) {
        menu = func_0014DAB0(20, 20, 6, c->i34 + 4, -1);
        func_0014E300(menu, 10);
        func_0014E3C0(menu);
        func_0014DD50(menu, "●クリア");
        func_0014DD50(menu, "●追加");
        func_0014DD50(menu, "●削除");
        func_0014DD50(menu, "●実行");
        for (i = 0; i < c->i34; i++) {
            seq = &c->seq[i];
            func_0014DD50(menu, SEQ_FORMAT, seq->rate, seq->i4, seq->i8);
        }
        sel = func_0014DDF8(menu, sel);
        func_0014DC50(menu);
        if (sel < 0)
            return;
        switch (sel) {
        case 0:
            c->i34 = 0;
            break;
        case 1:
            seq = &c->seq[c->i34++];
            seq->i4 = 0;
            seq->rate = 0;
            seq->i8 = 1;
            func_00189510(seq, c);
            break;
        case 2:
            func_001897F8(c);
            break;
        case 3:
            return;
        default:
            func_00189510(&c->seq[sel - 4], c);
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_212260", func_00189310);
INCLUDE_RODATA("asm/nonmatchings/unk_212260", D_00212340);
#endif

/* Edits one entry: blend frames, motion number and repeat count. */
void func_00189510(ViewSeq *seq, Viewer *c)
{
    SeqArg a;

    a.seq = seq;
    a.win = func_0014C5D0(20, 20, 7, 3, -1);
    a.field = &seq->i4;
    func_00189610(seq->i4, &a);
    a.field = &seq->i4;
    func_0014F9D8(200, 50, seq->i4, 0, c->motionCount - 1, 5, (void *)func_00189610, &a);
    a.field = &seq->rate;
    func_0014F9D8(200, 20, seq->rate, 0, 999, 5, (void *)func_00189610, &a);
    a.field = &seq->i8;
    func_0014F9D8(200, 80, seq->i8, 1, 99, 5, (void *)func_00189610, &a);
    func_0014C610(a.win);
}

/* Number input callback: store the value and redraw the entry's window. */
void func_00189610(int value, SeqArg *a)
{
    *a->field = value;
    func_0014C6B0(a->win, "%l補間時間 v:%3d\nモーション:%3d\nくりかえし:%3d", a->seq->rate,
                  a->seq->i4, a->seq->i8);
}

/* The model's note callback: on motion end (1) play the next entry, or loop the motion. */
void func_00189650(HHObject *self, Viewer *c, int mask, void *arg)
{
    ViewSeq *seq;
    int id;

    if (mask == 8) {
        func_00186480(self, c, mask, arg);
        return;
    }
    if (mask != 1)
        return;
    if (c->i30 == 0) {
        func_001229B8(c->model, 8, 0);
        func_00127648(c->model);
        func_00127828(c->model, c->speed[c->motionNo]);
        return;
    }
    if (c->i34 == 0) {
        func_001229B8(c->model, 8, 0);
        func_00127648(c->model);
        return;
    }
    if (c->i3C <= 0) {
        if (++c->i38 >= c->i34)
            c->i38 = 0;
        seq = &c->seq[c->i38];
        c->i3C = seq->i8;
        c->motionNo = seq->i4;
        id = c->motion[seq->i4] & 0xFFFFFF;
        if (seq->rate <= 0)
            func_00127490(c->model, id);
        else
            hhObjectMotionLoadByIDWithIP(c->model, id, seq->rate);
    } else {
        seq = &c->seq[c->i38];
        func_00127490(c->model, c->motion[seq->i4] & 0xFFFFFF);
    }
    c->i3C--;
}

/* Deletes entries picked from a menu until none is picked or the list is empty. */
void func_001897F8(Viewer *c)
{
    int menu, sel, i;
    ViewSeq *seq;

    if (c->i34 <= 0)
        return;
    sel = 0;
    for (;;) {
        menu = func_0014DAB0(20, 20, 6, c->i34, -1);
        func_0014E300(menu, 10);
        func_0014E3C0(menu);
        for (i = 0; i < c->i34; i++) {
            seq = &c->seq[i];
            func_0014DD50(menu, SEQ_FORMAT, seq->rate, seq->i4, seq->i8);
        }
        sel = func_0014DDF8(menu, sel);
        func_0014DC50(menu);
        if (sel < 0)
            return;
        for (i = sel; i < c->i34; i++)
            c->seq[i] = c->seq[i + 1];
        if (--c->i34 <= 0)
            return;
        if (sel >= c->i34)
            sel = c->i34 - 1;
    }
}
