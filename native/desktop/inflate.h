#ifndef EVA2_DESKTOP_INFLATE_H
#define EVA2_DESKTOP_INFLATE_H
#include <stdbool.h>
#include <stddef.h>

/* Raw deflate data that must fill `size` bytes exactly */
bool desktop_inflate(void *out, size_t size, const void *in, size_t packed);

#endif
