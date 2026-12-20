#include "common.h"
#include "fmmap.h"

typedef struct StatusIcon {
    int sprite, x4, transition, value;
    short x, y;
} StatusIcon;

typedef struct StatusStep {
    int frame, duration, rank, level;
} StatusStep;

typedef struct StatusLayout {
    StatusStep step[6];
} StatusLayout;

extern struct {
    int task, state;
    short x, y;
    StatusIcon icons[6];
    StatusIcon *icon[6];
    StatusLayout layout[2];
} D_free_01FE9BF8;
extern int D_free_01F8E3E8[];


void func_free_01F72E58(void)
{
}

void func_free_01F72E60(void)
{
}

void func_free_01F72E68(int id, int a)
{
    func_00181410(id, a);
}

void func_free_01F72E80(void)
{
    func_00180E70();
    func_00181258(func_00159D20(), 0, 0);
    func_00180F80(func_00159D20());
}

void func_free_01F72EC0(void)
{
    func_00180F28();
}

void func_free_01F72ED8(int id)
{
    func_00180F80(id);
}

void func_free_01F72EF0(int id)
{
    func_00180FF8(id);
}

void func_free_01F72F08(int id, int x, int y)
{
    func_00181058(id, x, y);
}

void func_free_01F72F20(int cid, int value)
{
    int change = func_001811F0(cid, value);
    if ((unsigned)(change + 2) >= 5 && cid == func_00159D20() && func_free_01F4AE30(cid)) {
        if (change > 0)
            func_free_01F40A40(func_free_01F72DD8, 1);
        else
            func_free_01F40A40(func_free_01F72E18, 1);
    }
}

void func_free_01F72FC8(int id, int x, int y)
{
    func_00181258(id, x, y);
}

void func_free_01F72FE0(int id, int x)
{
    func_001812E0(id, x);
}

void func_free_01F72FF8(void)
{
    func_00181368();
}

void func_free_01F73010(int id, int prio)
{
    func_00181390(id, prio);
}

void func_free_01F73028(int id, int x, int y, int prio)
{
    func_00181470(id, x, y, prio);
}

void func_free_01F73040(int id)
{
    func_00181520(id);
}

void func_free_01F73058(int t, int n)
{
    func_001815C8(t, n);
}

void func_free_01F73070(void)
{
    func_001816A8();
}

int func_free_01F73088(int value)
{
    if (value > 40)
        return 0;
    if (value > 30)
        return 1;
    if (value > 20)
        return 2;
    if (value > 10)
        return 3;
    return 4;
}

void func_free_01F730C8(void)
{
    int n;
    for (n = 1; n <= 5; n++) {
        D_free_01FE9BF8.layout[1].step[n].rank = 0;
        D_free_01FE9BF8.layout[1].step[n].level = 0;
    }
    for (n = 0; n < 3; n++) {
        int i;
        int best = 0, min = 101, level;
        for (i = 1; i <= 5; i++) {
            if (!D_free_01FE9BF8.layout[1].step[i].rank && D_free_01FE9BF8.icon[i]->value < min) {
                min = D_free_01FE9BF8.icon[i]->value;
                best = i;
            }
        }
        if (!best)
            break;
        level = func_free_01F73088(min);
        if (!level)
            break;
        for (i = 1; i <= 5; i++)
            if (D_free_01FE9BF8.layout[1].step[i].rank)
                D_free_01FE9BF8.layout[1].step[i].rank++;
        D_free_01FE9BF8.layout[1].step[best].rank = 1;
        D_free_01FE9BF8.layout[1].step[best].level = level;
    }
}

int func_free_01F73220(void)
{
    int i;
    for (i = 1; i <= 5; i++) {
        if (D_free_01FE9BF8.layout[0].step[i].rank != D_free_01FE9BF8.layout[1].step[i].rank)
            return 1;
        if (D_free_01FE9BF8.layout[0].step[i].level != D_free_01FE9BF8.layout[1].step[i].level)
            return 1;
    }
    return 0;
}

static inline void copy_layout(StatusLayout *dst, StatusLayout *src)
{
    *dst = *src;
}

void func_free_01F73270(void)
{
    StatusLayout *layout = D_free_01FE9BF8.layout;
    copy_layout(&layout[0], &layout[1]);
}

#ifdef NON_MATCHING /* The icon pointer and transition 2 constant are loaded in reverse order. */
void func_free_01F73330(void)
{
    int i;
    for (i = 1; i <= 5; i++) {
        if (D_free_01FE9BF8.layout[0].step[i].rank == D_free_01FE9BF8.layout[1].step[i].rank) {
            if (D_free_01FE9BF8.layout[0].step[i].level != D_free_01FE9BF8.layout[1].step[i].level) {
                D_free_01FE9BF8.icon[i]->transition = 4;
                D_free_01FE9BF8.layout[1].step[i].frame = 0;
                D_free_01FE9BF8.layout[1].step[i].duration = 32;
                continue;
            }
        } else if (D_free_01FE9BF8.layout[0].step[i].rank) {
            if (D_free_01FE9BF8.layout[1].step[i].rank) {
                int delta = D_free_01FE9BF8.layout[0].step[i].rank - D_free_01FE9BF8.layout[1].step[i].rank;
                D_free_01FE9BF8.icon[i]->transition = 3;
                D_free_01FE9BF8.layout[1].step[i].frame = 0;
                D_free_01FE9BF8.layout[1].step[i].duration = (delta < 0 ? -delta : delta) * 32;
            } else {
                D_free_01FE9BF8.icon[i]->transition = 1;
                D_free_01FE9BF8.layout[1].step[i].frame = 0;
                D_free_01FE9BF8.layout[1].step[i].duration = 32;
            }
            continue;
        } else if (D_free_01FE9BF8.layout[1].step[i].rank) {
            D_free_01FE9BF8.icon[i]->transition = 2;
            D_free_01FE9BF8.layout[1].step[i].frame = 0;
            D_free_01FE9BF8.layout[1].step[i].duration = 32;
            continue;
        }
        D_free_01FE9BF8.icon[i]->transition = 0;
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvstatus", func_free_01F73330);
#endif

void func_free_01F733F8(int i)
{
    int sprite = D_free_01FE9BF8.icon[i]->sprite;
    int rank = D_free_01FE9BF8.layout[1].step[i].rank;
    func_0014B6C8(sprite, func_0014FAF8(128, 0, D_free_01FE9BF8.layout[1].step[i].frame + 1, D_free_01FE9BF8.layout[1].step[i].duration));
    func_0014B668(sprite, D_free_01F8E3E8[rank]);
}

void func_free_01F73488(int i)
{
    int sprite = D_free_01FE9BF8.icon[i]->sprite;
    int rank = D_free_01FE9BF8.layout[1].step[i].rank;
    func_0014B6C8(sprite, func_0014FAF8(0, 128, D_free_01FE9BF8.layout[1].step[i].frame + 1, D_free_01FE9BF8.layout[1].step[i].duration));
    func_0014B668(sprite, D_free_01F8E3E8[rank]);
}

extern struct { short x, y; } D_free_01F8E3D8[];
extern struct { unsigned char r,g,b,a; } D_free_01F8E3C0[];

void func_free_01F73518(int i)
{
    int sprite = D_free_01FE9BF8.icon[i]->sprite;
    int to = D_free_01FE9BF8.layout[1].step[i].rank, from = D_free_01FE9BF8.layout[0].step[i].rank;
    int frame = D_free_01FE9BF8.layout[1].step[i].frame + 1, duration = D_free_01FE9BF8.layout[1].step[i].duration;
    int x = func_0014FAF8(D_free_01F8E3D8[from].x, D_free_01F8E3D8[to].x, frame, duration);
    int y = func_0014FAF8(D_free_01F8E3D8[from].y, D_free_01F8E3D8[to].y, frame, duration);
    D_free_01FE9BF8.icon[i]->x = x;
    D_free_01FE9BF8.icon[i]->y = y;
    func_0014B5A0(sprite, D_free_01FE9BF8.x + x, D_free_01FE9BF8.y + y);
    func_0014B668(sprite, D_free_01F8E3E8[to]);
}

void func_free_01F73648(int i)
{
    unsigned char color[4];
    int sprite = D_free_01FE9BF8.icon[i]->sprite;
    int frame = D_free_01FE9BF8.layout[1].step[i].frame + 1, duration = D_free_01FE9BF8.layout[1].step[i].duration;
    int from = D_free_01FE9BF8.layout[0].step[i].level, to = D_free_01FE9BF8.layout[1].step[i].level;
    int rank = D_free_01FE9BF8.layout[1].step[i].rank;
    color[0] = func_0014FAA0(D_free_01F8E3C0[from].r, D_free_01F8E3C0[to].r, frame, duration);
    color[1] = func_0014FAA0(D_free_01F8E3C0[from].g, D_free_01F8E3C0[to].g, frame, duration);
    color[2] = func_0014FAA0(D_free_01F8E3C0[from].b, D_free_01F8E3C0[to].b, frame, duration);
    color[3] = func_0014FAA0(D_free_01F8E3C0[from].a, D_free_01F8E3C0[to].a, frame, duration);
    func_0014BDF0(sprite, color);
    func_0014B668(sprite, D_free_01F8E3E8[rank]);
}

void func_free_01F737A8(int i)
{
    unsigned char color[4];
    int sprite = D_free_01FE9BF8.icon[i]->sprite;
    int rank = D_free_01FE9BF8.layout[1].step[i].rank;
    int from = D_free_01FE9BF8.layout[0].step[i].level, to = D_free_01FE9BF8.layout[1].step[i].level;
    int frame = D_free_01FE9BF8.layout[1].step[i].frame + 1, duration = D_free_01FE9BF8.layout[1].step[i].duration;
    color[0] = D_free_01F8E3C0[to].r;
    color[1] = D_free_01F8E3C0[to].g;
    color[2] = D_free_01F8E3C0[to].b;
    color[3] = func_0014FAA0(D_free_01F8E3C0[from].a, D_free_01F8E3C0[to].a, frame, duration);
    func_0014BDF0(sprite, color);
    func_0014B668(sprite, D_free_01F8E3E8[rank]);
}

void func_free_01F73890(void)
{
    int i, state = 0;
    for (i = 1; i <= 5; i++) {
        int frame = D_free_01FE9BF8.layout[1].step[i].frame, duration = D_free_01FE9BF8.layout[1].step[i].duration;
        if (frame < duration) {
            switch (D_free_01FE9BF8.icon[i]->transition) {
            case 1:
                func_free_01F733F8(i);
                break;
            case 2:
                func_free_01F73488(i);
                func_free_01F73518(i);
                func_free_01F737A8(i);
                break;
            case 3:
                func_free_01F73518(i);
                func_free_01F73648(i);
                break;
            case 4:
                func_free_01F73648(i);
                break;
            }
            D_free_01FE9BF8.layout[1].step[i].frame++;
            state = 2;
        }
        if (frame == duration) {
            D_free_01FE9BF8.layout[1].step[i].frame = 0;
            D_free_01FE9BF8.layout[1].step[i].duration = 0;
            D_free_01FE9BF8.icon[i]->transition = 0;
        }
    }
    D_free_01FE9BF8.state = state;
}

void func_free_01F73A08(void *arg)
{
    if (D_free_01FE9BF8.state == 1) {
        func_free_01F730C8();
        if (func_free_01F73220()) {
            func_free_01F73330();
            D_free_01FE9BF8.state = 2;
        }
    }
    if (D_free_01FE9BF8.state == 2) {
        func_free_01F73890();
        if (!D_free_01FE9BF8.state)
            func_free_01F73270();
    }
}

void func_free_01F73AA0(void)
{
    int i;
    func_001BD148(&D_free_01FE9BF8, 0, sizeof(D_free_01FE9BF8));
    D_free_01FE9BF8.task = -1;
    for (i = 1; i <= 5; i++) {
        D_free_01FE9BF8.layout[0].step[i].rank = 0;
        D_free_01FE9BF8.layout[1].step[i].rank = 0;
    }
    D_free_01FE9BF8.x = 16;
    D_free_01FE9BF8.y = 16;
}

void func_free_01F73B18(void)
{
    if (D_free_01FE9BF8.task != -1)
        func_free_01F73C48();
    func_001BD148(&D_free_01FE9BF8, 0, sizeof(D_free_01FE9BF8));
}

void func_free_01F73B60(void)
{
    int i;
    D_free_01FE9BF8.icon[0] = &D_free_01FE9BF8.icons[0];
    D_free_01FE9BF8.icon[0]->sprite = func_0014B898("jusokudo", 0, 0, 64);
    for (i = 1; i <= 5; i++) {
        D_free_01FE9BF8.icon[i] = &D_free_01FE9BF8.icons[i];
        D_free_01FE9BF8.icon[i]->sprite = func_0014BB88(D_free_01FE9BF8.icon[0]->sprite, i, 0, 0, 64);
        func_0014B410(D_free_01FE9BF8.icon[i]->sprite);
        func_0014B6C8(D_free_01FE9BF8.icon[i]->sprite, 0);
    }
    D_free_01FE9BF8.task = func_00145498(func_free_01F73A08, NULL);
}

void func_free_01F73C48(void)
{
    int i;
    func_00145530(D_free_01FE9BF8.task);
    D_free_01FE9BF8.task = -1;
    for (i = 1; i <= 5; i++) {
        if (D_free_01FE9BF8.icon[i]) {
            func_0014BCF8(D_free_01FE9BF8.icon[i]->sprite);
            D_free_01FE9BF8.icon[i] = NULL;
        }
    }
    func_0014B988(D_free_01FE9BF8.icon[0]->sprite);
}

void func_free_01F73CD0(void)
{
    int i;
    for (i = 1; i <= 5; i++)
        if (D_free_01FE9BF8.icon[i])
            func_0014B410(D_free_01FE9BF8.icon[i]->sprite);
}

void func_free_01F73D28(void)
{
    int i;
    for (i = 1; i <= 5; i++)
        if (D_free_01FE9BF8.icon[i])
            func_0014B458(D_free_01FE9BF8.icon[i]->sprite);
}

void func_free_01F73D80(void)
{
    func_free_01F73E08(0, 0);
    func_free_01F73CD0();
}

void func_free_01F73DA0(void)
{
    func_free_01F73D28();
    func_free_01F73E08(-268, 0);
}

void func_free_01F73DC8(int i, int value)
{
    if (D_free_01FE9BF8.icon[i]) {
        D_free_01FE9BF8.icon[i]->value = value;
        if (!D_free_01FE9BF8.state)
            D_free_01FE9BF8.state = 1;
    }
}

void func_free_01F73E08(int t, int n)
{
    int i;
    D_free_01FE9BF8.x = func_0014FB68(0, -268, t, n) + 16;
    D_free_01FE9BF8.y = 16;
    for (i = 1; i <= 5; i++) {
        StatusIcon *icon = D_free_01FE9BF8.icon[i];
        if (icon)
            func_0014B5A0(icon->sprite, D_free_01FE9BF8.x + icon->x, D_free_01FE9BF8.y + icon->y);
    }
}

void func_free_01F73EA8(int menu, void *arg)
{
    int *values = arg;
    int i = func_0014E530(menu) + 1;
    if (i < 6) {
        if (D_00215814 & 0x8000) {
            int value;
            if (D_00215804 & 0x8000)
                value = values[i] - 1;
            else
                value = values[i] - 10;
            values[i] = func_0014FBD0(value, 0, 100);
            func_0014E508(menu);
        }
        if (D_00215814 & 0x2000) {
            int value;
            if (D_00215804 & 0x2000)
                value = values[i] + 1;
            else
                value = values[i] + 10;
            values[i] = func_0014FBD0(value, 0, 100);
            func_0014E508(menu);
        }
    }
}

void func_free_01F73FD8(void)
{
    int values[6];
    int i, cursor;
    for (i = 1; i <= 5; i++)
        values[i] = func_00180300(func_00159D20(), i);
    cursor = 0;
    do {
        int menu = func_0014DAB0(0x4000, 0x4000, 4, 5, -1);
        func_0014E2D8(menu, func_free_01F73EA8, values);
        func_0014DD50(menu, "体力 %3d\n", values[1]);
        func_0014DD50(menu, "水分 %3d\n", values[2]);
        func_0014DD50(menu, "睡眠 %3d\n", values[3]);
        func_0014DD50(menu, "生理 %3d\n", values[4]);
        func_0014DD50(menu, "清潔 %3d\n", values[5]);
        cursor = func_0014DDF8(menu, cursor);
        if (!func_0014E5F8(menu)) {
            for (i = 1; i <= 5; i++)
                func_00180330(func_00159D20(), i, values[i]);
        }
        func_0014DC50(menu);
    } while (cursor >= 0);
    for (i = 1; i <= 5; i++)
        func_00180330(func_00159D20(), i, values[i]);
}
