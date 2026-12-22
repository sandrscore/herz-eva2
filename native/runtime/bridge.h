// Runs the native game module (tools/native_build.py) inside a PS2Recomp process.
//
// Native code sees the guest's 4 GB address space as a window of host memory whose base is in
// %gs, so a pointer is always a guest address. Guest RAM is one shared mapping that PS2Runtime
// and the window both use. The guest's code pages are the exception: the window has a private
// copy holding one jump per function, to the native version or to the recompiled one.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

class PS2Runtime;
struct R5900Context;

namespace eva2_native
{
    struct Function
    {
        uint32_t guest = 0;
        uint32_t native = 0;    // 0: recompiled only
        std::string signature;  // "ret:args", see Signatures in tools/native_build.py; "-" if unknown
        std::string name;
        bool enabled = false;
        uint64_t calls = 0;     // entries from recompiled code
        uint32_t stub = 0;      // where native code calls it; the guest address if 0 (game functions)

        bool bridgeable() const;
    };

    // Shared mappings. Call before PS2Memory allocates, from the operator new[] replacement.
    uint8_t *allocateGuestRam(size_t size);
    uint8_t *allocateScratchpad(size_t size);

    // Map the module and the guest view. The game image must already be in guest RAM.
    void load(PS2Runtime &runtime, const uint8_t *rdram, const std::string &elf, const std::string &table);

    // Add a mode overlay's module, after load(). Overlays share guest addresses, so all can be
    // loaded; the one in guest RAM is active. Its functions are not in functions().
    std::vector<Function> &loadOverlay(PS2Runtime &runtime, const std::string &elf, const std::string &table);

    std::vector<Function> &functions();
    Function *find(uint32_t guest);     // in the game or the active overlay

    // The functions of the overlay in guest RAM, or null if it has no module.
    std::vector<Function> *activeOverlay();

    // Select the native or the recompiled version for every caller.
    void enable(PS2Runtime &runtime, const std::vector<Function *> &list, bool native);

    // Host address of a guest address in the window, and the reverse for fault reports.
    uint64_t windowBase();

    // SIGFPE handler, with the third argument of sa_sigaction: give a trapped instruction its EE
    // result. False if it is not from native code. Needs SA_ONSTACK, since native code runs on the
    // guest stack.
    bool emulateArithmetic(void *context);

    uint32_t nativeMxcsr(uint32_t host);

    // Discard native frames after a non-local exit from inside a call.
    void abandon();
}
