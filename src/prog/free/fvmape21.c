#include "common.h"
#include "fmmap.h"

extern struct {
    HHObject *callback;
    int played, sound;
} D_free_01FD9C38;

void func_free_01F61120(void)
{
    D_free_01FD9C38.callback = func_001171F8(func_free_01F611B0, NULL, NULL);
    D_free_01FD9C38.sound = -1;
    D_free_01FD9C38.played = 0;
}

void func_free_01F61160(void)
{
    if (D_free_01FD9C38.sound >= 0)
        func_0010FEE0(D_free_01FD9C38.sound);
    if (D_free_01FD9C38.callback) {
        func_001172A0(D_free_01FD9C38.callback);
        D_free_01FD9C38.callback = NULL;
    }
}

void func_free_01F611B0(HHObject *self, void *work)
{
    if (func_0015AF80() == 17 * 60) {
        int remaining = func_free_01F38BC0();
        int sound = 0x4001;
        if (fcAIStateActionGet(func_00159D20()) == 1 && remaining < 5)
            sound = 0x4002;
        if (remaining <= 0)
            D_free_01FD9C38.played = 1;
        if (!D_free_01FD9C38.played) {
            D_free_01FD9C38.sound = func_0010FBB0(sound | 0x8000);
            D_free_01FD9C38.played = 1;
        }
    } else {
        D_free_01FD9C38.played = 0;
    }
}
