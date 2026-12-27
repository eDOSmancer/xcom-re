#include "game.h"

#define BASE_SLOTS 8 /* bases the game can hold */

/*
 * @0001f230: return the number of the first base slot that holds no base
 * (unused is 1), or -1 when all BASE_SLOTS slots hold one.
 */
short find_empty_base(void)
{
    short found = -1;
    short base;

    for (base = 0; base < BASE_SLOTS; base++) {
        if (baselist[base].unused != 0) {
            found = base;
            break;
        }
    }
    return found;
}
