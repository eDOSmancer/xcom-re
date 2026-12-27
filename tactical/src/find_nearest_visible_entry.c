#include "game.h"

/*
 * Leaves no code, but the original starts a new block of instructions where
 * it is called. Inferred: a debugging aid that was empty in the shipped game,
 * like do_nothing.
 */
static void debug_hook(void)
{
}


/*
 * @00018310: look through the entries of entries for the one that is
 * nearest to the origin (the sum of setup_line_and_sum, below 100) among
 * those that pass the same tests as scan_entries_for_sight. The winner is
 * stored in nearest_entry, its index in nearest_index and its place in
 * nearest_x, nearest_y and nearest_level. Returns the number of
 * entries whose line was measured, 0 when none was chosen.
 */
short find_nearest_visible_entry(void)
{
    short count = 0;
    short best = 100;
    short sum;
    short hit;
    short i;
    struct entry14 *entry = entries;

    debug_hook();
    DAT_00075720 = 1;
    nearest_index = -1;
    nearest_entry = NULL;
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
                count++;
                sum = setup_line_and_sum(current_x, current_y,
                        entry->x, entry->y);
                if (sum < best) {
                    set_screen_position(current_entry);
                    if (DAT_00075722 == 0 && DAT_00075724 != 0) {
                        if (current_entry->in_group != 0) {
                            find_path_2x2(entry->y, entry->x,
                                    entry->level);
                        } else {
                            find_path(entry->y, entry->x,
                                    entry->level);
                        }
                        hit = find_neighbour_entry(entry->y, entry->x,
                                entry->level);
                    } else {
                        hit = probe_entry_at_cell(entry->y, entry->x,
                                entry->level);
                    }
                    if (hit != 0) {
                        best = sum;
                        nearest_y = entry->y;
                        nearest_x = entry->x;
                        nearest_level = entry->level;
                        nearest_entry = entry;
                        nearest_index = i;
                    }
                }
            }
        }
        entry++;
    }
    if (nearest_entry == NULL) {
        count = 0;
    }
    return count;
}
