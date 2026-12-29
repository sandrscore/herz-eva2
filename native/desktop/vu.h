#ifndef EVA2_DESKTOP_VU_H
#define EVA2_DESKTOP_VU_H

/* A vector unit */
typedef struct Vu {
    _Alignas(16) float vf[35][4];                    /* 32: ACC. 33: writes to vf0. 34: temporary */
    unsigned short vi[16];
    float q, i;
    int top, itop;
    int keep_all;                       /* CLIP finds everything inside */
    unsigned words, pairs;              /* sizes of data (16 bytes) and code (8 bytes) */
    float (*data)[4];
    unsigned (*code)[2];
    unsigned long long hash;            /* of the code */
    struct VuProgram *programs, *program;
    void (*kick)(struct Vu *vu, unsigned address);
    unsigned pc;
} Vu;

void vu_init(Vu *vu, unsigned words, unsigned pairs, void (*kick)(Vu *, unsigned));
void vu_load(Vu *vu, unsigned at, const void *code, unsigned pairs);
void vu_run(Vu *vu, unsigned at);       /* until the program ends */
extern const char *vu_record;           /* for tools/vu_blocks.py: a file that gets the stretches that are not compiled */

/* Its memory, code and registers (keep.h) */
struct Keep;
void vu_keep(struct Keep *k, Vu *vu);

#endif
