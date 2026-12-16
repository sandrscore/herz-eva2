#ifndef EVA2_CDQUEUE_H
#define EVA2_CDQUEUE_H

/* One asynchronous read: 1 head sector, 3 body, 5 tail (even states wait). */
typedef struct CdReq {
    int state;                      /* +0x00 0 idle */
    int lsn;                        /* +0x04 */
    int off;                        /* +0x08 offset into the first sector */
    unsigned int size;              /* +0x0C bytes left */
    char *buf;                      /* +0x10 */
} CdReq;
extern CdReq D_00219810[2];
extern CdReq *D_00219838;                                       /* current request */
#define CD_QUEUE_END (&D_00219810[2])

#endif
