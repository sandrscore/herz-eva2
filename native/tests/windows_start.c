/* Watches a program start on Windows: windows_start SECONDS PROGRAM [ARGUMENTS]. Prints its use of the memory below 2 GB before its own code runs
 * and when it ends, its exceptions and its exit code. After SECONDS it is stopped, which counts as a good start. */
#include <windows.h>
#include <psapi.h>
#include <stdio.h>
#include <stdlib.h>

static void memory(HANDLE process, const char *when)
{
    MEMORY_BASIC_INFORMATION m;
    printf("Memory %s:\n", when);
    for (ULONG_PTR at = 0; at < 0x80000000 && VirtualQueryEx(process, (void *)at, &m, sizeof(m)); at = (ULONG_PTR)m.BaseAddress + m.RegionSize) {
        char name[MAX_PATH] = "";
        if (m.State == MEM_FREE)
            continue;
        if (m.Type != MEM_PRIVATE)
            GetMappedFileNameA(process, m.BaseAddress, name, sizeof(name));
        printf("  %08llx-%08llx %s %s protect %lx %s\n", (unsigned long long)m.BaseAddress, (unsigned long long)m.BaseAddress + m.RegionSize,
               m.State == MEM_COMMIT ? "used    " : "reserved", m.Type == MEM_PRIVATE ? "private" : m.Type == MEM_MAPPED ? "mapped " : "image  ", m.Protect, name);
    }
}

int main(int argc, char **argv)
{
    STARTUPINFOA start = {.cb = sizeof(start)};
    PROCESS_INFORMATION p;
    DEBUG_EVENT e;
    char line[4096] = "";
    int first = 1;
    if (argc < 3)
        return 2;
    for (int i = 2; i < argc; i++)
        snprintf(line + strlen(line), sizeof(line) - strlen(line), "%s\"%s\"", i > 2 ? " " : "", argv[i]);
    setvbuf(stdout, NULL, _IONBF, 0);
    SetEnvironmentVariableA("_NO_DEBUG_HEAP", "1");         /* as without a debugger */
    if (!CreateProcessA(NULL, line, NULL, NULL, TRUE, DEBUG_ONLY_THIS_PROCESS, NULL, NULL, &start, &p))
        return printf("It could not be started: error %lu\n", GetLastError()), 1;
    const ULONGLONG until = GetTickCount64() + 1000 * strtoul(argv[1], NULL, 10);
    for (;;) {
        DWORD go = DBG_CONTINUE;
        if (!WaitForDebugEvent(&e, 200)) {
            if (GetTickCount64() < until)
                continue;
            memory(p.hProcess, "at the end of the test");
            puts("It still runs: a good start");
            TerminateProcess(p.hProcess, 0);
            return 0;
        }
        if (e.dwDebugEventCode == EXCEPTION_DEBUG_EVENT) {
            const EXCEPTION_RECORD *r = &e.u.Exception.ExceptionRecord;
            if (first && r->ExceptionCode == EXCEPTION_BREAKPOINT) {
                memory(p.hProcess, "before its own code");
            } else {
                printf("Exception %lx at %p, %s chance, %p %p\n", r->ExceptionCode, r->ExceptionAddress, e.u.Exception.dwFirstChance ? "first" : "last",
                       (void *)r->ExceptionInformation[0], (void *)r->ExceptionInformation[1]);
                go = DBG_EXCEPTION_NOT_HANDLED;
            }
            first = 0;
        }
        if (e.dwDebugEventCode == EXIT_PROCESS_DEBUG_EVENT) {
            memory(p.hProcess, "when it ended");
            printf("Exit code %lx\n", e.u.ExitProcess.dwExitCode);
            return e.u.ExitProcess.dwExitCode != 0;
        }
        ContinueDebugEvent(e.dwProcessId, e.dwThreadId, go);
    }
}
