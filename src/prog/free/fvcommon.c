#include "common.h"
#include "fmmap.h"

#define DRAW_LINK 0x4C44

static inline void show_scene(int visible)
{
    func_free_01F69808(visible);
    func_free_01F66218(visible);
    func_free_01F59718(visible);
}

void func_free_01F58178(int visible)
{
    show_scene(visible);
    return;
}

static inline void set_draw_alpha(HHObject *object, int alpha)
{
    func_001349D0(object, alpha);
}

void func_free_01F581B0(HHObject *root, int alpha)
{
    if (root) {
        int value;
        if (root->objtype == DRAW_LINK)
            set_draw_alpha(root, alpha);
        value = alpha;
        func_00122D88(root, DRAW_LINK, func_free_01F58218, &value);
    }
}

void func_free_01F58218(HHObject *object, void *arg)
{
    set_draw_alpha(object, *(int *)arg);
    return;
}

static inline void set_z_test_enabled(HHObject *object, int enabled)
{
    hhModelZTestEnableSet((HHModel *)object, enabled);
}

void func_free_01F58238(HHObject *root, int enabled)
{
    if (root) {
        int value;
        if (root->objtype == DRAW_LINK)
            set_z_test_enabled(root, enabled);
        value = enabled;
        func_00122D88(root, DRAW_LINK, func_free_01F582A0, &value);
    }
}

void func_free_01F582A0(HHObject *object, void *arg)
{
    set_z_test_enabled(object, *(int *)arg);
    return;
}

static inline void set_draw_priority(HHObject *object, int priority)
{
    hhObjectDrawPrioSet(object, priority);
}

void func_free_01F582C0(HHObject *root, int priority)
{
    if (root) {
        int value;
        if (root->objtype == DRAW_LINK)
            set_draw_priority(root, priority);
        value = priority;
        func_00122D00(root, func_free_01F58320, &value);
    }
}

void func_free_01F58320(HHObject *object, void *arg)
{
    set_draw_priority(object, *(int *)arg);
    return;
}

typedef struct NoteHandler {
    void (*callback)(HHObject *, void *, int, int);
    void *param;
} NoteHandler;

void func_free_01F58340(HHObject *root, void (*callback)(HHObject *, void *, int, int), void *param)
{
    NoteHandler handler;
    handler.callback = callback;
    handler.param = param;
    func_00122D00(root, func_free_01F58388, &handler);
    func_free_01F58388(root, &handler);
}

void func_free_01F58388(HHObject *object, void *arg)
{
    NoteHandler *handler = arg;
    void (*callback)(HHObject *, void *, int, int) = handler->callback;
    object->notemask |= 4;
    object->userparam = handler->param;
    if (object->note_func)
        func_001433A8("[警告] イベント処理コールバックを上書きします。\n");
    object->note_func = callback;
}

static inline int load_motion(HHObject *object, int motion, int frames)
{
    if (frames > 0) {
        int result = hhObjectMotionLoadByIDWithIP(object, motion, frames);
        func_001229B8(object, 8, 0);
        return result;
    }
    return func_00127490(object, motion);
}

int _fvMotionPlay(const char *caller, HHObject *object, int motion)
{
    int result;
    if (!object)
        return 0;
    if (func_free_01F585B0(object, motion)) {
        func_0015B4E8(0);
        return 0;
    }
    func_free_01F58590(__FUNCTION__, object);
    result = load_motion(object, motion, 0);
    if (result == 1) {
        func_00127648(object);
        func_001229B8(object, 8, 0);
    } else {
        func_001433A8("モデル %p に対する motion %08x が失敗。\n", object, motion);
    }
    return result;
}

int _fvMotionPlayIP(const char *caller, HHObject *object, int motion, int frames)
{
    int result;
    if (!object)
        return 0;
    if (func_free_01F585B0(object, motion))
        return 0;
    if (frames < 5)
        frames = 5;
    func_free_01F58590(__FUNCTION__, object);
    result = load_motion(object, motion, frames);
    if (!result)
        func_001433A8("モデル %p に対する motion %08x が失敗。\n", object, motion);
    func_00127648(object);
    return result;
}

static inline void stop_object_motion(HHObject *object)
{
    func_00127710(object);
}

void func_free_01F58590(const char *caller, HHObject *object)
{
    stop_object_motion(object);
    return;
}

int func_free_01F585B0(HHObject *object, int motion)
{
    unsigned short offsets[512];
    unsigned char count, kind;
    unsigned short total;
    int file = ((motion & 0xFFFFFF) | 0x12000000) + object->i100;
    int fd = func_00114700(file);
    int size, required;
    if (fd == -1) {
        func_001433A8("ファイル %08x がありません。\n", file);
        return 1;
    }
    size = (hhFileSizeGet(fd) + 3) / 4 * 4;
    hhFileSeek(fd, 4, 0);
    func_001143F0(fd, &count, 1);
    func_001143F0(fd, &kind, 1);
    func_001143F0(fd, &total, 2);
    func_001143F0(fd, offsets, count * 2);
    hhFileClose(fd);
    required = count * 176 + size;
    required -= offsets[0];
    required += count * 16;
    required += (total - count) * 8;
    if (required + 4 <= 0) {
        func_free_01F2F718("fvcommon.c", 0x156, "Motion %08x is illigal.", motion);
        return 1;
    }
    return 0;
}

/* The blend is not used. */
int func_free_01F58718(HHObject *object, int index, int force, int blend)
{
    int result = -1;
    if (object) {
        int active = func_00128458(object);
        if (force)
            active = 0;
        func_00128748(object, index);
        result = active != 0;
    }
    return result;
}

void *func_free_01F58778(int archive, int id)
{
    void *data = NULL;
    if (func_00115038(archive, id)) {
        int fh = func_00114700(id);
        int size = hhFileSizeGet(fh);
        data = func_0014A420(size);
        func_001143F0(fh, data, size);
        hhFileClose(fh);
    }
    return data;
}

int func_free_01F587F8(int archive)
{
    int result = 0;
    int *ids = func_0014A420(func_00115010(archive) * sizeof(int));
    if (func_00115100(archive, ids, 0x11000000) > 0)
        result = ids[0] & 0xFFFFFF;
    func_0014A530(ids);
    return result;
}

void func_free_01F58870(Vec4 *pos, int angle)
{
    float radians = (((angle + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
    float s = func_001B51E8(radians);
    float c = cosf(radians);
    float x = pos->x, z = pos->z;
    pos->x = x * c - z * s;
    pos->z = x * s + z * c;
}

void func_free_01F58910(Vec4 *pos, int angle)
{
    float radians = (((angle + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
    float s = func_001B51E8(radians);
    float c = cosf(radians);
    float y = pos->y, z = pos->z;
    pos->y = y * c - z * s;
    pos->z = y * s + z * c;
}
