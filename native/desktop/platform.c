#define _GNU_SOURCE
/* Low memory, low stacks and context switches for game code. */
#include "platform.h"
#undef main
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#else
#include <sys/mman.h>
#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000
#endif
#endif

enum { PAGE = 0x10000, TASK_STACK = 256 * 1024, MAIN_STACK = 8 * 1024 * 1024 };

void (*platform_failed)(const char *text);

void platform_fail(const char *file, int line, const char *what)
{
    char text[600];
    fprintf(stderr, "%s:%d failed %s\n", file, line, what);
    snprintf(text, sizeof(text), "HERZ had to stop.\n\n%s\n%s, line %d", what, file, line);
    if (platform_failed)
        platform_failed(text);
    abort();
}

void *platform_alloc(unsigned size)
{
    void *p = NULL;
#ifdef _WIN32
    MEMORY_BASIC_INFORMATION m;
    for (uintptr_t at = 0x20000000; at < 0x7fff0000 && !p; at = (uintptr_t)m.BaseAddress + m.RegionSize) {
        if (!VirtualQuery((void *)at, &m, sizeof(m)))
            break;
        uintptr_t from = (at + 0xffff) & ~(uintptr_t)0xffff, end = (uintptr_t)m.BaseAddress + m.RegionSize;
        if (end > 0x7fff0000)
            end = 0x7fff0000;
        if (m.State == MEM_FREE && from < end && end - from >= size)
            p = VirtualAlloc((void *)from, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    }
#else
    p = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (p == MAP_FAILED)
        p = NULL;
#endif
    if (!p)
        platform_fail(__FILE__, __LINE__, "low memory");
    return p;
}

#ifdef _WIN32
/* Windows itself takes whatever is free below 2 GB before main starts, and 0x10000000 is always among it. Only the program's own
 * file comes earlier. So this empty space in it lies over the first two addresses; tools/desktop_game.py checks that. */
char platform_hardware_space[0x5000000] __attribute__((section("hardware")));

static bool have_space(uintptr_t at, unsigned size)
{
    const uintptr_t space = (uintptr_t)platform_hardware_space;
    return at >= space && at + size <= space + sizeof(platform_hardware_space);
}
#endif

void platform_map_hardware(void)
{
    static const struct { uintptr_t at; unsigned size; } maps[] = {
        {0x10000000, 0x10000}, {0x12000000, 0x10000}, {0x70000000, 0x10000},
    };
    for (unsigned i = 0; i < sizeof(maps) / sizeof(*maps); i++) {
        void *at = (void *)maps[i].at, *p;
#ifdef _WIN32
        p = have_space(maps[i].at, maps[i].size) ? at : VirtualAlloc(at, maps[i].size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
#else
        p = mmap(at, maps[i].size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
#endif
        if (p != at)
            platform_fail(__FILE__, __LINE__, i ? i > 1 ? "memory at 0x70000000" : "memory at 0x12000000" : "memory at 0x10000000");
    }
}

void platform_free(void *p, unsigned size)
{
    if (!p)
        return;
#ifdef _WIN32
    (void)size;
    VirtualFree(p, 0, MEM_RELEASE);
#else
    munmap(p, size);
#endif
}

/* Saves the registers a called function must keep, then resumes another stack.
 * CROSS makes the compiler save the extra ones Windows expects. Windows also
 * tracks the stack bounds of the running thread. */
CROSS void platform_swap(void **save, void *load);
__asm__(
    ".text\n.p2align 4\n.globl platform_swap\nplatform_swap:\n"
    "pushq %rbp\npushq %rbx\npushq %r12\npushq %r13\npushq %r14\npushq %r15\n"
#ifdef _WIN32
    "pushq %gs:0x8\npushq %gs:0x10\npushq %gs:0x1478\n"
#endif
    "subq $8, %rsp\nstmxcsr (%rsp)\nfnstcw 4(%rsp)\n"
    "movq %rsp, (%rdi)\nmovq %rsi, %rsp\n"
    "ldmxcsr (%rsp)\nfldcw 4(%rsp)\naddq $8, %rsp\n"
#ifdef _WIN32
    "popq %gs:0x1478\npopq %gs:0x10\npopq %gs:0x8\n"
#endif
    "popq %r15\npopq %r14\npopq %r13\npopq %r12\npopq %rbx\npopq %rbp\nret\n");

struct PlatformRun { void *saved[PLATFORM_CONTEXTS]; char *stacks[PLATFORM_CONTEXTS]; int current; };
static PlatformRun run;

/* The lowest part of a stack is unreadable, so an overflow stops at once. */
static char *make_stack(unsigned size)
{
    char *stack = platform_alloc(size);
#ifdef _WIN32
    DWORD old;
    if (!VirtualProtect(stack, PAGE, PAGE_NOACCESS, &old))
#else
    if (mprotect(stack, PAGE, PROT_NONE))
#endif
        platform_fail(__FILE__, __LINE__, "stack guard");
    return stack;
}

static void *first_frame(char *stack, unsigned size, GameFunc entry)
{
    uint64_t *sp = (uint64_t *)(stack + size);
    *--sp = 0;                                      /* no caller */
    *--sp = (uintptr_t)entry;
    sp -= 6;                                        /* zeroed registers */
    for (int i = 0; i < 6; i++)
        sp[i] = 0;
#ifdef _WIN32
    *--sp = (uintptr_t)stack + size;
    *--sp = (uintptr_t)stack + PAGE;
    *--sp = (uintptr_t)stack;
#endif
    *--sp = 0x037f00001f80;                         /* default x87 and SSE modes */
    return sp;
}

void platform_context_make(int context, GameFunc entry)
{
    if (context <= 0 || context >= PLATFORM_CONTEXTS)
        platform_fail(__FILE__, __LINE__, "context number");
    if (!run.stacks[context])
        run.stacks[context] = make_stack(TASK_STACK);
    run.saved[context] = first_frame(run.stacks[context], TASK_STACK, entry);
}

int platform_context_current(void) { return run.current; }

void platform_context_switch(int from, int to)
{
    run.current = to;
    platform_swap(&run.saved[from], run.saved[to]);
}

static void *outside;                   /* who called platform_go */

void platform_start(GameFunc entry)
{
    for (int i = 0; i < PLATFORM_CONTEXTS; i++)
        platform_free(run.stacks[i], i ? TASK_STACK : MAIN_STACK);
    run = (PlatformRun){0};
    run.stacks[0] = make_stack(MAIN_STACK);
    run.saved[0] = first_frame(run.stacks[0], MAIN_STACK, entry);
}

void platform_go(void) { platform_swap(&outside, run.saved[run.current]); }
void platform_stop(void) { platform_swap(&run.saved[run.current], outside); }

PlatformRun *platform_take(void)
{
    PlatformRun *kept = malloc(sizeof(*kept));
    if (!kept)
        platform_fail(__FILE__, __LINE__, "out of memory");
    *kept = run;
    run = (PlatformRun){0};
    return kept;
}

void platform_give(PlatformRun *kept)
{
    PlatformRun now = run;
    run = *kept, *kept = now;
    for (int i = 0; i < PLATFORM_CONTEXTS; i++)
        platform_free(kept->stacks[i], i ? TASK_STACK : MAIN_STACK);
    free(kept);
}

void platform_drop(PlatformRun *kept)
{
    PlatformRun *now = platform_take();
    run = *kept;
    platform_give(now);                 /* frees the other one */
    free(kept);
}

static void *outer, *program;
static int arg_count, result;
static char **args;

static CROSS void run_program(void)
{
    result = desktop_main(arg_count, args);
    platform_swap(&program, outer);
}

#ifdef _WIN32
/* The arguments as UTF-8. main gets them in the system's code page, which lacks most letters. */
static char **utf8_arguments(int *count)
{
    wchar_t **wide = CommandLineToArgvW(GetCommandLineW(), count);
    char **list = wide ? calloc(*count + 1, sizeof(*list)) : NULL;
    for (int i = 0; list && i < *count; i++) {
        int size = WideCharToMultiByte(CP_UTF8, 0, wide[i], -1, NULL, 0, NULL, NULL);
        if (!(list[i] = malloc(size)))
            return NULL;
        WideCharToMultiByte(CP_UTF8, 0, wide[i], -1, list[i], size, NULL, NULL);
    }
    return list;
}
#endif

int main(int argc, char **argv)
{
#ifdef _WIN32
    int count;
    char **list = utf8_arguments(&count);
    if (list)
        argc = count, argv = list;
#endif
    arg_count = argc;
    args = argv;
    platform_swap(&outer, first_frame(make_stack(MAIN_STACK), MAIN_STACK, run_program));
    return result;
}
