#include "game.h"

#define PERCENT 100
#define TILE_SIZE 16
#define LEVEL_HEIGHT 24

/*
 * @0001a070: the linked-slot sister of 000197a0. Take the key slot found by
 * find_key_slot_with_field_33 and the slot linked to it, look for the place
 * the unit has to go to (the entry in nearest_entry, or else the one from
 * choose_entry_to_approach), and roll the dice against a chance built from
 * weigh_entries_in_range, rate_key_slots and the unit's health. On success
 * the unit turns toward the place, pays a share of its time units, the
 * linked slot is freed and run_frames_until_action runs with the item's
 * range.
 */
void try_linked_slot_action(void)
{
    short chance;
    struct key_slot *linked;
    short cost;
    short range;
    short row;
    struct battle_unit *unit;
    short value;
    struct key_slot *slot;
    short link;
    struct battle_item_kind *kind;
    short col;
    struct entry14 *target;
    short level;
    short index;
    short number;

    col = -1;
    index = find_key_slot_with_field_33();
    if (index == -1) {
        return;
    }
    link = find_linked_slot(index);
    if (link == -1) {
        return;
    }
    slot = &key_slots[index];
    linked = &key_slots[link];
    kind = &item_kinds[linked->kind];
    range = kind->damage;
    cost = kind->snap_cost * current_unit->max_time_units / PERCENT;
    if (slot->hand != 0) {
        cost += 3;
    }
    if (linked->key == -1) {
        cost += 15;
    }
    if (current_unit->time_units < cost + reserve_time_units) {
        return;
    }
    set_screen_position(current_entry);
    path_records[0] = start_x;
    path_records[1] = start_y;
    path_records[2] = start_z;
    path_step_count = 0;
    target = nearest_entry;
    if (target != NULL) {
        row = target->y;
        level = target->level;
        col = target->x;
        path_records[3] = col * TILE_SIZE + 8;
        path_records[4] = row * TILE_SIZE + 8;
        path_records[5] = level * LEVEL_HEIGHT;
        unit = target->source;
        path_records[5] += unit->height;
        if (unit->is_kneeling) {
            path_records[5] -= unit->kneel_height;
        } else {
            path_records[5] -= unit->stand_height;
        }
        path_records[5] += 25;
        path_records[5] -= unit->base_height;
        path_step_count = 1;
        if (probe_cursor_records(col, row, level) == 0) {
            col = -1;
        }
    } else {
        number = choose_entry_to_approach();
        if (number != -1) {
            target = &entries[number];
            col = target->x;
            row = target->y;
            level = target->level;
        }
    }
    if (col == -1) {
        return;
    }
    chance = value = weigh_entries_in_range(row, col, level, range) * 10;
    if (value <= 0) {
        return;
    }
    value = rate_key_slots();
    if (value == -1 || index == value) {
        chance += 35;
    }
    if (current_unit->health < current_unit->max_health * 2 / 3) {
        chance += 25;
    }
    if (random_upto(100) >= chance) {
        return;
    }
    if (slot->hand != 0) {
        mark_slot_for_current_entry(index);
    }
    if (linked->key == -1) {
        give_key_slot(index);
    }
    turn_unit_toward(current_entry,
                     offset_direction(current_y, current_x, row, col));
    if (step_result != 0) {
        return;
    }
    if (linked->key == -1) {
        return;
    }
    if (current_entry->taken_over) {
        set_origin(current_y, current_x, current_z);
        DAT_00073a56 = 1;
    } else {
        set_origin(row, col, level);
        DAT_00073a56 = 0;
    }
    current_unit->time_units -= kind->snap_cost * current_unit->max_time_units
                              / PERCENT;
    linked->kind = -1;
    mark_set_index = shot_params[slot->kind][0];
    shot_sound = shot_params[slot->kind][1];
    impact_sound = shot_params[slot->kind][2];
    run_frames_until_action(range);
}
