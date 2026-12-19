#ifndef FREE_DBGPRIM_H
#define FREE_DBGPRIM_H

/* Descriptions for the debug primitives (src/unk_204950.c). */

struct Rect {
    int x, y, w, h;
};

/* A rectangle with a colour per corner. */
typedef struct RectDesc {
    int type;                       /* +0x00 */
    int pri;                        /* +0x04 */
    Rect r;                         /* +0x08 */
    unsigned char col[4][4];        /* +0x18 */
} RectDesc;

typedef struct LineDesc {
    int type;                       /* +0x00 */
    int pri;                        /* +0x04 */
    int p[4];                       /* +0x08 x0 y0 x1 y1 */
    unsigned char col[4];           /* +0x18 */
} LineDesc;

#endif
