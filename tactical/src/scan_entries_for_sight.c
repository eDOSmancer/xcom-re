#include "game.h"

/*
 * @0001e3e0: look through the entries of entries for one that is
 * visible (is_active set, and not a secondary member of a group), is not of
 * the mode active_side and whose turns_counted is not above the memory_turns of
 * the unit current_unit. For each such entry it draws the line from the
 * origin, then the ramp, then runs the two tests; the first entry for which
 * both pass ends the search. Returns 1 when one was found, 0 otherwise.
 */
short scan_entries_for_sight(void)
{
    short i;
    short found = 0;
    short hit;
    struct entry14 *entry = entries;

    for (i = 0; i < 80; i++) {
        if (entry->is_active != 0 &&
                (entry->in_group == 0 || entry->part == 0) &&
                entry->side != active_side &&
                current_unit->memory_turns >= entry->turns_counted) {
            setup_line(current_x, current_y,
                    entry->x, entry->y);
            setup_ramp(current_x, current_y, current_z,
                    entry->x, entry->y, entry->level);
            hit = walk_to_target(current_x, current_y, current_z,
                    entry->x, entry->y, entry->level,
                    20);
            if (hit != 0) {
                set_screen_position(current_entry);
                hit = probe_entry_at_cell(entry->y, entry->x,
                        entry->level);
                if (hit != 0) {
                    found = 1;
                    break;
                }
            }
        }
        entry++;
    }
    return found;
}


/*
 * @0001e500: does nothing. Left from tests: it is called with 12 to 15 while
 * DAT_00071c4c is set.
 */
void trace_point(short point)
{
}
