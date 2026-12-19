#include "common.h"
#include "free.h"

/* freedbgc.c: the last four debug messages, on the screen for a while. */
typedef struct Message {
    HHObject *obj;
    int time;
} Message;

extern struct {
    Message msg[4];
    HHObject *back;                 /* +0x20 */
    HHObject *updater;              /* +0x24 */
} D_free_01FB6280;

void func_free_01F2F630(void)
{
    int i, end;

    D_free_01FB6280.updater = func_001171F8((void (*)(HHObject *, void *))func_free_01F2F7D0, NULL, NULL);
    for (i = 0; i < 4; i++) {
        D_free_01FB6280.msg[i].obj = NULL;
        D_free_01FB6280.msg[i].time = 0;
    }
    D_free_01FB6280.back = hhPrimCreate(6);
    func_001213D8(D_free_01FB6280.back, 1);
    GM_NO_SIBCALL(end);
}

void func_free_01F2F6A8(void)
{
    int i, end;

    for (i = 0; i < 4; i++) {
        if (D_free_01FB6280.msg[i].obj)
            hhObjectDestroy(D_free_01FB6280.msg[i].obj);
    }
    func_001172A0(D_free_01FB6280.updater);
    GM_NO_SIBCALL(end);
}

void func_free_01F2F718(const char *file, int line, const char *fmt, ...)
{
    hh_va_list ap;

    if (func_free_01F2F9D8()) {
        __builtin_stdarg_start(ap, fmt);
        func_0015B328(file, line, fmt, ap);
    }
}

void func_free_01F2F7A8(const char *text)
{
    func_free_01F2F718("freedbgc.c", 131, text);
}

void func_free_01F2F7D0(void)
{
    short rect[4];
    int i, j, n;

    for (i = 0; i < 4; i++) {
        if (!func_0015AAE0())
            D_free_01FB6280.msg[i].time--;
        if (D_free_01FB6280.msg[i].time <= 0) {
            D_free_01FB6280.msg[i].time = 0;
            if (D_free_01FB6280.msg[i].obj) {
                hhObjectDestroy(D_free_01FB6280.msg[i].obj);
                D_free_01FB6280.msg[i].obj = NULL;
            }
        }
    }
    for (i = 0, j = 0; i < 4; i++) {
        if (D_free_01FB6280.msg[i].obj)
            D_free_01FB6280.msg[j++] = D_free_01FB6280.msg[i];
    }
    n = j;
    for (; j < 4; j++) {
        D_free_01FB6280.msg[j].obj = NULL;
        D_free_01FB6280.msg[j].time = 0;
    }
    for (i = 0; i < 4; i++) {
        HHObject *obj = D_free_01FB6280.msg[i].obj;
        if (obj) {
            obj->pos[0] = 30.0f;
            obj->pos[1] = i * 15 + 60;
            obj->flags |= 0x440000;
        }
    }
    func_0012B458(D_free_01FB6280.back);
    if (n > 0) {
        rect[0] = 25;
        rect[1] = 55;
        rect[2] = 512;
        rect[3] = n * 15 + 65;
        func_0012B7A0(D_free_01FB6280.back);
        hhPrimAddFRect(D_free_01FB6280.back, rect, 0x50202020);
        func_0012B4A8(D_free_01FB6280.back);
        D_free_01FB6280.back->pos[0] = 0.0f;
        D_free_01FB6280.back->pos[1] = 0.0f;
        D_free_01FB6280.back->flags |= 0x440000;
    }
}

/* A free message, or the oldest one. */
void *func_free_01F2F9D8(void)
{
    Message *p;
    int i;

    for (i = 0; i < 4; i++) {
        p = &D_free_01FB6280.msg[i];
        if (!p->obj)
            return p;
    }
    hhObjectDestroy(D_free_01FB6280.msg[0].obj);
    for (i = 1; i < 4; i++)
        D_free_01FB6280.msg[i - 1] = D_free_01FB6280.msg[i];
    p = &D_free_01FB6280.msg[3];
    p->obj = NULL;
    p->time = 0;
    return p;
}
