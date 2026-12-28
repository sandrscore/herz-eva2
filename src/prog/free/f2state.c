#include "common.h"
#include "desktop_place.h"
#include "free.h"
#include "desktop_pointer.h"

extern int D_free_01F8EA10[5];

int func_free_01F7A268(int uid)
{
    if (func_0015CFF0(uid)) {
        int current = func_0015D170(uid);
        int maximum = func_0015D150(uid);
        func_001433A8("%s->%d/%d\n", func_0015D7F8(uid), current, maximum);
        return current * 100 / maximum;
    }
    return 0;
}

const char *func_free_01F7A300(void)
{
    switch (func_0015C830()) {
    case 1:
        return "軽微";
    case 2:
        return "中規模";
    case 3:
        return "甚大";
    case 4:
        return "壊滅的";
    default:
        return "未定義";
    }
}

void func_free_01F7A380(int units, int city)
{
    char text[48];
    int list, status, i;
    float support;

    func_0014B410(units);
    func_0014B410(city);
    list = func_0016B728(64, 120, 18, 5, units, 48);
    status = func_0016B728(64, 300, 18, 2, city, 48);
    for (i = 0; i < 5; i++) {
        int uid = D_free_01F8EA10[i];
        if (func_0015CFC8(uid)) {
            func_001BE248(text, "ＥＶＡ%sの稼動状況　…　ロスト\n", func_0015D7F8(uid));
        } else if (func_0015CFF0(uid)) {
            int percent = func_free_01F7A268(uid);
            func_001507C8(text, "ＥＶＡ%sの稼動状況　…　%3D％\n", func_0015D7F8(uid), percent);
        } else {
            func_001BE248(text, "　\n");
        }
        func_0016B7F0(list, text);
    }
    support = func_0017F900();
    func_001BE248(text, "第３新東京市の被害　…　　　　%6s\n", func_free_01F7A300());
    func_0016B7F0(status, text);
    func_001507C8(text, "支援施設の稼動状況　…　　　%3D％\n", (int)(support * 100.0f));
    func_0016B7F0(status, text);
    while (!(D_00215804 & 0x60)) {
        hhTaskTrans();
        DESKTOP_NEXT();
    }
    func_0016B740(list);
    func_0016B740(status);
    func_0014B458(units);
    func_0014B458(city);
}

void func_free_01F7A5A0(void)
{
    int archive, sheet, frames, backdrop, units, city, i;

    func_free_01F3B300();
    archive = func_001509E0("game/state.har");
    sheet = func_0014B898("state01", 0, 0, 100);
    frames = func_0014B898("state02", 0, 0, 100);
    PLACE(BAR);
    backdrop = func_0014B898("nervback", 0, 0, 50);
    PLACE(MIDDLE);
    units = func_0014BB88(frames, 1, 0, 0, 48);
    city = func_0014BB88(frames, 2, 0, 0, 48);
    func_0016A3D8(sheet, 1, 2, -1, 48);
    func_0016D9C0();
    func_00169B08(63, 36, 0, 96);
    for (i = 0; i <= 36; i++) {
        func_0016D9F0(i, 36);
        func_0016A928(1, i);
        hhTaskTrans();
    }
    func_free_01F7A380(units, city);
    func_00169B08(63, 36, 96, 0);
    for (i = 0; i <= 36; i++) {
        func_0016D9F0(36 - i, 36);
        func_0016A928(0, i);
        hhTaskTrans();
    }
    func_0016A4C8();
    func_0016D9D8();
    func_0014BCF8(units);
    func_0014BCF8(city);
    func_0014B988(sheet);
    func_0014B988(frames);
    func_0014B988(backdrop);
    func_00150A50(archive);
    func_free_01F3B318();
}
