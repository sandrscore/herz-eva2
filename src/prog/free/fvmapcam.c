#ifndef NON_MATCHING
#define EVA2_NO_HEADER_STRINGS /* emitted with the camera parameter loader */
#endif
#include "common.h"
#include "fvmap.h"

struct CameraParams {
    Vec4 points[22];
    short path_size, path_count;
    short positions, position_count;
    short hidden_size, hidden_count;
    GimmickPos *path;
    GimmickPos *position;
    int *hidden;
    char pad178[8];
};

extern HHObject *D_free_01FD9490;
extern HHObject *D_free_01FD9498;
extern HHObject *D_free_01FD94A8;
extern int D_free_01FD94B8, D_free_01FD94BC, D_free_01FD94C0;
extern const char *D_free_01F8AE90[2];
extern int D_free_01F8AE98;

void func_free_01F59E90(void)
{
    int i;
    for (i = 15; i >= 0; i--)
        D_free_01FD9450.camera[i] = NULL;
    D_free_01FD9450.id = 0;
    D_free_01FD9450.previous = -1;
    D_free_01FD9450.count = 0;
    D_free_01FD9450.override = -1;
    D_free_01FD9450.automatic = 0;
    D_free_01FD9450.lock = 0;
}

#ifdef NON_MATCHING /* The final point write lacks two address register copies. */
/* Camera attributes use a 16-bit index followed by unaligned wire data. */
typedef union CameraValue {
    GimmickPos pos;
    short words[8];
} CameraValue;

typedef struct __attribute__((packed)) CameraPoint {
    float x, y, z;
} CameraPoint;

typedef struct CameraSegment {
    CameraPoint start, end;
} CameraSegment;

typedef union __attribute__((packed)) CameraName {
    char name[4];
    short words[2];
} CameraName;

static inline void set_camera_callback(HHObject *camera, void (*callback)(HHObject *, void *, int, int))
{
    if (camera->note_func)
        func_001433A8("[警告] イベント処理コールバックを上書きします。\n");
    camera->note_func = callback;
    camera->notemask |= 2;
}

static inline int camera_range(int degrees)
{
    if (degrees)
        return degrees * 65536 / 360;
    return 0;
}

void func_free_01F59EE0(HHObject *camera, int kind, short *value)
{
    CameraParams *data;
    union {
        CameraPoint point;
        CameraSegment line;
    } record;
    Vec4 *p;

    if (camera->objtype != 0x4143)
        return;
    data = camera->userparam;
    if (!data) {
        data = func_0014A740(sizeof(CameraParams), 1);
        camera->userparam = data;
        set_camera_callback(camera, func_free_01F5A4E0);
    }
    switch (kind) {
    case 1:
        if (!data->position) {
            data->positions = *value;
            data->position = func_0014A420(data->positions * 16);
        }
        break;
    case 2:
        if (data->position && data->position_count < data->positions) {
            ((CameraValue *)data->position)[data->position_count] = *(CameraValue *)value;
            data->position_count++;
        }
        break;
    case 4:
        if (!data->path) {
            data->path_size = *value;
            data->path = func_0014A420(data->path_size * 16);
        }
        break;
    case 3:
        if (data->path && data->path_count < data->path_size) {
            ((CameraValue *)data->path)[data->path_count] = *(CameraValue *)value;
            data->path_count++;
        }
        break;
    case 5:
        if (!data->hidden) {
            data->hidden_size = *value;
            data->hidden = func_0014A420(data->hidden_size * 16);
        }
        break;
    case 6:
        if (data->hidden && data->hidden_count < data->hidden_size) {
            ((CameraName *)data->hidden)[data->hidden_count] = *(CameraName *)value;
            data->hidden_count++;
        }
        break;
    case 7:
        {
            int w = camera_range(value[1]);
            int h = camera_range(value[3]);
            if (w < 0)
                w = -w;
            if (h < 0)
                h = -h;
            func_00112EA0((HHCamera *)camera, value[0] * 65536 / 360,
                          w, ((value[2] + 180) << 16) / 360, h);
        }
        break;
    case 10:
        {
            int i;
            record.line = *(CameraSegment *)(value + 1);
            i = *value * 2;
            p = &data->points[i];
            p->x = record.line.start.x;
            p->y = record.line.start.y;
            p->z = record.line.start.z;
            data->points[i + 1].x = record.line.end.x;
            data->points[i + 1].y = record.line.end.y;
            data->points[i + 1].z = record.line.end.z;
        }
        break;
    case 11:
        {
            int index = *value;
            record.point = *(CameraPoint *)(value + 1);
            data->points[index + 5].x = record.point.x;
            data->points[index + 5].y = record.point.y;
            data->points[index + 5].z = record.point.z;
        }
        break;
    }
}

#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvmapcam", func_free_01F59EE0);
#endif

void func_free_01F5A2A0(void)
{
    D_free_01FD94A8 = NULL;
}

void func_free_01F5A2B0(HHObject *camera, int id)
{
    D_free_01FD9450.camera[id] = camera;
    func_00112DA0((HHCamera *)camera, D_free_01FD9450.target);
    D_free_01FD9450.count++;
}

void func_free_01F5A2F8(HHObject *follow)
{
    D_free_01FD9450.follow = follow;
    func_001214E0(D_free_01FD9450.target, follow);
}

int func_free_01F5A328(void)
{
    int id = D_free_01FD9450.id;
    if (D_free_01FD9450.override)
        id = -1;
    return id;
}

int func_free_01F5A348(void)
{
    return D_free_01FD94B8;
}

int func_free_01F5A358(void)
{
    return D_free_01FD9450.active == D_free_01FD9450.manual;
}

static inline void select_camera(int cameraid)
{
    if (!(cameraid >= 0 && cameraid < D_free_01FD9450.count))
        func_001051D0("fvmapcam.c", 430, "cameraid >= 0 && cameraid < _env.CameraNum");
    if (cameraid != D_free_01FD9450.id) {
        func_free_01F5A558(D_free_01FD9450.camera[cameraid]);
        D_free_01FD9450.previous = D_free_01FD9450.id;
        D_free_01FD9450.id = cameraid;
        D_free_01FD9450.override = 0;
        func_free_01F5A4C8(0);
    }
}

void func_free_01F5A378(int cameraid)
{
    if (!D_free_01FD9450.count) {
        D_free_01FD9450.active = D_free_01FD9450.manual;
        return;
    }
    if (cameraid >= 0 && cameraid < D_free_01FD9450.count)
        select_camera(cameraid);
    return;
}

static inline void set_position(HHObject *camera, GimmickPos *pos)
{
    *(GimmickPos *)camera->pos = *pos;
    camera->flags |= 0x440000;
}

void func_free_01F5A428(GimmickPos *pos)
{
    set_position(func_free_01F5A680(), pos);
}

int func_free_01F5A480(void *pos)
{
    HHObject *camera = func_free_01F5A680();
    if (!camera)
        return 1;
    *(Vec4 *)pos = *(Vec4 *)camera->pos;
    return 0;
}

void func_free_01F5A4C8(int automatic)
{
    D_free_01FD94BC = automatic;
}

void func_free_01F5A4D8(void)
{
}

static inline void release_camera_params(HHObject *camera, void *param, int mask, int arg)
{
    if (mask == 2) {
        CameraParams *data = camera->userparam;
        if (data) {
            if (data->position)
                func_0014A530(data->position);
            if (data->path)
                func_0014A530(data->path);
            if (data->hidden)
                func_0014A530(data->hidden);
            func_0014A530(data);
        }
    }
}

void func_free_01F5A4E0(HHObject *camera, void *param, int mask, int arg)
{
    release_camera_params(camera, param, mask, arg);
    return;
}

static inline void activate_camera(HHObject *camera)
{
    int i, special = 0;
    char *name;
    CameraParams *data;

    func_free_01F59828(1);
    name = func_free_01F599A0(camera->id);
    if (name) {
        for (i = 0; i < 2; i++) {
            if (!func_001BE594(name, D_free_01F8AE90[i])) {
                special = 1;
                break;
            }
        }
    }
    if (special) {
        func_free_01F72CA8(1);
    } else {
        data = camera->userparam;
        if (data) {
            for (i = 0; i < data->hidden_count; i++)
                func_free_01F597C0(data->hidden[i], 0);
        }
        if (camera != D_free_01FD9450.manual)
            func_free_01F72CA8(0);
    }
    D_free_01FD9450.active = camera;
    func_001214E0(camera, D_free_01FD9450.parent);
}

void func_free_01F5A558(HHObject *camera)
{
    activate_camera(camera);
    return;
}

HHObject *func_free_01F5A680(void)
{
    HHObject *camera = NULL;
    if (D_free_01FD9450.id >= 0)
        camera = D_free_01FD9450.camera[D_free_01FD9450.id];
    if (D_free_01FD9450.override)
        camera = D_free_01FD9450.manual;
    return camera;
}

void func_free_01F5A6B8(void *pos, void *rot)
{
    int *angles = rot;
    set_position(D_free_01FD9450.manual, pos);
    hhObjectEulerSet(D_free_01FD9450.manual, angles[0], angles[1], angles[2]);
    func_free_01F5A558(D_free_01FD9450.manual);
    D_free_01FD9450.override = 1;
    D_free_01FD9450.previous = D_free_01FD9450.id;
    D_free_01FD9450.automatic = 0;
    D_free_01FD9450.id = -1;
}

static inline void resume_tracking(void)
{
    func_free_01F51CA0();
    D_free_01FD9450.id = -1;
    D_free_01FD9450.override = 0;
    func_free_01F5A4C8(1);
    func_free_01F5ABB0();
}

void func_free_01F5A750(void)
{
    resume_tracking();
    return;
}

int func_free_01F5A790(void *angles, void *original)
{
    int result;
    if (func_free_01F5A358())
        result = func_free_01F5A7E8(angles, original);
    else
        result = func_free_01F5A850(angles, original);
    return result;
}

int func_free_01F5A7E8(float *angles, GimmickPos *original)
{
    func_00121888(D_free_01FD9498, angles);
    if (original)
        *original = *(GimmickPos *)angles;
    return 1;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmapcam", func_free_01F5A850);

void func_free_01F5AAA0(int lock)
{
    D_free_01FD94C0 = lock;
}

void func_free_01F5AAB0(float height)
{
    HHObject *target = D_free_01FD9490;
    if (target) {
        target->pos[0] = 0;
        target->pos[1] = height;
        target->pos[2] = 0;
        target->flags |= 0x440000;
    }
}

float func_free_01F5AAE0(void)
{
    Vec4 pos;
    pos.y = 0;
    if (D_free_01FD9490)
        pos = *(Vec4 *)D_free_01FD9490->pos;
    return pos.y;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmapcam", D_free_01FB0C70);
INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmapcam", D_free_01FB0C88);

static inline void update_camera(void)
{
    func_0012E410("Free3DUpdate");
    if (func_free_01F58FC0()) {
        func_free_01F5ABB0();
        func_free_01F5AD68();
        func_free_01F5B228();
        func_free_01F5AB78();
    }
    func_0012E5E0("Free3DUpdate");
}

void func_free_01F5AB10(HHObject *self, void *work)
{
    update_camera();
    return;
}

static inline void apply_camera(void)
{
    HHObject *active = D_free_01FD94A8;
    func_00139158(func_00139138(), active);
}

void func_free_01F5AB78(void)
{
    apply_camera();
    return;
}

void func_free_01F5ABB0(void)
{
    if (D_free_01FD9450.automatic && D_free_01FD9450.follow) {
        Vec4 pos = *(Vec4 *)D_free_01FD9450.follow->pos;
        int id = func_free_01F6D158(func_free_01F59880(), &pos, D_free_01F8AE98);
        D_free_01F8AE98 = id;
        if (D_free_01FD9450.id < 0 && !func_free_01F5AC80()) {
            D_free_01FD9450.id = -1;
            if (id < 0)
                id = D_free_01FD9450.previous;
        }
        if (id >= 0 && D_free_01FD9450.id != id) {
            func_free_01F5A378(id);
            func_free_01F5A4C8(1);
        }
    }
}

int func_free_01F5AC80(void)
{
    HHCamera *camera = func_00139138()->camera;
    Vec4 eye, pos;
    sceVu0FVECTOR screen;
    HHObject *probe;
    if (!camera)
        return 0;
    func_00112A28(camera);
    eye = *(Vec4 *)D_free_01FD9450.manual->pos;
    pos = *(Vec4 *)D_free_01FD9450.follow->pos;
    pos.y = eye.y;
    probe = hhObjectCreate();
    set_position(probe, (GimmickPos *)&pos);
    func_00123AB8(probe, screen);
    hhObjectDestroy(probe);
    return screen[0] >= 0 && screen[0] <= 512;
}

#ifdef NON_MATCHING /* The switch arms end in sibling jumps instead of calls. */
void func_free_01F5AD68(void)
{
    HHObject *camera = func_free_01F5A680();
    if (camera) {
        CameraParams *data = camera->userparam;
        if (data) {
            switch (data->path_count) {
            case 0:
                func_free_01F5ADE0(data);
                break;
            case 1:
            default:
                func_free_01F5AE08(data);
                break;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvmapcam", func_free_01F5AD68);
#endif

void func_free_01F5ADE0(CameraParams *data)
{
    if (data->positions > 0)
        func_free_01F5A428(data->position);
}

void func_free_01F5AE08(CameraParams *data)
{
    func_free_01F5AE20(data, data->path);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmapcam", func_free_01F5AE20);

void func_free_01F5B228(void)
{
    Vec4 target, eye, delta;
    float length;
    if (!func_free_01F5A680() || !D_free_01FD9450.follow)
        return;
    target = *(Vec4 *)D_free_01FD9450.follow->pos;
    func_free_01F5A480(&eye);
    delta.x = (target.x - eye.x) / 3.0f;
    delta.y = 0.0f;
    delta.z = (target.z - eye.z) / 3.0f;
    length = sqrtf(delta.x * delta.x + delta.z * delta.z);
    if (length < 1.0f)
        return;
    length = (length - 1.0f) / length;
    delta.x *= length;
    delta.z *= length;
}

void func_free_01F5B318(void)
{
    func_free_01F5BA50(0, 0);
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmapcam", D_free_01FB0CA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmapcam", D_free_01FB0CC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmapcam", D_free_01FB0CD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmapcam", D_free_01FB0CF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmapcam", D_free_01FB0D08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmapcam", D_free_01FB0D20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmapcam", D_free_01FB0D38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmapcam", D_free_01FB0D50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmapcam", D_free_01FB0D68);

extern char *D_free_01F8AEA0[9];

/* View options and the snapshot command. */
void func_free_01F5B338(HHObject *guide, HHObject *label)
{
    int item = 0;
    int menu = func_0014DAB0(0x4000, 0x4000, 10, 9, -1);

    func_0014E648(menu, D_free_01F8AEA0, 9);
    while ((item = func_0014DDF8(menu, item)) >= 0) {
        switch (item) {
        case 0:
            func_001213D8(guide, 1);
            func_001213D8(label, 1);
            break;
        case 1:
            func_001213D8(guide, 0);
            func_001213D8(label, 0);
            break;
        case 2:
            func_free_01F74968();
            break;
        case 3:
            func_free_01F749A0();
            break;
        case 4:
            func_free_01F63FA0(1);
            break;
        case 5:
            func_free_01F63FA0(0);
            break;
        case 6:
            func_free_01F72CA8(1);
            break;
        case 7:
            func_free_01F72CA8(0);
            func_free_01F59828(1);
            break;
        case 8:
            func_0014E4A0(menu);
            hhTaskSleep(2);
            func_00140178();
            func_0014E438(menu);
            break;
        }
    }
    func_0014DC50(menu);
}

const short D_free_01FB0DA8[4] __attribute__((aligned(8))) = { 0, 0, 200, 40 };

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmapcam", func_free_01F5B4B8);

static inline void draw_camera(float *pos, int *angles)
{
    func_free_01F5B4B8(func_free_01F5A680(), pos, angles);
}

void func_free_01F5BA50(float *pos, int *angles)
{
    draw_camera(pos, angles);
    return;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmapcam", func_free_01F5BA90);

char *func_free_01F5BD30(void)
{
    if (!D_free_01FD94A8)
        return NULL;
    return func_free_01F599A0(D_free_01FD94A8->id);
}
