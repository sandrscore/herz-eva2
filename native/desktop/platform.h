#ifndef EVA2_DESKTOP_PLATFORM_H
#define EVA2_DESKTOP_PLATFORM_H

/* The program has two sides. Game code (src/ and the files listed as GAME in
 * native/Makefile) has 4-byte pointers and is built by tools/gamecc.py. PC code
 * is ordinary 64-bit C. Mark every function called from the other side CROSS,
 * callbacks too: on Windows the two sides use different calling conventions.
 *
 * Pass at most six arguments across, and give game code only pointers to
 * static data, locals or platform_alloc memory. malloc and SDL memory can lie
 * above 4 GB. Shared structs must not contain pointers or `long`. */
#if defined(_WIN32) && !defined(__ILP32__)
#define CROSS __attribute__((sysv_abi))
#else
#define CROSS
#endif

typedef void (CROSS *GameFunc)(void);

CROSS __attribute__((noreturn)) void platform_fail(const char *file, int line, const char *what);

/* Zeroed memory below 2 GB. */
CROSS void *platform_alloc(unsigned size);
CROSS void platform_free(void *p, unsigned size);

/* Contexts 1 to PLATFORM_CONTEXTS - 1 have their own low stack. Context 0 is
 * the caller's. An entry function must switch away and never return. */
enum { PLATFORM_CONTEXTS = 33 };
CROSS void platform_context_make(int context, GameFunc entry);
CROSS void platform_context_switch(int from, int to);

#ifndef __ILP32__
/* platform.c owns main and runs the program on a low stack. */
#define main desktop_main
int desktop_main(int argc, char **argv);
#endif
#endif
