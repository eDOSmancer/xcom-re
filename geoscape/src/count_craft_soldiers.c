#include "game.h"

#define SOLDIER_SLOTS 250
#define RANK_FREE -1

/*
 * @00021bd0: count the soldiers in soldier.dat that are in use (rank not -1)
 * and in the given craft. Looks at all 250 records.
 */
short count_craft_soldiers(short craft)
{
    short i;
    short count;
    struct soldier_rec *s;

    count = 0;
    s = soldierlist;
    for (i = 0; i < SOLDIER_SLOTS; i++) {
        if (s->rank != RANK_FREE && craft == s->craft) {
            count++;
        }
        s++;
    }
    return count;
}
