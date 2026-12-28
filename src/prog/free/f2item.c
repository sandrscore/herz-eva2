#include "common.h"
#include "fmmap.h"
#include "f2info.h"
#include "desktop_pointer.h"

extern struct {
    int cid, archive;
    union {
        struct {
            int sheet, list_frame, text_frame, use, discard, sash;
        };
        int sprites[6];
    };
    int list, text;
} D_free_01FE9F30;

#ifdef EVA2_DESKTOP
extern void func_0016C640(int n, void (*func)(int, void *), void *arg);
static void desktop_list(int sno, void *arg);
#endif

int func_free_01F77A08(int cid, int slot)
{
    if (func_00166838(cid, slot) == 11 && func_00168090(cid))
        return 0;
    return 1;
}

const char *func_free_01F77A50(int cid, int slot)
{
    int item = func_00166838(cid, slot);
    if (cid == 3 && item == 62)
        return "なんだか大切なものと感じた。";
    if (func_00168090(cid) && item == 11)
        return "未成年は飲酒禁止です。\nお酒は二十歳になってから。";
    return NULL;
}

void func_free_01F77AD0(int slot, void *arg)
{
    func_0016B770(D_free_01FE9F30.text);
    func_0016B7F0(D_free_01FE9F30.text, (const char *)func_00165CE8(D_free_01FE9F30.cid, slot));
}

void func_free_01F77B28(void)
{
    int count, i;
    D_free_01FE9F30.archive = func_001509E0("free/status.har");
    D_free_01FE9F30.sash = func_0014B898("sash18", 0, 0, 128);
    func_free_01F7A798(D_free_01FE9F30.sash, 1, 2, 48);
    func_free_01F7A7B8(52);
    D_free_01FE9F30.sheet = func_0014B898("stitem01", 0, 0, 48);
    D_free_01FE9F30.list_frame = func_0014BB88(D_free_01FE9F30.sheet, 2, 0, 0, 48);
    D_free_01FE9F30.text_frame = func_0014BB88(D_free_01FE9F30.sheet, 3, 0, 0, 48);
    D_free_01FE9F30.use = func_0014BB88(D_free_01FE9F30.sheet, 5, 400, 320, 48);
    D_free_01FE9F30.discard = func_0014BB88(D_free_01FE9F30.sheet, 6, 400, 350, 48);
    func_0014B410(D_free_01FE9F30.list_frame);
    func_0014B410(D_free_01FE9F30.text_frame);
    func_0014B410(D_free_01FE9F30.use);
    func_0014B410(D_free_01FE9F30.discard);
    func_0014B6C8(D_free_01FE9F30.use, 64);
    func_0014B6C8(D_free_01FE9F30.discard, 64);
    D_free_01FE9F30.text = func_0016B728(36, 320, 15, 3, D_free_01FE9F30.text_frame, 48);
    func_0016B7F0(D_free_01FE9F30.text, "アイテムがありません。");
    count = func_00165C68(D_free_01FE9F30.cid);
    D_free_01FE9F30.list = func_0016C340(36, 80, 10, 8, D_free_01FE9F30.list_frame, 48);
    if (count > 0) {
        for (i = 0; i < count; i++)
            func_0016C490(D_free_01FE9F30.list, (const char *)func_00165C88(D_free_01FE9F30.cid, i));
        func_0016C4D0(D_free_01FE9F30.list, func_free_01F77AD0, NULL);
#ifdef EVA2_DESKTOP
        func_0016C640(D_free_01FE9F30.list, desktop_list, NULL);
#endif
    }
    func_0016C780(D_free_01FE9F30.list);
}

void func_free_01F77D20(void)
{
    int count, i;
    func_0016C550(D_free_01FE9F30.list);
    count = func_00165C68(D_free_01FE9F30.cid);
    if (count == 0) {
        func_0016B770(D_free_01FE9F30.text);
        func_0016B7F0(D_free_01FE9F30.text, "アイテムがありません。");
        return;
    }
    for (i = 0; i < count; i++)
        func_0016C490(D_free_01FE9F30.list, (const char *)func_00165C88(D_free_01FE9F30.cid, i));
}

void func_free_01F77DD8(void)
{
    int i;
    func_0016C440(D_free_01FE9F30.list);
    func_0016B740(D_free_01FE9F30.text);
    func_0014B458(D_free_01FE9F30.list_frame);
    func_0014B458(D_free_01FE9F30.text_frame);
    func_0014B458(D_free_01FE9F30.use);
    func_0014B458(D_free_01FE9F30.discard);
    func_free_01F7A810(52);
    func_free_01F7A868();
    for (i = 0; i < 6; i++)
        func_0014B988(D_free_01FE9F30.sprites[i]);
    func_00150A50(D_free_01FE9F30.archive);
}

void func_free_01F77E80(void)
{
    int frame, duration = 8;
    for (frame = 1; frame <= duration; frame++) {
        int alpha = func_0014FAA0(0, 128, frame, duration);
        func_0016BC90(D_free_01FE9F30.text, alpha);
        func_0016C7C0(D_free_01FE9F30.list, alpha);
        func_0014B6C8(D_free_01FE9F30.use, alpha / 2);
        func_0014B6C8(D_free_01FE9F30.discard, alpha / 2);
        hhTaskTrans();
    }
    hhTaskTrans();
}

void func_free_01F77F38(void)
{
    int frame, duration = 8;
    for (frame = 1; frame <= duration; frame++) {
        int alpha = func_0014FAA0(128, 0, frame, duration);
        func_0016BC90(D_free_01FE9F30.text, alpha);
        func_0016C7C0(D_free_01FE9F30.list, alpha);
        func_0014B6C8(D_free_01FE9F30.use, alpha / 2);
        func_0014B6C8(D_free_01FE9F30.discard, alpha / 2);
        hhTaskTrans();
    }
    hhTaskTrans();
}

void func_free_01F77FF0(int slot)
{
    const char *name = (const char *)func_00165C88(D_free_01FE9F30.cid, slot);
    int win = func_0014C5D0(36, 320, 20, 3, -1);
    func_0014C6B0(win, "%sを捨てました。", name);
    func_0014C7A0(win);
    func_0014C610(win);
    func_free_01F3D988(D_free_01FE9F30.cid, slot);
}

int func_free_01F78088(int action, int slot)
{
    int win, item, answer;

    func_0016B930(D_free_01FE9F30.text);
    func_0014B458(D_free_01FE9F30.use);
    func_0014B458(D_free_01FE9F30.discard);
    win = func_0014C5D0(36, 320, 20, 3, -1);
    item = func_00166838(D_free_01FE9F30.cid, slot);
    if (action == 1) {
        if (func_001653B0(item, 8)) {
            func_0014C6B0(win, "%sを使いますか？", func_00165C88(D_free_01FE9F30.cid, slot));
            answer = func_0014C9F8(win, 0, 1);
        } else {
            func_0014C670(win, (const char *)func_00165DA8(D_free_01FE9F30.cid, slot));
            func_0014C7A0(win);
            answer = 1;
        }
    } else {
        func_0014C6B0(win, "%sを捨てます。\nよろしいですか？", func_00165C88(D_free_01FE9F30.cid, slot));
        answer = func_0014C9F8(win, 0, 1);
    }
    func_0014C610(win);
    if (action == 2 && answer == 0) {
        func_free_01F77FF0(slot);
        func_free_01F77D20();
    }
    func_0014B410(D_free_01FE9F30.use);
    func_0014B410(D_free_01FE9F30.discard);
    func_0016B8A0(D_free_01FE9F30.text);
    return answer;
}

void func_free_01F78210(int action)
{
    if (action == 0) {
        func_0014B6C8(D_free_01FE9F30.use, 64);
        func_0014B6C8(D_free_01FE9F30.discard, 64);
        func_0014B5A0(D_free_01FE9F30.use, 400, 320);
        func_0014B5A0(D_free_01FE9F30.discard, 400, 350);
    }
    if (action == 1) {
        func_0014B6C8(D_free_01FE9F30.use, 128);
        func_0014B6C8(D_free_01FE9F30.discard, 64);
        func_0014B5A0(D_free_01FE9F30.use, 386, 320);
        func_0014B5A0(D_free_01FE9F30.discard, 400, 350);
    }
    if (action == 2) {
        func_0014B6C8(D_free_01FE9F30.use, 64);
        func_0014B6C8(D_free_01FE9F30.discard, 128);
        func_0014B5A0(D_free_01FE9F30.use, 400, 320);
        func_0014B5A0(D_free_01FE9F30.discard, 386, 350);
    }
}

#ifdef EVA2_DESKTOP
extern void func_0014E508(int sno);     /* choose.c: the current line is chosen */

static int clicked;                     /* use or discard, while the list was still in use */

/* The button under the pointer, or 0. `press` as in desktop_hot. */
static int desktop_button(int action, int press, int *click)
{
    int i, no, hot, over = 0;

    for (i = 1; i <= 2; i++) {
        no = i == 1 ? D_free_01FE9F30.use : D_free_01FE9F30.discard;
        hot = desktop_hot(HOT_BUTTON, press, action == i ? 386 : 400, 290 + 30 * i, func_0014B9D8(no), func_0014BA18(no));
        if (hot)
            over = i;
        if (hot == 2)
            *click = i;
    }
    return over;
}

static void desktop_list(int sno, void *arg)
{
    clicked = 0;
    desktop_button(0, 0, &clicked);
    if (clicked)
        func_0014E508(sno);
}
#endif

int func_free_01F78320(int action, int slot)
{
#ifdef EVA2_DESKTOP
    int over, none;

    if (clicked) {
        action = clicked;
        clicked = 0;
        func_free_01F78210(action);
        func_0010FBB0(61);
        action = func_free_01F78088(action, slot) ? 0 : action;
        func_free_01F78210(0);
        return action;
    }
#endif
    while (1) {
        hhTaskTrans();
#ifdef EVA2_DESKTOP
        desktop_hot(HOT_LIST, 0x40, 30, 76, 230, 200);
        over = desktop_button(action, 0x20, &none);
        if (over != 0 && over != action) {
            action = over;
            func_0010FBB0(63);
        }
#endif
        if (D_00215814 & 0x1000) {
            func_0010FBB0(63);
            action = action == 1 ? 2 : 1;
        }
        if (D_00215814 & 0x4000) {
            func_0010FBB0(63);
            action = action == 1 ? 2 : 1;
        }
        if (D_00215804 & 0x43) {
            func_0010FBB0(79);
            action = 0;
            break;
        }
        if (D_00215804 & 0x2C) {
            func_0010FBB0(61);
            action = func_free_01F78088(action, slot) ? 0 : action;
            break;
        }
        func_free_01F78210(action);
    }
    func_free_01F78210(0);
    return action;
}

void func_free_01F78440(void)
{
    int slot = 0;
    while ((slot = func_0016C510(D_free_01FE9F30.list, slot)) >= 0) {
        int action = func_free_01F78320(1, slot);
        if (action == 1) {
            func_free_01F3D888(slot);
            break;
        }
        if (action == 2)
            slot = 0;
    }
}

void func_free_01F784B8(void)
{
    D_free_01FE9F30.cid = func_00159D20();
    func_001063F8(9);
    func_free_01F77B28();
    func_free_01F77E80();
    func_free_01F78440();
    func_free_01F77F38();
    func_free_01F77DD8();
    func_001063F8(0);
}

void func_free_01F78510(void)
{
    int slot = func_free_01F3D878();
    int item, win;
    const char *message;

    func_free_01F3D888(-1);
    if (slot < 0)
        return;
    item = func_00166838(D_free_01FE9F30.cid, slot);
    if (func_001653B0(item, 16)) {
        int topic = func_free_01F3D910(D_free_01FE9F30.cid, slot);
        win = func_0014C5D0(0x4000, 0x4000, 20, 3, -1);
        if (!topic) {
            func_0014C670(win, (const char *)func_00165350(item));
        } else {
            int level = func_00167140(D_free_01FE9F30.cid, topic);
            int last = level - 1;
            func_0014C6B0(win, "%sに関する情報が\n%sから%sにあがりました。", func_00169A08(topic), func_00169A38(last), func_00169A38(level));
        }
        func_0014C7A0(win);
        func_0014C610(win);
        return;
    }
    message = func_free_01F77A50(D_free_01FE9F30.cid, slot);
    if (!message)
        message = (const char *)func_00165DA8(D_free_01FE9F30.cid, slot);
    win = func_0014C5D0(0x4000, 0x4000, 20, 3, -1);
    func_0014CD10(win);
    func_0014C670(win, message);
    func_0014C7A0(win);
    func_0014C610(win);
    if (!func_free_01F77A08(D_free_01FE9F30.cid, slot))
        return;
    func_free_01F3D898(D_free_01FE9F30.cid, slot);
}
