#include "game.h"

/*
 * @000173e0: count the entries that see (x, y, z) and can reach it. An entry
 * counts when it is active, is the first of its group, belongs to another
 * side (not side 0 while side 2 is active), has a turns_counted not above
 * the memory_turns of the current unit, has (x, y) in its sector, and
 * walk_to_target gets there. smallest_line_sum is left with the smallest
 * setup_line_and_sum of the counted entries, or 100.
 */
short count_sector_entries(short x, short y, short z)
{
    short k;
    short line;
    short count;
    short level;
    struct entry14 *e;

    e = entries;
    count = 0;
    smallest_line_sum = 100;
    for (k = 0; k < 80; k++, e++) {
        if (e->is_active != 1) {
            continue;
        }
        if (e->in_group == 1 && e->part != 0) {
            continue;
        }
        if (e->side == active_side || (active_side == 2 && e->side == 0)) {
            continue;
        }
        if (current_unit->memory_turns < e->turns_counted) {
            continue;
        }
        if (in_sector(e->y, e->x, y, x, e->source->facing) == 0) {
            continue;
        }
        setup_line(x, y, e->x, e->y);
        setup_ramp(x, y, z, e->x, e->y, e->level);
        level = e->level;
        if (walk_to_target(x, y, z, e->x, e->y, level, 20) == 0) {
            continue;
        }
        line = setup_line_and_sum(x, y, e->x, e->y);
        if (smallest_line_sum > line) {
            smallest_line_sum = line;
        }
        count++;
    }
    return count;
}
