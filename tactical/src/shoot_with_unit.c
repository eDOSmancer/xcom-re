#include "game.h"

/*
 * @00038650: one unit's turn of wild shots. The unit panel is drawn when the
 * mode allows it. If the unit can attack, the cost (step_cost) and the hit
 * chance (shot_accuracy) come from the weapon kind; then up to ten shots go to
 * the nearest visible entry, or to a random place near the origin, while time
 * units last. The view is redrawn at the end and the screen waits for the
 * mouse or a count of 400000. Inferred from the bytes: unit, z and number are
 * used twice, unit later as the row of the target, z first as the "weapon is
 * in the right hand" flag, number first as the weapon kind and later as the
 * wait count.
 */
void shoot_with_unit(short unit)
{
    int number;
    short z;
    unsigned char dir;
    struct battle_item_kind *weapon;
    short y;
    short value;
    short shots;

    z = 0;
    if (DAT_00073a46 == 0 || current_entry->taken_over) {
        draw_unit_panel(unit);
    }
    if (can_unit_attack(unit) != 0) {
        load_attack_data(unit);
        weapon = &item_kinds[*attack_kind_ptr];
        step_cost = weapon->auto_cost * current_unit->max_time_units / 100;
        number = *attack_kind_ptr;
        if (current_unit->right_hand == number) {
            z = 1;
        }
        if (weapon->auto_cost != 0) {
            step_cost =
            weapon->auto_cost * current_unit->max_time_units / 100;
            value = (short)weapon->auto_accuracy;
        } else {
            step_cost =
            weapon->snap_cost * current_unit->max_time_units / 100;
            value = weapon->snap_accuracy;
        }
        shot_accuracy =
        value * unit_accuracy(current_unit, weapon, z) / 200;
        shots = 0;
        if (DAT_00073a46 != 0 && current_entry->taken_over == 0) {
            view_y = grid_height;
            view_x = grid_width;
        }
        step_result = 0;
        while (step_result == 0 && shots < 10) {
            shots++;
            if (current_unit->time_units < step_cost) {
                break;
            }
            if (find_nearest_visible_entry() != 0) {
                unit = nearest_y;
                y = nearest_x;
                z = nearest_level;
            } else {
                unit = random_upto(13) + current_y;
                y = random_upto(13) + current_x;
                z = current_z;
            }
            dir = offset_direction(current_y, current_x, unit, y);
            turn_unit_toward(current_entry, dir);
            if (step_result != 0) {
                continue;
            }
            set_screen_position(current_entry);
            value = probe_entry_at_cell(unit, y, z);
            if (value == 0) {
                continue;
            }
            if (current_unit->health != 0) {
                fire_unit_shot();
            }
            current_unit->time_units -= step_cost;
            if (weapon->auto_cost == 0) {
                continue;
            }
            if (current_unit->health != 0) {
                fire_unit_shot();
            }
            if (current_unit->health != 0) {
                fire_unit_shot();
            }
        }
        step_result = 0;
    }
    current_unit->time_units = 0;
    current_unit->morale_state = 0;
    set_origin(current_y, current_x, current_z);
    draw_view_window();
    unpack_picture(icons_picture, screen);
    if (DAT_00073a46 == 0) {
        draw_small_number(layer_view_mode, 15, screen + 0xbc68);
        darken_mode_block();
        draw_unit_bars();
        copy_to_screen(1);
    }
    if (DAT_00073a46 == 0) {
        number = 400000;
        while (mouse_button == 0 && number != 0) {
            number--;
        }
        wait_and_set_counters();
    }
}
