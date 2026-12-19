#ifndef FREE_CODE_H
#define FREE_CODE_H
/* The script interpreter of the main ELF (src/unk_204f00.c), as its functions see it. */
#include "im.h"

struct CodeState {
    int id;
    int sel;
    int flag;                       /* trace the calls */
    int word[36];
    unsigned char *args;            /* +0x9C in the script */
    short buf[16];                  /* +0xA0 with the variables filled in */
    Im *user;                       /* +0xC0 */
};
typedef struct CodeState CodeState;

struct CodeFunc {
    unsigned short argc;
    unsigned short var;             /* which arguments are variables */
    void (*func)(CodeState *st);
    const char *name;
};

#endif
