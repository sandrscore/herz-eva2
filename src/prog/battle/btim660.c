#include "common.h"
#include "battle.h"

void func_battle_01F2C778(BtIm660Info *self)
{
    struct A2 { short a, b; };
    int i;
    struct A2 *p = (struct A2 *) ((char *) func_00168FB8((int) self->x8) + 8);
    struct A2 *d = (struct A2 *) &self->xE;
    for (i = 0; i < 4; i++, d++, p++) {
        *d = *p;
    }
}

void func_battle_01F2C7D8(BtIm660Info2 *self, int b, int c, int d)
{
    self->x8 = 0;
    self->xA = b;
    func_battle_01F58568(&self->x24);
    self->x0 = c;
    self->x4 = d;
    self->x30 = (c == func_00159D20()) ? d : c;
    self->x34 = -1;
    self->x38 = -1;
    self->x1E = 0;
    self->x3C = -1;
}

void func_battle_01F2C850(BtIm660Info3 *self, BtWork *work)
{
    self->x20 = work;
}

void func_battle_01F2C858(BtIm660 *self)
{
    int n;

    n = self->x3C;
    if (n != -1) {
        func_0010FEE0(n);
        self->x3C = -1;
    }
    func_battle_01F2D418(self);
    func_battle_01F2D4A0(self);
    func_battle_01F585A8(&self->x24);
}

void func_battle_01F2C8B0(BtIm660Info *self, int b)
{
    unsigned short n;

    n = (unsigned short) self->x8;
    self->x8 = (short) b;
    self->xC = (short) n;
    func_battle_01F2C778(self);
    func_battle_01F585D0((BtIm660Info *) ((char *) self + 0x24), (int) self->x8);
}

void func_battle_01F2C8E8(BtIm660Info *self)
{
    short n;

    func_battle_01F2CAC8(self);
    n = self->x8;
    switch (n) {
    case 0x296:
        func_battle_01F2CF88((BtIm660 *) self);
        return;
    case 0x294:
        func_battle_01F2CF18((BtIm660 *) self);
        return;
    case 0x295:
        func_battle_01F2CF60((BtIm660 *) self);
        return;
    case 0x297:
        func_battle_01F2CFF0((BtIm660 *) self);
        return;
    case 0x298:
        func_battle_01F2D070((BtIm660 *) self);
        return;
    case 0x299:
        func_battle_01F2D0C8((int) self);
        return;
    case 0x29A:
        func_battle_01F2D0D0((BtIm660 *) self);
        return;
    case 0x29B:
        func_battle_01F2D0F8((BtIm660 *) self);
        return;
    case 0x29C:
        func_battle_01F2D120((BtIm660 *) self);
        return;
    case 0x29D:
        func_battle_01F2D148((BtIm660 *) self);
        return;
    case 0x29E:
        func_battle_01F2D218((BtIm660 *) self);
        return;
    case 0x29F:
        func_battle_01F2D270((BtIm660 *) self);
        return;
    case 0x169:
        func_battle_01F2CDE8((BtIm660 *) self);
        return;
    }
}

void func_battle_01F2CAC8(BtIm660Info *self)
{
    Im *ptr;

    ptr = func_0014A420(0x104U);
    func_001BD148(ptr, 0, 0x104);
    *(short *) ((char *) ptr + 0x0) = (unsigned short) self->x8;
    *(char *) ((char *) ptr + 0x54) = (unsigned char) (unsigned char) self->x0;
    *(char *) ((char *) ptr + 0x55) = (unsigned char) (unsigned char) self->x4;
    func_00169070(ptr);
    func_0014A530(ptr);
    func_00152ED8(self->x0);
    func_00152ED8(self->x4);
}

struct It { unsigned short a, b; };
struct I6 { int x0, x4; short x8, xA, xC; struct It v[4]; };
int func_battle_01F2CB40(BtIm660Info *arg0)
{
    struct I6 *w = (struct I6 *) arg0;
    struct It v[4];
    int i;
    int n = 0;
    int t, id, r;
    for (i = 0; i < 4; i++) {
        if (w->v[i].a != 0) {
            v[n++] = w->v[i];
        }
    }
    if (n == 0) {
        return 0;
    }
    t = func_00169000(w->x8, 2);
    id = t == 0 ? w->x4 : w->x0;
    if (id == func_00159D20()) {
        r = func_battle_01F2CC48(arg0);
    } else {
        if (n == 0) {
            func_001051D0("btim660.c", 0xF4, "cnt!=0");
        }
        r = v[0].a;
    }
    if (t == 0) {
        int k = w->x0;
        w->x0 = w->x4;
        w->x4 = k;
    }
    return r;
}

int func_battle_01F2CC48(BtIm660Info *self)
{
    char buf[128];
    int n3;
    int i;
    unsigned short n2;

    func_00161070();
    for (i = 0; i < 4; i += 1) {
        n2 = self->xE[i].x0;
        if (n2 != 0) {
            func_battle_01F19A78((int) n2, buf);
            func_battle_01F59510(i, (int) n2, buf);
        }
    }
    n3 = func_00161348();
    func_001614C8();
    return n3;
}

void func_battle_01F2CCD0(BtIm660Info *self)
{
    int v = self->xA;
    do {
        func_battle_01F2C8B0(self, v);
        func_battle_01F2C8E8(self);
        v = func_battle_01F2CB40(self);
    } while (v != 0);
}

int func_battle_01F2CD18(BtWork *work)
{
    BtIm660 im;
    int cid = func_00159D20();
    func_battle_01F2C7D8((BtIm660Info3 *) &im, 0x294, cid, func_battle_01F2D4F0());
    func_battle_01F2C850((BtIm660Info3 *) &im, work);
    func_battle_01F2CCD0((BtIm660Info *) &im);
    func_battle_01F2C858(&im);
    return im.x1E;
}

int func_battle_01F2CD80(BtWork *work)
{
    BtIm660 im;
    int cid = func_00159D20();
    func_battle_01F2C7D8((BtIm660Info3 *) &im, 0x169, cid, func_battle_01F2D4F0());
    func_battle_01F2C850((BtIm660Info3 *) &im, work);
    func_battle_01F2CCD0((BtIm660Info *) &im);
    func_battle_01F2C858(&im);
    return im.x1E;
}

void func_battle_01F2CDE8(BtIm660 *self)
{
    int n;

    if ((func_00159D20() == 4) || (func_battle_01F08AE0(NULL) <= 0)) {
        D_battle_01F61208->x4 = 0;
    } else {
        D_battle_01F61208->x4 = (int) D_battle_01F62C00;
    }
    n = func_battle_01F28F60();
    switch (n) {
    case 0:
        func_battle_01F2D450(self, "im/im035901.zpt");
        break;
    case 1:
        func_battle_01F2D450(self, "im/im035902.zpt");
        break;
    case 2:
        func_battle_01F2D450(self, "im/im035903.zpt");
        break;
    }
    if (!(func_001615B0(&D_battle_01F61208->x0) == 0)) {
        return;
    }
    if (func_00159D20() == 4) {
        self->x1E = 1;
        return;
    }
    func_battle_01F2D308((BtIm660Info4 *) self, 0x297U);
}

void func_battle_01F2CF18(BtIm660 *self)
{
    int x;
    int y;

    func_battle_01F2D450(self, "im/im066000.zpt");
    *(void **) &self->x3C = (void *) func_0010FBB0(0x8041);
    x = self->x0;
    y = self->x4;
    func_battle_01F2D340(self, 1, x, y);
}

void func_battle_01F2CF60(BtIm660 *self)
{
    func_battle_01F2D340(self, 1, self->x0, self->x4);
}

void func_battle_01F2CF88(BtIm660 *self)
{
    func_battle_01F2D340(self, 1, self->x0, self->x4);
    func_battle_01F2D298(self, func_battle_01F08AE0(NULL) >= 2 && ((float (*)(int)) func_battle_01F08C08)((int) self->x20) < 1.0f ? 0x298 : 0x299);
}

void func_battle_01F2CFF0(BtIm660 *self)
{
    func_battle_01F2D450(self, "im/im066600.zpt");
    func_battle_01F2D410((int) self);
    func_battle_01F2D340(self, 1, self->x0, self->x4);
    if (self->xA == 0x169) {
        func_battle_01F2D298(self, 0x29B);
        func_battle_01F2D298(self, 0x29C);
    }
}

void func_battle_01F2D070(BtIm660 *self)
{
    func_battle_01F2D340(self, 1, self->x0, self->x4);
    if (func_battle_01F08AE0(NULL) < 2) {
        func_battle_01F2D298(self, 0x29F);
    }
}

void func_battle_01F2D0C8(int a)
{

}

void func_battle_01F2D0D0(BtIm660 *self)
{
    func_battle_01F2D340(self, 1, self->x0, self->x4);
}

void func_battle_01F2D0F8(BtIm660 *self)
{
    func_battle_01F2D340(self, 1, self->x0, self->x4);
}

void func_battle_01F2D120(BtIm660 *self)
{
    func_battle_01F2D340(self, 1, self->x0, self->x4);
}

void func_battle_01F2D148(BtIm660 *self)
{
    short n;
    int n2;

    n2 = self->x4;
    func_battle_01F2D410((int) self);
    func_battle_01F2D340(self, 1, self->x0, self->x4);
    n = self->xC;
    switch (n) {
    case 0x29a:
        func_00153C10(n2, -7);
        func_00167F00(8);
        break;
    case 0x29b:
        func_00153C10(n2, -4);
        break;
    case 0x29c:
        func_00153C10(n2, -2);
        break;
    }
    func_00152ED8(n2);
    self->x1E = 1;
}

void func_battle_01F2D218(BtIm660 *self)
{
    int n;

    n = self->x0;
    func_battle_01F2D340(self, 1, n, self->x4);
    self->x1E = 1;
    func_00153C10(n, -2);
    func_00152ED8(n);
}

void func_battle_01F2D270(BtIm660 *self)
{
    func_battle_01F2D340(self, 1, self->x0, self->x4);
}

void func_battle_01F2D298(BtIm660 *self, int b)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (self->xE[i].x0 == b) {
            func_001BD148(&self->xE[i], 0, 4);
        }
    }
}

void func_battle_01F2D308(BtIm660Info4 *self, int b)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (((unsigned short *) ((char *) self + 0xE))[i * 2] == 0) {
            ((unsigned short *) ((char *) self + 0xE))[i * 2] = b;
        }
    }
}

void func_battle_01F2D340(BtIm660 *self, int b, int c, int d)
{
    BtImtextInfo3 *t = func_battle_01F586A8((BtImtextInfo2 *) &self->x24, (b & 0xFF) + (((d & 0xFF) << 16) + ((c & 0xFF) << 8)));
    if (self->x4 == func_00159D20()) {
        if (self->x34 == -1) {
            func_00163930(3);
            self->x34 = func_00163278(self->x30, t->x4);
        } else {
            self->x34 = func_00163798(self->x34, self->x30, t->x4);
        }
    }
    func_00162480(c, 0, 0, 0, (char *) &t->x8, self->x30 == c ? self->x34 : -1, t->x0);
}

void func_battle_01F2D410(int a)
{

}

void func_battle_01F2D418(BtIm660 *self)
{
    int n;

    n = self->x34;
    if (n != -1) {
        func_00163368(n);
    }
}

void func_battle_01F2D450(BtIm660 *self, char *buf)
{
    int n;

    func_battle_01F2D4A0(self);
    n = func_0014B898(buf, 0x4000, 0x4000, 0x64);
    self->x38 = n;
    func_0014B738(n, 0x30);
}

void func_battle_01F2D4A0(BtIm660 *self)
{
    int n;

    n = self->x38;
    if (n != -1) {
        func_0014B7B8(n, 0x30);
        func_0014B988(self->x38);
        self->x38 = -1;
    }
}

int func_battle_01F2D4F0(void)
{
    int i;
    int cid;
    for (i = 0; i < 8; i++) {
        cid = D_battle_01F61218[i];
        if (func_00167FA0(cid) != 0) {
            return cid;
        }
    }
    return 5;
}

void func_battle_01F2D560(void)
{
    BtWork wk;
    int save, save2;
    int cur = 0, num = 3, ang = 0, who = 0;
    int i, w;
    save = func_00159D20();
    save2 = func_battle_01F44958() - 1;
    func_battle_01F43228(&wk.xE0, 0);
    wk.xDC = &wk.xE0;
top:
    w = func_battle_01F56FA0(0xE, 5);
loop:
    func_0014E3C0(w);
    func_0014DD50(w, "テスト実行ＩＭ６６０");
    func_0014DD50(w, "テスト実行ＩＭ６６３");
    func_0014DD50(w, "プレーヤ:%s", func_battle_01F560E0(D_battle_01F61238[who]));
    func_0014DD50(w, "出撃人数:%d", num);
    func_0014DD50(w, "使徒　　:%s", func_battle_01F566B0(D_battle_01F61250[ang]));
    func_battle_01F57000(w, 0x4000, 0x4000, 0x20);
    cur = func_0014DDF8(w, cur);
    switch (cur) {
    case 2:
        if (++who >= 5) {
            who = 0;
        }
        goto loop;
    case 3:
        if (++num >= 4) {
            num = 1;
        }
        goto loop;
    case 4:
        if (++ang >= 14) {
            ang = 0;
        }
        goto loop;
    case 0:
    case 1:
        func_battle_01F44EF8(&wk);
        func_00159D30(D_battle_01F61238[who], "btIm660Test");
        for (i = 0; i < 5; i++) {
            if (D_battle_01F61238[i] == func_00159D20()) {
                continue;
            }
            if (wk.x4 >= num) {
                break;
            }
            func_battle_01F44F58(&wk, D_battle_01F61238[i]);
        }
        func_battle_01F44A18(ang);
        func_battle_01F44A08(D_battle_01F61250[ang]);
        func_battle_01F4E110(&wk);
        func_battle_01F56FE8(w);
        if (cur == 0) {
            func_battle_01F2CD18(&wk);
        } else {
            func_battle_01F2CD80(&wk);
        }
        goto top;
    }
    func_battle_01F56FE8(w);
    func_00159D30(save, "btIm660Test");
    func_battle_01F44A08(save2);
}
