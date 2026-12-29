/* Copies of a running game (keep.h). Most of its memory is empty, so pages of zeros are only noted. */
#include "keep.h"
#include "platform.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

enum { PAGE = 4096 };
struct Keep { unsigned char *data; size_t at, size, room; bool back; };

static unsigned char *next(Keep *k, size_t size)
{
    if (k->back) {
        if (size > k->size - k->at)
            platform_fail(__FILE__, __LINE__, "kept data");
    } else if (k->at + size > k->room) {
        k->room = (k->at + size) * 2 + (1 << 20);
        k->data = realloc(k->data, k->room);
        if (!k->data)
            platform_fail(__FILE__, __LINE__, "out of memory");
    }
    k->at += size;
    if (!k->back)
        k->size = k->at;
    return k->data + k->at - size;
}

Keep *keep_new(void)
{
    Keep *k = calloc(1, sizeof(*k));
    if (!k)
        platform_fail(__FILE__, __LINE__, "out of memory");
    return k;
}

void keep_back(Keep *k) { k->back = true, k->at = 0; }

void keep_free(Keep *k)
{
    if (k)
        free(k->data);
    free(k);
}

static bool empty(const unsigned char *p, size_t size) { return !*p && !memcmp(p, p + 1, size - 1); }

void keep(Keep *k, void *at, size_t size)
{
    for (unsigned char *p = at; size;) {
        size_t n = size < PAGE ? size : PAGE;
        if (k->back) {
            if (*next(k, 1))
                memcpy(p, next(k, n), n);
            else if (!empty(p, n))          /* writing would make the system find memory for it */
                memset(p, 0, n);
        } else {
            bool full = !empty(p, n);
            *next(k, 1) = full;
            if (full)
                memcpy(next(k, n), p, n);
        }
        p += n, size -= n;
    }
}

void keep_block(Keep *k, void **block, size_t used, size_t *room)
{
    KEEP(k, used);
    if (k->back && used > *room) {
        *block = realloc(*block, used);
        if (!*block)
            platform_fail(__FILE__, __LINE__, "out of memory");
        *room = used;
    }
    keep(k, *block, used);
}
