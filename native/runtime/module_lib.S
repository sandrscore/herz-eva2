# Helpers that GCC calls from the native game module. They stay inside the module: calling the
# guest's copies would cross the bridge for every structure copy. Pointers are guest addresses.
#define WINDOW_BASE gs:[0x3FFF0F00]
    .intel_syntax noprefix
    .text

.macro FUNCTION name
    .p2align 4
    .globl native_lib.\name
    .type native_lib.\name, @function
native_lib.\name:
.endm

.macro POINTERS
    mov edi, edi
    mov esi, esi
    mov edx, edx
    add rdi, WINDOW_BASE
    add rsi, WINDOW_BASE
.endm

FUNCTION memcpy
    mov eax, edi
    POINTERS
    mov ecx, edx
    rep movsb
    ret

FUNCTION memmove
    mov ecx, edi
    sub ecx, esi
    cmp ecx, edx
    jae native_lib.memcpy
    mov eax, edi
    POINTERS
1:  sub rdx, 1
    jb 2f
    mov cl, [rsi + rdx]
    mov [rdi + rdx], cl
    jmp 1b
2:  ret

FUNCTION memset
    mov r8d, edi
    mov edi, edi
    add rdi, WINDOW_BASE
    mov ecx, edx
    mov eax, esi
    rep stosb
    mov eax, r8d
    ret

FUNCTION memcmp
    POINTERS
    xor ecx, ecx
1:  cmp rcx, rdx
    je 2f
    movzx eax, byte ptr [rdi + rcx]
    movzx r8d, byte ptr [rsi + rcx]
    add rcx, 1
    sub eax, r8d
    je 1b
    ret
2:  xor eax, eax
    ret

FUNCTION abs
    mov eax, edi
    neg eax
    cmovs eax, edi
    ret

# Flags of comiss a, b for floats that x86 cannot order, as the EE orders them: by sign and
# magnitude. The caller stored b at -40(%rsp) and a at -36(%rsp) before the call.
FUNCTION unordered
    mov [rsp - 48], rax
    mov [rsp - 56], rcx
    mov eax, [rsp - 28]
    btr eax, 31
    jnc 1f
    neg eax
1:  mov ecx, [rsp - 32]
    btr ecx, 31
    jnc 2f
    neg ecx
2:  add eax, 0x80000000         # signed order to unsigned, whose flags are those of comiss
    add ecx, 0x80000000
    cmp eax, ecx
    lahf
    and ah, 0xFB                # clear PF: ordered
    sahf
    mov rax, [rsp - 48]
    mov rcx, [rsp - 56]
    ret

# a op b for floats with exponent 255, or with such a result: the EE has neither infinity nor NaN.
# Both are clamped to the largest x86 float, as PS2Recomp does. An overflow traps and is clamped
# in arithmetic.cpp. The caller stored b at -40(%rsp) and a at -36(%rsp); the result replaces b.
# Changes r11 and xmm15 only, not the flags.
.macro CLAMP slot
    mov eax, [rsp + \slot]
    mov r11d, eax
    btr r11d, 31
    cmp r11d, 0x7F800000
    jb 1f
    and eax, 0x80000000
    or eax, 0x7F7FFFFF
    mov [rsp + \slot], eax
1:
.endm

.macro EE_FLOAT op
FUNCTION \op
    pushfq
    pop r11
    mov [rsp - 56], r11
    mov [rsp - 48], rax
    CLAMP -32
    CLAMP -28
    movss xmm15, [rsp - 28]
    \op xmm15, dword ptr [rsp - 32]
    movss [rsp - 32], xmm15
    mov rax, [rsp - 48]
    push [rsp - 56]
    popfq
    ret
.endm

    EE_FLOAT addss
    EE_FLOAT subss
    EE_FLOAT mulss

# Call or jump through the guest address in r11d. Only the code pages hold stubs. Anything else
# is overlay code in guest RAM.
FUNCTION indirect
    mov r10d, r11d
    sub r10d, 0x100000
    cmp r10d, 0xC5000
    jae 1f
    add r11, WINDOW_BASE
    jmp r11
1:  jmp qword ptr gs:[0x3FFF0F08]

# The budget ran out (SPEND in tools/native_build.py): leave for the scheduler and come back.
    .globl eva2_checkpoint
    .type eva2_checkpoint, @function
eva2_checkpoint:
    mov r11d, 4                 # kCheckpoint in bridge.cpp
    jmp qword ptr gs:[0x3FFF0F08]

    .section .note.GNU-stack, "", @progbits
