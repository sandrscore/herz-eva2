#include "common.h"
#include "free.h"
#include "shell.h"

void free_debug_print_entry(int cid, char *buf, int size);

/* One line about each person. */
void (*D_free_01F81178[5])(int cid, char *buf, int size) = {
    func_free_01F2FC20, free_debug_print_entry, func_free_01F2FC20, func_free_01F2FC20, func_free_01F2FC20
};

void func_free_01F2FA80(void)
{
    char buf[0x80];
    int cid;

    for (cid = CP_SHINJI; cid < CP_MAX; cid++) {
        char *p = buf + func_001BE248(buf, "[%2d] ", cid);
        D_free_01F81178[func_00166B80(cid)](cid, p, sizeof(buf) - (p - buf));
    }
}

void free_debug_print_entry(int cid, char *buf, int size)
{
    Vec4 pos;
    int map;
    AIEnv *ai;

    map = func_free_01F4D128(cid);
    fmCharaPosGet(cid, &pos);
    buf += func_001BE248(buf, "geom %2d(%5d,%5d) action %4d", map, (int)(pos.x * 100.0f), (int)(pos.z * 100.0f),
                         fcAIStateActionGet(cid));
    ai = func_free_01F301E8(cid, __FUNCTION__);
    if (ai->task)
        func_001BE248(buf, "(pc=%08X,sp=%08X(%5d))", (int)func_00137678(ai->task), (int)func_00137680(ai->task),
                      (int)func_00137688(ai->task));
}

void func_free_01F2FC20(int cid, char *buf, int size)
{
    func_001BE248(buf, "sleep");
}
