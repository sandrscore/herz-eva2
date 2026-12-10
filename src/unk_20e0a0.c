/* Event-script commands: the handler table and the message, picture, sound, camera and
 * flag commands built on restore's helpers. */
#include "common.h"
#include "game/evscript.h"

#define NULL 0

typedef struct EvOp {
    unsigned int mask;              /* debug filter */
    int (*fn)();
} EvOp;

typedef struct EvMsgHead {
    int chara;                      /* +0x00 */
    int flags;                      /* +0x04 */
    int nid;                        /* +0x08 */
} EvMsgHead;

typedef struct EvMsgCmd {           /* op 1 */
    unsigned short op;
    short pad2;
    EvMsgHead h;                    /* +0x04 */
    unsigned char text[1];          /* +0x10 */
} EvMsgCmd;

extern const EvOp D_0020E158[];

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern int func_001507C8(char *d, const char *fmt, ...);        /* sprintf */
extern int func_0014C5D0(int x, int y, int cols, int rows, int color);  /* window create */
extern void func_0014C610(int win);
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern int func_00159D20(void);
extern int func_00163900(void);
extern EvCmd *func_0016DAA8(void);
extern int func_0016DBA8(void);
extern int func_0016DC98(void);
extern int func_0016DD70(void);
extern int func_0016DD88(void);
extern void func_0016DDA8(int f, int *type, int *x, int *y);
extern void func_0016E090(int win, int face, int open);
extern int func_0016E330(int id);
extern void func_0016E398(unsigned char *s, char *d, int size);
extern int func_0016E720(int cid, unsigned char kao, int pos, int x, int y, int fade);
extern int func_0016E758(int cid, unsigned char kao, int pos, int x, int y, int fade);
extern void func_0016E870(int fade);
extern void func_0016E8A8(int fade);
extern int func_0017A9F8(int n);
extern int func_0017C548(int type);                             /* option setting */
extern void func_00182F30(int n);
extern void func_00182F78(void);
extern void func_00182FA8(void);
extern int func_00182FC0(int nid);
extern int func_001713B8();
extern int func_0010CC00(int n);                                /* random below n */
extern int func_0016DBD0(void);
extern int func_0016DBF8(void);
extern int func_0016DC20(void);
extern int func_0016DC48(void);
extern int func_0016F940(int who);
extern int func_00175DF8(int flags, char *s);
extern int func_00175EB8(int flags, char *s);
extern int func_00176710(int a);
extern int func_00176748(int a);
extern int func_00152BC8();
extern int func_00152C40();
extern int func_00158740();
extern int func_00158B68();
extern int func_0015CA18();
extern int func_00164CA0();
extern int func_001655D8();
extern int func_001656E0();
extern int func_00165A38();
extern int func_00167140();
extern int func_001680F8();
extern int func_0016DD00();
extern int func_0016FA48();
extern int func_0016FBA8();
extern int func_0016FC28();
extern int func_0016FC48();
extern int func_0016FD00();
extern int func_0016FDB0();
extern int func_0015CFC8();
extern int func_0015D668();
extern int func_0015D688();
extern int func_0015D728();
extern int func_0015D748();
extern void func_0015D768();
extern void func_00164C18();
extern int func_00168090();
extern int func_0016DEB0(int who, int b);
extern int func_0016DEF0(void);
extern void func_0016DF30(int a, int b, int c);
extern void func_0016DF68(int a);
extern void func_00153C10();
extern void func_00157F58();
extern void func_0015AB40();
extern void func_0015AE90();
extern void func_0015B2F0();
extern void func_0015B310();
extern void func_0015D218();
extern void func_0015D5D0();
extern void func_0015D5F8();
extern void func_00165670();
extern void func_00166BA0();
extern void func_00166BE8();
extern void func_00166D10();
extern void func_00166D40();
extern void func_00166D98();
extern void func_00167170();
extern void func_001671A8();
extern void func_00170668();
extern void func_001769C0();
extern void func_00176B30();
extern void func_00176C20();
extern int func_00176C78();
extern void func_00176CF0();
extern void func_00176D98();
extern void func_0017B120();
extern int func_0016DB68(void);
extern void func_0016E7A0(int fade);
extern void func_0016E8E0(void);
extern void func_0016EA40();                                    /* (col), (col, n) */
extern void func_0016EA58(unsigned int col, int in);
extern void func_00169BE0(const char *by, int id, int time);
extern void func_00169C48(int id, int time);
extern void func_0015AEC0();
extern void func_00170888();
extern void func_00175B18();
extern void func_0017A618();
extern void func_0017A7C8();
extern void func_0017A840();
extern void func_0017A928();
extern void func_00181C38();
extern const char D_0020DC80[];                                 /* data directory */
extern int D_001DE420;                                          /* telop file toggle */
extern int func_00152B40();
extern void func_001213D8();
extern void hhObjectDestroy();
extern int func_001BE7EC(const char *s);                        /* strlen */
extern int func_001BE248(char *d, const char *fmt, ...);        /* sprintf */
extern int func_0017A5D0(const char *name);
extern int func_0016EBD0(int flags, char *name);
extern int func_0016EE90(int flags, char *name);
extern int func_0016F098(int flags, char *name);
extern void func_0016F318(const char *s, const char *end, char *d, int size);

void func_001715D8(int a, int b, int wait);
void func_001716B0(int chara, int flags, int nid, unsigned char *text);
void func_00171950(int *pchara, int *pflags);
int func_00171AF8(int chara, int flags);
int func_00171C98(int chara);
int func_00171DE8(unsigned int n, int mine, int other);

/* Run command op (debug builds can filter commands by kind). */
void func_001713D8(int op)
{
    int (*f)();
    unsigned int mask;

    /* permuter: fn loaded before mask, debug read twice */
    f = D_0020E158[op].fn;
    mask = D_0020E158[op].mask;
    if (D_001DE41C->debug != 0 && !(D_001DE41C->debug & mask)) {
        f = func_001713B8;
    }
    f();
}

INCLUDE_RODATA("asm/nonmatchings/unk_20e0a0", D_0020E158);

#ifdef NON_MATCHING /* two saved registers (the text pointer and the context address) swapped */
/* Message command. */
int func_00171438(int chara, int flags, int nid, unsigned char *text)
{
    char buf[0x80];
    int win;
    int no;

    win = -1;
    no = func_0016E330(nid);
    if (D_001DE41C->debug & 1 & 0xFF) {
        win = func_0014C5D0(0x4000, 0x40, 0xC, 4, 2);
        func_001507C8(buf, "場所　%3D\nナレ元番　%7D\nナレ番号　%7D", D_001DE41C->pc, nid, no);
        func_0014C6B0(win, buf);
    }
    func_00171950(&chara, &flags);
    if (D_001DE41C->obj->type == 9) {
        func_001715D8(chara, flags, no);
    } else {
        func_001716B0(chara, flags, no, text);
    }
    if (D_001DE41C->debug & 1 & 0xFF) {
        if (!(flags & 0x1000)) {
            if (flags & 0x10000) {
                func_0016E8A8(func_00163900());
            } else {
                func_0016E870(func_00163900());
            }
        }
        if (win != -1) {
            func_0014C610(win);
        }
    }
    D_001DE41C->pc++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00171438);
#endif

void func_001715D8(int a, int b, int wait)
{
    int v[3];
    int h;
    if (func_0017C548(3))
        return;
    if (wait > 0)
        func_00182F30(wait);
    func_0016DDA8(b, &v[0], &v[1], &v[2]);
    h = func_0016E720(a, b, v[1], v[2], v[0], func_00163900());
    if (wait > 0) {
        func_0016E090(h, b, 1);
        func_00182FA8();
        func_0016E090(h, b, 0);
    }
    func_0016E870(func_00163900());
}

void func_001716B0(int chara, int flags, int nid, unsigned char *text)
{
    MsgArg m;
    char buf[0x200];
    int pos[3];
    int h;
    int who;
    int len;

    h = -1;
    who = func_00171C98(chara);
    if (flags & 0x1000) {
        if (flags & 0x10000) {
            func_0016E8A8(func_00163900());
        } else {
            func_0016E870(func_00163900());
        }
    } else {
        if (flags & 0x8000) {
            if (flags & 0x10000) {
                func_0016E8A8(func_00163900());
            } else {
                func_0016E870(func_00163900());
            }
        }
        func_0016DDA8(flags, &pos[0], &pos[1], &pos[2]);
        if (flags & 0x10000) {
            h = func_0016E758(who, flags & 0xFF, pos[1], pos[2], pos[0], func_00163900());
        } else {
            h = func_0016E720(who, flags & 0xFF, pos[1], pos[2], pos[0], func_00163900());
        }
        if (flags & 0x80000) {
            func_0017A9F8(0xF);
        }
    }
    if ((flags & 0x6000) == 0x6000) {
        return;
    }
    if (flags & 0x4000) {
        nid = 0;
    }
    if (flags & 0x2000) {
        if (nid > 0 && func_0017C548(3) == 0) {
            len = func_00182FC0(nid);
            if (len != 0) {
                func_001433A8("gmVoicePlay(nid:%d)\n", nid);
                func_0016E090(h, flags, 1);
                func_00182F30(nid);
                if (func_0017A9F8(len)) {
                    func_00182F78();
                } else {
                    func_00182FA8();
                }
                func_0016E090(h, flags, 0);
                return;
            }
        }
        func_0017A9F8(0x96);
        return;
    }
    if (D_001DE41C->nowait) {
        chara = 0;
    }
    func_0016E398(text, buf, 0x200);
    m.win = func_00171AF8(chara, flags);
    m.text = buf;
    m.facewin = h;
    m.speed = nid;
    m.kao = flags;
    D_001DE41C->obj->cls->msg(&m);
}

/* Speaker and face fix-ups. */
void func_00171950(int *pchara, int *pflags)
{
    int c;
    int f;
    int t;

    c = *pchara;
    f = *pflags;
    switch (c) {
    case 0x3E8:
    case 0x44C:
        c = 0xD;
        break;
    case 0x7D0:
    case 0x834:
        c = 0xF;
        break;
    }
    if ((unsigned int)c >= 0x48) {
        c = 0;
    }
    if (!func_0016DD70()) {
        if ((unsigned int)(c - 0x14) < 0x34) {
            c = 0;
        }
    }
    if (c == 0) {
        f |= 0x1000;
    }
    if (c == 1 && func_0016DC98()) {
        switch (f & 0xFF) {
        case 0x22:
            f = (f & ~0xFF) | 0x25;
            break;
        case 0x21:
            f = (f & ~0xFF) | 0x24;
            break;
        }
    }
    t = D_001DE41C->obj->type;
    if (t == 2) {
        f |= 0x1000;
    }
    if (t == 9) {
        f |= 0x2000;
    }
    if (f & 0x20000) {
        f &= ~0xC00;
        if (D_001DE41C->obj->side == 1) {
            f |= 0x400;
        } else if (D_001DE41C->obj->side == 2) {
            f |= 0x800;
        }
    }
    if (f & 0x40000) {
        f &= ~0xC00;
        if (D_001DE41C->obj->side == 1) {
            f |= 0x800;
        } else if (D_001DE41C->obj->side == 2) {
            f |= 0x400;
        }
    }
    *pchara = c;
    *pflags = f;
}

/* Message window type for a speaker and face. */
int func_00171AF8(int chara, int flags)
{
    int r = chara;

    switch (flags & 0xFF) {
    case 10:
    case 11:
        if (chara == 4) {
            r = 0x34;
        } else if (chara == 8) {
            r = 0x38;
        } else if (chara == 9) {
            r = 0x39;
        } else if (chara == 1) {
            r = 0x3E;
        } else if (chara == 2) {
            r = 0x41;
        } else if (chara == 3) {
            r = 0x43;
        } else if (chara == 0xD) {
            r = 0x45;
        } else if (chara == 0xF) {
            r = 0x46;
        }
        break;
    case 12:
        if (chara == 8) {
            r = 0x38;
        } else if (chara == 3) {
            r = 0x44;
        } else if (chara == 2) {
            r = 0x42;
        }
        break;
    case 13:
    case 14:
        if (chara == 2) {
            r = 0x42;
        }
        break;
    case 15:
        if (chara == 1) {
            r = 0x3F;
        }
        break;
    case 16:
        if (chara == 1) {
            r = 0x40;
        }
        break;
    case 19:
        if (chara == 7) {
            r = 0x37;
            break;
        }
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 38:
    case 39:
    case 40:
    case 41:
        if (chara == 1) {
            r = func_0016DC98() ? 0x3F : 0x3E;
        } else if (chara == 2) {
            r = 0x41;
        } else if (chara == 3) {
            r = 0x43;
        } else if (chara == 0xD) {
            r = 0x45;
        } else if (chara == 0xF) {
            r = 0x46;
        }
        break;
    case 36:
    case 37:
        r = (chara != 1) ? chara : 0x3F;
        break;
    }
    return r;
}

/* Face for a speaker. */
int func_00171C98(int chara)
{
    switch (chara) {
    case 0x33:
        return 1;
    case 0x34:
        return 4;
    case 0x35:
        return 5;
    case 0x36:
        return 6;
    case 0x37:
        return 7;
    case 0x38:
        return 8;
    case 0x39:
        return 9;
    case 0x3A:
        return 0xA;
    case 0x3D:
        return 0xE;
    default:
        return chara;
    }
}

/* Run the next n messages that belong to speaker nid. */
int func_00171D10(unsigned int n, int nid)
{
    EvMsgCmd *c;
    EvMsgHead *h;
    int base;
    unsigned int i;
    int r;

    base = ++D_001DE41C->pc;
    for (i = 0; i < n; i++) {
        D_001DE41C->pc = base + i;
        if (func_0016DBA8() && func_0016DD88() == nid) {
            c = (EvMsgCmd *)func_0016DAA8();
            h = &c->h;
            r = func_00171438(h->chara, h->flags, h->nid, c->text);
            if (r == 0) {
                return r;
            }
        }
    }
    D_001DE41C->pc = base + n;
    return 1;
}

/* The same, choosing by whether the speaker is the player. */
int func_00171DE8(unsigned int n, int mine, int other)
{
    EvMsgCmd *c;
    EvMsgHead *h;
    int base;
    unsigned int i;
    int who;
    int me;
    int r;

    base = ++D_001DE41C->pc;
    for (i = 0; i < n; i++) {
        D_001DE41C->pc = base + i;
        if (func_0016DBA8()) {
            who = func_0016DD88();
            me = who == func_00159D20();
            if (func_0016F940(who) && ((mine && me) || (other && !me))) {
                c = (EvMsgCmd *)func_0016DAA8();
                h = &c->h;
                r = func_00171438(h->chara, h->flags, h->nid, c->text);
                if (r == 0) {
                    return r;
                }
            }
        }
    }
    D_001DE41C->pc = base + n;
    return 1;
}

void func_00171F10(int n)
{
    func_00171DE8(n, 1, 0);
}

void func_00171F30(int n)
{
    func_00171DE8(n, 0, 1);
}

void func_00171F50(int n)
{
    func_00171DE8(n, 1, 1);
}

/* The same with a speaker test, stopping when the speaker changes. */
int func_00171F70(unsigned int n, int mine, int other, int (*pred)(int))
{
    EvMsgCmd *c;
    EvMsgHead *h;
    int base;
    unsigned int i;
    int who;
    int me;
    int found;
    int last;
    int r;

    found = 0;
    last = 0;
    base = ++D_001DE41C->pc;
    for (i = 0; i < n; i++) {
        D_001DE41C->pc = base + i;
        if (!func_0016DBA8()) {
            continue;
        }
        who = func_0016DD88();
        me = who == func_00159D20();
        if (!pred(who)) {
            continue;
        }
        if (!((mine && me) || (other && !me))) {
            continue;
        }
        if (found && who != last) {
            break;
        }
        c = (EvMsgCmd *)func_0016DAA8();
        h = &c->h;
        r = func_00171438(h->chara, h->flags, h->nid, c->text);
        if (r == 0) {
            return r;
        }
        last = who;
        found = 1;
    }
    D_001DE41C->pc = base + n;
    return 1;
}

void func_001720B8(unsigned int n)
{
    func_00171F70(n, 1, 1, func_0016F940);
}

void func_001720E0(unsigned int n)
{
    func_00171F70(n, 0, 1, func_0016F940);
}

/* Find a message from a random start, then run that speaker's messages. */
int func_00172108(unsigned int n, int mine, int other, int (*pred)(int))
{
    int base;
    int start;
    unsigned int i;
    unsigned int j;
    int who = 0;
    int me;

    base = ++D_001DE41C->pc;
    start = func_0010CC00(n);
    for (i = 0; i < n; i++) {
        j = start + i;
        D_001DE41C->pc = j;
        if (j >= n) {
            D_001DE41C->pc = j - n;
        }
        D_001DE41C->pc += base;
        if (!func_0016DBA8()) {
            continue;
        }
        who = func_0016DD88();
        me = who == func_00159D20();
        if (!pred(who)) {
            continue;
        }
        if ((mine && me) || (other && !me)) {
            break;
        }
    }
    if (i >= n) {
        D_001DE41C->pc = base + n;
        return 1;
    }
    D_001DE41C->pc = base - 1;
    return func_00171D10(n, who);
}

void func_00172290(unsigned int n)
{
    func_00172108(n, 1, 1, func_0016F940);
}

void func_001722B8(unsigned int n)
{
    func_00172108(n, 0, 1, func_0016F940);
}

/* One message, chosen by the object or at random. */
int func_001722E0(int n)
{
    EvMsgCmd *c;
    EvMsgHead *h;
    int base;
    int start;
    int sel;
    unsigned int i;
    unsigned int j;
    int r;

    base = ++D_001DE41C->pc;
    sel = D_001DE41C->obj->pick;
    if (sel == 0) {
        start = func_0010CC00(n);
        i = 0;
    } else {
        start = sel - 1;
        if (start < 0) {
            start = 0;
        } else if (start >= n) {
            start = n - 1;
        }
        i = 0;
    }
    while (i < n) {
        j = start + i;
        i++;
        D_001DE41C->pc = j;
        if (j >= n) {
            D_001DE41C->pc = j - n;
        }
        D_001DE41C->pc += base;
        if (func_0016DBA8() && func_0016F940(func_0016DD88())) {
            c = (EvMsgCmd *)func_0016DAA8();
            h = &c->h;
            r = func_00171438(h->chara, h->flags, h->nid, c->text);
            if (r == 0) {
                return r;
            }
            break;
        }
    }
    D_001DE41C->pc = base + n;
    return 1;
}

/* Is the speaker one of the object's pilots? */
int func_00172430(int who)
{
    int p;
    int i;

    switch (who) {
    case 1:
        p = 2;
        break;
    case 2:
        p = 3;
        break;
    case 3:
        p = 1;
        break;
    case 0xD:
    case 0x44C:
        p = 4;
        break;
    case 0xF:
    case 0x834:
        p = 5;
        break;
    default:
        func_001433A8("変なＩＤ %d\n", who);
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (D_001DE41C->obj->pilot[i] != 0 && D_001DE41C->obj->pilot[i] == p) {
            return 1;
        }
    }
    return 0;
}

void func_00172538(unsigned int n)
{
    func_00172108(n, 1, 1, func_00172430);
}

void func_00172560(unsigned int n)
{
    func_001433A8("OnExtractImportantPilot 現在未実装\n");
    func_00172108(n, 1, 1, func_00172430);
}

void func_001725A0(unsigned int n)
{
    func_00171F70(n, 1, 1, func_00172430);
}

/* Run n commands of any kind when both speakers are present. */
int func_001725C8(unsigned int n, int a, int b)
{
    EvMsgCmd *c;
    EvMsgHead *h;
    EvCmd *e;
    int base;
    unsigned int i;
    int r;

    base = ++D_001DE41C->pc;
    if (func_0016F940(a) && func_0016F940(b)) {
        for (i = 0; i < n; i++) {
            D_001DE41C->pc = base + i;
            r = 0;
            if (func_0016DBA8()) {
                c = (EvMsgCmd *)func_0016DAA8();
                h = &c->h;
                r = func_00171438(h->chara, h->flags, h->nid, c->text);
            }
            if (r == 0) {
                if (func_0016DBD0()) {
                    e = func_0016DAA8();
                    r = func_00175DF8(e->arg, (char *)(e + 1));
                }
                if (r == 0) {
                    if (func_0016DBF8()) {
                        e = func_0016DAA8();
                        r = func_00175EB8(e->arg, (char *)(e + 1));
                    }
                    if (r == 0) {
                        if (func_0016DC20()) {
                            r = func_00176748(func_0016DAA8()->arg);
                        }
                        if (r == 0) {
                            if (func_0016DC48()) {
                                r = func_00176710(func_0016DAA8()->arg);
                            }
                            if (r == 0) {
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    }
    D_001DE41C->pc = base + n;
    return 1;
}

/* The object's fixed message, if any. */
int func_00172770(int n)
{
    EvMsgCmd *c;
    EvMsgHead *h;
    int base;
    int k;
    int r;

    k = D_001DE41C->obj->sel;
    base = ++D_001DE41C->pc;
    if (k != -1) {
        D_001DE41C->pc = base + k;
        c = (EvMsgCmd *)func_0016DAA8();
        h = &c->h;
        r = func_00171438(h->chara, h->flags, h->nid, c->text);
        if (r == 0) {
            return r;
        }
    }
    D_001DE41C->pc = base + n;
    return 1;
}

int func_00172808(unsigned int n)
{
    int r = func_00171D10(n, func_0016FA48());

    D_001DE41C->nowait = 0;
    return r;
}

void func_00172848(unsigned int n)
{
    func_00171D10(n, func_0016FC28());
}

void func_00172878(unsigned int n)
{
    func_00171D10(n, func_0016FC48());
}

/* The message of the speaker the player likes best. */
int func_001728A8(unsigned int n)
{
    EvMsgCmd *c;
    EvMsgHead *h;
    int base;
    unsigned int i;
    int who;
    int v;
    int best;
    int idx;
    int r;

    best = 0x80000000;
    idx = -1;
    base = ++D_001DE41C->pc;
    for (i = 0; i < n; i++) {
        D_001DE41C->pc = base + i;
        if (func_0016DBA8()) {
            who = func_0016DD88();
            v = func_00152C40(func_00159D20(), who);
            if (who != func_00159D20() && func_0016F940(who) && best < v) {
                best = v;
                idx = i;
            }
        }
    }
    if (idx >= 0) {
        D_001DE41C->pc = base + idx;
        c = (EvMsgCmd *)func_0016DAA8();
        h = &c->h;
        r = func_00171438(h->chara, h->flags, h->nid, c->text);
        if (r == 0) {
            return r;
        }
    }
    D_001DE41C->pc = base + n;
    return 1;
}

int func_001729E0(unsigned int n, int b)
{
    return func_00171D10(n, b ? D_001DE41C->obj->who1 : D_001DE41C->obj->who0);
}

/* Jump. */
int func_00172A28(int d)
{
    D_001DE41C->pc += d;
    return 1;
}

/* Branch commands: skip t commands when the test holds, else e. */
int func_00172A48(int t, int e, int who)
{
    int r = 0;

    switch (who) {
    case 0x3E8:
        if (func_00159D20() == 0xD && !func_001680F8(0xD)) {
            r = 1;
        }
        break;
    case 0x44C:
        if (func_00159D20() == 0xD && func_001680F8(0xD)) {
            r = 1;
        }
        break;
    case 0x7D0:
        if (func_00159D20() == 0xF && !func_001680F8(0xF)) {
            r = 1;
        }
        break;
    case 0x834:
        if (func_00159D20() == 0xF && func_001680F8(0xF)) {
            r = 1;
        }
        break;
    default:
        r = who == func_00159D20();
        break;
    }
    if (r) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00172BA8(int t, int e, int who)
{
    if (func_0016F940(who)) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00172C08(int t, int e, int who)
{
    int r = 0;

    switch (who) {
    case 0x3E8:
        if (D_001DE41C->obj->chara == 0xD && !func_001680F8(0xD)) {
            r = 1;
        }
        break;
    case 0x44C:
        if (D_001DE41C->obj->chara == 0xD && func_001680F8(0xD)) {
            r = 1;
        }
        break;
    case 0x7D0:
        if (D_001DE41C->obj->chara == 0xF && !func_001680F8(0xF)) {
            r = 1;
        }
        break;
    case 0x834:
        if (D_001DE41C->obj->chara == 0xF && func_001680F8(0xF)) {
            r = 1;
        }
        break;
    default:
        r = D_001DE41C->obj->chara == who;
        break;
    }
    if (r) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00172D78(int t, int e, int v)
{
    if (D_001DE41C->obj->f18 == v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00172DA8(int t, int e)
{
    if (D_001DE41C->obj->chara == func_00159D20()) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00172E28(int t, int e)
{
    if (func_00164CA0(0xA07)) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00172E88(int t, int e)
{
    if (func_00164CA0(0xA08)) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00172EE8(int t, int e)
{
    if (func_00164CA0(0xA05)) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00172F48(int t, int e)
{
    if (func_00164CA0(0xA06)) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00172FA8(int t, int e)
{
    if (func_00164CA0(0xA09)) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173008(int t, int e)
{
    if (func_00164CA0(0xA0A)) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173068(int t, int e, int who, int v)
{
    if (func_00152BC8(who) >= v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_001730E0(int t, int e, int a, int b, int v)
{
    if (func_00165A38(a, b) >= v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

void func_00173160(int t, int e, int b, int v)
{
    func_001730E0(t, e, func_00159D20(), b, v);
}

int func_001731C0(int t, int e, int who)
{
    if (func_0016FA48() == who) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

void func_00173230(int t, int e)
{
    func_001731C0(t, e, func_00159D20());
}

int func_00173270(int t, int e)
{
    if (func_001656E0(func_00159D20(), func_0016FA48())) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_001732F0(int t, int e)
{
    if (func_001656E0(func_0016FA48(), func_00159D20())) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173370(int t, int e, int id)
{
    int buf[20];

    if (func_00158740(id, buf, 6) <= 0) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_001733D8(int t, int e, int a, int v)
{
    if (func_00167140(func_00159D20(), a) >= v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173460(int t, int e, int a, int v)
{
    if (func_00167140(func_00159D20(), a) == v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_001734E0(int t, int e, int v)
{
    if (func_0015CA18() >= v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173558(int t, int e, int id, int v)
{
    int buf[20];
    int x;

    x = func_00158B68(id, buf, 8, 3) > 0 ? buf[0] : 0;
    if (x == v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_001735E8(int t, int e, int id, int v)
{
    int buf[20];
    int x;

    x = func_00158B68(id, buf, 8, 1) > 0 ? buf[0] : 0;
    if (x == v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173678(int t, int e, int v)
{
    if (func_0016FBA8(func_00159D20()) == v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_001736F0(int t, int e, int a, int v)
{
    if (func_0016FD00(a) == v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173760(int t, int e, int v)
{
    int buf[20];
    int n;
    int i;
    int sum;

    sum = 0;
    n = func_00158740(0, buf, 4);
    for (i = 0; i < n; i++) {
        sum += func_00152BC8(buf[i]);
    }
    if (sum >= v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173820(int who)
{
    int v = func_00165A38(who, 4) + func_0015CA18();

    return func_0010CC00(100) < v;
}

int func_00173860(int who)
{
    int v = func_00165A38(who, 4) + func_0015CA18();

    return func_0010CC00(200) < v;
}

int func_001738A0(int t, int e, int v)
{
    if (func_0016FC48() == v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173910(int t, int e)
{
    if (func_00173820(func_00159D20())) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173978(int t, int e)
{
    if (func_00173860(func_00159D20())) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_001739E0(int t, int e)
{
    if (func_00173860(func_0016FC48())) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173A48(int t, int e)
{
    if (func_00173860(func_0016FDB0())) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173AB0(int t, int e, int v)
{
    if (D_001DE41C->f5C == v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173AE0(int t, int e, int v)
{
    if (func_001655D8(v)) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173B40(int t, int e, int who)
{
    int (*f)(int) = D_001DE41C->obj->test;

    if (f != NULL) {
        if (f(who)) {
            D_001DE41C->pc += t;
        } else {
            D_001DE41C->pc += e;
        }
    } else if (func_0016DD00(who)) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173BE0(int t, int e, int v)
{
    if (D_001DE41C->obj->f1C == v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173C10(int t, int e, int v)
{
    if (D_001DE41C->obj->f20 == v) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173C40(int t, int e, int k, int v)
{
    int r;

    switch (k) {
    case 1:
        r = v == D_001DE41C->obj->who1;
        break;
    case 2:
        r = v == D_001DE41C->obj->who0;
        break;
    default:
        r = 0;
        if (v == D_001DE41C->obj->who1 || v == D_001DE41C->obj->who0) {
            r = 1;
        }
        break;
    }
    if (r) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173CE8(int t, int e, int v)
{
    if ((D_001DE41C->obj->f30 - 1) % 9 == (v - 1) % 9) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173D40(int t, int e)
{
    if (D_001DE41C->obj->f30 == 9) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173D78(int t, int e)
{
    if (D_001DE41C->obj->f30 >= 10) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173DB0(int t, int e)
{
    if (D_001DE41C->obj->f30 == 0x12 && func_00164CA0(0xA08)) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173E40(int t, int e)
{
    if (D_001DE41C->obj->f30 == 0x12) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173E78(int t, int e)
{
    if (D_001DE41C->obj->f10 == 1) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173EB0(int t, int e)
{
    if (D_001DE41C->obj->f10 == 2) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173EE8(int t, int e)
{
    if (D_001DE41C->obj->f10 == 3) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173F20(int t, int e)
{
    if (D_001DE41C->obj->f10 == 5) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173F58(int t, int e)
{
    if (D_001DE41C->obj->f18 == 0xB && D_001DE41C->obj->f10 == 4) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00173FB0(int t, int e)
{
    if (D_001DE41C->obj->f18 == 0xB && D_001DE41C->obj->f10 == 5) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174008(int t, int e)
{
    if (D_001DE41C->obj->f10 == 6) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174040(int t, int e)
{
    if (D_001DE41C->obj->f10 == 7) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174078(int t, int e)
{
    if (D_001DE41C->obj->f10 == 8) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_001740B0(int t, int e)
{
    if (D_001DE41C->obj->f10 == 9) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_001740E8(int t, int e)
{
    if (D_001DE41C->obj->f10 == 0xA) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174120(int t, int e)
{
    if ((unsigned int)(D_001DE41C->obj->f10 - 6) < 2) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174158(int t, int e)
{
    if ((unsigned int)(D_001DE41C->obj->f10 - 9) < 2) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174190(int t, int e)
{
    if (D_001DE41C->obj->f10 == 0xB) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_001741C8(int t, int e)
{
    if (D_001DE41C->obj->f10 == 0xC) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174200(int t, int e)
{
    if (D_001DE41C->obj->f10 == 0xD) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174238(int d)
{
    D_001DE41C->pc += d;
    return 1;
}

int func_00174258(int t, int e)
{
    if (D_001DE41C->obj->f10 == 0x10) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174290(int d)
{
    D_001DE41C->pc += d;
    return 1;
}

int func_001742B0(int t, int e)
{
    if (D_001DE41C->obj->f10 == 0xE) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_001742E8(int t, int e)
{
    if (func_00164CA0(0xA18)) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174348(int t, int e)
{
    if (D_001DE41C->obj->f10 == 0xF) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174380(int t, int e)
{
    if (func_0015CFC8(2)) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

/* Is who the present pilot the player likes best? */
int func_001743E0(int t, int e, int who)
{
    int i;
    int v;
    int best;
    int sel;

    best = 0x80000000;
    sel = 0;
    for (i = 1; i < 0x11; i++) {
        if (i != func_00159D20() && func_0016F940(i) && func_00168090(i)) {
            v = func_00152C40(func_00159D20(), i);
            if (best < v) {
                best = v;
                sel = i;
            }
        }
    }
    if (who == sel) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_001744D8(int t, int e)
{
    if (D_001DE41C->f66 == 0) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174508(int t, int e)
{
    if (D_001DE41C->obj->f10 == 0x11) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174540(int t, int e)
{
    if (D_001DE41C->obj->f10 == 0x12) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_00174578(int t, int e)
{
    if (D_001DE41C->obj->f10 == 0x13) {
        D_001DE41C->pc += t;
    } else {
        D_001DE41C->pc += e;
    }
    return 1;
}

int func_001745B0(int on)
{
    func_00164C18(0xA07, on);
    func_0015D768(on);
    D_001DE41C->pc++;
    return 1;
}

int func_00174600(int on)
{
    func_00164C18(0xA05, on);
    if (on) {
        func_0015D668();
    }
    D_001DE41C->pc++;
    return 1;
}

int func_00174658(int on)
{
    func_00164C18(0xA06, on);
    D_001DE41C->pc++;
    return 1;
}

int func_00174690(int on)
{
    func_00164C18(0xA09, on);
    D_001DE41C->pc++;
    return 1;
}

int func_001746C8(int on)
{
    func_00164C18(0xA0A, on);
    D_001DE41C->pc++;
    return 1;
}

int func_00174700(int on)
{
    func_00164C18(0xA03, on);
    if (on) {
        func_0015D728();
    }
    D_001DE41C->pc++;
    return 1;
}

int func_00174758(int on)
{
    func_00164C18(0xA04, on);
    if (on) {
        func_0015D748();
    }
    D_001DE41C->pc++;
    return 1;
}

int func_001747B0(int on)
{
    func_00164C18(0xA02, on);
    if (on) {
        func_0015D688();
    }
    D_001DE41C->pc++;
    return 1;
}

/* Advance the clock by days. */
int func_00174808(int days)
{
    int i;
    int type;

    type = D_001DE41C->obj->type;
    D_001DE41C->res->f14 = days;
    if (type == 0) {
        for (i = 1; i < 6; i++) {
            func_0016DF30(func_00159D20(), i, 0);
        }
        func_0017B120(days * 60);
    }
    func_0015AB40(days * 60);
    if (D_001DE41C->obj->type == 0) {
        func_0016DF68(func_00159D20());
    }
    D_001DE41C->pc++;
    return 1;
}

/* Advance the clock to a time of day. */
int func_001748E0(int day)
{
    int tm[8];
    int d;

    D_001DE41C->res->f10 = day;
    func_0015AE90(tm);
    d = day * 1440 + (32 - tm[3]) * 60 - tm[4];
    func_0015B2F0(0x1000);
    d -= 1440;
    func_0015AB40(d);
    func_0015B310(0x1000);
    func_0017B120(d);
    if (D_001DE41C->obj->type == 0 && D_001DE41C->debug == 0) {
        func_00176CF0(day);
    }
    D_001DE41C->pc++;
    return 1;
}

int func_001749D0(int v)
{
    func_00166BA0(v, 1);
    func_00166BE8(v, 0);
    switch (v) {
    case 2:
        func_0015D218(3);
        break;
    case 3:
        func_0015D218(1);
        func_00164C18(0xA0F, 1);
        break;
    }
    D_001DE41C->pc++;
    return 1;
}

int func_00174A68(int v)
{
    func_0015D218(v);
    D_001DE41C->pc++;
    return 1;
}

int func_00174AA0(int a, int b)
{
    func_00167170(func_00159D20(), a, b);
    D_001DE41C->pc++;
    return 1;
}

int func_00174AF8(void)
{
    func_00157F58();
    D_001DE41C->pc++;
    return 1;
}

int func_00174B30(int a)
{
    func_00153C10(func_00159D20(), a);
    D_001DE41C->pc++;
    return 1;
}

int func_00174B78(int a)
{
    func_00153C10(func_0016FC28(), a);
    D_001DE41C->pc++;
    return 1;
}

int func_00174BC0(void)
{
    func_00165670();
    D_001DE41C->pc++;
    return 1;
}

int func_00174BF8(int a)
{
    if (D_001DE41C->obj->cls->f24 != NULL) {
        D_001DE41C->obj->cls->f24(a);
    }
    D_001DE41C->pc++;
    return 1;
}

int func_00174C50(void)
{
    func_00164C18(0xA0D, 1);
    D_001DE41C->pc++;
    return 1;
}

int func_00174C88(void)
{
    func_00164C18(0xA0D, 0);
    D_001DE41C->pc++;
    return 1;
}

/* Pick four of the 24 candidates at random. */
int func_00174CC0(void)
{
    int k = 4;
    int n;
    int i;

    n = 0;
    {
        int pick[k];

        for (i = 1; i < 25; i++) {
            if (n < 4) {
                pick[n++] = i;
            } else {
                n++;
                if (func_0010CC00(n) >= n - 4) {
                    pick[func_0010CC00(4)] = i;
                }
            }
        }
        if (n > 4) {
            n = 4;
        }
        for (i = 0; i < n; i++) {
            func_001671A8(0xB, pick[i]);
        }
    }
    D_001DE41C->pc++;
    return 1;
}

int func_00174DC0(void)
{
    func_00176D98(4);
    func_00176D98(7);
    func_00176D98(0xB);
    D_001DE41C->pc++;
    return 1;
}

int func_00174E08(void)
{
    static const int D_0020E768[] = {
        0, 0x1A, 0x1A, 0x1A, 0xA, 9, 9, 0xC, 0xC, 9, 9, 0xA, 0, 0x1A, 0, 0x1A, 0,
    };
    int i;

    func_0016DEF0();
    for (i = 1; i < 0x11; i++) {
        if (func_0016F940(i) && func_00176C78(i)) {
            func_0016DEB0(i, D_0020E768[i]);
            func_00176B30(i, 0x46);
        }
    }
    D_001DE41C->pc++;
    return 1;
}

int func_00174EA0(void)
{
    func_00164C18(0xA17, 1);
    D_001DE41C->pc++;
    return 1;
}

int func_00174ED8(void)
{
    func_00164C18(0xA17, 1);
    D_001DE41C->pc++;
    return 1;
}

int func_00174F10(void)
{
    func_00164C18(0xA17, 1);
    D_001DE41C->pc++;
    return 1;
}

int func_00174F48(void)
{
    func_00164C18(0xA01, 1);
    D_001DE41C->pc++;
    return 1;
}

int func_00174F80(void)
{
    int who = func_0016FA48();

    func_0016DEB0(who, 0x1F);
    if (who == 3) {
        func_00166BA0(who, 4);
        func_00166BE8(who, 2);
        func_00166D10(who);
    } else {
        func_00166D98(who);
    }
    D_001DE41C->pc++;
    return 1;
}

int func_00175008(void)
{
    int who = func_0016FC48();

    func_0016DEB0(who, 0x1F);
    func_00166D40(who);
    D_001DE41C->pc++;
    return 1;
}

int func_00175060(void)
{
    int who = func_0016FDB0();

    func_0016DEB0(who, 0x1F);
    func_00166D40(who);
    D_001DE41C->pc++;
    return 1;
}

int func_001750B8(void)
{
    func_00164C18(0xA19, 1);
    func_0016DEB0(1, 1);
    D_001DE41C->pc++;
    return 1;
}

int func_00175100(void)
{
    func_00176D98(0x10);
    D_001DE41C->pc++;
    return 1;
}

int func_00175138(void)
{
    func_0016DEB0(0xC, 0x21);
    func_00166BA0(0xC, 3);
    func_00166BE8(0xC, 1);
    if (!func_001680F8(0xD)) {
        func_0016DEB0(0xD, 0x21);
        func_00166BA0(0xD, 3);
        func_00166BE8(0xD, 1);
    }
    func_0016DEB0(0xE, 0x21);
    func_00166BA0(0xE, 3);
    func_00166BE8(0xE, 1);
    D_001DE41C->pc++;
    return 1;
}

int func_001751E0(void)
{
    func_0015D5F8();
    D_001DE41C->pc++;
    return 1;
}

int func_00175218(void)
{
    func_00164C18(0xA0C, 1);
    func_0015D5D0();
    D_001DE41C->pc++;
    return 1;
}

int func_00175258(int who, int b)
{
    func_0016DEB0(who, b);
    D_001DE41C->pc++;
    return 1;
}

void func_00175290(int b)
{
    func_00175258(func_00159D20(), b);
}

/* Commands that end the script with a result. */
int func_001752C0(void)
{
    D_001DE41C->skip = 1;
    D_001DE41C->res->kind = 0;
    return 1;
}

int func_001752E0(void)
{
    EvResult *r;

    func_00170668();
    r = D_001DE41C->res;
    r->kind = 1;
    func_001769C0(r->f10 == 0);
    D_001DE41C->skip = 1;
    return 1;
}

int func_00175338(int a)
{
    EvObj *o = D_001DE41C->obj;
    EvResult *r = D_001DE41C->res;
    int type = o->type;

    r->kind = 2;
    r->a4 = a;
    if (type == 7) {
        if (o->f4 == 1 && a == 6) {
            r->a6 = 3;
            goto done;
        }
        if (D_001DE41C->obj->type == 7 && D_001DE41C->obj->f4 == 2 && a == 0x17) {
            D_001DE41C->res->a6 = 4;
            goto done;
        }
    }
    if (D_001DE41C->obj->f10 == 4) {
        D_001DE41C->res->a6 = 1;
    } else if (D_001DE41C->obj->f10 == 5) {
        D_001DE41C->res->a6 = 2;
    } else if (D_001DE41C->obj->type == 7 && D_001DE41C->obj->f4 == 5 && a == 6) {
        D_001DE41C->res->a6 = 8;
    } else {
        D_001DE41C->res->a6 = 0;
    }
done:
    D_001DE41C->skip = 1;
    return 1;
}

int func_00175468(int a)
{
    EvResult *r = D_001DE41C->res;

    r->kind = 3;
    r->a4 = a;
    r->a6 = 0;
    if (a == 0x1A) {
        func_00176C20();
    }
    D_001DE41C->skip = 1;
    return 1;
}

int func_001754C8(int a)
{
    EvResult *r = D_001DE41C->res;

    r->kind = 4;
    r->a4 = a;
    r->a6 = 0;
    D_001DE41C->skip = 1;
    return 1;
}

int func_001754F8(void)
{
    D_001DE41C->res->kind = 5;
    D_001DE41C->skip = 1;
    return 1;
}

int func_00175520(void)
{
    D_001DE41C->res->kind = 6;
    D_001DE41C->skip = 1;
    return 1;
}

int func_00175548(int a)
{
    EvResult *r = D_001DE41C->res;

    r->kind = 0xC;
    r->f8 = 1;
    r->fC = a;
    D_001DE41C->skip = 1;
    return 1;
}

int func_00175578(int a)
{
    EvResult *r = D_001DE41C->res;

    r->kind = 0xC;
    r->f8 = 5;
    r->fC = a;
    D_001DE41C->skip = 1;
    return 1;
}

int func_001755A8(int a)
{
    EvResult *r = D_001DE41C->res;

    r->kind = 0xC;
    r->f8 = 7;
    r->fC = a;
    D_001DE41C->skip = 1;
    return 1;
}

int func_001755D8(int a)
{
    EvResult *r = D_001DE41C->res;

    r->kind = 0xC;
    r->f8 = 8;
    r->fC = a;
    D_001DE41C->skip = 1;
    return 1;
}

int func_00175608(int a)
{
    EvResult *r = D_001DE41C->res;

    r->kind = 0xC;
    r->f8 = 0;
    r->fC = a;
    D_001DE41C->skip = 1;
    return 1;
}

int func_00175638(void)
{
    D_001DE41C->res->kind = 0xD;
    D_001DE41C->skip = 1;
    return 1;
}

/* Screen effects, scene changes and endings. */
int func_00175660(int op)
{
    int tm[8];

    switch (op) {
    case 1:
        if (D_001DE41C->obj->f4C != NULL) {
            D_001DE41C->obj->f4C(D_001DE41C->obj->a50);
        }
        break;
    case 0x12D:
        func_0016E7A0(0);
        func_0016E8E0();
        func_00175B18(4);
        break;
    case 0x12E:
        func_0016E7A0(0);
        func_0016E8E0();
        func_00175B18(5);
        break;
    case 0x12F:
        func_0016E7A0(0);
        func_0016E8E0();
        func_00175B18(2);
        break;
    case 0x130:
        func_0016E7A0(0);
        func_0016E8E0();
        func_00175B18(3);
        break;
    case 0x1F5:
        func_0016EA40(0xFF000000);
        break;
    case 0x1F6:
        func_0016EA40(0xFFFFFFFF);
        break;
    case 0x1F7:
        func_0016EA40(0xFF0000FF, 0x1F);
        break;
    case 0x1F8:
        func_0017A840(0xFFFFFFFF, 0x1F, 0x30);
        break;
    case 0x1F9:
        func_0017A840(0xFF0000FF, 0x1F, 0x30);
        break;
    case 0x1FA:
        func_0016EA40(0xFFFFFFFF);
        break;
    case 0x1FB:
        func_0016EA58(0xFFFFFFFF, 1);
        break;
    case 0x1FC:
        func_0017A618();
        break;
    case 0x1FD:
        func_0017A7C8(0, 0x2D);
        break;
    case 0x1FE:
        func_0017A928(0xFFFFFFFF, 0x1F, 0x30);
        break;
    case 0x1FF:
        func_0017A928(0xFF0000FF, 0x1F, 0x30);
        break;
    case 0x200:
        func_0017A7C8(1, 0xF);
        break;
    case 0x201:
        func_0016E7A0(0);
        func_0016E8E0();
        func_00181C38();
        break;
    case 0x259:
        D_001DE41C->res->f18 = 1;
        break;
    case 0x25A:
        D_001DE41C->res->kind = 0xE;
        D_001DE41C->skip = 1;
        break;
    case 0x25C:
        func_00164C18(0xA18, 1);
        break;
    case 0x25D:
        func_00169C48(4, func_0016DB68() ? 4 : 0x30);
        func_0016E7A0(0);
        func_0016E8E0();
        func_00170888();
        func_0015AE90(tm);
        tm[3] = 0xF;
        tm[4] = 0;
        func_0015AEC0(tm);
        func_0016DEB0(func_00159D20(), 0x15);
        func_00169BE0("OnEffect", 4, func_0016DB68() ? 4 : 0x30);
        D_001DE41C->skip = 1;
        break;
    case 0x25E:
        D_001DE41C->res->kind = 7;
        D_001DE41C->skip = 1;
        break;
    case 0x25F:
        func_00169C48(0x46, func_0016DB68() ? 4 : 0x30);
        break;
    case 0x260:
        func_00169C48(4, func_0016DB68() ? 4 : 0x30);
        break;
    case 0x261:
        D_001DE41C->res->kind = 8;
        D_001DE41C->skip = 1;
        break;
    case 0x262:
        D_001DE41C->res->kind = 9;
        D_001DE41C->skip = 1;
        break;
    case 0x263:
        D_001DE41C->res->kind = 0xA;
        D_001DE41C->skip = 1;
        break;
    case 0x264:
        D_001DE41C->res->kind = 0xB;
        D_001DE41C->skip = 1;
        break;
    }
    D_001DE41C->pc++;
    return 1;
}

/* Run the class's scene change with a fade primitive up. */
void func_00175B18(int n)
{
    struct HHObject *h;

    if (D_001DE41C->obj->cls->f1C != NULL) {
        h = (struct HHObject *)func_00152B40(1, 0x3C);
        func_001213D8(h, 1);
        D_001DE41C->obj->cls->f1C(n, D_001DE41C);
        hhObjectDestroy(h);
    }
}

/* Class callbacks with a position. */
int func_00175BB8(int a, int x, int y, int z, int p, int q, int r)
{
    float v[4];
    int w[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 1.0f;
    w[0] = p;
    w[1] = q;
    w[2] = r;
    w[3] = 1;
    if (D_001DE41C->obj->cls->f4 != NULL) {
        if (D_001DE41C->obj->cls->f4(a, v, w) == 1) {
            return 0;
        }
    }
    D_001DE41C->pc++;
    return 1;
}

int func_00175C70(int a, int b)
{
    if (D_001DE41C->obj->cls->f8 != NULL) {
        if (D_001DE41C->obj->cls->f8(a, b) == 1) {
            return 0;
        }
    }
    D_001DE41C->pc++;
    return 1;
}

int func_00175CD8(int a, int x, int y, int z, int p, int q)
{
    float v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 1.0f;
    if (D_001DE41C->obj->cls->f10 != NULL) {
        if (D_001DE41C->obj->cls->f10(a, v, p, q) == 1) {
            return 0;
        }
    }
    D_001DE41C->pc++;
    return 1;
}

int func_00175D80(void)
{
    if (D_001DE41C->obj->cls->f14 != NULL) {
        D_001DE41C->obj->cls->f14();
    }
    if (D_001DE41C->obj->cls->fC != NULL) {
        D_001DE41C->obj->cls->fC();
    }
    D_001DE41C->pc++;
    return 1;
}

/* Background, picture and caption loaders: "key=value" names a file. */
int func_00175DF8(int flags, char *s)
{
    char buf[0x80];

    if (*s == 0) {
        func_0016EBD0(flags, 0);
    } else {
        func_0016F318(s, s + func_001BE7EC(s) + 1, buf, 0x80);
        if (!func_0017A5D0(buf)) {
            func_001BE248(buf, "%s%s", D_0020DC80, "mybg.zpt");
        }
        func_0016EBD0(flags, buf);
    }
    D_001DE41C->pc++;
    return 1;
}

int func_00175EB8(int flags, char *s)
{
    char buf[0x40];

    if (*s == 0) {
        func_0016EE90(flags, 0);
    } else {
        func_0016F318(s, s + func_001BE7EC(s) + 1, buf, 0x40);
        if (!func_0017A5D0(buf)) {
            func_001BE248(buf, "%s%s", D_0020DC80, "mypic.zpt");
        }
        func_0016EE90(flags, buf);
    }
    D_001DE41C->pc++;
    return 1;
}

int func_00175F78(int flags, char *s)
{
    char buf[0x80];

    if (*s == 0) {
        func_0016F098(flags, 0);
    } else {
        func_0016F318(s, s + func_001BE7EC(s) + 1, buf, 0x80);
        if (!func_0017A5D0(buf)) {
            D_001DE420 = !D_001DE420;
            if (D_001DE420) {
                func_001BE248(buf, "%s%s", D_0020DC80, "mytelop1.zpt");
            } else {
                func_001BE248(buf, "%s%s", D_0020DC80, "mytelop2.zpt");
            }
        }
        func_0016F098(flags, buf);
    }
    D_001DE41C->pc++;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176078);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001760F0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176248);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176350);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176428);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001764D0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176660);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001766B8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176710);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176748);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001767B8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176808);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176850);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176888);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176998);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001769C0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176A38);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176B30);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176BA8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176C20);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176C78);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176CF0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176D98);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176DF8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176E28);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176E48);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176E68);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176E88);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176EA8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176EC8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176EE8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176F08);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176F28);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176F50);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176F70);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176F90);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176FB0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176FD0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00176FF0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177018);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177038);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177058);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177078);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177098);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001770C0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001770E8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177110);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177138);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177160);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177188);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001771B0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001771D8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177200);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177228);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177250);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177280);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001772B0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001772D8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177300);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177328);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177350);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177380);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001773B0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001773D8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177408);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177438);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177460);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177490);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001774B8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001774E0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177508);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177530);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177558);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177580);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001775A8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001775D0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001775F8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177620);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177648);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177678);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001776A0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001776C8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001776F0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177718);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177740);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177768);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177790);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001777B8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001777E0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177808);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177830);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177858);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177880);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001778A8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001778D0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001778F8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177920);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177948);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177970);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177998);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001779C0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001779E8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177A10);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177A38);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177A60);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177A88);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177AB0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177AD8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177B00);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177B28);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177B50);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177B78);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177BA0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177BC0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177BE0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177C00);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177C20);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177C40);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177C60);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177C80);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177CA0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177CC0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177CE0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177D00);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177D20);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177D48);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177D70);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177D90);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177DB0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177DD0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177DF0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177E08);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177E20);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177E38);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177E50);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177E68);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177E80);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177E98);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177EB0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177EC8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177EE0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177EF8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177F10);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177F28);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177F40);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177F58);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177F80);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177FA0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177FB8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177FD0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00177FE8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178000);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178020);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178040);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178060);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178078);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178090);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001780B0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001780D0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001780F0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178110);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178130);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178148);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178168);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001781A0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001781C8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178200);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178218);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178240);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178268);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178290);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001782B0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001782D0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001782F0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178310);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178330);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178358);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178378);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178398);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001783B0);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_001783F8);

INCLUDE_ASM("asm/nonmatchings/unk_20e0a0", func_00178478);
