#include "common.h"
#include "desktop_place.h"
#include "fvmap.h"

typedef struct MapInfo {
    char *archive;
    int model, type;
    float height;
    int music, sound, resident, group;
} MapInfo;

typedef struct MapSettings {
    int kind, id, x8, region_count;
    float r, g, b;
} MapSettings;

typedef struct MapName {
    int name, code;
} MapName;

extern MapInfo D_free_01F8A798[48];
extern MapSettings D_free_01F8AD98, D_free_01FD9420;
extern int D_free_01FD943C, D_free_01FD9440, D_free_01FD9444, D_free_01FD9448;
extern HHObject *D_free_01FD8850, *D_free_01FD885C;
extern char *D_free_01FD8854;
extern MapName *D_free_01FD8858;
extern int D_free_01FD8A60[48];
extern unsigned char D_free_01FD8B20[48][48];

static inline void set_ambient(void)
{
    hhLightColorRGBSet(func_00139138()->ambient, D_free_01FD9420.r, D_free_01FD9420.g, D_free_01FD9420.b);
}

void func_free_01F589B0(void)
{
    int i, j;
    D_free_01FD943C = -1;
    D_free_01FD9444 = -1;
    D_free_01FD9440 = 0;
    func_free_01F58B68();
    func_free_01F58BB8();
    set_ambient();
    D_free_01FD9448 = -1;
    func_free_01F59D58();
    func_free_01F5BD68();
    func_free_01F5EF78();
    func_free_01F72BC8();
    for (i = 0; i < 48; i++) {
        for (j = 0; j < 48; j++) {
            D_free_01FD8B20[i][j] = 0;
            if (D_free_01F8A798[i].model == D_free_01F8A798[j].model)
                D_free_01FD8B20[i][j] = D_free_01F8A798[i].model != 0;
        }
    }
}

void func_free_01F58AB0(void)
{
    func_00139158(func_00139138(), NULL);
    func_free_01F72C28();
    func_free_01F5EF88();
    func_free_01F5BF48();
    func_free_01F59198(D_free_01FD943C);
    func_free_01F58B68();
    func_free_01F58BB8();
    func_free_01F59DF8();
    if (D_free_01FD9448 >= 0)
        func_00114F88(D_free_01FD9448);
    D_free_01FD9448 = -1;
    if (D_free_01FD885C) {
        hhObjectDestroy(D_free_01FD885C);
        D_free_01FD885C = NULL;
    }
}

void func_free_01F58B68(void)
{
    D_free_01FD9420 = D_free_01F8AD98;
}

static inline void reset_map(void)
{
    func_free_01F59E90();
    func_free_01F5C018();
    func_001BD148(D_free_01FD8A60, 0, sizeof(D_free_01FD8A60));
}

void func_free_01F58BB8(void)
{
    reset_map();
    return;
}

static inline void set_map(int map)
{
    int *current = &D_free_01FD943C;
    func_free_01F72C70();
    func_free_01F590E8(map);
    *current = map;
    if (map > 0)
        func_free_01F58C40(map);
}

void func_free_01F58BF0(int map, int *options)
{
    set_map(map);
    return;
}

static inline void start_map_music(int map)
{
    int music;
    func_free_01F41048();
    music = func_free_01F58C98(map);
    if (music) {
        D_free_01FD9444 = music;
        func_free_01F40D00(music);
        return;
    }
    func_free_01F40D00(0);
}

void func_free_01F58C40(int map)
{
    start_map_music(map);
    return;
}

extern int *D_free_01F8AE78[4];

int func_free_01F58C98(int map)
{
    MapInfo *info = &D_free_01F8A798[map];
    int music = D_free_01F8A798[map].music;
    /* Maps 1 through 7 share the mansion archive. In the next group,
     * the last three maps have a daytime track. */
    if (info->archive && map > 0 && map >= 8 && map < 22 && map >= 19) {
        unsigned int time = func_0015AF80();
        if (time < 420 || time >= 1050)
            music = -1;
    }
    if (func_00164CA0(0xB23)) {
        int group = D_free_01F8A798[map].group;
        int track = 0;
        if ((unsigned int)group < 4)
            track = D_free_01F8AE78[group][func_00167EE0()];
        if (track)
            music = track;
        func_00164C18(0xB23, 0);
    }
    if (func_00164CA0(0xA17))
        music = 14;
    if (map == 25)
        music = 10;
    return music;
}

static inline void select_map(int map)
{
    D_free_01FD943C = map;
    if (D_free_01FD8850) {
        func_free_01F5C058();
        func_free_01F69310(D_free_01FD943C);
        func_free_01F5AAB0(D_free_01F8A798[D_free_01FD943C].height);
    }
}

void func_free_01F58DA0(int map)
{
    select_map(map);
    return;
}

void func_free_01F58E00(void)
{
    func_free_01F72C70();
    func_free_01F59198(D_free_01FD943C);
    D_free_01FD943C = -1;
    if (func_free_01F41018())
        func_free_01F40DA0(60);
}

int func_free_01F58E58(int map)
{
    int load = 0;
    char *old, *next;
    if (D_free_01FD943C == map)
        return 0;
    old = NULL;
    if (D_free_01FD943C >= 0)
        old = D_free_01F8A798[D_free_01FD943C].archive;
    next = D_free_01F8A798[map].archive;
    if (next) {
        load = 1;
        if (old)
            load = func_001BE594(old, next) != 0;
    }
    return load;
}

int func_free_01F58ED8(int map)
{
    int result = 0;
    if (D_free_01FD943C >= 0 && D_free_01FD943C != map) {
        int unload = 0;
        char *old = D_free_01F8A798[D_free_01FD943C].archive;
        char *next = D_free_01F8A798[map].archive;
        if (old) {
            unload = 1;
            if (next)
                unload = func_001BE594(old, next) != 0;
        }
        result = D_free_01FD8850 ? unload : 0;
    }
    return result;
}

int func_free_01F58F50(int map)
{
    char *old, *next;
    int current;
    if (!D_free_01FD8850)
        return 0;
    current = D_free_01FD943C;
    if (current < 0)
        return 0;
    old = D_free_01F8A798[current].archive;
    if (!old)
        return 0;
    next = D_free_01F8A798[map].archive;
    if (!next)
        return 0;
    return !func_001BE594(next, old);
}

int func_free_01F58FC0(void)
{
    return D_free_01FD8850 != NULL;
}

int func_free_01F58FD0(int map, signed char *maps, int capacity)
{
    int i, count;
    char *name;
    if (capacity <= 0)
        return 0;
    name = D_free_01F8A798[map].archive;
    if (!name)
        return 0;
    count = 0;
    for (i = 1; i < 48; i++) {
        char *other = D_free_01F8A798[i].archive;
        if (other && !func_001BE594(name, other)) {
            maps[count++] = i;
            if (count >= capacity)
                break;
        }
    }
    return count;
}

int func_free_01F590A0(int from, int to)
{
    if ((unsigned)from >= 48 || to < 0 || to >= 48)
        return 0;
    return D_free_01FD8B20[from][to];
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0A18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0A20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0A28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0A30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0A38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0A40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0A48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0A50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0A58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0A60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0A68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0A70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0A78);

void func_free_01F590E8(int map)
{
    char path[32];
    int archive = -1;
    func_001BE248(path, "map/%s.har", D_free_01F8A798[map].archive);
    if (!D_free_01F8A798[map].resident) {
        archive = hhFileArchiveLoad(path);
        func_0015B928(archive);
    }
    func_free_01F591B0(D_free_01F8A798[map].model, archive);
    D_free_01FD943C = map;
    func_free_01F5EFA8();
    if (archive >= 0)
        func_00114F88(archive);
    return;
}

void func_free_01F59198(int map)
{
    func_free_01F59618();
}

static inline void load_map_model(int model, int archive)
{
    int i;
    HHObject *obj;
    func_free_01F58B68();
    func_free_01F58BB8();
    hhObjectUserParamFuncSet(func_free_01F59EE0, 1, 11);
    hhObjectUserParamFuncSet(func_free_01F5C120, 12, 13);
    hhObjectUserParamFuncSet(func_free_01F593E0, 24, 24);
    hhObjectUserParamFuncSet(func_free_01F593E0, 9, 9);
    hhObjectUserParamFuncSet(func_free_01F593E0, 25, 25);
    D_free_01FD8850 = hhObjectGetByID(model);
    if (func_00127490(D_free_01FD8850, model))
        func_00127648(D_free_01FD8850);
    func_free_01F582C0(D_free_01FD8850, 0x87);
    func_00122F50();
    if (!D_free_01FD8850)
        func_001051D0("fvmap.c", 0x370, "MapModel != NULL");
    for (i = 0; i < 64; i++) {
        obj = func_00122BA0(D_free_01FD8850, "DC0", i);
        if (obj) {
            func_free_01F5C3C0(obj, D_free_01FD9420.id);
            D_free_01FD9420.id++;
        }
    }
    for (i = 0; i < 8; i++) {
        obj = func_00122BA0(D_free_01FD8850, "DAL", i);
        if (obj) {
            func_free_01F5C3C0(obj, D_free_01FD9420.id);
            D_free_01FD9420.id++;
        }
    }
    for (i = 0; i < 16; i++) {
        obj = func_00122BA0(D_free_01FD8850, "C000", i);
        if (obj)
            func_free_01F5A2B0(obj, i);
    }
    func_free_01F5A750();
    D_free_01FD8854 = func_free_01F58778(archive, 0x2080001);
    D_free_01FD8858 = func_free_01F58778(archive, 0x2080002);
    func_free_01F72770();
    func_free_01F72CA8(0);
    func_0014A910();
}

void func_free_01F591B0(int model, int archive)
{
    load_map_model(model, archive);
    return;
}

extern HHObject *D_free_01FD8860[128];
extern int D_free_01FB0AC8[8], D_free_01FB0AE8[8], D_free_01FB0B08[8];

typedef struct MapBounds {
    struct { float x, y, z; } point[2];
} MapBounds;

typedef struct MapRegion {
    WorldPos corner[8];
    int x80, map, x88, x8C;
} MapRegion;

static inline void map_region_callback(HHObject *obj, void (*callback)(HHObject *, void *, int, int))
{
    if (obj->note_func)
        func_001433A8("[警告] イベント処理コールバックを上書きします。\n");
    obj->note_func = callback;
    obj->notemask |= 2;
}

void func_free_01F593E0(HHObject *obj, int kind, void *data)
{
    MapRegion *region = obj->userparam;
    if (!region) {
        region = func_0014A740(sizeof(MapRegion), 1);
        obj->userparam = region;
        map_region_callback(obj, func_free_01F596C0);
        if (D_free_01FD9420.region_count < 128) {
            D_free_01FD8860[D_free_01FD9420.region_count] = obj;
            D_free_01FD9420.region_count++;
        }
    }
    switch (kind) {
    case 25: {
        MapBounds bounds = *(MapBounds *)data;
        Vec4 pos = *(Vec4 *)obj->pos;
        Vec4 scale = *(Vec4 *)obj->scale;
        int i;
        for (i = 0; i < 8; i++) {
            region->corner[i].x = pos.x + scale.x * bounds.point[D_free_01FB0AC8[i]].x;
            /* The original uses the X transform for Y as well. */
            region->corner[i].y = pos.x + scale.x * bounds.point[D_free_01FB0AE8[i]].y;
            region->corner[i].z = pos.z + scale.z * bounds.point[D_free_01FB0B08[i]].z;
        }
        break;
    }
    case 24: {
        unsigned short map = *(unsigned short *)data;
        if (map <= 48) {
            region->map = (short)map;
            func_free_01F5C5B8(obj, region->map);
            func_free_01F5C740(obj, region->map);
        }
        break;
    }
    }
}

static inline void release_map(void)
{
    func_free_01F5F078();
    D_free_01FD943C = -1;
    func_free_01F5A2A0();
    if (D_free_01FD8854) {
        func_0014A530(D_free_01FD8854);
        D_free_01FD8854 = NULL;
    }
    if (D_free_01FD8858) {
        func_0014A530(D_free_01FD8858);
        D_free_01FD8858 = NULL;
    }
    if (D_free_01FD8850) {
        hhObjectDestroy(D_free_01FD8850);
        D_free_01FD8850 = NULL;
    }
    func_free_01F58B68();
    func_free_01F58BB8();
}

void func_free_01F59618(void)
{
    release_map();
    return;
}

static inline void release_map_data(HHObject *object, int mask)
{
    if (mask == 2 && object->userparam)
        func_0014A530(object->userparam);
}

void func_free_01F596C0(HHObject *object, void *param, int mask, int arg)
{
    release_map_data(object, mask);
    return;
}

static inline void set_map_alpha(int alpha)
{
    func_free_01F581B0(D_free_01FD8850, alpha);
}

void func_free_01F596F0(int alpha)
{
    set_map_alpha(alpha);
    return;
}

void func_free_01F59718(int visible)
{
    D_free_01FD9440 = visible;
    if (D_free_01FD8850)
        func_001213D8(D_free_01FD8850, visible);
    if (visible) {
        func_free_01F5A378(func_free_01F5A328());
        func_free_01F5A4C8(1);
        set_ambient();
    }
}

int func_free_01F597B0(void)
{
    return D_free_01FD9440;
}

static inline void set_node_enabled(HHObject *object, int enabled)
{
    func_00123280(object, enabled);
}

static inline void enable_map_part(HHObject **object, int id, int enabled)
{
    *object = func_001214A8(D_free_01FD8850, id);
    if (!*object)
        func_free_01F599A0(id);
    else
        func_00123280(*object, enabled);
}

void func_free_01F597C0(int id, int enabled)
{
    HHObject *object;
    enable_map_part(&object, id, enabled);
}

#ifdef EVA2_DESKTOP
void desktop_map_part_beside(int id)
{
    HHObject *object = func_001214A8(D_free_01FD8850, id);

    if (object)
        desktop_show_beside(object, 1);
}

void desktop_map_part_continue(const char *id, int axis, float at, float length, HHObject *camera)
{
    HHObject *object = D_free_01FD8850 ? func_001214A8(D_free_01FD8850, *(const int *)id) : NULL;

    if (object)
        desktop_model_continue(object, axis, at, length, camera);
}
#endif

void func_free_01F59828(int enabled)
{
    if (D_free_01FD8850)
        func_00122D00(D_free_01FD8850, func_free_01F59860, &enabled);
}

void func_free_01F59860(HHObject *object, void *arg)
{
    set_node_enabled(object, *(int *)arg);
    return;
}

int func_free_01F59880(void)
{
    return D_free_01FD943C;
}

int func_free_01F59890(void)
{
    return D_free_01FD9420.id;
}

int func_free_01F598A0(int map)
{
    int result = -1;
    if ((unsigned)map < 48)
        result = D_free_01F8A798[map].type;
    return result;
}

int func_free_01F598C8(int map)
{
    int result = 0;
    if ((unsigned)map < 48)
        result = D_free_01F8A798[map].sound;
    return result;
}

int func_free_01F598F0(int map)
{
    int volume = 127;
    switch (func_free_01F598C8(map)) {
    case 67:
        if (map == 21)
            volume = func_free_01F5F148(37);
        break;
    case 70:
        volume = 63;
        break;
    }
    return volume;
}

HHObject *func_free_01F59960(const char *name)
{
    int id = func_free_01F59A60(name);
    if (id)
        return func_001214A8(D_free_01FD8850, id);
    return NULL;
}

char *func_free_01F599A0(int id)
{
    int code[2];
    code[0] = id;
    code[1] = 0;
    return func_free_01F599C8((char *)code);
}

char *func_free_01F599C8(const char *code)
{
    char *name = NULL;
    if (D_free_01FD8854 && D_free_01FD8858) {
        MapName *entry;
        for (entry = D_free_01FD8858; entry->name >= 0; entry++) {
            if (!func_001BE594(D_free_01FD8854 + entry->code, code)) {
                name = D_free_01FD8854 + entry->name;
                break;
            }
        }
    }
    return name;
}

int func_free_01F59A60(const char *name)
{
    unsigned char *code;
    if (!D_free_01FD8850)
        return 0;
    code = NULL;
    if (D_free_01FD8854 && D_free_01FD8858) {
        MapName *entry;
        for (entry = D_free_01FD8858; entry->name >= 0; entry++) {
            if (!func_001BE594(D_free_01FD8854 + entry->name, name)) {
                code = (unsigned char *)D_free_01FD8854 + entry->code;
                break;
            }
        }
    }
    if (!code)
        return 0;
    return code[0] | ((unsigned)code[3] << 24) | ((code[2] << 16) | (code[1] << 8));
}

int func_free_01F59B30(int model, int map, int archive)
{
    int cid;
    func_free_01F59618();
    for (cid = PID_BEGIN; cid < PID_MAX; cid++)
        func_free_01F62C70(cid);
    hhTaskTrans();
    hhTaskTrans();
    hhTaskTrans();
    hhTaskTrans();
    func_free_01F591B0(model, archive);
    D_free_01FD943C = map;
    func_free_01F5EFA8();
    return 0;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0AC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0AE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmap", D_free_01FB0B08);

extern int D_free_01F8AE88;

HHObject *func_free_01F59BD0(void)
{
    int win, i, choice;
    MapName *entry;
    char *name;
    if (!D_free_01FD8854 || !D_free_01FD8858)
        return NULL;
    win = func_0014DAB0(0x4000, 50, 19, 8, -1);
    for (entry = D_free_01FD8858, i = 0; entry->name >= 0; entry++, i++)
        func_0014DD50(win, "%s\n", D_free_01FD8854 + entry->name);
    if (D_free_01F8AE88 >= i)
        D_free_01F8AE88 = 0;
    choice = func_0014DDF8(win, D_free_01F8AE88);
    func_0014DC50(win);
    if (choice < 0)
        return NULL;
    i = 0;
    name = NULL;
    for (entry = D_free_01FD8858; entry->name >= 0; entry++, i++) {
        char *candidate = D_free_01FD8854 + entry->name;
        if (i == choice)
            name = candidate;
    }
    if (!name)
        return NULL;
    D_free_01F8AE88 = choice;
    return func_free_01F59960(name);
}

HHObject *func_free_01F59D48(void)
{
    return D_free_01FD8850;
}

static inline void create_map_cameras(void)
{
    HHObject *target;
    D_free_01FD9450.follow = NULL;
    D_free_01FD9450.manual = (HHObject *)func_00112B20();
    func_00112EA0((HHCamera *)D_free_01FD9450.manual, 0, 0x8000, 0, 0x8000);
    D_free_01FD9450.target = hhObjectCreate();
    target = D_free_01FD9450.target;
    target->flags |= 0x440000;
    target->pos[1] = 0.5f;
    target->pos[2] = 0.0f;
    target->pos[0] = 0.0f;
    D_free_01FD9450.parent = hhObjectCreate();
    D_free_01FD9450.callback = func_001171F8(func_free_01F5AB10, NULL, NULL);
    D_free_01FD9450.extra = NULL;
    func_free_01F59E90();
}

void func_free_01F59D58(void)
{
    create_map_cameras();
    return;
}

void func_free_01F59DF8(void)
{
#ifdef EVA2_DESKTOP
    desktop_model_continue_none();      /* it reads the cameras' places */
#endif
    if (D_free_01FD9450.callback) {
        func_001172A0(D_free_01FD9450.callback);
        D_free_01FD9450.callback = NULL;
    }
    if (D_free_01FD9450.target) {
        hhObjectDestroy(D_free_01FD9450.target);
        D_free_01FD9450.target = NULL;
    }
    if (D_free_01FD9450.parent) {
        hhObjectDestroy(D_free_01FD9450.parent);
        D_free_01FD9450.parent = NULL;
    }
    if (D_free_01FD9450.manual) {
        hhObjectDestroy(D_free_01FD9450.manual);
        D_free_01FD9450.manual = NULL;
    }
    if (D_free_01FD9450.extra) {
        hhObjectDestroy(D_free_01FD9450.extra);
        D_free_01FD9450.extra = NULL;
    }
}
