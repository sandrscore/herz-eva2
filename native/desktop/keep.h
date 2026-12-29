#ifndef EVA2_DESKTOP_KEEP_H
#define EVA2_DESKTOP_KEEP_H
#include <stddef.h>

/* A copy of everything a running game consists of, to go back to it later. Each part of the program lists its variables
 * in a function that is called once to copy them and once more, in the same order, to put them back. */
typedef struct Keep Keep;
Keep *keep_new(void);                   /* now `keep` copies */
void keep_back(Keep *k);                /* now it puts back, from the start */
void keep_free(Keep *k);

void keep(Keep *k, void *at, size_t size);
#define KEEP(k, variable) keep(k, &(variable), sizeof(variable))
/* The first `used` bytes of a block from malloc, which may have been moved or freed since. */
void keep_block(Keep *k, void **block, size_t used, size_t *room);

#endif
