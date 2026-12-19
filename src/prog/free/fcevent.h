#ifndef FCEVENT_H
#define FCEVENT_H
/* What can happen on a day: the scripted events, and the angels. */

/* A scripted event and when it may happen. */
struct EventEntry {
    short number;
    short need[2];                  /* +0x02 events that must have been */
    unsigned char any;              /* +0x06 1: one of the flags is enough */
    unsigned char day;              /* +0x07 0: not bound to a day */
    unsigned char talk;             /* +0x08 */
    unsigned char unk9;
    unsigned char hour;             /* +0x0A not before */
    unsigned char ino;              /* +0x0B an item the player must have */
    unsigned char flag[2];          /* +0x0C D_free_01F85D08 */
    unsigned char alive[2];         /* +0x0E */
    unsigned char angel;            /* +0x10 must have been */
    unsigned char unit;             /* +0x11 must be usable */
    unsigned char place;            /* +0x12 */
    unsigned char cond;             /* +0x13 conditions[] */
};

/* An angel and when it may come. */
struct AngelEntry {
    unsigned char uid;
    unsigned char on;
    unsigned char unit[2];          /* +0x02 must be usable */
    unsigned char alive[3];         /* +0x04 */
    unsigned char flag;             /* +0x07 D_free_01F85D08 */
    unsigned char event;            /* +0x08 that must have been */
    unsigned char off;              /* +0x09 */
    unsigned short rate[11];        /* +0x0A by the number of angels so far */
    unsigned char cond;             /* +0x20 rates[] */
    unsigned char boost;            /* +0x21 the event changes the rate */
    unsigned short percent;         /* +0x22 */
};

/* An event that is wanted. */
struct EventCall {
    int place;
    int fade;
    int follow;                     /* the player may be on another map afterwards */
};

extern int D_free_01F85D08[];

#endif
