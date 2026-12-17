/* Asynchronous CD read state machine and wait callbacks. */
#define EVA2_NO_HEADER_STRINGS
#include "common.h"
#include "cdqueue.h"

typedef struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
} SemaParam;

extern int D_001D3910;                                          /* debug flags */
extern int D_001D3BE8;                                          /* sceCdRMode */
extern char D_00219010[0x800];                                  /* sector buffer */
extern int D_00219AC0;
extern int D_00231AC8;
extern unsigned char D_00231AD0;
extern int D_00231B10;
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void *func_001BCF94(void *d, const void *s, int n);      /* memcpy */
extern void func_00107D88(void);
extern int sceCdRead(int lsn, unsigned int sectors, void *buf, int *mode); /* sceCdRead */
extern int sceCdSync(int mode);                             /* sceCdSync */
extern int sceCdGetError(void);                                 /* sceCdGetError */
extern int CreateSema(SemaParam *p);                         /* CreateSema */
extern int DeleteSema(int sema);                             /* DeleteSema */
extern int iSignalSema(int sema);                             /* iSignalSema */
extern int WaitSema(int sema);                             /* WaitSema */
extern int SetAlarm(unsigned short time, void (*f)(int, unsigned short, void *), void *arg); /* SetAlarm */
void func_00107D08(int id, unsigned short time, void *arg);

#ifdef NON_MATCHING /* The CD request pointer uses a different register. */
void func_00107A30(void)
{
    CdReq *r;
    CdReq *part;
    CdReq *head;
    CdReq *next, *request;
    CdReq **active;
    int lsn, lsn_after, state_after;
    void *buf;
    char *buffer_after;
    unsigned int n, sectors, remaining;

    switch (D_00219838->state) {
    case 0:
        break;
    case 1:
        active = &D_00219838;
        r = *active;
        if (r->off != 0)
            goto scratch;
        r->state = 3;
        goto body;
    case 2:
        if (sceCdSync(1) != 0) {
            break;
        }
        if (sceCdGetError() != 0) {
            goto retry;
        }
        part = D_00219838;
        n = 0x800;
        n -= part->off;
        if (part->size < n) {
            n = part->size;
        }
        func_001BCF94(part->buf, D_00219010 + part->off, n);
        head = D_00219838;
        lsn_after = head->lsn + 1;
        remaining = head->size - n;
        buffer_after = head->buf + n;
        state_after = head->state + 1;
        head->lsn = lsn_after;
        head->size = remaining;
        head->buf = buffer_after;
        head->off = 0;
        head->state = state_after;
    case 3:
        active = &D_00219838;
    body:
        request = *active;
        sectors = request->size >> 11;
        if (sectors == 0) {
            request->state = 5;
            goto tail;
        }
        if (sceCdRead(request->lsn, sectors, request->buf, &D_001D3BE8) != 0)
            (*active)->state++;
        break;
    case 4:
    {
        CdReq *bodyReq;

        if (sceCdSync(1) != 0) {
            break;
        }
        if (sceCdGetError() != 0) {
            goto retry;
        }
        bodyReq = D_00219838;
        sectors = bodyReq->size >> 11;
        bodyReq->lsn += sectors;
        bodyReq->size -= sectors << 11;
        bodyReq->buf += sectors << 11;
        if (bodyReq->size == 0) {
            goto done;
        }
        bodyReq->state++;
    }
    case 5:
    tail:
        active = &D_00219838;
        r = *active;
        if (r->size == 0) {
            goto done;
        }
    scratch:
        lsn = r->lsn;
        buf = D_00219010;
        sectors = 1;
        if (sceCdRead(lsn, sectors, buf, &D_001D3BE8) != 0)
            (*active)->state++;
        break;
    case 6:
        if (sceCdSync(1) != 0) {
            break;
        }
        if (sceCdGetError() != 0) {
        retry:
            D_00219838->state--;
            break;
        }
        func_001BCF94(D_00219838->buf, D_00219010, D_00219838->size);
    done:
    {
        CdReq *endreq;

        endreq = D_00219838;
        next = endreq + 1;
        endreq->state = 0;
        D_00219838 = next < CD_QUEUE_END ? next : D_00219810;
        break;
    }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cdqueue", func_00107A30);
#endif

void func_00107CA0(void)
{
    SemaParam p;
    int sema;

    func_001433A8(">>>>>>>>>>>>>>>>>>> _sce_cd_read_wait is called.\n");
    p.maxCount = 1;
    p.initCount = 0;
    p.option = 0;
    sema = CreateSema(&p);
    SetAlarm(480, func_00107D08, (void *)sema);
    WaitSema(sema);
    DeleteSema(sema);
}

void func_00107D08(int id, unsigned short time, void *arg)
{
    iSignalSema((int)arg);
    __asm__ volatile("sync.l\n\tei");
}

void func_00107D30(void)
{
    D_00219AC0 = 0;
    D_00231AC8 = 0;
    D_00231B10 = 0;
    D_00231AD0 = 0;
    if (!(D_001D3910 & 0x400)) {
        func_00107D88();
    }
}
