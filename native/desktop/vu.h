#ifndef EVA2_DESKTOP_VU_H
#define EVA2_DESKTOP_VU_H

typedef struct VuOp VuOp;

/* A vector unit. The game's microprograms run in an interpreter. */
typedef struct Vu {
    _Alignas(16) float vf[34][4];                    /* 32: ACC. 33: writes to vf0 */
    unsigned short vi[16];
    float q, i;
    int top, itop;
    unsigned words, pairs;              /* sizes of data (16 bytes) and code (8 bytes) */
    float (*data)[4];
    unsigned (*code)[2];
    VuOp *ops;
    void (*kick)(struct Vu *vu, unsigned address);
    unsigned pc;
} Vu;

void vu_init(Vu *vu, unsigned words, unsigned pairs, void (*kick)(Vu *, unsigned));
void vu_load(Vu *vu, unsigned at, const void *code, unsigned pairs);
void vu_run(Vu *vu, unsigned at);       /* until the program ends */

#endif
