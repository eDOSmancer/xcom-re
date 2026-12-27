#include "game.h"

#define SLOT_COUNT 20

/*
 * @0003cc10: return 0 when a slot of the 20-entry table at walk_steps
 * holds the pair (a, b), 1 when none does. Each slot is 6 bytes: a, b, c.
 */
short pair_is_free(short a, short b)
{
    short result;
    short *slot;
    short i;

    result = 1;
    slot = walk_steps;
    for (i = 0; i < SLOT_COUNT; i++) {
        if (a == slot[0] && b == slot[1]) {
            result = 0;
            break;
        }
        slot += 3;
    }
    return result;
}
