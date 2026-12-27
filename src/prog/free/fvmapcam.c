#include "common.h"
#include "desktop_place.h"
#include "fvmap.h"

struct CameraParams {
    Vec4 points[5];
    GimmickPos anchor[17];
    short path_size, path_count;
    short positions, position_count;
    short hidden_size, hidden_count;
    GimmickPos *path;
    GimmickPos *position;
    int *hidden;
    char pad178[8];
};

/* The part of a camera's work that limits its angles. */
struct CameraLimit {
    char pad0[0x1D0];
    unsigned short x, y;
    unsigned short width, height;   /* +0x1D4 */
    char pad1D8[0x3C];
    HHObject *target;               /* +0x214 */
};

extern float func_001B5360(float x);                                 /* asinf */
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
            data->anchor[index].x = record.point.x;
            data->anchor[index].y = record.point.y;
            data->anchor[index].z = record.point.z;
        }
        break;
    }
}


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

#ifdef EVA2_DESKTOP
extern void desktop_map_part_beside(int id);                       /* fvmap.c */
extern void desktop_map_part_continue(const char *id, int axis, float at, float length, HHObject *camera);

/* Pieces of a map that a camera hides because 4:3 does not show the hole. */
static void show_beside(const char *camera, CameraParams *data)
{
    static const struct { char camera[24], part[8]; } parts[] = {
        { "x_02_camera_02", "M002" }, { "x_02_camera_02", "M00E" },
        { "x_07_camera_01_bath_c", "M01E" },
        { "x_21_camera_02_class_e", "M007" }, { "x_21_camera_07_class_e", "M006" },
    };
    int i, j;

    for (i = 0; camera && i < sizeof(parts) / sizeof(parts[0]); i++) {
        if (func_001BE594(camera, parts[i].camera))
            continue;
        for (j = 0; j < data->hidden_count; j++)
            if (data->hidden[j] == *(const int *)parts[i].part)
                desktop_map_part_beside(data->hidden[j]);
    }
}

/* Cameras outside a room, whose walls and floor end at the plane of the wall that is left out. And
 * the photos behind the classroom's windows: town on one side, trees on the other. They meet just
 * beside the 4:3 picture, so there the one that the camera looks at goes on in front of the other. */
static void show_continued(HHObject *camera, const char *name)
{
    enum { X, Y, Z };
    static const struct { char camera[24]; int axis; float at; char part[8]; float length; int photo; } parts[] = {
        { "x_02_camera_02", X, -1.76f, "M029", 1.0f },
        { "x_04_camera_01_shinji_c", Z, 6.88f, "M012" },
        { "x_05_camera_01_asuka_c", Z, 6.88f, "M015" }, { "x_05_camera_01_asuka_c", Z, 6.88f, "M00F" },
        { "x_06_camera_01_misato_a", Z, -5.85f, "M019" }, { "x_06_camera_01_misato_a", Z, -5.85f, "M01B" },
        { "x_06_camera_01_misato_a", Z, -5.85f, "M00E" }, { "x_06_camera_01_misato_a", Z, -5.85f, "M01F" },
        { "x_07_camera_01_bath_c", Z, 3.52f, "M01C" }, { "x_07_camera_01_bath_c", Z, 3.52f, "M028" },
        { "x_07_camera_01_bath_c", Z, 3.52f, "M00D" }, { "x_07_camera_01_bath_c", Z, 3.383f, "M028" },
        { "x_21_camera_01_class_e", X, -6.07f, "M000" }, { "x_21_camera_01_class_e", X, -6.07f, "M007" },
        { "x_21_camera_02_class_e", X, -6.07f, "M000" }, { "x_21_camera_02_class_e", X, -6.07f, "M007" },
        { "x_21_camera_03_class_e", X, -6.07f, "M000" }, { "x_21_camera_03_class_e", X, -6.07f, "M006" },
        { "x_21_camera_03_class_e", X, -6.07f, "M005" },
        { "x_21_camera_07_class_e", X, -6.07f, "M000" }, { "x_21_camera_07_class_e", X, -6.07f, "M006" },
        { "x_21_camera_07_class_e", X, -6.07f, "M005" },
        { "x_21_camera_06_class_a", Z, -1.97f, "M008", 6.0f, 1 },
        { "x_21_camera_05_class_c", Z, -2.14f, "M008", 6.0f, 1 },
    };
    int i;

    desktop_model_continue_none();
    for (i = 0; name && i < sizeof(parts) / sizeof(parts[0]); i++)
        if (!func_001BE594(name, parts[i].camera))
            desktop_map_part_continue(parts[i].part, parts[i].axis, parts[i].at,
                                      parts[i].length ? parts[i].length : 3.0f,
                                      parts[i].photo ? camera : NULL);
}
#endif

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
#ifdef EVA2_DESKTOP
    show_continued(camera, name);
#endif
    if (special) {
        func_free_01F72CA8(1);
    } else {
        data = camera->userparam;
        if (data) {
            for (i = 0; i < data->hidden_count; i++)
                func_free_01F597C0(data->hidden[i], 0);
#ifdef EVA2_DESKTOP
            show_beside(name, data);
#endif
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

static inline float ang2rad(int a)
{
    return (((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
}

int func_free_01F5A850(float *angles, float *original)
{
    Vec4 direction, eye, target;
    struct CameraLimit *limit;
    HHObject *camera = func_free_01F5A680(), *aim;
    int x, y, delta;
    if (!camera)
        return 0;
    limit = camera->work;
    aim = limit->target;
    if (!aim)
        return 0;
    func_00121AA8(camera, &eye.x);
    func_00121AA8(aim, &target.x);
    direction.x = target.x - eye.x;
    direction.y = target.y - eye.y;
    direction.z = target.z - eye.z;
    direction.w = target.w - eye.w;
    sceVu0Normalize(&direction.x, &direction.x);
    angles[0] = func_001B5360(-direction.y);
    angles[1] = func_001B5378(direction.x, direction.z);
    angles[2] = 0;
    if (original) {
        original[0] = angles[0];
        original[1] = angles[1];
    }
    x = rad2ang(angles[0]);
    y = rad2ang(angles[1]);
    delta = angle_delta(x, limit->x);
    if (delta < -limit->width)
        x = (limit->x - limit->width) & 0xFFFF;
    if (delta > limit->width)
        x = (limit->x + limit->width) & 0xFFFF;
    delta = angle_delta(y, limit->y);
    if (delta < -limit->height)
        y = (limit->y - limit->height) & 0xFFFF;
    if (delta > limit->height)
        y = (limit->y + limit->height) & 0xFFFF;
    angles[0] = ang2rad(x);
    angles[1] = ang2rad(y);
    return 1;
}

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

int func_free_01F5AD68(void)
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
                func_free_01F5AE08(data);
                break;
            default:
                func_free_01F5AE08(data);
                break;
            }
        }
    }
}

void func_free_01F5ADE0(CameraParams *data)
{
    if (data->positions > 0)
        func_free_01F5A428(data->position);
}

void func_free_01F5AE08(CameraParams *data)
{
    func_free_01F5AE20(data, data->path);
}

static inline float camera_distance(Vec4 *a, Vec4 *b)
{
    Vec4 d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
}

void func_free_01F5AE20(CameraParams *data, GimmickPos *center)
{
    Vec4 pos, best, hit, look;
    float dx, dz, far, total, length;
    int i, none, side;
    GimmickPos *a, *b;
    if (!D_free_01FD9450.follow)
        return;
    pos = *(Vec4 *)D_free_01FD9450.follow->pos;
    none = 1;
    far = 0.0f;
    dx = pos.x - center->x;
    dz = pos.z - center->z;
    for (i = 0; i < data->position_count; i++) {
        float px, pz, ex, ez, det;
        a = &data->position[i];
        b = &data->position[(i + 1) % data->position_count];
        px = center->x - a->x;
        pz = center->z - a->z;
        ex = b->x - a->x;
        ez = b->z - a->z;
        det = ex * dz - dx * ez;
        if (det != 0.0f) {
            float t = (px * dz - dx * pz) / det;
            if (t >= 0.0f && t <= 1.0f) {
                float distance;
                *(GimmickPos *)&hit = *a;
                hit.x += ex * t;
                hit.y += (b->y - a->y) * t;
                hit.z += ez * t;
                distance = camera_distance(&pos, &hit);
                if (distance > far) {
                    far = distance;
                    none = 0;
                    best = hit;
                }
            }
        }
    }
    if (none) {
        a = data->position;
        b = &data->position[data->position_count - 1];
        side = func_00135448(&pos.x, &a->x, &b->x);
        if (side == func_00135448(&pos.x, &a->x, &center->x))
            *(GimmickPos *)&best = *b;
        else
            *(GimmickPos *)&best = *a;
    }
    func_free_01F5A428((GimmickPos *)&best);
    total = sqrtf((best.x - center->x) * (best.x - center->x) + (best.z - center->z) * (best.z - center->z));
    length = sqrtf((best.x - pos.x) * (best.x - pos.x) + (best.z - pos.z) * (best.z - pos.z));
    look = *(Vec4 *)D_free_01FD9450.target->pos;
    look.y = best.y + (center->y - best.y) * length / total;
    set_position(D_free_01FD9450.target, (GimmickPos *)&look);
}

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

#define AS_POS(p) (*(GimmickPos *)(p))
#define ROUND_UP(x) ((int)-floorf(-(x)))

struct CameraAngles {
    int x, y, z, w;
};

static inline int whole_degrees(int angle)
{
    return (angle & 0xFFFF) * 360 / 65536;
}

/* Moves the free camera with the pad until L3 or R3 is pressed. */
void func_free_01F5B4B8(HHObject *unused, Vec4 *outpos, CameraAngles *outangles)
{
    Vec4 pos = { 0, 1.0f, 0, 0 };
    CameraAngles angles = { 0, 0, 0, 0 };
    short rect[4] = { 0, 0, 200, 40 };
    HHObject *camera, *text, *back;
    int buttons, visible;
    camera = func_free_01F5A680();
    if (camera) {
        pos = *(Vec4 *)camera->pos;
        func_001218B0(camera, &angles.x);
    }
    if (outpos)
        AS_POS(&pos) = AS_POS(outpos);
    if (outangles)
        angles = *outangles;
    func_00112DA0((HHCamera *)D_free_01FD9450.manual, NULL);
    set_position(D_free_01FD9450.manual, (GimmickPos *)&pos);
    hhObjectEulerSet(D_free_01FD9450.manual, angles.x, angles.y, angles.z);
    text = func_00132968(func_00113968(), 25, 2, 5);
    text->pos[0] = 300.0f;
    text->pos[1] = 20.0f;
    text->flags |= 0x440000;
    func_00132BC8(text, -1);
    func_001213D8(text, 1);
    back = hhPrimCreate(6);
    back->pos[0] = 290.0f;
    back->pos[1] = 15.0f;
    back->flags |= 0x440000;
    func_0012B7A0(back);
    hhPrimAddFRect(back, rect, 0x50202020);
    func_0012B4A8(back);
    func_001213D8(back, 1);
    func_free_01F5A558(D_free_01FD9450.manual);
    D_free_01FD9450.override = 1;
    func_free_01F5A4C8(0);
    visible = func_free_01F597B0();
    while (!((buttons = func_0012A390(0)) & 0x600)) {
        int move, turn;
        if (buttons & 1)
            pos.y += 1.0f / 20.0f;
        if (buttons & 2)
            pos.y -= 1.0f / 20.0f;
        turn = move = 0;
        if (buttons & 0x1000) {
            move = 128;
            turn = 0;
        }
        if (buttons & 0x4000) {
            move = 128;
            turn = 0x8000;
        }
        if (buttons & 0x2000) {
            move = 128;
            turn = 0xC000;
        }
        if (buttons & 0x8000) {
            move = 128;
            turn = 0x4000;
        }
        if (move > 0) {
            pos.x += func_001B51E8(ang2rad(angles.y + turn)) * (1.0f / 20.0f);
            pos.z += cosf(ang2rad(angles.y + turn)) * (1.0f / 20.0f);
        }
        if (buttons & 0x20)
            angles.y -= 182;
        if (buttons & 0x80)
            angles.y += 182;
        if (buttons & 0x10)
            angles.x -= 182;
        if (buttons & 0x40)
            angles.x += 182;
        if (buttons & 0x100)
            func_free_01F5B338(text, back);
        func_free_01F5A428((GimmickPos *)&pos);
        hhObjectEulerSet(D_free_01FD9450.manual, angles.x, angles.y, angles.z);
        hhTextCls(text);
        hhTextPrintf(text, "Pos (%5d,%5d,%5d)\nRot (%5d,%5d,%5d)\n",
            ROUND_UP(pos.x * 100.0f), ROUND_UP(pos.y * 100.0f), ROUND_UP(pos.z * 100.0f),
            whole_degrees(angles.x), whole_degrees(angles.y), whole_degrees(angles.z));
        hhTaskTrans();
    }
    func_free_01F59718(visible);
    hhObjectDestroy(text);
    hhObjectDestroy(back);
    if (outpos)
        *outpos = pos;
    if (outangles)
        *outangles = angles;
}

static inline void draw_camera(float *pos, int *angles)
{
    func_free_01F5B4B8(func_free_01F5A680(), pos, angles);
}

void func_free_01F5BA50(float *pos, int *angles)
{
    draw_camera(pos, angles);
    return;
}

void func_free_01F5BA90(void)
{
    int i, j;
    if (D_free_01FD9450.extra) {
        hhObjectDestroy(D_free_01FD9450.extra);
        D_free_01FD9450.extra = NULL;
        return;
    }
    D_free_01FD9450.extra = hhPrimCreate(10);
    func_00122A40(D_free_01FD9450.extra, 0);
    func_001213D8(D_free_01FD9450.extra, 1);
    D_free_01FD9450.extra->pos[0] = 0;
    D_free_01FD9450.extra->pos[1] = 0;
    D_free_01FD9450.extra->pos[2] = 0;
    D_free_01FD9450.extra->flags |= 0x440000;
    hhObjectEulerSet(D_free_01FD9450.extra, 0x4000, 0, 0);
    D_free_01FD9450.extra->scale[0] = D_free_01FD9450.extra->scale[1] = D_free_01FD9450.extra->scale[2] = 0.01f;
    D_free_01FD9450.extra->flags |= 0x440000;
    D_free_01FD9450.extra->flags = (D_free_01FD9450.extra->flags & ~0x200000) |
        ((D_free_01FD9450.extra->scale[0] != 1.0f || D_free_01FD9450.extra->scale[1] != 1.0f || D_free_01FD9450.extra->scale[2] != 1.0f) << 21);
    func_001229B8(D_free_01FD9450.extra, 2, 2);
    func_0012B458(D_free_01FD9450.extra);
    func_0012B7A0(D_free_01FD9450.extra);
    for (i = 0; i < D_free_01FD9450.count; i++) {
        CameraParams *data = D_free_01FD9450.camera[i]->userparam;
        if (data) {
            for (j = 0; j < data->position_count; j++) {
                short tri[6];
                int x = data->position[j].x * 100.0f;
                int z = data->position[j].z * 100.0f;
                tri[0] = x;
                tri[1] = z;
                tri[2] = x - 5;
                tri[3] = z - 5;
                tri[4] = x + 5;
                tri[5] = z - 5;
                hhPrimAddFTri(D_free_01FD9450.extra, tri, 0x800000FF);
                if (data->position_count >= 2) {
                    int next = (j + 1) % data->position_count;
                    hhPrimAddFLine(D_free_01FD9450.extra, data->position[j].x * 100.0f, data->position[j].z * 100.0f,
                                   data->position[next].x * 100.0f, data->position[next].z * 100.0f, 0x8000FFFF);
                }
            }
        }
    }
    func_0012B4A8(D_free_01FD9450.extra);
}

char *func_free_01F5BD30(void)
{
    if (!D_free_01FD94A8)
        return NULL;
    return func_free_01F599A0(D_free_01FD94A8->id);
}
