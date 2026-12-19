/* The programs that say how much a thing is wanted: a stack machine. */
#include "common.h"
#include "prog.h"
#include "im.h"
#include "npc.h"

typedef struct NpcVm {
    int stack[7];
    int count;                      /* +0x1C */
    int act, pas;                   /* +0x20 */
    int cid, other;                 /* +0x28 whose value, and towards whom */
    int cid2, other2;               /* +0x30 added to it */
    int value;                      /* +0x38 which */
} NpcVm;

typedef void NpcOp(unsigned short op, NpcVm *vm);
typedef int NpcValue(int cid, int other);
typedef void NpcWho(NpcVm *vm);
typedef int NpcUnary(int v, NpcVm *vm);
typedef int NpcBinary(int a, int b);

static NpcOp func_free_01F359A0, func_free_01F359D8, func_free_01F35A80, func_free_01F35AE8;
static NpcValue func_free_01F35BB0, func_free_01F35BC8, func_free_01F35BE0, func_free_01F35BF8, func_free_01F35C10, func_free_01F35C28,
    func_free_01F35C40, func_free_01F35C58, func_free_01F35C70, func_free_01F35C88, func_free_01F35CA0, func_free_01F35CB8,
    func_free_01F35CD0, func_free_01F35CE8, func_free_01F35D00, func_free_01F35D18, func_free_01F35D30, func_free_01F35D48;
static NpcWho func_free_01F35D60, func_free_01F35D78, fc_ai_npc_script_pid_active, fc_ai_npc_script_pid_passive,
    func_free_01F35E60, fc_ai_npc_script_pid_talking;
static NpcUnary func_free_01F35EF8, func_free_01F35F10, func_free_01F35F28, func_free_01F35F40;
static NpcBinary func_free_01F36060, func_free_01F36068, func_free_01F36070, func_free_01F36078;
static void func_free_01F35B58(NpcVm *vm, int v);
static int func_free_01F35B88(NpcVm *vm);
static int func_free_01F35F58(int v, NpcVm *vm, int rank);

static NpcOp *opfunclist[] = {
    NULL, func_free_01F359A0, func_free_01F359D8, func_free_01F35A80, func_free_01F35AE8
};

static NpcValue *valuefunclist[] = {
    func_free_01F35BB0, func_free_01F35BB0, func_00152CB0, func_00152C08,
    func_00152C40, func_00152C78, func_free_01F35BC8, func_free_01F35BE0,
    func_free_01F35BF8, func_free_01F35C28, func_free_01F35C10, func_free_01F35C40,
    func_free_01F35C58, func_free_01F35C70, func_free_01F35C70, func_free_01F35C88,
    func_free_01F35CA0, func_free_01F35CB8, func_free_01F35CD0, func_free_01F35CE8,
    func_free_01F35D00, func_free_01F35D18, func_free_01F35D30, func_free_01F35D48
};

static NpcWho *pidfunclist[] = {
    func_free_01F35D60, func_free_01F35D78, fc_ai_npc_script_pid_active, fc_ai_npc_script_pid_passive,
    func_free_01F35E60, fc_ai_npc_script_pid_talking, fc_ai_npc_script_pid_active,
    fc_ai_npc_script_pid_passive
};

static NpcUnary *unaryfunclist[] = {
    func_free_01F35EF8, func_free_01F35F10, func_free_01F35F28, func_free_01F35F40
};

static NpcBinary *binaryfunclist[] = {
    func_free_01F36060, func_free_01F36068, func_free_01F36070, func_free_01F36078
};

#ifdef NON_MATCHING /* the op is loaded into v0 and masked into a0 (diff 4) */
int func_free_01F35918(unsigned short *code, int act, int pas)
{
    NpcVm vm;
    int i, v;

    vm.act = act;
    vm.pas = pas;
    vm.count = 0;
    i = 0;
    while (code[i]) {
        int op = code[i++];

        opfunclist[(unsigned short)op >> 12](op, &vm);
    }
    v = func_free_01F35B88(&vm);
    return v < 0 ? 0 : v;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/npcscript", func_free_01F35918);
#endif

/* A number of 12 bits. */
static void func_free_01F359A0(unsigned short op, NpcVm *vm)
{
    int end;
    int v = op & 0x7FF;

    if (op & 0x800)
        v |= ~0x7FF;
    func_free_01F35B58(vm, v);
    GM_NO_SIBCALL(end);
}

/* What somebody has or feels. */
static void func_free_01F359D8(unsigned short op, NpcVm *vm)
{
    NpcValue *func;
    int a = 0;
    int b, end;

    pidfunclist[(op & 0xF00) >> 8](vm);
    vm->value = op & 0xFF;
    func = valuefunclist[op & 0xFF];
    if (vm->cid)
        a = func(vm->cid, vm->other);
    b = 0;
    if (vm->cid2)
        b = func(vm->cid2, vm->other2);
    func_free_01F35B58(vm, a + b);
    GM_NO_SIBCALL(end);
}

static void func_free_01F35A80(unsigned short op, NpcVm *vm)
{
    NpcUnary *func = unaryfunclist[op & 0xFFF];
    int end;

    if (func)
        func_free_01F35B58(vm, func(func_free_01F35B88(vm), vm));
    GM_NO_SIBCALL(end);
}

static void func_free_01F35AE8(unsigned short op, NpcVm *vm)
{
    NpcBinary *func = binaryfunclist[op & 0xFFF];
    int b = func_free_01F35B88(vm);
    int a = func_free_01F35B88(vm);
    int end;

    func_free_01F35B58(vm, func(a, b));
    GM_NO_SIBCALL(end);
}

static void func_free_01F35B58(NpcVm *vm, int v)
{
    if (vm->count < 7) {
        vm->stack[vm->count] = v;
        vm->count++;
    }
}

static int func_free_01F35B88(NpcVm *vm)
{
    int v = 0;

    if (vm->count > 0)
        v = vm->stack[--vm->count];
    return v;
}

static int func_free_01F35BB0(int cid, int other)
{
    return func_00152BC8(cid);
}

static int func_free_01F35BC8(int cid, int other)
{
    return func_00159880(cid);
}

static int func_free_01F35BE0(int cid, int other)
{
    return func_00159970(cid);
}

static int func_free_01F35BF8(int cid, int other)
{
    return func_001598F8(cid);
}

static int func_free_01F35C10(int cid, int other)
{
    return func_001599E8(cid);
}

static int func_free_01F35C28(int cid, int other)
{
    return func_00159A60(cid);
}

static int func_free_01F35C40(int cid, int other)
{
    return func_00158250(cid, 1);
}

static int func_free_01F35C58(int cid, int other)
{
    return func_00158250(cid, 2);
}

static int func_free_01F35C70(int cid, int other)
{
    return func_00158250(cid, 3);
}

static int func_free_01F35C88(int cid, int other)
{
    return func_00158250(cid, 4);
}

static int func_free_01F35CA0(int cid, int other)
{
    return func_00158250(cid, 5);
}

static int func_free_01F35CB8(int cid, int other)
{
    return func_00158250(cid, 6);
}

static int func_free_01F35CD0(int cid, int other)
{
    return func_00158250(cid, 7);
}

static int func_free_01F35CE8(int cid, int other)
{
    return func_00165A38(cid, 1);
}

static int func_free_01F35D00(int cid, int other)
{
    return func_00165A38(cid, 2);
}

static int func_free_01F35D18(int cid, int other)
{
    return func_00165A38(cid, 3);
}

static int func_free_01F35D30(int cid, int other)
{
    return func_00165A38(cid, 4);
}

static int func_free_01F35D48(int cid, int other)
{
    return func_001672B0(cid);
}

/* Of the actor. */
static void func_free_01F35D60(NpcVm *vm)
{
    vm->cid = vm->act;
    vm->other = vm->pas;
    vm->cid2 = 0;
}

/* Of the one acted on. */
static void func_free_01F35D78(NpcVm *vm)
{
    vm->cid = vm->pas;
    vm->other = vm->act;
    vm->cid2 = 0;
}

static void fc_ai_npc_script_pid_active(NpcVm *vm)
{
    Im *im;

    vm->cid = 0;
    vm->cid2 = 0;
    if (!fcAIStateTrapped(vm->pas) && func_free_01F312C8(vm->pas)) {
        im = _fcAIStateIMArgGet(vm->pas, "fc_ai_npc_script_pid_active");
        vm->cid = vm->pas;
        vm->other = im->act;
    }
}

static void fc_ai_npc_script_pid_passive(NpcVm *vm)
{
    Im *im;

    vm->cid = 0;
    vm->cid2 = 0;
    if (!fcAIStateTrapped(vm->pas) && func_free_01F312C8(vm->pas)) {
        im = _fcAIStateIMArgGet(vm->pas, "fc_ai_npc_script_pid_passive");
        vm->cid = vm->pas;
        vm->other = im->pas;
    }
}

/* Of each to the other. */
static void func_free_01F35E60(NpcVm *vm)
{
    vm->cid = vm->act;
    vm->other = vm->pas;
    vm->cid2 = vm->pas;
    vm->other2 = vm->act;
}

/* Of the actor to both who are talking. */
static void fc_ai_npc_script_pid_talking(NpcVm *vm)
{
    Im *im;

    vm->cid = 0;
    vm->cid2 = 0;
    if (!fcAIStateTrapped(vm->pas) && func_free_01F312C8(vm->pas)) {
        im = _fcAIStateIMArgGet(vm->pas, "fc_ai_npc_script_pid_talking");
        vm->cid = vm->act;
        vm->other = im->act;
        vm->cid2 = vm->act;
        vm->other2 = im->pas;
    }
}

static int func_free_01F35EF8(int v, NpcVm *vm)
{
    return v < 0 ? -v : v;
}

static int func_free_01F35F10(int v, NpcVm *vm)
{
    return func_free_01F35F58(v, vm, 1);
}

static int func_free_01F35F28(int v, NpcVm *vm)
{
    return func_free_01F35F58(v, vm, 2);
}

static int func_free_01F35F40(int v, NpcVm *vm)
{
    return func_free_01F35F58(v, vm, 3);
}

/* The value towards the one who comes first (second, third) in it. */
static int func_free_01F35F58(int v, NpcVm *vm, int rank)
{
    int list[20];
    NpcValue *func;

    if (func_00158740(vm->act, (int)list, 1) < rank)
        return 0;
    func = NULL;
    switch (vm->value) {
    case 3:
        func_00158B68(vm->act, list, 1, 0);
        func = func_00152C08;
        break;
    case 4:
        func_00158B68(vm->act, list, 1, 1);
        func = func_00152C40;
        break;
    case 5:
        func_00158B68(vm->act, list, 1, 2);
        func = func_00152C78;
        break;
    }
    if (!func)
        return 0;
    return func(vm->act, list[rank - 1]);
}

static int func_free_01F36060(int a, int b)
{
    return a + b;
}

static int func_free_01F36068(int a, int b)
{
    return a - b;
}

static int func_free_01F36070(int a, int b)
{
    return a * b;
}

static int func_free_01F36078(int a, int b)
{
    int v = 0;

    if (b)
        v = a / b;
    return v;
}
