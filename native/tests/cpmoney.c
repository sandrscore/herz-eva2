/* Host fixture for the matching money routines. Only the record lookup is
 * replaced. The record prefix is intentionally opaque. */
#include "platform.h"
#include <assert.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>

struct Person {
    unsigned char prefix[108];
    int money;
};
_Static_assert(offsetof(struct Person, money) == 108 && sizeof(int) == 4, "EE money field");
static struct Person people[16];

CROSS char *func_001596F8(int id)
{
    assert(id >= 1 && id <= 16);
    return (char *)&people[id - 1];
}

CROSS int *func_00165780(int id);
CROSS int func_001657D0(int money);
CROSS int func_001657F0(int id);
CROSS void func_00165810(int id, int money);
CROSS void func_00165850(int id, int delta);
CROSS void func_00165888(int id, int delta);

int main(int argc, char **argv)
{
    assert(func_00165780(1) == &people[0].money);
    assert(func_001657D0(INT_MIN) == 0);
    assert(func_001657D0(INT_MAX) == 999999);
    func_00165810(16, 123);
    func_00165810(1, -1);
    assert(func_001657F0(1) == 0);
    func_00165850(1, 999998);
    assert(func_001657F0(1) == 999998);
    func_00165850(1, 2);
    assert(func_001657F0(1) == 999999);
    func_00165888(1, 99);
    assert(func_001657F0(1) == 999900);
    func_00165888(1, 1000000);
    assert(func_001657F0(1) == 0);
    assert(func_001657F0(16) == 123);
    puts("PASS cpmoney");
    return 0;
}
