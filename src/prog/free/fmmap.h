#ifndef FMMAP_H
#define FMMAP_H
/* Maps and the people on them. */
#include "im.h"
#include "shell.h"

extern HHObject *func_free_01F59BD0(void);

static inline int rad2ang(float a)
{
    return (int)(a * 32768.0f / PI) & 0xFFFF;
}

/* The environment lookup checks the character id, even when no fields are read. */
static inline void check_character(int cid)
{
    func_free_01F62A88(cid);
}

static inline int angle_delta(int target, int current)
{
    int d = (target & 0xFFFF) - (current & 0xFFFF);
    if (d < -0x8000)
        d += 0x10000;
    if (d > 0x8000)
        d -= 0x10000;
    return d;
}

/* One set of character operations for each map mode, including the two
 * implementations for ordinary maps with and without a model. */
struct CharaOps {
    int (*manual)(int);
    int (*move)(int, MovePlan *, int);
    void (*update)(int);
    int (*jump)(int, int);
    int (*motion)(int, int, int);
    int (*play)(int, int);
    int (*wait)(int);
    int (*check)(int);
    int (*end)(int);
    int (*busy)(int);
    int (*reset)(int);
    int (*current)(int);
    int (*turn)(int, int);
    int (*turn_check)(int);
    int (*turn_wait)(int);
    int (*position)(int, void *);
    int (*rotation)(int, int);
    void (*display)(int, int);
    int (*visible)(int, int, int);
    int (*proximity)(int, int);
    int (*distance)(int, int);
    void (*look)(int, int, int, int);
    int (*look_set)(int, int);
    int (*look_check)(int, int);
    int (*look_wait)(int, int);
    int (*clear)(int);
    void (*show)(int, int);
    int (*node)(int, int, int, int);
};

/* A triangle of a map's floor. */
typedef struct MapTri {
    short pt[3];
    short next[3];                  /* the triangle behind each side, or -1 */
} MapTri;

struct MapSpot {
    int map;
    int tri;
};

struct MapMesh {
    short x0;
    short count;
    MapPoint *pt;
    MapTri *tri;
};

/* The three objects held by a character model (fvchara.c). */
struct LightColor {
    float r, g, b, a;
};

typedef struct LightData {
    float dir[4];
    LightColor color;
    float power;
} LightData;

struct HHLight {
    char pad[0xE4];
    LightData *work;
};

typedef struct MotionSlot {
    HHObject *object;
    int thing;
    short x8;
    short state;                    /* 2 requests removal */
    HHObject *lights[4];
} MotionSlot;

struct JointConstraint {
    int target, current;
    int limit, xC, speed, frames;
};

struct JointNode {
    unsigned char x0, parent, accelerate, x3;
    HHObject *object;
    HHObject *enabled;
    HHObject *tip;
    HHObject *active;
    HHObject *base;
    JointConstraint axis[2];
};

/* The archive and joint settings of a character model. */
extern struct CharacterFile {
    char *name;
    int x4, x8;
    float xC, x10, x14;
    int pan, tilt;                  /* +0x18 joint limits */
} D_free_01F8B380[];

struct GimmickPos {
    float x, y, z, w;
};

/* A doorway or border between two maps, and the nearest point on it. */
struct PolygonList {
    unsigned short count, sizes[1];
};

struct MapBoundary {
    short x0, z0, x1, z1;
    short map, x, z, other_map, other_x, other_z;
    short door;
    char pad16[4];
    unsigned char blended;
    char pad1B[5];
};

struct BoundaryHit {
    int distance;
    MapPoint point;
};

struct CharaEnv {
    unsigned char note_index, track, x2;
    char pad3[3];
    unsigned char fixed_light, x7;
    unsigned char x8, query[2], notified;
    char padC[0x14];
    int cid, visible;
    int model;                      /* +0x28 */
    int x2C;
    HHObject *root, *node;
    HHObject *pivot;
    HHObject *parts[2];             /* +0x3C */
    HHObject *body;
    HHObject *shadow;
    char pad4C[0x24];
    int archive, variant;
    HHLight *directional;
    int x7C;
    Vec4 direction, color;
    HHObject *point_lights[2];
    HHObject *near_light[2];        /* +0x0A8 map lights that shine on the person */
    float near_weight[2];
    int near_map[2];
    GimmickPos history[12];         /* light samples, four-byte aligned */
    unsigned int cursor;
    GimmickPos colors[12];
    unsigned int color_cursor;
    float scales[60];               /* +0x248 */
    int scale_cursor;
    char pad33C[0xC4];
    Vec4 target;
    unsigned char marker_moved;     /* +0x410 the ground marker left the person's feet */
    HHObject *marker;
    HHObject *turn_node;
    int yaw, desired_yaw, turn_speed, turn_frame;
    JointNode joint[3];             /* +0x42C */
    int current_motion;             /* clip in low 24 bits, marker in high byte */
    void (*notify)(int, MotionWait *);
    MotionWait *notify_arg;
    float motion_speed;
    int x514;
    int motion;
    int note_count;
    int x520;
    char pad524[0xC];
    Vec4 current_pos, previous_pos;
    Vec4 root_pos;                  /* +0x550 */
    int look_state, look_frame, look_angle;
    HHObject *attachment;
    MotionSlot slot[3];
    HHModel *models[16];
    int model_count;
    HHObject *draw_link;
    HHObject *shadow_nodes[16];     /* +0x60C the parts that cast a shadow */
    int shadow_count;
    HHObject *shadow_root;
    float light_weight;
    short x658;
    unsigned short x65A;
    int draw_priority;
    HHObject **nodes;               /* +0x660 the model's nodes and their saved positions */
    Vec4 *node_pos;
    int node_count;
    char pad66C[4];
};

/* Actions for the objects on a map. */
struct ViewGimmick {
    int id;
    int archive;
    HHObject *parent;
    HHObject *root, *object;
    int visible, x18;
    int action, state;
    float start[4], end[4];
    float speed;                    /* +0x44 */
    int marker, motion;
    int x50;
    HHObject *follow;
    char pad58[8];
    Vec4 origin;
    int turn, yaw;
    char pad78[8];
    Vec4 scale;
    int moving;
    char pad94[12];
    Vec4 velocity, acceleration;
    HHLight *light;
    int playing;
    int alpha, target;
    Vec4 saved_pos;
    int use_saved;
    char padE4[12];
};

#endif
