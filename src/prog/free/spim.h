#ifndef SPIM_H
#define SPIM_H
/* 状況: when an event may happen (fcsp.c); a table entry for each case. */
struct SpParam {
    unsigned char type;
    unsigned char bits;
    signed char max;                /* > 100: as the other one has */
    signed char min;                /* < 0: as the other one has */
};

struct SpRel {
    unsigned short type;
    short max;
    short min;
};

struct SpIm {
    unsigned short number;          /* the event; 0 ends the table */
    unsigned char player;           /* +0x02 the player's part */
    unsigned char range;            /* +0x03 */
    unsigned char mapcond;          /* +0x04 */
    unsigned char x5;
    unsigned char intercept;        /* +0x06 the kind of event it breaks into */
    unsigned char flags;            /* +0x07 */
    SpParam actparam[2];            /* +0x08 */
    SpParam psvparam[2];            /* +0x10 */
    SpRel rel[2];                   /* +0x18 active to passive, and back */
    unsigned short act;             /* +0x24 person bits */
    unsigned short psv;             /* +0x26 */
    struct {
        unsigned char min, max;
    } satis[5];                     /* +0x28 */
    unsigned char mode;             /* +0x32 */
    unsigned char locate;           /* +0x33 */
    unsigned char gameflag;         /* +0x34 */
    unsigned char special;          /* +0x35 */
    unsigned char x36;
    unsigned char x37;
    unsigned int nomap[2];          /* +0x38 map bits: not there */
    unsigned short begin, end;             /* +0x40 minutes of the day */
    unsigned char scenario[12];     /* +0x44 */
    unsigned short notyet[2];       /* +0x50 events not seen by anybody */
    unsigned short done[2];         /* +0x54 */
    unsigned short notyet2[2];      /* +0x58 */
    unsigned short done2[2];        /* +0x5C */
    unsigned char third;            /* +0x60 */
    unsigned char third1, third2;   /* +0x61 */
    unsigned char item;             /* +0x63 */
    SpParam param3rd;               /* +0x64 */
    SpRel rel3rd;                   /* +0x68 */
    char pad6E[0x12];
};

/* Which events it may break into; as long as its list. */
struct SpIntercept {
    short number;
    unsigned short count;
    unsigned short list[1];
};

#endif
