#include "common.h"
#include "fmmap.h"
#include "fvdemo.h"
#include "spim.h"

extern const char *D_free_01F8D608[][6];

/* What people say when a need gets urgent. */

int func_free_01F70DE0(int id)
{
    return id == 3 ? 5 : id;
}

void func_free_01F70DF0(int group, int index)
{
    func_00161CF8(0, D_free_01F8D608[group][index]);
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmurmur", D_free_01FB4578);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmurmur", D_free_01FB45B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmurmur", D_free_01FB45D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmurmur", D_free_01FB45F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmurmur", D_free_01FB4608);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmurmur", D_free_01FB4628);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmurmur", D_free_01FB4640);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmurmur", D_free_01FB4658);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmurmur", D_free_01FB4668);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmurmur", D_free_01FB4678);
