#include "game.h"

/*
 * @000197a0: try to use the key slot of the current entry: find where the
 * unit would have to go (the entry in nearest_entry, or else the place that
 * pick_scored_record gives for the item), run the path check there, and roll
 * the dice against a chance built from weigh_entries_in_range, the unit's
 * remaining time units and its health. On success the slot is marked, the
 * unit pays a quarter of max_time_units, turns toward the place and
 * use_key_slot_item runs. `value` is a scratch variable for several results.
 * The path state of ramp_direction .. major_is_longer is restored afterwards.
 */
void try_key_slot_action(void)
{
    short row;
    short col;
    short saved_cc;
    short level;
    short range;
    short saved_ca;
    short chance;
    int  rec;
    struct battle_item_kind *kind;
    short saved_ce;
    struct key_slot *slot;
    short value;
    short index;
    unsigned char *pos;
    int number;

    col = -1;
    index = find_current_key_slot();
    if (index == -1) {
        return;
    }
    slot = &key_slots[index];
    number = slot->kind;
    kind = &item_kinds[number];
    range = kind->damage;
    if (current_unit->time_units
        < reserve_time_units + current_unit->max_time_units / 2) {
        return;
    }
    if (nearest_entry != NULL) {
        col = nearest_entry->x;
        row = nearest_entry->y;
        level = nearest_entry->level;
    } else {
        rec = pick_scored_record(range);
        if (rec != -1) {
            pos = &route_records[rec * 24];
            col = pos[1];
            row = pos[0];
            level = pos[2];
        }
    }
    if (col == -1) {
        return;
    }
    show_unit_marks = 1;
    set_screen_position(current_entry);
    unit_load_limit = current_unit->load_limit;
    ramp_rate = kind->weight;
    value = set_second_point_and_run(row, col, level);
    show_unit_marks = 0;
    if (value == 0) {
        return;
    }
    saved_cc = level_direction;
    saved_ca = ramp_direction;
    saved_ce = major_is_longer;
    chance = value = weigh_entries_in_range(row, col, level, range) * 10;
    if (value <= 0) {
        return;
    }
    value = rate_key_slots();
    if (value == -1) {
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
    slot->rounds_or_fuse = turn_count;
    current_unit->time_units -= current_unit->max_time_units / 4;
    turn_unit_toward(current_entry,
                     offset_direction(current_y, current_x, row, col));
    if (step_result != 0) {
        return;
    }
    if (current_entry->taken_over) {
        set_origin(current_y, current_x, current_z);
        DAT_00073a56 = 1;
    } else {
        set_origin(row, col, level);
        DAT_00073a56 = 0;
    }
    level_direction = saved_cc;
    ramp_direction = saved_ca;
    major_is_longer = saved_ce;
    ramp_count_max = ramp_full;
    ramp_count_min = ramp_value;
    ramp_countdown = ramp_error;
    use_key_slot_item(index);
}
