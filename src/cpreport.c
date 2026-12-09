/* cpreport.c: per-person report queue and the four report gauges. */
#include "common.h"
#include "game_assert.h"

#define REPORT_MAX 10

typedef struct Report {
    unsigned char x0;               /* +0xF4 in the person record */
    unsigned char item[REPORT_MAX]; /* +0x01 */
    unsigned char size;             /* +0x0B */
} Report;

typedef struct ReportGauge {
    int v;
    int lo, hi;
} ReportGauge;

extern ReportGauge D_001DD610[4];

extern char *func_001596F8(int id);                             /* gmchara.c: person record lookup */
extern int func_001523D8(int v, int lo, int hi);                /* clamp */
extern int func_001657F0(int id);                               /* cpmoney: money */
extern void func_00165888(int id, int delta);                   /* cpmoney: pay */
extern int func_0015C998(void);
extern void func_0015C9E0(int v);

Report *func_00167890(int id)
{
    char *person = func_001596F8(id);
#line 25
    ASSERT(person);
    return (Report *)(person + 244);
}

int func_001678E0(int cid)
{
    return func_00167890(cid)->x0;
}

void func_00167900(int cid, int v)
{
    func_00167890(cid)->x0 = v;
}

int func_00167928(int cid)
{
    return func_00167890(cid)->size;
}

int func_00167948(int cid, int i)
{
    return func_00167890(cid)->item[i];
}

int func_00167978(int cid)
{
    return func_00167890(cid)->item[0];
}

void func_00167998(int cid, int v)
{
    Report *report = func_00167890(cid);
#line 151
    ASSERT(report->size<REPORT_MAX);
    report->item[report->size++] = v;
}

void func_00167A08(int cid)
{
    Report *report = func_00167890(cid);
    int i;
#line 174
    ASSERT(report->size>0);
    report->size--;
    for (i = 0; i < report->size; i++) {
        report->item[i] = report->item[i + 1];
        report->item[i + 1] = 0;
    }
}

void func_00167A90(unsigned int i, int v)
{
    if (i < 4)
        D_001DD610[i].v = func_001523D8(v, D_001DD610[i].lo, D_001DD610[i].hi);
}

int func_00167AF8(unsigned int i)
{
    int v = 0;

    if (i < 4)
        v = D_001DD610[i].v;
    return v;
}

int func_00167B28(unsigned int i)
{
    int v = 0;

    if (i < 4)
        v = D_001DD610[i].hi;
    return v;
}

int func_00167B58(unsigned int i)
{
    int v = 0;

    if (i < 4)
        v = D_001DD610[i].lo;
    return v;
}

/* Pay what is owed, or as much as the person has. */
void func_00167B88(int cid)
{
    int money = func_001657F0(cid);
    int owed = func_0015C998();

    if (money >= owed) {
        func_00165888(cid, owed);
        func_0015C9E0(owed);
    } else {
        func_00165888(cid, money);
        func_0015C9E0(money);
    }
}
