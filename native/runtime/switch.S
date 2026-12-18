# Stack switches between the host and native game code, which runs on the guest stack.
# Offsets match Switch in bridge.cpp.
#define HOST_SP   0
#define GUEST_SP  8
#define TARGET   16
#define GPR      24
#define XMM      72
#define RAX     136
#define REASON  144

    .intel_syntax noprefix
    .text

.macro SAVE_HOST
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    mov [rdi + HOST_SP], rsp
.endm

.macro TO_HOST reason
    mov qword ptr [r10 + REASON], \reason
    mov rsp, [r10 + HOST_SP]
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret
.endm

# void eva2_switch_enter(Switch *): call TARGET with its arguments on the guest stack
    .globl eva2_switch_enter
    .type eva2_switch_enter, @function
eva2_switch_enter:
    SAVE_HOST
    mov r10, rdi
    mov rsp, [r10 + GUEST_SP]
    .irp n, 0, 1, 2, 3, 4, 5, 6, 7
    movsd xmm\n, [r10 + XMM + 8 * \n]
    .endr
    mov rdi, [r10 + GPR]
    mov rsi, [r10 + GPR + 8]
    mov rdx, [r10 + GPR + 16]
    mov rcx, [r10 + GPR + 24]
    mov r8, [r10 + GPR + 32]
    mov r9, [r10 + GPR + 40]
    xor eax, eax
    jmp [r10 + TARGET]

# void eva2_switch_resume(Switch *): return RAX/XMM0 to the native caller suspended at GUEST_SP
    .globl eva2_switch_resume
    .type eva2_switch_resume, @function
eva2_switch_resume:
    SAVE_HOST
    mov rsp, [rdi + GUEST_SP]
    mov rax, [rdi + RAX]
    movsd xmm0, [rdi + XMM]
    pop r11
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret

# A native function entered by eva2_switch_enter returns here.
    .globl eva2_native_return
eva2_native_return:
    mov r10, [rip + eva2_current_switch]
    mov [r10 + GUEST_SP], rsp
    mov [r10 + RAX], rax
    movsd [r10 + XMM], xmm0
    TO_HOST 0

# Native code called a guest address without a native version. The stub there is a five-byte
# call, so the pushed return address identifies the function.
    .globl eva2_guest_call
eva2_guest_call:
    pop r11
    sub r11, 5
    .globl eva2_guest_call_r11      # the address is in r11 already
eva2_guest_call_r11:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    push r11
    mov r10, [rip + eva2_current_switch]
    mov [r10 + GUEST_SP], rsp
    mov [r10 + TARGET], r11
    mov [r10 + GPR], rdi
    mov [r10 + GPR + 8], rsi
    mov [r10 + GPR + 16], rdx
    mov [r10 + GPR + 24], rcx
    mov [r10 + GPR + 32], r8
    mov [r10 + GPR + 40], r9
    movzx eax, al
    mov [r10 + RAX], rax
    .irp n, 0, 1, 2, 3, 4, 5, 6, 7
    movsd [r10 + XMM + 8 * \n], xmm\n
    .endr
    TO_HOST 1

    .section .note.GNU-stack, "", @progbits
