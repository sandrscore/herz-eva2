/* The game's heap and data keep their PS2 layout in the 64-bit program. The
 * expected layout hash came from separate 32-bit builds for Linux and Windows. */
#include "platform.h"
#include <assert.h>
#include <stdio.h>

extern CROSS unsigned heap_layout(void);
extern CROSS int heap_compaction(void);
extern CROSS int data_pointers(void);

int main(int argc, char **argv)
{
    unsigned hash = heap_layout();
    fprintf(stderr, "Heap layout %08x\n", hash);
    assert(hash == 0x9680e4c1);
    assert(heap_compaction() == 95044);
    int count = data_pointers();
    assert(count == 2776);
    printf("Heap load, compaction and %d stored data pointers passed\n", count);
    return 0;
}
