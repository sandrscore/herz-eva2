/* Character ids. */
typedef enum BtPid { PID_NONE, PID_BEGIN, PID_MAX = 17 } BtPid;
/* A cell of the building map. */
typedef struct BtCell { short x0, x2; } BtCell;
typedef struct BtPresent { unsigned short x0; short x2; } BtPresent;
typedef struct BtMemDat { int x0, x4, x8; unsigned short xC; unsigned char xE; int x10, x14; } BtMemDat;
typedef enum TabSt { TAB_IDLE, TAB_MOVE, TAB_TURN } TabSt;
extern char D_battle_01F6E2E8[];
extern char D_battle_01F6E2F0[];
extern char D_battle_01F6E2F8[];
extern char D_battle_01F6E300[];
extern char D_battle_01F6E308[];
extern char D_battle_01F6E310[];
