#ifndef SHELL_H
#define SHELL_H
/* What the free mode keeps about each person (freedb.c). */
#include "im.h"

/* An event. Its own type: the stores show that the original did not use int here. */
typedef enum ImNumber { IM_NUMBER_NONE = -1, IM_NUMBER_WAIT, IM_NUMBER_GO } ImNumber;

typedef struct AIReserve {
    short number, who, map, arg;
} AIReserve;

/* Where a person walks to. */
typedef enum MoveKind { MOVE_NONE, MOVE_MAP, MOVE_SPOT } MoveKind;

struct MovePlan {
    MoveKind kind;
    enum MoveMode { MOVE_MODE_0, MOVE_MODE_1 } x4;
    int x8;
    int map;                        /* +0x0C */
    int x10;
    int count;                      /* +0x14 points in path */
    unsigned short flags;           /* +0x18 1: use the thing on the spot */
    unsigned short rot;             /* +0x1A */
    unsigned short x1C;
    Vec4 pos;                       /* +0x20 */
    struct {
        float x, y, z, w;
    } path[5];                      /* +0x30 */
};

/* What a person is doing: fcstate.c. */
struct AIEnv {
    int npc;                        /* not the player */
    int mode;                       /* +0x04 */
    HHTask *task;                   /* +0x08 the thread that plays events */
    int last;                       /* +0x0C the event before */
    int target;                     /* +0x10 and whom it was with */
    Im *im;                         /* +0x14 the event of another person it is part of */
    Im own;                         /* +0x18 */
    unsigned char playing;          /* +0x11C */
    unsigned char suspended;        /* +0x11D */
    short x11E;
    ImNumber first;                 /* +0x120 the event chosen */
    Pid partner;                    /* +0x124 and with whom */
    int ignore;                     /* +0x128 not to be taken into events */
    int nearmiss;                   /* +0x12C */
    int next;                       /* +0x130 the event reserved */
    AIReserve reserve[8];           /* +0x134 what to do next, the last first */
    int reserves;                   /* +0x174 */
    int interval[6];                /* +0x178 */
    int elapsed[6];                 /* +0x190 */
    short prevmap;                  /* +0x1A8 */
    unsigned char desire;           /* +0x1AA */
    unsigned char x1AB;
    unsigned short desirelog[3];    /* +0x1AC the last ones */
    unsigned short numberlog[3];    /* +0x1B2 */
    MovePlan plan;                  /* +0x1C0 the last one */
    int nearflag;                   /* +0x240 */
    int map;                        /* +0x244 where it last meant to go */
    int arg;
    int flags;
    int reentry;                    /* +0x250 */
    unsigned char waitable;         /* +0x254 */
    unsigned char locked;           /* +0x255 */
    unsigned char x256;
    unsigned char keep;             /* +0x257 what ignore becomes after a restart */
    unsigned short wait776;         /* +0x258 */
    unsigned short wait777;         /* +0x25A */
    ImBackup backup[8];             /* +0x25C the scripts of the events around this one */
    int script_backup_index;        /* +0x31C */
};

typedef struct LookSetting {
    int active;
    char pad4[0xC];
    union {
        int angle;
        Vec4 target;
        struct {
            int person, node, offset;
        };
    };
    char pad20[0x10];
} LookSetting;

typedef struct GimmickRewrite {
    int from, to;
} GimmickRewrite;

/* Where a person is: fmchara.c. */
typedef struct AutoMove {
    int flags;
    int state;
    char pad8[8];
    MovePlan plan;                  /* +0x10 */
    short gateway;                  /* +0x90 next map, zero at destination */
    char pad92[14];
} AutoMove;

struct MapRecord {
    int id;
    unsigned char data[32];
};

struct WorldPos { float x, y, z, w; };

struct PathPoint {
    float x, y, z, w;
};

struct GeomEnv {
    int map;
    char pad4[4];
    unsigned char moving, result, in_motion, failure;
    unsigned char paused;
    unsigned char atdoor;           /* +0x0D going through a door */
    unsigned char xE;
    unsigned char ignoreSE;
    Vec4 pos;                       /* +0x10 */
    int last_cell;
    char pad24[0xC];
    WorldPos last_pos;
    int rot;                        /* +0x40 */
    short x44;
    short display_action;
    float walk;                      /* +0x48 metres a frame */
    float hekomi;                     /* +0x4C walking when down */
    float run;                     /* +0x50 */
    float back;                     /* +0x54 */
    float side;                   /* +0x58 */
    float speed;                    /* +0x5C of the motion */
    int motion;                     /* +0x60 the one wanted */
    int loops;                      /* +0x64 times it has been played */
    int blend;                      /* +0x68 frames to blend into the next one */
    int x6C, x70;
    int x74;
    int alpha;                      /* +0x78 */
    char pad7C[4];
    AutoMove move;                  /* +0x80 */
    char path[0xC90];               /* +0x120 */
    unsigned int since;             /* +0xDB0 time spent between areas */
    unsigned int until;             /* +0xDB4 */
    int door;                       /* +0xDB8 fmdoor.c: what it does */
    int cut;                        /* +0xDBC the picture goes dark */
    int doorwait;                   /* +0xDC0 */
    int doorid;                     /* +0xDC4 */
    int doorignore;                 /* +0xDC8 the AI state before */
    int doormotion;                 /* +0xDCC */
    int xDD0, destination;
    GimmickRewrite rewrite[4];      /* +0xDD8 */
    char padDF8[8];
    Vec4 move_start;                /* +0xE00 */
    struct PathPoint extra[5];
    int xE60;
    char padE64[12];
    LookSetting look[3];            /* +0xE70 */
    Zone *extension;                /* +0xF00 */
    char padF04[0x40C];
};

struct TimeForward {
    int alone;                      /* only the player's part: the others go on */
};

typedef struct ShellEnv {
    char pad0[0x400];
    AIEnv ai;                       /* +0x400 */
    GeomEnv geom;                   /* +0x720 */
} ShellEnv;

extern ShellEnv D_free_01FB6430[CP_MAX];

extern AIEnv *func_free_01F301E8(int cid, const char *who);
extern GeomEnv *func_free_01F30240(int cid, const char *who);
extern Im *_fcAIStateIMArgGet(int cid, const char *who);

struct SpotMatch {
    unsigned short x0, number;
    GimmickSpot *spot;
};

/* A spot from which a thing on the map is used: units are centimetres. */
struct GimmickSpot {
    unsigned short id;              /* the event it is for */
    unsigned short rot;             /* +0x02 */
    struct {
        short x, z;
    } pos[CP_MAX];                  /* +0x04 where each person stands */
    short viewpos[3];               /* +0x48 for the player: centimetres and degrees */
    short viewrot[3];               /* +0x4E */
    unsigned char view;             /* +0x54 use them */
    unsigned char on;               /* +0x55 0 ends the table */
    unsigned char thing[6];         /* +0x56, on entries */
    unsigned char count;            /* +0x5C points in path */
    char pad5D;
    unsigned short objects;         /* +0x5E */
    unsigned short object[4];
    struct {
        short x, z;
    } out;                          /* +0x68 */
    struct {
        short x, z;
    } path[4];                      /* +0x6C */
    char pad7C[2];
    unsigned char attr;             /* +0x7E 1: the thing is used, 2: for many, 8 */
};

/* A thing on the map to be used. */
struct Gimmick {
    unsigned char x0, x1, x2;
    unsigned char kind;
    unsigned char x4;
    unsigned char map;
};

/* A kind of thing: the map data holds a list. */
struct ThingKind {
    unsigned short id;
    union {
        unsigned short number;
        struct { unsigned char x2, kind; };
    };
    unsigned char type;
    unsigned char map;
    unsigned short mask;
    short x0, y0, x1, y1;
    char pad10[16];
};

#define PID_OK(cid) ((cid) >= CP_SHINJI && (cid) < CP_MAX)

#endif
