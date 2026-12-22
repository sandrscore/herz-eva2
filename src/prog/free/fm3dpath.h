#ifndef FM3DPATH_H
#define FM3DPATH_H
#include "fmpotent.h"

struct PathRequest {
    Vec4 pos;
    MoveKind kind;
    int map, x18, x1C;
    int flags;
    PathPoint *path;
    int count, options, rot, x34;
    char pad38[8];
};

struct PathState {
    PathPoint positions[64];
    PathPoint direction[64];
    MapMesh mesh;
    int x80C;
    PathRequest request;
    HHObject *object;
    short from_x, from_z, to_x, to_z;
    short start_tri, end_tri;
    unsigned char cid, map;
    unsigned char result;
    unsigned char driver;
    short count;
    short route[63];
    int phase, failure;
    int init_step;
    int turn_step, turn_delta;
    union {
        int rotation;
        unsigned short heading;
    };
    int speed;
    int point, progress, x908;
    int angles[8];
    int cursor;
    int distance[17];               /* +0x930 previous distance by character */
    Vec4 target;                    /* +0x980 */
    Vec4 previous;
    int x9A0;
    Potential potential;            /* +0x9B0 */
    Vec4 xB20;
    union {                         /* stores here are ordered as through a union */
        WorldPos samples[16];
        float sample_values[16][4];
    };
    float sample_speed[16];
    int sample_count;
    int exit_step;
    char padC78[0xC];
    int door_started;
    char padC88[8];
};

extern int func_free_01F53F68(int cid, PathRequest *request, Vec4 *goal);
extern int func_free_01F54810(int cid, PathState *state, int map, Vec4 *goal);
extern int func_free_01F57528(int cid, Vec4 *goal, PathState *env, const char *who);
extern int func_free_01F57788(int cid, Vec4 *goal, PathState *trace, const char *who);

#endif
