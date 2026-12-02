#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"
#include "game_assert.h"

/* Mesh table: loaded mesh files by ID, reference counted. */
typedef struct HHMeshTbl {
    int ref;                    /* +0x0 */
    int id;                     /* +0x4 */
    void *data;                 /* +0x8 file image (packet buffer) */
} HHMeshTbl;

#define MESHTBL_SIZE 512
#define NULL 0
extern HHMeshTbl D_002C5F88[MESHTBL_SIZE];                      /* meshtbl */
extern int D_002C7788;
#define meshtbl D_002C5F88
#define meshtbl_num D_002C7788

extern int func_00114680(const char *name);                     /* file open by name */
extern int func_00114700(int id);                               /* file open by ID */
extern void hhFileClose(int fh);
extern int hhFileSizeGet(int fh);
extern int func_001143F0(int fh, void *dst, int size);         /* read an open file */
extern int func_00115370(const char *name);                     /* file ID of a name */
extern void *func_0014A420(int size);                           /* packet buffer allocation */
extern void func_0014A530(void *buf);                           /* packet buffer free */
HHMeshTbl *func_0013C508(int id);
HHMeshTbl *func_0013C558(void *data);
void func_0013C5A8(HHMeshTbl *tbl);
HHMeshTbl *meshtbl_load_by_handle(int fh, int id);

void hhMeshExit(void)
{
#line 75
    HH_ASSERTMSG(meshtbl_num==0, ("メッシュが全て開放されていません"));
}

HHMeshTbl *hhMeshOpenByID(int id)
{
    HHMeshTbl *tbl = func_0013C508(id);

    if (tbl == 0) {
        int fh = func_00114700(id);

#line 91
        HH_ASSERTMSG(fh!=-1, ("指定されたメッシュ ID=%xが存在しません。", id));
        tbl = meshtbl_load_by_handle(fh, id);
        hhFileClose(fh);
    }
    return tbl;
}

HHMeshTbl *func_0013C398(const char *name)
{
    int id = func_00115370(name);
    HHMeshTbl *tbl = func_0013C508(id);

    if (tbl == 0) {
        int fh = func_00114680(name);

#line 113
        ASSERT(fh!=-1);
        tbl = meshtbl_load_by_handle(fh, id);
        hhFileClose(fh);
    }
    return tbl;
}

void func_0013C430(void) {
}

/* Take a reference; the first one runs the open callback on the data. */
void *func_0013C438(HHMeshTbl *tbl, void (*open)(void *data))
{
    HHMeshTbl *t = tbl;         /* permuter: the copy gives the original's scheduling */

    if (t->ref == 0)
        open(t->data);
    t->ref++;
    return t->data;
}

/* Drop a reference; the last one runs the close callback and frees the entry. */
void func_0013C480(void *data, void (*close)(void *data))
{
    HHMeshTbl *tbl = func_0013C558(data);

#line 159
    ASSERT(tbl!=NULL);
    if (--tbl->ref == 0) {
        close(tbl->data);
        func_0013C5A8(tbl);
    }
}

HHMeshTbl *func_0013C508(int id)
{
    HHMeshTbl *t = meshtbl;
    int i;

    for (i = 0; i < meshtbl_num; i++, t++) {
        if (t->id == id)
            return t;
    }
    return 0;
}

HHMeshTbl *func_0013C558(void *data)
{
    HHMeshTbl *t = meshtbl;
    int i;

    for (i = 0; i < meshtbl_num; i++, t++) {
        if (t->data == data)
            return t;
    }
    return 0;
}

void func_0013C5A8(HHMeshTbl *tbl)
{
    int idx = tbl - meshtbl;

#line 212
    ASSERT(idx<meshtbl_num);
    ASSERT(meshtbl_num>0);
    func_0014A530(tbl->data);
    for (; idx < meshtbl_num - 1; idx++)
        meshtbl[idx] = meshtbl[idx + 1];
    meshtbl_num--;
}

HHMeshTbl *meshtbl_load_by_handle(int fh, int id)
{
    HHMeshTbl *t;

#line 243
    HH_ASSERTMSG(meshtbl_num<MESHTBL_SIZE, ("メッシュ管理テーブルが足りません"));
    t = &meshtbl[meshtbl_num++];
    t->id = id;
    t->ref = 0;
    t->data = 0;
    t->data = func_0014A420(hhFileSizeGet(fh));
    func_001143F0(fh, t->data, 0);
    return t;
}

/* Clip and fog state (near, far, scale; no strings, so the unit boundary is a guess). */
extern float D_002C778C, D_002C7790, D_002C7794, D_002C7798, D_002C779C, D_002C77A0;
extern int D_002C77A4, D_002C77A8, D_002C77AC, D_002C77B0;

void func_0013C7B8(void)
{
    D_002C77AC = 0;
    D_002C77B0 = 1;
    D_002C77A8 = 0;
    D_002C77A4 = -1;
    D_002C778C = 3000.0f;
    D_002C7790 = 0;
    D_002C7794 = 30000.0f;
    D_002C7798 = 0;
    D_002C779C = 1.0f;
    D_002C77A0 = 0;
}

void func_0013C838(int v)
{
    D_002C77A4 = v;
}

int func_0013C848(void)
{
    return D_002C77A4;
}

void func_0013C858(float a, float b)
{
    D_002C778C = a;
    D_002C7794 = b;
}

float func_0013C870(void)
{
    return D_002C778C;
}

float func_0013C880(void)
{
    return D_002C7794;
}

void func_0013C890(float v)
{
    D_002C779C = v;
}

float func_0013C8A0(void)
{
    return D_002C779C;
}

void func_0013C8B0(int v)
{
    D_002C77AC = v;
}

int func_0013C8C0(void)
{
    return D_002C77AC;
}

void func_0013C8D0(void) {
}
