#include "game.h"

#define LIST_SIZE 21       /* entry numbers in entry_list, -1 at the end */
#define ENTRY_COUNT 80
#define SIGHT_RANGE 20
#define SURE_RANGE 19      /* nearer than this the light does not count */
#define DARK 10            /* a cell with this value or more is dark */

/*
 * @00025b50: fills the list entry_list with the numbers of the entries of
 * the other sides that see the current unit and can attack it, -1 after the
 * last: near enough, turned toward it, nothing in the way, and close or its
 * cell lit. Returns 1 when there is at least one.
 */
short collect_entries_in_range(void)
{
    short seen;
    struct entry14 *entry;
    short range;
    unsigned char *plane_1;
    short y;
    short i;
    short light;
    short z;
    unsigned char *plane_2;
    short cell;
    short x;
    short *out;
    short found;

    found = 0;
    entry = entries;
    range = SIGHT_RANGE;
    for (i = 0, out = entry_list; i < LIST_SIZE; i++, out++) {
        *out = -1;
    }
    out = entry_list;
    for (i = 0; i < ENTRY_COUNT; i++, entry++) {
        if (entry->is_active != 0 && entry->side != active_side) {
            x = entry->x;
            y = entry->y;
            z = entry->level;
            if (range * 2 >= setup_line_and_sum(x, y, current_x, current_y)
                && (in_sector(y, x, current_y, current_x,
                        entry->source->facing) != 0
                    || entry->bit_7 != 0)) {
                setup_ramp(x, y, z, current_x, current_y, current_z);
                if (walk_to_target(x, y, z, current_x, current_y, current_z,
                        SIGHT_RANGE) != 0) {
                    seen = 0;
                    if (DAT_00073a48 == 1 && entry->side != 0) {
                        seen = 1;
                    }
                    if (seen == 0) {
                        if (setup_line_and_sum(x, y, current_x, current_y)
                            < SURE_RANGE) {
                            seen = 1;
                        } else {
                            plane_1 = source_map;
                            plane_2 = source_map_2;
                            cell = current_y * grid_width + current_x
                                + current_z * level_cells;
                            plane_1 += cell;
                            plane_2 += cell;
                            light = *plane_1;
                            if (*plane_2 < light) {
                                light = *plane_2;
                            }
                            if (light < DARK) {
                                seen = 1;
                            }
                        }
                    }
                    if (seen != 0) {
                        if (DAT_00073a46 != 0 && entry->side == 0) {
                            DAT_00073a54 = 0;
                        }
                        current_entry->taken_over = 1;
                        if (can_unit_attack(i) != 0 && active_side != 2) {
                            set_screen_position(entry);
                            if (check_plus_around_unit(current_entry) != 0) {
                                found = 1;
                                *out++ = i;
                            }
                        }
                    }
                }
            }
        }
    }
    return found;
}
