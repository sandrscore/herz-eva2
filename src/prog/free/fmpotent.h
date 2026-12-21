#ifndef FMPOTENT_H
#define FMPOTENT_H

/* Walking as in a field of forces: the target attracts, the other people repel. */
struct Potential {
    Vec4 pos[CP_MAX];               /* where each person was */
    int dir[CP_MAX];                /* +0x110 the side on which to pass */
    unsigned char known[CP_MAX];             /* +0x154 */
};

struct PotentialMove {
    int x0;
    Vec4 from;                      /* +0x10 */
    Vec4 to;                        /* +0x20 */
};

#endif
