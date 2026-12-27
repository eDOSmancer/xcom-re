#include "game.h"

#define NO_RECORD 0xff     /* route_index of the unit: nothing chosen */
#define MAX_TRIES 3
#define PATH_DONE 5        /* walk_result when there is nowhere to go */
#define SPAWN_NEEDS_MODE_2 0x10
#define ROUTE_POINTS ((struct spawn_point *)route_records)

/*
 * @00016070: walk the current unit along the route from its record
 * (route_pos) to the one that it has chosen (route_index), one record after the
 * other, and choose a new one when it arrives. When there is no route, up to
 * three other records are tried. `strict` is handed on to find_route, and
 * is dropped at random between the tries. walk_result ends the walk; it
 * becomes 5 when the unit has nowhere to go.
 */
void walk_unit_route(short strict)
{
    unsigned char mode;     /* bits: what the unit may pass */
    short tries;
    short target;
    short length;
    short i;
    short record;
    short y;
    short x;
    short level;

    mode = 0;
    if (current_unit->bit_1 != 0) {
        mode = 1;
    }
    if (current_entry->in_group == 0) {
        mode += 2;
    }
    if (current_unit->move_mode == 2) {
        mode += 4;
    }
    if (current_unit->route_index != NO_RECORD) {
        walk_result = 0;
         while (walk_result == 0) {
            target = current_unit->route_index;
            length = find_route(current_unit->route_pos, target, mode, strict);
            if (length == 0) {
                strict = length = 0;
                current_unit->route_index = pick_unit_record(current_index);
                tries = 0;
                while (length == 0 && tries < MAX_TRIES) {
                    if (strict != 0
                            && random_upto(3) <= current_unit->aggression) {
                        strict = 0;
                    }
                    target = current_unit->route_index;
                    length = find_route(current_unit->route_pos, target, mode,
                            strict);
                    if (length == 0) {
                        if (active_side == 1) {
                            ROUTE_POINTS[target].flags_13
                                    = ROUTE_POINTS[target].flags_13
                                        | SPAWN_NEEDS_MODE_2;
                        }
                        current_unit->route_index = candidate_list[
                            random_upto(candidate_count - 1)];
                        if (current_unit->route_index == NO_RECORD) {
                            break;
                        }
                    }
                    tries++;
                }
            }
            i = 1;
            if (length == 0) {
                walk_result = PATH_DONE;
                return;
            }
            while (walk_result == 0 && current_unit->route_pos != target) {
                record = record_index[i];
                y = ROUTE_POINTS[record].y;
                x = ROUTE_POINTS[record].x;
                level = ROUTE_POINTS[record].level;
                walk_unit_path(y, x, level);
                i++;
                if (walk_result == 0) {
                    current_unit->route_pos = record;
                }
            }
            if (current_unit->route_pos == target) {
                if (active_side == 1) {
                    ROUTE_POINTS[target].flags_13
                            = ROUTE_POINTS[target].flags_13
                                | SPAWN_NEEDS_MODE_2;
                }
                if (mission_state.mission_mode == 2
                        && ROUTE_POINTS[target].field_16 != 0) {
                    return;
                }
                current_unit->route_index = pick_unit_record(current_index);
            }
        }
        return;
    }
    walk_result = PATH_DONE;
}
