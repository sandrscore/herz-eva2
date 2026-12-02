#ifndef HAHIG_HHMEM_H
#define HAHIG_HHMEM_H

typedef struct HHMemArea {
    char name[32];
    int count, amount;
    unsigned int minsize, maxsize;
} HHMemArea;

/* Memory statistics gathered for the default heap. */
typedef struct HHMemStat {
    HHMemArea use[20];          /* +0x000 used blocks by comment */
    HHMemArea pool[20];         /* +0x3C0 count = live elements, amount = element size */
    HHMemArea free;             /* +0x780 */
    int nuse, npool;            /* +0x7B0 */
    int totaluse, totalsize, heapsize; /* +0x7B8 blocks, bytes, heap size */
} HHMemStat;

void func_00119E48(HHMemStat *st);

#endif
