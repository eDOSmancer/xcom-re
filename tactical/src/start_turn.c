#include "game.h"

#define MENU_COLOUR 16 /* colour of the texts of the message */

/*
 * @000297b0: change of turn. Unless reselecting is set, the side that
 * moves (active_side) is switched, the marks are cleared and every entry
 * of the new side is refreshed: a unit that has to rest pays its time units
 * (a message waits for a click when a unit is too tired), then gets new
 * values from its items and is selected; the counters of the panel follow.
 */
void start_turn(void)
{
    short colour = MENU_COLOUR;
    short clicked = 0;
    short i;
    short sum;
    struct battle_unit *unit;
    short k;
    short percent;
    short limit;
    struct entry14 *entry;
    struct key_slot *slot;

    no_op(16);
    if (reselecting == 0) {
        process_key_slots();
        tally_battle_result();
        if (active_side == 0) {
            active_side = 1;
            move_speed = alien_move_speed;
        } else {
            active_side = 0;
            move_speed = xcom_move_speed;
        }
        replace_walls_by_alt_record();
        if (active_side == 0) {
            burn_cell_marks();
            spread_marks();
            spread_marks_to_neighbours();
            apply_mark_damage_to_units();
            step_cell_marks();
        }
        for (i = 0, slot = key_slots; i < 170; i++, slot++) {
            if (active_side == 0) {
                slot->is_marked = 0;
            } else {
                slot->is_flagged = 0;
            }
        }
        for (i = 0, entry = entries; i < 80; i++, entry++) {
            entry->taken_over = 0;
        }
        expire_key_slots();
        for (i = 0, entry = entries; i < 80; i++, entry++) {
            unit = entry->source;
            unit->bit_3 = 0;
            unit->is_marked = 0;
            if (entry->is_active && entry->side == active_side
                && entry->bit_6) {
                entry->bit_6 = 0;
                if (active_side != 0) {
                    entry->side = 0;
                } else {
                    entry->side = 1;
                }
            }
            if (entry->is_active && entry->side == active_side
                && (!entry->in_group || entry->part == 0)) {
                sum = 0;
                for (k = 0; k < 6; k++) {
                    sum += unit->wounds[k];
                }
                if (sum >= unit->health) {
                    turn_entry_into_slots(i);
                    if (entry->side == 0) {
                        draw_nested_frame(48, 30, 88, 260, 1);
                        text_centre_x = 160;
                        draw_text(&unit->name[1], colour, 64, 80, 0);
                        text_centre_x = 160;
                        text_wrap_width = 240;
                        draw_text(game_text[109], colour, 80, 80, 0);
                        draw_button(112, 100, 18, 120, colour,
                                     game_text[77]);
                        copy_to_screen(1);
                        wait_for_flag();
                        while (clicked == 0) {
                            clicked = click_box_under_mouse();
                        }
                    }
                } else {
                    unit->health -= sum;
                }
                if (unit->stun >= unit->health) {
                    drop_entry_as_item(i);
                }
            }
            if (entry->is_active && entry->side == active_side) {
                if (!entry->in_group || entry->part == 0) {
                    if (unit->stun != 0) {
                        unit->stun--;
                    }
                    sum = unit->wounds[4] + unit->wounds[5];
                    percent = 100 - sum * 10;
                    sum = sum_carried_weight(i);
                    limit = unit->load_limit;
                    if (sum > limit) {
                        percent = limit * percent / sum;
                    }
                    unit->time_units = percent * unit->max_time_units / 100;
                    sum = unit->wounds[3];
                    percent = 100 - sum * 10;
                    unit->energy += percent * unit->energy_regen / 100;
                    if (unit->energy > unit->max_energy) {
                        unit->energy = unit->max_energy;
                    }
                    set_current_entry(i);
                    refresh_unit_view();
                    current_unit->walk_phase = 0;
                }
                if (DAT_00073a48 == 2 || active_side == 0) {
                    entry->taken_over = 1;
                }
                if (entry->turns_counted != 0xff) {
                    entry->turns_counted++;
                }
            }
        }
        if (active_side == 0) {
            turn_number++;
        }
        turn_count++;
        fill_byte_plane();
        if (turn_number > 0) {
            draw_info_panel();
        }
        if (active_side == 1 && DAT_00073a48 == 1) {
            screen_mode = 0x11;
        } else {
            screen_mode = 0x10;
        }
        mouse_check_due = 0;
        moving_side = active_side;
    }
    no_op(17);
}
