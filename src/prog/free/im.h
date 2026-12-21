#ifndef IM_H
#define IM_H
/* Events between people ("im%04d"): the actor (act), the one acted on (pas) and a third who
 * drops in (trd). */
#include "free.h"

/* Default position and resource for a map object. */
struct ObjectInfo {
    unsigned char kind, joint;      /* and the node it is held by */
    unsigned short angle;
    float x, y, z;
    unsigned int map_mask;
    int file;                       /* +0x14 */
    char name[0xD];
    unsigned char alpha, maps[2];
    struct {
        unsigned char type, value;
        unsigned char x2, sound;
    } action[5];                    /* +0x28 */
    unsigned short speed;           /* +0x3C in thousandths */
    unsigned char loadcond;
    unsigned char movable;
    unsigned short replaces[2];     /* +0x40 */
    float start[3], end[3];
    char pad5C;
    unsigned char setup;            /* +0x5D index of the start function */
    unsigned char light_mode;
    unsigned char cid;
};

typedef struct ImFace {
    int slot;                       /* +0x58 face plate, -1 when none */
    int chara;                      /* +0x5C */
    int expr;                       /* +0x60 */
    int size;                       /* +0x64 */
    int ofs;                        /* +0x68 expression set */
} ImFace;

/* Posture of the two main persons. */
typedef struct ImPose {
    int who[2];                     /* +0x6C */
    int partner[2];                 /* +0x74 */
    int enter[2];                   /* +0x7C motions */
    int leave[2];                   /* +0x84 */
} ImPose;

typedef struct ImCode {
    int handle;                     /* script slot, -1 when none */
    int number;
    char *buffer;
} ImCode;

typedef struct ImText {
    int handle;                     /* text table, -1 when none */
    int number;
    void *buffer;
} ImText;

/* The two, as fcim.c puts them aside. */
typedef struct ImBackup {
    ImCode code;
    ImText text;
} ImBackup;

typedef struct ImSprite {
    int handle[4];                  /* -1 when none */
} ImSprite;

/* A follow-up event. */
struct ImNext {
    unsigned short number;
    unsigned short arg;
};

struct ImInfo {
    char pad0[3];
    unsigned char kind;             /* +0x03 spim.h: intercept */
    char pad4[4];
    ImNext next[4];                 /* +0x08 */
};

struct Im {
    short number;                   /* +0x00 */
    short pad2;
    short next[4];                  /* +0x04 follow-up events */
    short padC[2];
    short list[32];                 /* +0x10 */
    unsigned char count;            /* +0x50 entries in list */
    unsigned char busy;             /* +0x51 */
    short x52;                      /* +0x52 the event that breaks in */
    unsigned char act;              /* +0x54 */
    unsigned char pas;              /* +0x55 */
    unsigned char trd;              /* +0x56 */
    unsigned char x57;
    ImFace face;                    /* +0x58 */
    ImPose pose;                    /* +0x6C */
    ImCode code;                    /* +0x8C */
    ImText text;                    /* +0x98 */
    ImSprite sprite;                /* +0xA4 */
    int kind;                       /* +0xB4 the player's part: 1 act, 2 pas, 4 trd, 0 none */
    int xB8;
    int rider;                      /* +0xBC who func_free_01F030A8 was called for */
    char padC0[4];
    int xC4;
    int state;                      /* +0xC8 1 and 2: to undo at the end */
    struct {                        /* +0xCC event 1: where to */
        unsigned int arg : 12;      /* the kind of thing, or the spot */
        unsigned int next : 12;     /* the event to play there */
        unsigned int flags : 2;     /* 1: arg is a spot; 2: to where it last went */
        unsigned int map : 6;
    } go;
    unsigned char topic;            /* +0xD0 what im_ask.c asks */
    unsigned char about;            /* +0xD1 the person asked about */
    unsigned char nazo;             /* +0xD2 im0044.c: the mystery */
    unsigned char favour;           /* +0xD3 im0045.c: what is asked for */
    unsigned char whom;             /* +0xD4 */
    unsigned char detail;           /* +0xD5 */
    unsigned char feel;             /* +0xD6 */
    unsigned char advice;           /* +0xD7 im0049.c: what about */
    unsigned char food;             /* +0xD8 im0586.c */
    unsigned char item;             /* +0xD9 im0627.c: the one used */
    signed char sno;                /* +0xDA im_show.c: the pocket it is in */
    unsigned char greet;            /* +0xDB im_hello.c: 2 after a long time, 3 by the hour */
    char padDC[0x11];
    signed char answer;             /* +0xED */
    char padEE[0x16];
};

/* im_test.c. fcim.c calls it without its argument. */
extern int func_free_01F00CA0();
/* fc_cron.c. im_phone.c calls it with an argument. */
extern int func_free_01F38D70();
/* fclocate.c, fcbusy.c: im0215.c and im_join.c leave out arguments. */
extern int func_free_01F3C630();
extern void func_free_01F3CD80();
/* fcdelay.c, fcbgm.c: some events pass arguments that they do not take. */
extern int func_free_01F40AF8();

/* What im0045.c asks for. */
typedef enum Favour {
    FAVOUR_MONEY, FAVOUR_ITEM, FAVOUR_MESSAGE, FAVOUR_FRIEND
} Favour;

/* What a person may choose, and who would. */
typedef struct ImChoice {
    unsigned short value;
    unsigned short who;             /* person bits, from the first person up */
} ImChoice;

/* A place on a map: units are centimetres. */
struct MapPoint {
    short x, z;
    short attr, x6;
};

struct MapArea {
    short attr;
    short count;                    /* corners, after the centre */
    MapPoint pt[9];
};

struct Zone {
    int map;
    MapArea area;
};

/* Which parts of the map count, and a zone to keep out of. */
struct ZoneFilter {
    unsigned char on[4];
    Zone *zone;
};

/* A spot with a map (unk: func_free_01F3D058). */
struct Place {
    int map;
    char pad4[0xC];
    Vec4 pos;                       /* +0x10 */
    int rot;                        /* +0x20 */
};

#endif
