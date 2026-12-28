#include "common.h"
#include "hahig/hhobject.h"
#include "prog.h"
#include "desktop_pointer.h"

/* The staff roll: lines of one or two text sprites, some underlined, scroll up over a 3D scene. */

#define SCREEN_H 448
#define ROLL_FRAMES 8640.0f                     /* 144 seconds */
#define STAFF_MAX 64

/* Where a line's sprites go: a single one ends left of the centre or is centred; a pair leaves a gap. */
enum { LEFT, LEFT_WIDE, LEFT_FIXED, PAIR, PAIR_WIDE };

typedef struct StaffLine {
    unsigned int flags;
    short left, right;                          /* text sprites, -1 none */
} StaffLine;

#define LINE(align, height, rule, left, right) {(align) << 1 | (height) << 4 | (rule) << 20, left, right}
#define LINE_END {1 | PAIR << 1 | 1 << 4, -1, -1}
#define LINE_IS_END(l) ((l)->flags & 1)
#define LINE_ALIGN(l) ((l)->flags >> 1 & 7)
#define LINE_HEIGHT(l) ((l)->flags >> 4 & 0xFFFF)   /* dots to the next line */
#define LINE_RULE(l) ((l)->flags >> 20 & 1)         /* a rule under the text */

typedef struct Staff {
    int done;                                   /* +0x000 */
    int har;                                    /* +0x004 */
    int sheet[18];                              /* +0x008 staffNN.zpt, from 1 */
    int spr[STAFF_MAX];                         /* +0x050 ring of sprites on screen */
    int line[STAFF_MAX][2];                     /* +0x150 their lines (debug primitives) */
    int line_x[STAFF_MAX];                      /* +0x350 */
    float y[STAFF_MAX];                         /* +0x450 */
    int cur;                                    /* +0x550 next ring entry */
    float speed;                                /* +0x554 dots a frame */
    float wait;                                 /* +0x558 dots to the next line */
    StaffLine *next;                            /* +0x55C */
} Staff;

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern void func_001051D0(const char *file, int line, const char *expr);
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern int func_001509E0(const char *name);                     /* open an archive */
extern void func_00150A50(int har);
extern void func_00110D80(int no, int loop);                    /* stream */
extern void func_00110E90(void);
extern void func_00146130(int i);                               /* debug primitive free */
extern void func_00146260(int i, float x, float y);
extern void func_0014B628(int no, float y);
extern int func_0014B9D8(int no);                               /* width */
extern int func_0014BA18(int no);                               /* height */
extern void func_0014BB08(int no, float sx, float sy);
extern int func_0014BF30(const char *name);                     /* sprite sheet */
extern void func_0014BF50(int no);
extern void func_0014BF98(int no, int blend);
extern void viewer_open(const char *name, int id);
extern void viewer_close(void);
extern void viewer_ambient_set(float r, float g, float b);
#ifdef EVA2_DESKTOP
extern void desktop_backdrop_open(const char *name);            /* makes it wide enough */
extern void desktop_backdrop_close(void);
#endif

void func_ending_01F002B8(void);
void func_ending_01F00418(void);
void func_ending_01F00570(int i);
void func_ending_01F00988(void);
void func_ending_01F00B28(StaffLine *l);
int func_ending_01F00EA8(void);

StaffLine D_ending_01F01B00[] = {
    LINE(PAIR, 32, 0, 1, -1),
    LINE(PAIR, 32, 0, 153, -1),
    LINE(PAIR, 440, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 120, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 2, -1),
    LINE(PAIR, 32, 0, 3, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 121, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 48, 0, 5, 6),
    LINE(LEFT, 16, 0, 7, -1),
    LINE(LEFT_FIXED, 16, 0, 8, -1),
    LINE(LEFT, 48, 0, 12, -1),
    LINE(PAIR, 48, 0, 9, 11),
    LINE(PAIR, 48, 0, 13, 14),
    LINE(PAIR, 48, 0, 15, 16),
    LINE(PAIR, 48, 0, 17, 4),
    LINE(PAIR, 48, 0, 18, 25),
    LINE(LEFT, 16, 0, 20, -1),
    LINE(LEFT_FIXED, 16, 0, 31, -1),
    LINE(LEFT, 48, 0, 22, -1),
    LINE(PAIR, 48, 0, 24, 19),
    LINE(PAIR, 48, 0, 26, 27),
    LINE(LEFT, 16, 0, 28, -1),
    LINE(LEFT_FIXED, 16, 0, 29, -1),
    LINE(LEFT, 48, 0, 30, -1),
    LINE(PAIR, 48, 0, 32, 40),
    LINE(PAIR, 48, 0, 35, 36),
    LINE(PAIR, 48, 0, 37, 38),
    LINE(PAIR, 48, 0, 39, 33),
    LINE(PAIR, 48, 0, 41, 23),
    LINE(PAIR, 48, 0, 42, 43),
    LINE(PAIR, 48, 0, 44, 45),
    LINE(PAIR, 48, 0, 47, 48),
    LINE(PAIR, 48, 0, 49, 50),
    LINE(PAIR, 48, 0, 51, 52),
    LINE(PAIR, 48, 0, 53, 54),
    LINE(PAIR, 440, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 122, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 128, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 148, -1),
    LINE(PAIR, 32, 0, 57, -1),
    LINE(PAIR, 32, 0, 63, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 66, -1),
    LINE(PAIR, 32, 0, 58, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 126, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 65, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 123, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 68, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 130, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 69, -1),
    LINE(PAIR, 32, 0, 70, -1),
    LINE(PAIR, 32, 0, 71, -1),
    LINE(PAIR, 32, 0, 72, -1),
    LINE(PAIR, 32, 0, 73, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 127, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 74, -1),
    LINE(PAIR, 32, 0, 75, -1),
    LINE(PAIR, 32, 0, 76, -1),
    LINE(PAIR, 32, 0, 77, -1),
    LINE(PAIR, 32, 0, 78, -1),
    LINE(PAIR, 32, 0, 79, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 129, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR_WIDE, 32, 0, 81, 82),
    LINE(PAIR_WIDE, 32, 0, 83, 84),
    LINE(PAIR_WIDE, 32, 0, 85, 86),
    LINE(PAIR_WIDE, 32, 0, 87, 88),
    LINE(PAIR_WIDE, 32, 0, 89, 90),
    LINE(PAIR_WIDE, 32, 0, 95, 91),
    LINE(PAIR_WIDE, 32, 0, 94, 96),
    LINE(LEFT_WIDE, 32, 0, 97, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 131, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 98, -1),
    LINE(PAIR, 32, 0, 99, -1),
    LINE(PAIR, 32, 0, 100, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 132, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 92, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 133, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 101, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 137, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 139, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 104, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 138, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 105, -1),
    LINE(PAIR, 32, 0, 106, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 141, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 107, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 142, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 108, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 144, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 109, -1),
    LINE(PAIR, 440, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 145, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 110, -1),
    LINE(PAIR, 32, 0, 111, -1),
    LINE(PAIR, 32, 0, 112, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 143, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 113, -1),
    LINE(PAIR, 32, 0, 115, -1),
    LINE(PAIR, 32, 0, 117, -1),
    LINE(PAIR, 32, 0, 116, -1),
    LINE(PAIR, 32, 0, 118, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 124, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 59, -1),
    LINE(PAIR, 32, 0, 60, -1),
    LINE(PAIR, 32, 0, 146, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 157, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 158, -1),
    LINE(PAIR, 32, 0, 159, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 151, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 64, -1),
    LINE(PAIR, 440, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 150, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 56, -1),
    LINE(PAIR, 440, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 140, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 2, -1),
    LINE(PAIR, 32, 0, 3, -1),
    LINE(PAIR, 440, 0, -1, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 1, 134, -1),
    LINE(PAIR, 16, 0, -1, -1),
    LINE(PAIR, 32, 0, 119, -1),
    LINE(PAIR, 440, 0, -1, -1),
    LINE(PAIR, 32, 0, 149, -1),
    LINE(PAIR, 32, 0, 161, -1),
    LINE(PAIR, 32, 0, 152, -1),
    LINE(PAIR, 48, 0, -1, -1),
    LINE_END,
};

Staff *staff = NULL;

/* The whole roll; the start button leaves it. */
void func_ending_01F001B0(void)
{
    int i;
#ifdef EVA2_DESKTOP
    extern unsigned short D_00215808;
    int held = 0;
#endif

    func_00169BB0(4);
    func_ending_01F002B8();
#ifdef EVA2_DESKTOP
    desktop_backdrop_open("game/staff01.har");
#endif
    viewer_open("game/staff01.har", 0x266000);
    viewer_ambient_set(1.0f, 0.7f, 1.0f);
    func_00110D80(3, 0);
    func_00169BE0("edStaffRoll", 4, 48);
    for (i = 0; i < 8640; i++) {
        if (func_0012A358(0) & 0x800)
            goto end;
#ifdef EVA2_DESKTOP
        /* The key or the mouse button for back leaves it too, held for a second. */
        held = desktop_using() != USING_PAD && (D_00215808 & 0x40) ? held + 1 : 0;
        if (held == 60)
            goto end;
#endif
        func_ending_01F00988();
        hhTaskTrans();
    }
    for (i = 0; i < 120; i++) {
        if (func_0012A358(0) & 0x800)
            goto end;
        hhTaskTrans();
    }
end:
    func_00110E90();
    func_00169C48(4, 48);
    func_ending_01F00418();
    viewer_close();
#ifdef EVA2_DESKTOP
    desktop_backdrop_close();
#endif
    func_00169BC8(4);
}

void func_ending_01F002B8(void)
{
    char name[64];
    int i;

    if ((staff = func_0014A420(sizeof(Staff))) == NULL)
        func_001051D0("staff.c", 415, "starffroll!=NULL");
    staff->har = func_001509E0("game/staff.har");
    for (i = 1; i < 18; i++) {
        func_001BE248(name, "staff%02d.zpt", i);
        staff->sheet[i] = func_0014BF30(name);
    }
    for (i = 0; i < STAFF_MAX; i++) {
        staff->y[i] = SCREEN_H + 8;
        staff->spr[i] = -1;
        staff->line[i][0] = -1;
        staff->line[i][1] = -1;
    }
    staff->cur = 0;
    staff->speed = func_ending_01F00EA8() / ROLL_FRAMES;
    staff->wait = 0.0f;
    staff->done = 0;
    staff->next = D_ending_01F01B00;
    func_001433A8("staff roll speed %6.4f\n", staff->speed);
}

void func_ending_01F00418(void)
{
    int i;

    for (i = 0; i < STAFF_MAX; i++)
        if (staff->spr[i] != -1)
            func_ending_01F00570(i);
    for (i = 1; i < 18; i++)
        func_0014BF50(staff->sheet[i]);
    func_00150A50(staff->har);
    func_0014A530(staff);
}

/* Take the next ring entry. */
int func_ending_01F004C8(void)
{
    int i = staff->cur;

    if (staff->spr[i] != -1) {
        func_001433A8("リングバッファを超えました");
        func_ending_01F00570(i);
    }
    staff->y[i] = SCREEN_H + 8;
    staff->cur = (staff->cur + 1) % STAFF_MAX;
    return i;
}

void func_ending_01F00570(int i)
{
    int no;

    func_0014BCF8(staff->spr[i]);
    staff->spr[i] = -1;
    no = staff->line[i][0];
    if (no != -1) {
        func_00146130(no);
        staff->line[i][0] = -1;
    }
    no = staff->line[i][1];
    if (no != -1) {
        func_00146130(no);
        staff->line[i][1] = -1;
    }
}

/* Text sprite no, below the screen; the sheets hold consecutive numbers. */
int func_ending_01F00638(int no)
{
    if (no >= 162)
        return -1;
    if (no >= 160)
        return func_0014BB88(staff->sheet[17], no - 160, 0x4000, SCREEN_H + 64, 72);
    if (no >= 156)
        return func_0014BB88(staff->sheet[16], no - 156, 0x4000, SCREEN_H + 64, 72);
    if (no >= 154)
        return func_0014BB88(staff->sheet[15], no - 154, 0x4000, SCREEN_H + 64, 72);
    if (no >= 147)
        return func_0014BB88(staff->sheet[14], no - 147, 0x4000, SCREEN_H + 64, 72);
    if (no >= 136)
        return func_0014BB88(staff->sheet[13], no - 136, 0x4000, SCREEN_H + 64, 72);
    if (no >= 125)
        return func_0014BB88(staff->sheet[12], no - 125, 0x4000, SCREEN_H + 64, 72);
    if (no >= 114)
        return func_0014BB88(staff->sheet[11], no - 114, 0x4000, SCREEN_H + 64, 72);
    if (no >= 103)
        return func_0014BB88(staff->sheet[10], no - 103, 0x4000, SCREEN_H + 64, 72);
    if (no >= 93)
        return func_0014BB88(staff->sheet[9], no - 93, 0x4000, SCREEN_H + 64, 72);
    if (no >= 80)
        return func_0014BB88(staff->sheet[8], no - 80, 0x4000, SCREEN_H + 64, 72);
    if (no >= 67)
        return func_0014BB88(staff->sheet[7], no - 67, 0x4000, SCREEN_H + 64, 72);
    if (no >= 55)
        return func_0014BB88(staff->sheet[6], no - 55, 0x4000, SCREEN_H + 64, 72);
    if (no >= 46)
        return func_0014BB88(staff->sheet[5], no - 46, 0x4000, SCREEN_H + 64, 72);
    if (no >= 34)
        return func_0014BB88(staff->sheet[4], no - 34, 0x4000, SCREEN_H + 64, 72);
    if (no >= 21)
        return func_0014BB88(staff->sheet[3], no - 21, 0x4000, SCREEN_H + 64, 72);
    if (no >= 10)
        return func_0014BB88(staff->sheet[2], no - 10, 0x4000, SCREEN_H + 64, 72);
    if (no >= 0)
        return func_0014BB88(staff->sheet[1], no, 0x4000, SCREEN_H + 64, 72);
    return -1;
}

void func_ending_01F00988(void)
{
    int i, no;
    float y;

    if (staff->done)
        return;
    if (staff->wait <= 0.0f)
        func_ending_01F00B28(staff->next++);
    for (i = 0; i < STAFF_MAX; i++) {
        if (staff->spr[i] == -1)
            continue;
        y = staff->y[i] - staff->speed;
        staff->y[i] = y;
        if (-func_0014BA18(staff->spr[i]) >= (int)y) {
            func_ending_01F00570(i);
        } else {
            func_0014B628(staff->spr[i], y);
            no = staff->line[i][0];
            if (no != -1)
                func_00146260(no, staff->line_x[i], y + 32.0f);
            no = staff->line[i][1];
            if (no != -1)
                func_00146260(no, 256.0f, y + 32.0f);
        }
    }
    staff->wait -= staff->speed;
}

/* Put the next line below the screen. */
void func_ending_01F00B28(StaffLine *l)
{
    int x = 0x4000;
    int wl = 0;
    int wr = 0;
    int il = -1, ir = -1;
    int no, len;

    if (LINE_IS_END(l))
        staff->done = 1;
    if (l->left != -1) {
        il = func_ending_01F004C8();
        no = func_ending_01F00638(l->left);
        staff->spr[il] = no;
        if (no != -1) {
            func_0014B410(no);
            func_0014BF98(no, 2);
            wl = func_0014B9D8(no);
            switch (LINE_ALIGN(l)) {
            case LEFT:
                x = 256 - wl;
                break;
            case LEFT_WIDE:
                x = 240 - wl;
                break;
            case LEFT_FIXED:
                x = 248;
                break;
            case PAIR:
                x = l->right == -1 ? 0x4000 : 256 - wl;
                break;
            case PAIR_WIDE:
                x = l->right == -1 ? 0x4000 : 240 - wl;
                break;
            }
            func_0014B4A0(no, x);
        }
    }
    if (l->right != -1) {
        ir = func_ending_01F004C8();
        no = func_ending_01F00638(l->right);
        staff->spr[ir] = no;
        if (no != -1) {
            func_0014B410(no);
            func_0014BF98(no, 2);
            wr = func_0014B9D8(no);
            func_0014B4A0(no, LINE_ALIGN(l) == PAIR_WIDE ? 272 : 248);
        }
    }
    if (LINE_RULE(l)) {
        len = 0;
        switch (LINE_ALIGN(l)) {
        case LEFT:
            len = wl + 32;
            break;
        case LEFT_WIDE:
            len = wl + 48;
            break;
        case LEFT_FIXED:
            len = wl + 32;
            break;
        case PAIR:
            if (l->right != -1)
                len = (wl < wr ? wr : wl) + 32;
            else
                len = wl / 2 + 32;
            break;
        case PAIR_WIDE:
            if (l->right != -1)
                len = (wl < wr ? wr : wl) + 48;
            else
                len = wl / 2 + 32;
            break;
        }
        if (len > 0) {
            int i = func_ending_01F004C8();

            no = func_ending_01F00638(155);
            staff->spr[i] = no;
            if (no != -1) {
                func_0014B410(no);
                func_0014BF98(no, 2);
                func_0014BB08(no, len * 2.0f / func_0014B9D8(no), 1.0f);
                staff->y[i] += 24.0f;
                func_0014B4A0(no, 256 - len);
            }
        }
    }
    staff->wait += LINE_HEIGHT(l);
}

/* Height of the roll. */
int func_ending_01F00EA8(void)
{
    StaffLine *l = D_ending_01F01B00;
    int total = 0;

    do {
        total += LINE_HEIGHT(l);
    } while (!LINE_IS_END(l++));
    func_001433A8("total=%ddot\n", total);
    return total;
}
