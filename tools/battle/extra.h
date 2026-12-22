/* Character ids. */
typedef enum BtPid { PID_NONE, PID_BEGIN, PID_MAX = 17 } BtPid;
/* A cell of the building map. */
typedef struct BtCell { short x0, x2; } BtCell;
typedef struct BtPresent { unsigned short x0; short x2; } BtPresent;
