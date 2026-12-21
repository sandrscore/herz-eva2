#include "common.h"
#include "im.h"
#include "dbgprim.h"

/* Letterbox with full-figure pictures for the special moments. */

#define CENTER 0x4000

typedef struct Letterbox {
    int band;
    int top, bottom;
    int top2, bottom2;
} Letterbox;

extern Letterbox D_free_01FB6030;

/* The black band; returns its handle. */
int func_free_01F04710(int w, int h)
{
    RectDesc d;

    d.type = 5;
    d.pri = 0x34;
    func_001490B8(&d.r, (0x200 - w) / 2, (0x1C0 - h) / 2, w, h);
    func_00149118(d.col[0], 0, 0, 0xC0, 0x80);
    func_00149118(d.col[1], 0, 0, 0xC0, 0x80);
    func_00149118(d.col[2], 0, 0, 0, 0x80);
    func_00149118(d.col[3], 0, 0, 0, 0x80);
    return func_00146000((void *)&d);
}

int func_free_01F047D8(int x0, int y0, int x1, int y1)
{
    LineDesc d;

    d.type = 0;
    d.pri = 0x31;
    func_00149160(d.p, x0, y0, x1, y1);
    func_00149118(d.col, 0xF8, 0xC8, 0x28, 0x80);
    return func_00146000((void *)&d);
}

#ifdef NON_MATCHING /* The frame counter and the lower edge use swapped registers. */
/* Two lines shoot across, then the band opens to height h. */
void func_free_01F04840(int h)
{
    Letterbox b;
    int p, q, t, len;

    len = 8;
    for (t = 1; t <= len; t++) {
        p = func_0014FAA0(0, 0x1FF, t, len);
        b.band = func_free_01F04710(0x200, func_0014FAA0(0, 8, t, len));
        b.top = func_free_01F047D8(0, 0xDC, p, 0xDC);
        q = 0x1FF;
        q -= p;
        b.bottom = func_free_01F047D8(0x1FF, 0xE4, q, 0xE4);
        b.top2 = func_free_01F047D8(0, 0xDD, p, 0xDD);
        b.bottom2 = func_free_01F047D8(0x1FF, 0xE3, q, 0xE3);
        hhTaskTrans();
        if (t == len)
            hhTaskSleep(3);
        func_00146130(b.band);
        func_00146130(b.top);
        func_00146130(b.bottom);
        func_00146130(b.top2);
        func_00146130(b.bottom2);
    }
    len = 16;
    for (t = 1; t <= len; t++) {
        q = func_0014FAA0(0, h, t, len);
        p = 0x1C0 - q;
        b.band = func_free_01F04710(0x1FF, q);
        p /= 2;
        b.top = func_free_01F047D8(0, p, 0x1FF, p);
        q = (0x1C0 + q) / 2;
        b.bottom = func_free_01F047D8(0, q, 0x1FF, q);
        p++;
        b.top2 = func_free_01F047D8(0, p, 0x1FF, p);
        q--;
        b.bottom2 = func_free_01F047D8(0, q, 0x1FF, q);
        hhTaskTrans();
        func_00146130(b.band);
        func_00146130(b.top);
        func_00146130(b.bottom);
        func_00146130(b.top2);
        func_00146130(b.bottom2);
    }
    q = h;
    p = 0x1C0 - q;
    D_free_01FB6030.band = func_free_01F04710(0x1FF, q);
    p /= 2;
    D_free_01FB6030.top = func_free_01F047D8(0, p, 0x1FF, p);
    q = (0x1C0 + q) / 2;
    D_free_01FB6030.bottom = func_free_01F047D8(0, q, 0x1FF, q);
    p++;
    D_free_01FB6030.top2 = func_free_01F047D8(0, p, 0x1FF, p);
    q--;
    D_free_01FB6030.bottom2 = func_free_01F047D8(0, q, 0x1FF, q);
    hhTaskSleep(10);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im_effect", func_free_01F04840);
#endif

void func_free_01F04B28(void)
{
    func_00146130(D_free_01FB6030.band);
    func_00146130(D_free_01FB6030.top);
    func_00146130(D_free_01FB6030.bottom);
    func_00146130(D_free_01FB6030.top2);
    func_00146130(D_free_01FB6030.bottom2);
}

/* The picture slides in to the centre. */
void func_free_01F04B70(const char *name)
{
    int no = func_0014B898(name, 0, 0, 0x32);
    int w = func_0014B9D8(no);
    int x0, x1, t, x, a, n;

    func_0014BA18(no);
    func_free_01F04840(0x80);
    func_0014B410(no);
    x1 = (0x200 - w) / 2;
    x0 = x1 - w / 2;
    n = 0x80;
    for (t = 1; t <= n; t++) {
        x = func_0014FAF8(x0, x1, t, n);
        a = func_0014FAA0(0, 0x80, t, n);
        func_0014B5A0(no, x, CENTER);
        func_0014B6C8(no, a);
        hhTaskTrans();
    }
    hhTaskSleep(60);
    func_free_01F04B28();
    func_0014B988(no);
}

void func_free_01F04CA0(int cid)
{
    char name[0x20];

    func_001BE248(name, "body/b%02d_01.zpt", cid);
    func_free_01F04B70(name);
}

void func_free_01F04CD0(int cid)
{
    char name[0x20];

    func_001BE248(name, "body/b%02d_02.zpt", cid);
    func_free_01F04B70(name);
}

/* The mirrored picture slides in from the left. */
void func_free_01F04D00(const char *name)
{
    int no = func_0014B898(name, 0, 0, 0x32);
    int w, t, x, a, n;

    func_0014B258(no, 1, 1);
    w = func_0014B9D8(no);
    func_0014BA18(no);
    func_free_01F04840(0x80);
    func_0014B410(no);
    n = 0x80;
    for (t = 1; t <= n; t++) {
        x = func_0014FAF8(0, w, t, n) - w;
        x -= 26;
        a = func_0014FAA0(0, 0x80, t, n);
        func_0014B5A0(no, x, CENTER);
        func_0014B6C8(no, a);
        hhTaskTrans();
    }
    hhTaskSleep(60);
    func_free_01F04B28();
    func_0014B988(no);
}

void func_free_01F04E18(int cid)
{
    char name[0x20];

    func_001BE248(name, "body/b%02d_05.zpt", cid);
    func_free_01F04D00(name);
}

/* Two pictures meet. */
void func_free_01F04E48(const char *left, const char *right)
{
    int no[2];
    int w, t, x, a, n;

    no[0] = func_0014B898(left, 0, 0, 0x32);
    no[1] = func_0014B898(right, 0, 0, 0x33);
    func_0014B258(no[0], 1, 1);
    w = func_0014B9D8(no[0]);
    func_0014BA18(no[0]);
    func_free_01F04840(0x80);
    func_0014B410(no[0]);
    func_0014B410(no[1]);
    n = 0x80;
    for (t = 0; t <= n; t++) {
        x = func_0014FAF8(0, w, t, n) - w - 80;
        a = func_0014FAA0(0, 0x80, t, n);
        func_0014B5A0(no[0], x, CENTER);
        func_0014B6C8(no[0], a);
        x = func_0014FAF8(w, 0, t, n) + 0xD0;
        a = func_0014FAA0(0, 0x80, t, n);
        func_0014B5A0(no[1], x, CENTER);
        func_0014B6C8(no[1], a);
        hhTaskTrans();
    }
    hhTaskSleep(60);
    func_free_01F04B28();
    func_0014B988(no[0]);
    func_0014B988(no[1]);
}

void func_free_01F04FD0(int a, int b)
{
    char left[0x20], right[0x20];

    func_001BE248(left, "body/b%02d_05.zpt", a);
    func_001BE248(right, "body/b%02d_05.zpt", b);
    func_free_01F04E48(left, right);
}

void imEffect(Im *im)
{
    int act = im->act, pas = im->pas;

    if (im->kind == 0)
        return;
    if (pas != func_00159D20())
        return;
    func_00169CC8(0x3F, 48);
    switch (im->number) {
    case 78:
        func_free_01F04CA0(act);
        break;
    case 95:
        func_free_01F04FD0(act, pas);
        break;
    case 80:
    case 91:
    case 110:
        func_free_01F04E18(act);
        break;
    case 111:
        func_free_01F04E18(act);
        break;
    case 128:
    case 782:
    case 479:
    case 53:
    case 23:
    case 31:
        func_free_01F04CD0(act);
        break;
    case 850:
        func_free_01F04CD0(act);
        break;
    }
    func_00169BE0(__FUNCTION__, 0x3F, 48);
}

void imEffectKiss(Im *im)
{
    if (im->kind) {
        func_00169CC8(0x3F, 48);
        func_free_01F04E18(im->act);
        func_00169BE0(__FUNCTION__, 0x3F, 48);
    }
}

void func_free_01F05258(Im *im, int h)
{
    if (im->kind)
        func_free_01F04840(h);
}

void func_free_01F05288(Im *im)
{
    if (im->kind)
        func_free_01F04B28();
}
