#include "common.h"
#include "fmmap.h"
#include "fvmenu.h"

/* The two notices that name what the people in view are doing. */
struct NoticeLayout {
    int start, end, y, kind, dx, dy, indent;
};

extern struct {
    MenuNotice notice[2];
    HHObject *object;
    int enabled;
} D_free_01FE9E08;
extern void (*D_free_01F8E508[])(MenuNotice *);
extern struct NoticeLayout D_free_01F8E4D0[2];
extern void (*D_free_01F8E520[])(MenuNotice *, struct NoticeLayout *);
extern int D_free_01FE9E3C;

void func_free_01F754C8(void)
{
    int i;
    D_free_01FE9E08.enabled = 0;
    for (i = 0; i < 2; i++) {
        MenuNotice *notice = &D_free_01FE9E08.notice[i];
        notice->id = 0;
        notice->state = 1;
        notice->frame = 0;
        notice->window = -1;
        notice->sprite = -1;
        notice->last_im = -1;
    }
    D_free_01FE9E08.object = func_001171F8(func_free_01F755F0, NULL, NULL);
}

void func_free_01F75540(void)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (D_free_01FE9E08.notice[i].window >= 0)
            func_0014C610(D_free_01FE9E08.notice[i].window);
        if (D_free_01FE9E08.notice[i].sprite >= 0)
            func_0014B988(D_free_01FE9E08.notice[i].sprite);
    }
    if (D_free_01FE9E08.object) {
        func_001172A0(D_free_01FE9E08.object);
        D_free_01FE9E08.object = NULL;
    }
}

void func_free_01F755D0(int enabled)
{
    D_free_01FE9E3C = enabled;
}

int func_free_01F755E0(void)
{
    return D_free_01FE9E3C;
}

static inline void update_notices(void)
{
    int i;
    for (i = 0; i < 2; i++) {
        void (*update)(MenuNotice *) = D_free_01F8E508[D_free_01FE9E08.notice[i].state];
        if (update)
            update(&D_free_01FE9E08.notice[i]);
    }
    func_free_01F758F0();
    func_free_01F75AC8();
}

void func_free_01F755F0(HHObject *self, void *work)
{
    update_notices();
    return;
}

void func_free_01F75688(MenuNotice *notice)
{
    int id, i;
    for (id = 1; id <= 16; id++) {
        if (!func_free_01F75C90(func_00159D20(), id))
            continue;
        for (i = 0; i < 2; i++)
            if (id == D_free_01FE9E08.notice[i].id)
                break;
        if (i >= 2) {
            notice->state = 2;
            notice->id = id;
            notice->frame = 0;
            notice->sprite = func_0014B898(func_00161788(id), 0, 0, 64);
            notice->window = func_0014C5F8(0, 0, 17, 1, 3, 65);
            notice->last_im = -1;
            func_0014B410(notice->sprite);
            func_0014CC58(notice->window, 0);
            return;
        }
    }
}

void func_free_01F757C0(MenuNotice *notice)
{
    if (func_free_01F75C90(func_00159D20(), notice->id)) {
        if (++notice->frame >= 12) {
            notice->frame = 12;
            notice->state = 3;
        }
    } else {
        notice->state = 4;
    }
}

void func_free_01F75828(MenuNotice *notice)
{
    if (!func_free_01F75C90(func_00159D20(), notice->id)) {
        notice->frame = 12;
        notice->state = 4;
    }
}

void func_free_01F75870(MenuNotice *notice)
{
    if (func_free_01F75C90(func_00159D20(), notice->id)) {
        notice->state = 2;
        return;
    }
    notice->frame -= 2;
    if (notice->frame <= 0) {
        func_0014C610(notice->window);
        func_0014B988(notice->sprite);
        notice->id = 0;
        notice->state = 1;
        notice->frame = 0;
        notice->window = -1;
        notice->sprite = -1;
    }
}

void func_free_01F758F0(void)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (D_free_01FE9E08.notice[i].state != 1) {
            void (*draw)(MenuNotice *, struct NoticeLayout *) = D_free_01F8E520[D_free_01F8E4D0[i].kind];
            if (draw)
                draw(&D_free_01FE9E08.notice[i], &D_free_01F8E4D0[i]);
        }
    }
}

#ifdef NON_MATCHING /* Register allocation and scheduling differ. */
static inline void position_notice(MenuNotice *notice, struct NoticeLayout *layout)
{
    int duration = 12;
    int frame = notice->state == 4 ? duration : notice->frame;
    int alpha = (notice->frame << 7) / duration;
    int x = (layout->end * frame + layout->start * (duration - frame)) / duration;

    if (alpha < 0)
        alpha = 0;
    func_0014C2F0(notice->window, x, layout->y);
    func_0014CC58(notice->window, alpha);
    func_0014B5A0(notice->sprite, x + layout->dx, layout->y + layout->dy);
    func_0014B6C8(notice->sprite, (notice->frame << 7) / duration);
}

void func_free_01F759C8(MenuNotice *notice, struct NoticeLayout *layout)
{
    position_notice(notice, layout);
    return;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvnotice", func_free_01F759C8);
#endif

extern struct { int window; char rest[20]; } D_free_01FE9E14[];

#ifdef NON_MATCHING /* The loop initializes and advances the notice and layout pointers in a different order. */
void func_free_01F75AC8(void)
{
    int i;
    MenuNotice *notice = D_free_01FE9E08.notice;
    char text[48], idle[48];
    for (i = 0; i < 2; i++, notice++) {
        int im, target;
        if (notice->state == 1 || !notice->id)
            continue;
        im = fcAIStateLastIMGet(notice->id);
        target = fcAIStateLastTargetGet(notice->id);
        if (im != notice->last_im) {
            int indent, j;
            text[0] = 0;
            switch (im) {
            case 223:
                break;
            case 1:
                func_free_01F75E28(notice->id, text);
                break;
            default:
                func_free_01F3AC30(im, target, text);
                break;
            }
            text[24] = 0;
            switch (im) {
            case -1: case 0: case 1:
                func_free_01F3AC30(1, 0, idle);
                if (!func_001BE594(text, idle))
                    continue;
            }
            indent = (24 - (int)func_001BE7EC(text)) / 2;
            if (indent < 0)
                indent = 0;
            indent += D_free_01F8E4D0[i].indent;
            func_0014C760(notice->window);
            for (j = 0; j < indent; j++)
                func_0014C6B0(D_free_01FE9E14[i].window, " ");
            func_0014C6B0(notice->window, text);
        }
        notice->last_im = im;
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvnotice", func_free_01F75AC8);
#endif

int func_free_01F75C90(int cid, int other)
{
    Vec4 a, b, delta;
    int action;
    if (!D_free_01FE9E3C)
        return 0;
    if (cid == other)
        return 0;
    switch (fcAIStateActionGet(other)) {
    case -1: case 0:
        return 0;
    }
    switch (fcAIStateLastIMGet(other)) {
    case -1: case 0:
    case 223: case 224:
    case 0x397 ... 0x39D:
        return 0;
    case 1:
        action = fcAIStateActionGet(other);
        if (action != 0x240 && action != 0x25D)
            return 0;
        break;
    }
    if (!func_free_01F4F248(cid, other))
        return 0;
    fmCharaPosGet(cid, &a);
    fmCharaPosGet(other, &b);
    delta.x = a.x - b.x;
    delta.y = a.y - b.y;
    delta.z = a.z - b.z;
    if (sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) > 2.0f)
        return 0;
    return 1;
}

void func_free_01F75E28(int cid, char *buf)
{
    int action = fcAIStateActionGet(cid);
    if (action == 0x240 || action == 0x25D)
        __builtin_strcpy(buf, "来客の対応に向かっている");
    else
        buf[0] = 0;
}
