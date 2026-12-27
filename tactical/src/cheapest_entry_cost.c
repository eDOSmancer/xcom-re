#include <stdlib.h>
#include "game.h"


/*
 * @0001bb90: the cheapest line from (row, col) to an entry of
 * entries that counts for the current mode and is not above the
 * level limit of the unit; each level of height difference adds 3.
 * Returns 0xff when no entry qualifies.
 */
short cheapest_entry_cost(short row, short col, short level)
{
    struct entry14 *entry;
    short best = 0xff;
    short cost;
    short i;
    int diff;
    int steps;

    for (i = 0, entry = entries; i < 80; i++, entry++) {
        if (entry->is_active != 0) {
            if (((active_side == 1) && (entry->side != 1)) ||
                ((active_side == 2) && (entry->side == 1))) {
                if (current_unit->memory_turns >= entry->turns_counted) {
                    cost = setup_line_and_sum(col, row, entry->x,
                                              entry->y);
                    diff = entry->level;
                    diff = level - diff;
                    steps = abs(diff);
                    cost += steps * 3;
                    if (cost < best) {
                        best = cost;
                    }
                }
            }
        }
    }
    return best;
}
