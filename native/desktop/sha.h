#ifndef EVA2_DESKTOP_SHA_H
#define EVA2_DESKTOP_SHA_H
#include <SDL3/SDL.h>

/* SHA-256 of what is added piece by piece */
typedef struct { Uint32 h[8]; Uint64 length; Uint8 block[64]; } Sha;
void sha_begin(Sha *s);
void sha_add(Sha *s, const void *data, size_t size);
void sha_end(Sha *s, char out[65]);     /* in small hexadecimal digits */

#endif
