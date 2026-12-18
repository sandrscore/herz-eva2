/* EE startup. There is no C stack until SetupThread returns. */
#define CLEAR_GPR(n) "    padduw $" #n ",$0,$0\n"
#define CLEAR_FPR(n) "    mtc1 $0,$f" #n "\n"
#define CLEAR_FOUR(op,a,b,c,d) op(a) op(b) op(c) op(d)
#define LOAD_ADDR_HI(reg,sym) "    lui $" #reg ",%hi(" #sym ")\n"
#define LOAD_ADDR_LO(reg,sym) "    addiu $" #reg ",$" #reg ",%lo(" #sym ")\n"

/* This label denotes the image base, used as the stack size by SetupThread.
 * The first two words are padding before the actual entry point. */
const char eva2_image_base[8] __attribute__((section(".text"), aligned(8))) = {0};

__asm__(
    ".text\n"
    ".set noat\n"
    ".set noreorder\n"
    ".align 3\n"
    ".globl _start\n"
    ".ent _start\n"
    "_start:\n"
    CLEAR_GPR(1) CLEAR_GPR(2) CLEAR_GPR(3)
    CLEAR_FOUR(CLEAR_GPR,4,5,6,7)
    CLEAR_FOUR(CLEAR_GPR,8,9,10,11)
    CLEAR_FOUR(CLEAR_GPR,12,13,14,15)
    CLEAR_FOUR(CLEAR_GPR,16,17,18,19)
    CLEAR_FOUR(CLEAR_GPR,20,21,22,23)
    CLEAR_GPR(24) CLEAR_GPR(25)
    CLEAR_FOUR(CLEAR_GPR,28,29,30,31)
    "    mthi $0\n"
    "    mthi1 $0\n"
    "    mtlo $0\n"
    "    mtlo1 $0\n"
    "    mtsah $0,0\n"
    CLEAR_FOUR(CLEAR_FPR,0,1,2,3)
    CLEAR_FOUR(CLEAR_FPR,4,5,6,7)
    CLEAR_FOUR(CLEAR_FPR,8,9,10,11)
    CLEAR_FOUR(CLEAR_FPR,12,13,14,15)
    CLEAR_FOUR(CLEAR_FPR,16,17,18,19)
    CLEAR_FOUR(CLEAR_FPR,20,21,22,23)
    CLEAR_FOUR(CLEAR_FPR,24,25,26,27)
    CLEAR_FOUR(CLEAR_FPR,28,29,30,31)
    "    adda.s $f0,$f1\n"
    "    sync.p\n"
    "    ctc1 $0,$31\n"

    /* Clear BSS in quadwords, including the final address. */
    LOAD_ADDR_HI(2,D_00215800)
    LOAD_ADDR_HI(3,D_39ADE0)
    LOAD_ADDR_LO(2,D_00215800)
    LOAD_ADDR_LO(3,D_39ADE0)
    "1:  sq $0,0($2)\n"
    "    nop\n"
    "    sltu $1,$2,$3\n"
    "    nop\n"
    "    nop\n"
    "    bnez $1,1b\n"
    "     addiu $2,$2,16\n"

    /* SetupThread(gp, stack, stack size, args, exit handler). */
    LOAD_ADDR_HI(4,D_0021D770)
    LOAD_ADDR_HI(5,D_1E00000)
    LOAD_ADDR_HI(6,eva2_image_base)
    LOAD_ADDR_HI(7,D_00215880)
    LOAD_ADDR_HI(8,func_001001D0)
    LOAD_ADDR_LO(4,D_0021D770)
    LOAD_ADDR_LO(5,D_1E00000)
    LOAD_ADDR_LO(6,eva2_image_base)
    LOAD_ADDR_LO(7,D_00215880)
    LOAD_ADDR_LO(8,func_001001D0)
    "    daddu $gp,$4,$0\n"
    "    addiu $3,$0,60\n"
    "    syscall\n"
    "    daddu $sp,$2,$0\n"

    /* SetupHeap(end, -1), initialize the runtime and enter main. */
    LOAD_ADDR_HI(4,D_39ADE0)
    "    lui $5,0\n"
    LOAD_ADDR_LO(4,D_39ADE0)
    "    addiu $5,$5,-1\n"
    "    addiu $3,$0,61\n"
    "    syscall\n"
    "    jal func_001A2D28\n"
    "     nop\n"
    "    jal FlushCache\n"
    "     daddu $4,$0,$0\n"
    "    ei\n"
    LOAD_ADDR_HI(2,D_00215880)
    LOAD_ADDR_LO(2,D_00215880)
    "    lw $4,0($2)\n"
    "    jal func_00100310\n"
    "     addiu $5,$2,4\n"
    "    j func_001A3110\n"
    "     daddu $4,$2,$0\n"
    ".end _start\n"

    /* Alternate exit with status zero. */
    ".globl func_001001C8\n"
    ".ent func_001001C8\n"
    "func_001001C8:\n"
    "    j func_001A3110\n"
    "     daddu $4,$0,$0\n"
    ".end func_001001C8\n"

    /* ExitThread is the return address installed by SetupThread. */
    ".globl func_001001D0\n"
    ".ent func_001001D0\n"
    "func_001001D0:\n"
    "    addiu $3,$0,35\n"
    "    syscall\n"
    ".end func_001001D0\n"
    ".set reorder\n"
    ".set at\n"
);
