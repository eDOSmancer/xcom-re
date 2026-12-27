#include "game.h"

#define ENTRY_COUNT 80

/*
 * @0001c230: return 1 when no entry of entries that counts (is_active set,
 * side equal to 1) has a unit with plan 2, route_index equal to b and
 * route_pos equal to a. Return 0 when one does.
 */
short no_counted_unit(short a, short b)
{
    int result;
    short i;
    struct entry14 *entry;

    result = 1;
    entry = entries;
    for (i = 0; i < ENTRY_COUNT; i++, entry++) {
        if (entry->is_active != 0 && entry->side == 1
                && entry->source->plan == 2
                && entry->source->route_index == b
                && entry->source->route_pos == a) {
            result = 0;
            break;
        }
    }
    return result;
}
