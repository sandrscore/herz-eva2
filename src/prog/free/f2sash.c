#include "common.h"
#include "free.h"

void func_free_01F7A798(int sheet, int first, int last, int priority)
{
    func_0016A3D8(sheet, first, last, -1, priority);
}

void func_free_01F7A7B8(int id)
{
    int frame;
    func_00169B08(id, 36, 0, 112);
    for (frame = 1; frame <= 36; frame++) {
        func_0016A928(1, frame);
        hhTaskTrans();
    }
}

void func_free_01F7A810(int id)
{
    int frame;
    func_00169B08(id, 36, 112, 0);
    for (frame = 1; frame <= 36; frame++) {
        func_0016A928(0, frame);
        hhTaskTrans();
    }
}

void func_free_01F7A868(void)
{
    func_0016A4C8();
}
