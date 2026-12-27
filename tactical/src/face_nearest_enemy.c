#include <stdlib.h>
#include "game.h"

#define MAX_CHAIN 21     /* entries of record_index */
#define LOS_RANGE 20     /* last argument of the line-of-sight test */

/*
 * Leaves no code, but the original starts a new block of instructions where
 * it is called. Inferred: a debugging aid that was empty in the shipped game,
 * like do_nothing.
 */
static void debug_hook(void)
{
}


/*
 * @0001dfc0: choose a cell to walk to for the unit current_unit. The entry
 * of entries that is visible (bit_1, no other flag), not above the
 * unit's memory_turns and nearest to the origin (distance plus 3 per level) is
 * taken. When the origin sees it, its own cell is the target. Otherwise the
 * chain of records from find_route is followed up to the first record the
 * origin sees, and the cells of the path path_steps (3 bytes each) from
 * the last record up to the first one that is not seen; the last seen one is
 * the target. The result of offset_direction for the target is stored in the
 * unit's facing. face_search_active is set while this runs.
 */
void face_nearest_enemy(void)
{
    unsigned char *record;
    unsigned char *cell;
    short i;
    struct entry14 *entry;
    short best;
    short best_index;
    short distance;
    struct battle_unit *unit;
    short saved_entry;
    short origin_node;
    short entry_node;
    short node;
    short seen;
    unsigned char flags;
    short x;
    short y;
    short z;
    short target_x;
    short target_y;
    unsigned char *spot;
    short result;

    best = 255;
    best_index = -1;
    entry = entries;
    debug_hook();
    face_search_active = 1;
    for (i = 0; i < 80; i++, entry++) {
        if (entry->is_active && entry->side == 0
                && current_unit->memory_turns >= entry->turns_counted) {
            distance = setup_line_and_sum(current_x, current_y,
                    entry->x, entry->y);
            distance = abs(current_z - entry->level) * 3 + distance;
            if (distance < best) {
                best = distance;
                best_index = i;
            }
        }
    }
    if (best_index != -1) {
        result = current_index;
        saved_entry = result;
        entry = &entries[best_index];
        setup_line(current_x, current_y, entry->x,
                entry->y);
        setup_ramp(current_x, current_y, current_z,
                entry->x, entry->y, entry->level);
        if (walk_to_target(current_x, current_y, current_z,
                entry->x, entry->y, entry->level,
                LOS_RANGE) != 0) {
            current_unit->facing = offset_direction(current_y,
                    current_x, entry->y, entry->x);
        } else {
            unit = entry->source;
            origin_node = find_route_point_near(current_y, current_x,
                    current_z);
            set_current_entry(best_index);
            entry_node = find_route_point_near(entry->y, entry->x,
                    entry->level);
            set_current_entry(saved_entry);
            if (origin_node != -1 && entry_node != -1) {
                flags = 0;
                if (unit->bit_1) {
                    flags = 1;
                }
                if (!entry->in_group) {
                    flags += 2;
                }
                if (unit->move_mode == 2) {
                    flags += 4;
                }
                if (find_route(entry_node, origin_node, flags, 0) != 0) {
                    i = 0;
                    do {
                        node = record_index[i];
                        spot = &route_records[node * 24];
                        record = spot;
                        setup_line(current_x, current_y,
                                record[1], record[0]);
                        setup_ramp(current_x, current_y, current_z,
                                record[1], record[0], record[2]);
                        seen = walk_to_target(current_x, current_y,
                                current_z, record[1], record[0],
                                record[2], LOS_RANGE);
                        if (seen != 0 || node == origin_node) {
                            break;
                        }
                        i++;
                    } while (node != origin_node && i < MAX_CHAIN);
                    if (i == 0) {
                        i = 1;
                    }
                    node = record_index[i - 1];
                    if (find_path(route_records[node * 24],
                            route_records[node * 24 + 1],
                            route_records[node * 24 + 2]) != 0) {
                        cell = &path_steps;
                        do {
                            x = cell[0];
                            y = cell[1];
                            z = cell[2];
                            setup_line(current_x, current_y, y, x);
                            setup_ramp(current_x, current_y,
                                    current_z, y, x, z);
                            seen = walk_to_target(current_x, current_y,
                                    current_z, y, x, z, LOS_RANGE);
                            if (seen != 0) {
                                target_x = x;
                                target_y = y;
                            }
                            cell += 6;
                        } while (seen != 0);
                        current_unit->facing = offset_direction(current_y,
                                current_x, target_x, target_y);
                    }
                }
            }
        }
    }
    face_search_active = 0;
}
