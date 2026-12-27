#include "game.h"

/*
 * @0001dba0: start of a turn for side 1: flag the entries of the table
 * at entries, then run the end-of-turn pass for side 2 (active_side
 * is 2 while it runs): every entry of side 2 that is on gets its turns_counted
 * counter advanced and its unit's points restored, and is shown.
 */
void run_side_two_turn(void)
{
    short i;
    short k;
    short total;
    short pct;
    int sum;
    struct battle_unit *unit;
    struct entry14 *entry;

    for (i = 0, entry = entries; i < 80; i++, entry++) {
        if (entry->side != 0) {
            entry->taken_over = 0;
        }
        if (DAT_00071c4c != 0) {
            entry->taken_over = 1;
        }
    }
    for (i = 0, entry = entries; i < 80; i++, entry++) {
        if (entry->side == 0 && entry->is_active) {
            set_current_entry(i);
            refresh_unit_view();
        }
    }
    active_side = 2;
    expire_key_slots();
    for (entry = entries, i = 0; i < 80; i++, entry++) {
        if (entry->side == 2 && entry->is_active) {
            if (entry->turns_counted != 255) {
                entry->turns_counted++;
            }
            unit = entry->source;
            total = 0;
            for (k = 0; k < 6; k++) {
                total += unit->wounds[k];
            }
            if (total >= unit->health) {
                turn_entry_into_slots(i);
            } else {
                unit->health -= total;
            }
            if (unit->stun >= unit->health) {
                drop_entry_as_item(i);
            }
            if (unit->stun != 0) {
                unit->stun--;
            }
            sum = unit->wounds[4] + unit->wounds[5];
            pct = 100 - sum * 10;
            unit->time_units = pct * unit->max_time_units / 100;
            sum = unit->wounds[3];
            pct = 100 - sum * 10;
            unit->energy += pct * unit->energy_regen / 100;
            if (unit->energy > unit->max_energy) {
                unit->energy = unit->max_energy;
            }
            unit->walk_phase = 0;
            set_current_entry(i);
            refresh_unit_view();
        }
    }
    for (i = 0, entry = entries; i < 80; i++, entry++) {
        if (entry->side == 2 && entry->is_active) {
            set_current_entry(i);
            refresh_unit_view();
            take_move_turn();
        }
    }
    active_side = 1;
}
