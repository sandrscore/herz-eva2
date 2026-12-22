/* Game side of the pointer test: the unchanged heap under load, and every
 * pointer stored in the main data file. */
#include "../../src/hahig/hhmem.c"
#include "platform.h"

#define CHECK(e) do { if (!(e)) platform_fail(__FILE__, __LINE__, #e); } while (0)

void *D_002A9278, *D_002A9268[4];
int D_002A8FE0;
const char D_001FF7A8[] = "Memory Pool";
void hhTaskTrans(void) { platform_fail(__FILE__, __LINE__, "heap ran out of memory"); }

enum { SLOTS = 48, OBJECTS = 64, BLOCK = 5000 };
static unsigned seed = 1, hash = 2166136261u;
static int events, length[SLOTS];
static void *slot[SLOTS], *object[OBJECTS];

static unsigned pick(void) { return (seed = seed * 1103515245u + 12345u) >> 8 & 0xFFFFFF; }
static void mix(unsigned v) { hash = (hash ^ v) * 16777619u; }
static void moved(int event, void *p) { events++; mix(event); }

static void fill(int k)
{
    for (int i = 0; i < length[k]; i++)
        ((unsigned char *)slot[k])[i] = k * 7 + i;
}

static void verify(int k)
{
    for (int i = 0; i < length[k]; i++)
        CHECK(((unsigned char *)slot[k])[i] == (unsigned char)(k * 7 + i));
}

static void walk(HHMemHeap *heap)
{
    char *base = (char *)heap;
    for (HHMemBlock *b = heap->used; b; b = b->next) {
        mix((char *)b - base);
        mix(b->size);
        mix(b->high);
        mix(b->comment[0]);
    }
    for (HHMemBlk *f = heap->head; f; f = f->next) {
        mix((char *)f - base);
        mix(f->size);
    }
    mix(heap->free);
    mix((char *)heap->bound - base);
}

static HHMemHeap *new_heap(int size)
{
    hhMemInit();                /* checks the record sizes */
    HHMemHeap *heap = func_00119080(platform_alloc(size), size);
    func_00119688(heap);
    return heap;
}

/* Returns a hash of the block layout over time. */
CROSS unsigned heap_layout(void)
{
    HHMemHeap *heap = new_heap(0x400000);
    HHMemPool *pool = func_00119868(0, 28);
    func_00119C70(pool, "objects");
    for (int i = 0; i < 20000; i++) {
        int k = pick() % SLOTS;
        if (!slot[k]) {
            length[k] = pick() % 6000 + 1;
            slot[k] = func_001191C0(0, length[k]);
            hhMemCommentSet(slot[k], "test");
            fill(k);
        } else {
            verify(k);
            if (pick() % 4 == 0 && length[k] > 200)
                hhMemReduce((int *)&slot[k], length[k] /= 2);
            else
                hhMemFreePtr(&slot[k]);
        }
        k = pick() % OBJECTS;
        if (!object[k]) {
            object[k] = hhMemPoolAlloc(pool);
        } else {
            hhMemPoolFree(pool, object[k]);
            object[k] = 0;
        }
        if (i % 50 == 0)
            walk(heap);
    }
    return hash;
}

/* Compaction, one hole at a time. The game's code damages the heap unless the
 * gap is exactly as long as the block that moves into it. */
CROSS int heap_compaction(void)
{
    HHMemHeap *heap = new_heap(0x100000);
    for (int k = 0; k < SLOTS; k++)
        slot[k] = 0;
    for (int i = 0; i < 2000; i++) {
        int k = i < SLOTS ? i : pick() % SLOTS, before;
        if (slot[k]) {
            verify(k);
            hhMemFreePtr(&slot[k]);
            do {
                before = events;
                func_00118D90(heap);
            } while (events != before);
        }
        func_001191C0(&slot[k], length[k] = BLOCK);
        func_00119668(&slot[k], moved);
        fill(k);
    }
    for (int k = 0; k < SLOTS; k++)
        verify(k);
    return events;
}

extern unsigned game_data[], check_table[][4], check_count;
enum { WORD, CODE, DATA, INSIDE };

/* Follows every stored pointer. Returns how many there are. */
CROSS int data_pointers(void)
{
    for (unsigned i = 0; i < check_count; i++) {
        unsigned *row = check_table[i], value = game_data[row[0] / 4], got = value;
        if (row[1] == CODE)
            got = ((unsigned (*)(void))value)();
        else if (row[1] == DATA)
            got = *(unsigned *)(value - row[3]) + row[3];
        else if (row[1] == INSIDE)
            got = value - (unsigned)game_data + 0x1D2780;
        CHECK(got == row[2]);
    }
    return check_count;
}
