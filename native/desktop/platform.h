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
 * the caller's. From PLATFORM_THREADS on they are PS2 threads. An entry function must switch away and never return. */
enum { PLATFORM_THREADS = 33, PLATFORM_CONTEXTS = 37 };
CROSS void platform_context_make(int context, GameFunc entry);
CROSS void platform_context_switch(int from, int to);
CROSS int platform_context_current(void);

#ifndef __ILP32__
extern void (*platform_failed)(const char *text);      /* tells the player, before platform_fail ends the program */

/* Ordinary memory at the addresses of the scratchpad and the device registers
 * the game still reads. Call before the first platform_alloc. */
void platform_map_hardware(void);

/* A run of the game: context 0 begins with `entry`, on a large low stack of its own. platform_go goes on with it until it
 * calls platform_stop, in whichever context. Taking a run away leaves none, so that another can start. Giving it back
 * ends the one there is, and dropping it keeps that one. */
typedef struct PlatformRun PlatformRun;
void platform_start(GameFunc entry);
void platform_go(void);
void platform_stop(void);
PlatformRun *platform_take(void);
void platform_give(PlatformRun *kept);
void platform_drop(PlatformRun *kept);

/* platform.c owns main and runs the program on a low stack. */
#define main desktop_main
int desktop_main(int argc, char **argv);
#endif
#endif
