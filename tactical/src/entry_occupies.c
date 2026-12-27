#include "game.h"

#define ENTRY_COUNT 80

/*
 * @0003bb10: 1 if an active entry of entries lies at (y, x, z), unless
 * self is part of a group and refers to the same unit as that entry.
 * Returns 0 if there is no such entry.
 */
short entry_occupies(short y, short x, short z, struct entry14 *self)
{
    short i;
    struct battle_unit *source;
    short result;
    struct entry14 *entry;

    result = 0;
    i = 0;
    source = self->source;
    entry = entries;
    while (i < ENTRY_COUNT) {
        if (entry->is_active != 0
            && entry->y == y
            && entry->x == x
            && entry->level == z) {
            if (self->in_group == 0 || source != entry->source) {
                result = 1;
                break;
            }
        }
        i++;
        entry++;
    }
    return result;
}
