#include "game.h"

/*
 * @00038b80: the highest level among the active entries (bit 2 of
 * is_active set, side zero), and the value given to that level: 150 for
 * 5, 125 for 4, 115 for 3, 110 for 2, otherwise 100.
 */
int highest_active_level_value(void)
{
    struct entry14 *entry;
    short level;
    int value;
    short best;
    short i;

    value = 100;
    best = 0;
    entry = entries;
    for (i = 0; i < 80; i++) {
        if (entry->is_active != 0 && entry->side == 0) {
            level = entry->source->rank;
            if (level > best) {
                best = level;
            }
        }
        entry++;
    }
    if (best == 5) {
        value = 150;
    }
    if (best == 4) {
        value = 125;
    }
    if (best == 3) {
        value = 115;
    }
    if (best == 2) {
        value = 110;
    }
    return value;
}
