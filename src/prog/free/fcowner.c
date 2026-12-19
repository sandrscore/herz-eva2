#include "common.h"
#include "im.h"

/* Who of a list is on one of the maps, and free? */
int func_free_01F403C0(int *map, int maps, int *who, int count)
{
    int at[4];
    int i, j;

    for (i = 0; i < count; i++)
        at[i] = func_free_01F4D128(who[i]);
    for (j = 0; j < maps; j++) {
        for (i = 0; i < count; i++) {
            if (map[j] == at[i] && func_free_01F4AE30(who[i]))
                return who[i];
        }
    }
    return 0;
}

/* Who opens the door of a home? */
int func_free_01F404C0(int map)
{
    switch (map) {
    case 2: {
        static int who[3] = { CP_SHINJI, CP_ASUKA, CP_MISATO };
        static int near[7] = { 2, 7, 1, 6, 3, 4, 5 };

        return func_free_01F403C0(near, 7, who, 3);
    }
    case 0x13: {
        static int who[1] = { CP_REI };
        static int near[2] = { 0x13, 0x14 };

        return func_free_01F403C0(near, 2, who, 1);
    }
    }
    return 0;
}
