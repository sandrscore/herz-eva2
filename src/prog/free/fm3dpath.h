#ifndef FM3DPATH_H
#define FM3DPATH_H

struct PathRequest {
    Vec4 pos;
    MoveKind kind;
    int map, x18, x1C;
    int flags;
    void *path;
    int count, options, rot, x34;
    char pad38[8];
};

struct PathState {
    char pad0[0x810];
    PathRequest request;
    char pad850[0x12];
    unsigned char result;
    unsigned char driver;
    short count;
    char pad866[0x86];
    int init_step;
    char pad8F0[8];
    unsigned short heading;
    char pad8FA[0x37A];
    int exit_step;
    char padC78[0x18];
};

extern int func_free_01F53F68(int cid, PathRequest *request, Vec4 *goal);
extern int func_free_01F54810(int cid, PathState *state, int map, Vec4 *goal);
extern int func_free_01F57788(int cid, Vec4 *goal, PathState *trace, const char *who);

#endif
