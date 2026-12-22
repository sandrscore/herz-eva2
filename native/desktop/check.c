/* For `desktop_game.py --check`: reports game code that reads or writes past the end
 * of a local array. The PS2's stack layout often hides this, the PC's does not.
 *
 * The compiler (GCC's kernel address sanitizer) marks the gaps between local arrays
 * in a map with one byte per 8 bytes of memory, and calls these functions before
 * each access. */
#include "platform.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/mman.h>

#define SHADOW 0x20000000u              /* as in tools/desktop_game.py */

__attribute__((constructor)) static void start(void)
{
    if (mmap((void *)(uintptr_t)SHADOW, 0x20000000, PROT_READ | PROT_WRITE,
             MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE | MAP_NORESERVE, -1, 0) == MAP_FAILED)
        platform_fail(__FILE__, __LINE__, "memory for checking");
}

static void check(unsigned at, unsigned size, const char *what, void *from)
{
    static void *seen[4096];
    static int count;
    const signed char *shadow = (const signed char *)(uintptr_t)SHADOW;
    unsigned bad = 0, end = at + size;
    for (unsigned p = at; p < end && !bad; p = (p | 7) + 1) {
        int s = shadow[p / 8], last = (end - 1) / 8 == p / 8 ? (end - 1) & 7 : 7;
        if (s < 0 || (s && last >= s))
            bad = p;
    }
    if (!bad)
        return;
    for (int i = 0; i < count; i++)
        if (seen[i] == from)
            return;
    if (count < 4096)
        seen[count++] = from;
    /* The frame starts with a mark, a list of its variables and its function. */
    const unsigned *frame = (const unsigned *)(uintptr_t)(bad & ~31u);
    for (int i = 0; i < 4096 && frame[0] != 0x41B58AB3; i++)
        frame -= 8;
    bool found = frame[0] == 0x41B58AB3;
    printf("CHECK %s %u at %p function %#x offset %u of \"%s\"\n", what, size, from,
           found ? frame[2] : 0, found ? at - (unsigned)(uintptr_t)frame : 0, found ? (const char *)(uintptr_t)frame[1] : "?");
    fflush(stdout);
}

#define ACCESS(n) \
    void __asan_load##n##_noabort(unsigned at) { check(at, n, "read", __builtin_return_address(0)); } \
    void __asan_store##n##_noabort(unsigned at) { check(at, n, "write", __builtin_return_address(0)); }
ACCESS(1) ACCESS(2) ACCESS(4) ACCESS(8) ACCESS(16)
void __asan_loadN_noabort(unsigned at, unsigned size) { check(at, size, "read", __builtin_return_address(0)); }
void __asan_storeN_noabort(unsigned at, unsigned size) { check(at, size, "write", __builtin_return_address(0)); }
void __asan_handle_no_return(void) {}
