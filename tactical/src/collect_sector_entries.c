#include "game.h"

#define ENTRY_COUNT 80
#define BOX_COUNT 10
#define GROUP_SIZE 4
#define ALWAYS_SEEN 19          /* nearer entries are seen in the dark */
#define DARK 10                 /* shades from here on hide an entry */

/*
 * @0004a0d0: collects the entries of the other sides that the current unit
 * sees from the cell (x0, y0) on level `from`, in sector dir and within
 * range. In the dark (inferred: both light bytes of the cell are compared
 * and the lower one counts) only near entries are seen. Inferred: `shade`
 * also holds the part number, and the two equal branches at
 * turns_counted = 0 (the original tests in_group there without using it).
 */
void collect_sector_entries(short x0, short y0, short from, short dir,
        short range)
{
    short x;
    unsigned char *plane_2;
    unsigned char *plane_1;
    short visible;
    short other;
    short level;
    short i;
    short index;
    short shade;
    struct entry14 *entry;
    short y;

    DAT_000723c8 = 0;
    number_box_count = 0;
    entry = entries;
    for (i = 0; i < BOX_COUNT; i++) {
        DAT_0008123c[i] = NULL;
    }
    for (i = 0; i < ENTRY_COUNT; entry++, i++) {
        if (entry->is_active == 1 && entry->side != active_side) {
            x = entry->x;
            y = entry->y;
            level = entry->level;
            if (range * 2 >= setup_line_and_sum(x0, y0, x, y)
                    && in_sector(y0, x0, y, x, dir) != 0) {
                setup_ramp(x0, y0, from, x, y, level);
                if (test_line_between_entries(entry) != 0) {
                    visible = 0;
                    if (DAT_00073a48 == 1 && active_side != 0) {
                        visible = 1;
                    }
                    if (visible == 0) {
                        if (setup_line_and_sum(x0, y0, x, y) < ALWAYS_SEEN) {
                            visible = 1;
                        } else {
                            plane_1 = source_map;
                            plane_2 = source_map_2;
                            index = y * grid_width + x;
                            index += level * level_cells;
                            plane_2 += index;
                            plane_1 += index;
                            shade = *plane_1;
                            other = *plane_2;
                            if (other < shade) {
                                shade = other;
                            }
                            if (shade < DARK) {
                                visible = 1;
                            }
                        }
                    }
                    if (visible != 0) {
                        if (entry->in_group) {
                            shade = entry->part;
                            i -= shade;
                            entry -= shade;
                        }
                        if (current_entry->side == 2) {
                            if (entry->side == 1 && entry->turns_counted > 0) {
                                DAT_000723c8 = 1;
                            }
                            if (entry->in_group) {
                                entry->turns_counted = 0;
                            } else {
                                entry->turns_counted = 0;
                            }
                            if (!entry->in_group || entry->part == 0) {
                                number_box_count++;
                            }
                        } else {
                            if (!entry->taken_over) {
                                if (DAT_00073a48 == 2) {
                                    DAT_000723c8 = 1;
                                    entry->taken_over = 1;
                                } else {
                                    if (entry->side != 2
                                            || current_entry->side != 1) {
                                        entry->taken_over = 1;
                                    }
                                    if (current_entry->side != 0
                                            || entry->side != 2) {
                                        DAT_000723c8 = 1;
                                    }
                                }
                                if (entry->in_group) {
                                    entry->taken_over = 1;
                                    entry[1].taken_over = 1;
                                    entry[2].taken_over = 1;
                                    entry[3].taken_over = 1;
                                }
                            }
                            if (DAT_00073a48 == 2 || current_entry->side != 0
                                    || entry->side != 2) {
                                if (!entry->in_group || entry->part == 0) {
                                    if (number_box_count < BOX_COUNT) {
                                        DAT_0008123c[number_box_count] = entry;
                                    }
                                    number_box_count++;
                                }
                            }
                            if (entry->in_group) {
                                entry->turns_counted = 0;
                            } else {
                                entry->turns_counted = 0;
                            }
                        }
                        if (entry->in_group) {
                            entry += GROUP_SIZE;
                            i += GROUP_SIZE;
                        }
                    }
                }
            }
        }
    }
}
