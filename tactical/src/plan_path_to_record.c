#include "game.h"

#define PATH_MAX_STEPS 8
#define SCORE_START 100
#define SCORE_PER_STEP 10

/*
 * @0001a880: plan a walk of the entry with index who toward the record
 * with index goal of route_records. The record nearest to the origin that
 * the origin can reach is found first; find_route then gives a chain of
 * records from it (record_index on), and the chain is followed until the
 * entry itself can reach the next record. The cells are written as screen
 * positions (x * 16 + 8, y * 16 + 8, level * 24 + 8) to the path that
 * starts at path_records[3] and counted in path_step_count. Returns 100 minus
 * 10 per cell, or 0 when there is no path, it is longer than 8 cells or
 * the entry's own cell fails probe_cursor_records.
 */
short plan_path_to_record(short goal, short who)
{
        short result;
    short best_distance;
    short ok;
    short i;
    short distance;
    short found;
        short *out;
    struct entry14 *entry;
    short *step;
    unsigned char *record;
    unsigned char flags;

    result = 0;
    best_distance = SCORE_START;
    found = -1;
    record = route_records;
    for (i = 0; i < route_count; i++, record += 24) {
        distance = setup_line_and_sum(current_y, current_x,
                                      record[0], record[1]);
        if (distance < best_distance) {
            setup_line(current_x, current_y, record[1], record[0]);
            setup_ramp(current_x, current_y, current_z,
                       record[1], record[0], record[2]);
            if (walk_to_target(current_x, current_y, current_z,
                             record[1], record[0], record[2], 20) != 0) {
                found = i;
                best_distance = distance;
            }
        }
    }
    if (found != -1) {
        flags = 0;
        if (current_unit->bit_1) {
            flags = 1;
        }
        if (!current_entry->in_group) {
            flags += 2;
        }
        if (current_unit->move_mode == 2) {
            flags += 4;
        }
        path_step_count = 0;
        entry = &entries[who];
        out = &path_records[3];
        if (found != goal) {
            ok = find_route(found, goal, flags, 0);
            if (ok != 0) {
                record = &route_records[record_index[1] * 24];
                setup_line(current_x, current_y, record[1],
                             record[0]);
                setup_ramp(current_x, current_y, current_z,
                           record[1], record[0], record[2]);
                if (walk_to_target(current_x, current_y, current_z,
                                 record[1], record[0], record[2],
                                 20) != 0) {
                    step = &record_index[1];
                } else {
                    step = &record_index[0];
                }
                do {
                    record = &route_records[*step * 24];
                    *out++ = record[1] * 16 + 8;
                    *out++ = record[0] * 16 + 8;
                    *out++ = record[2] * 24 + 8;
                    path_step_count++;
                    if (*step == goal) {
                        break;
                    }
                    step++;
                    setup_line(entry->x, entry->y,
                                 record[1], record[0]);
                    setup_ramp(entry->x, entry->y,
                               entry->level, record[1], record[0],
                               record[2]);
                } while (walk_to_target(entry->x, entry->y,
                                      entry->level, record[1],
                                      record[0], record[2], 20) == 0
                         && path_step_count < PATH_MAX_STEPS);
            }
        } else {
            record = &route_records[goal * 24];
            *out++ = record[1] * 16 + 8;
            *out++ = record[0] * 16 + 8;
            *out++ = record[2] * 24 + 8;
            path_step_count = 1;
            ok = 1;
        }
        if (ok != 0) {
            if (entry->y != record[0] || entry->x != record[1]
                    || entry->level != record[2]) {
                *out++ = entry->x * 16 + 8;
                *out++ = entry->y * 16 + 8;
                *out++ = entry->level * 24 + 8;
                path_step_count++;
            }
            if (path_step_count > PATH_MAX_STEPS) {
            result = 0;
            } else {
                result = SCORE_START - path_step_count * SCORE_PER_STEP;
                if (probe_cursor_records(entry->x, entry->y,
                                 entry->level) == 0) {
                result = 0;
                }
            }
        }
    }
    return result;
}
