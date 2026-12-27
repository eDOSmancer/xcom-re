#include "game.h"

/*
 * @00037c10: store the active unit's psi_skill times its psi_strength, divided
 * by 50, in aim_skill. Returns 1 when psi_skill is not zero, else 0.
 */
unsigned char store_scaled_field(void)
{
    unsigned char active;

    active = 0;
    if (current_unit->psi_skill != 0) {
        active = 1;
    }
    aim_skill = current_unit->psi_strength * current_unit->psi_skill / 50;
    return active;
}


/*
 * @00037c50: a unit tries to hit the entry found in the search cell:
 * hits when a random value plus its scaled skill beats a threshold.
 */
void attack_found_entry(void)
{
    struct entry14 *entry;
    short hit;
    short dist;
    int roll;
    short limit;
    int wait;
    struct battle_unit *unit;

    cursor_kind = 1;
    if (left_clicks_taken != 0
        && find_entry_at(view_y + mouse_cell_dy,
                         view_x + mouse_cell_dx, view_z) != 0
        && found_entry->side != active_side
        && !found_entry->bit_6) {
        if (current_unit->time_units >= 25) {
            play_sound(27, 63, 160);
            target_y = view_y + mouse_cell_dy;
            target_x = view_x + mouse_cell_dx;
            target_z = view_z;
            entry = found_entry;
            hide_cursor();
            mouse_on_map = 0;
            hit_anim_left = 4;
            do {
                draw_view_window();
                copy_screen_range(1, screen, screen + 0xb400);
                hit_anim_left--;
            } while (hit_anim_left > 0);
            draw_view_window();
            copy_screen_range(1, screen, screen + 0xb400);
            redraw_mouse_cursor();
            mouse_on_map = 1;
            unpack_picture(icons_picture, screen);
            current_unit->time_units -= 25;
            store_scaled_field();
            dist = setup_line_and_sum(current_x, current_y,
                                      entry->x, entry->y);
            roll = random_upto(55);
            hit = aim_skill + roll - dist / 2;
            limit = entry->source->psi_strength + 30;
            if (entry->source->psi_skill >= 5) {
                limit += entry->source->psi_skill / 5;
            }
            current_unit->psi_xp++;
            if (hit > limit) {
                unit = entry->source;
                entry->side = active_side;
                entry->bit_6 = 1;
                unit->time_units = unit->max_time_units;
                unit->energy += unit->energy_regen;
                if (unit->energy > unit->max_energy) {
                    unit->energy = unit->max_energy;
                }
                current_unit->psi_xp += 2;
                wait_and_set_counters();
                draw_nested_frame(12, 30, 120, 260, 0);
                text_centre_x = 160;
                text_wrap_width = 200;
                draw_text(game_text[62], 1, 70, 60, 0);
                copy_screen_range(1, screen, screen + 0xb400);
                wait = 150;
                while (mouse_button == 0 && wait != 0) {
                    wait--;
                    call_with_low_word(1);
                }
                wait_and_set_counters();
            }
        } else {
            step_result = 1;
        }
    }
    if (right_clicks_taken != 0) {
        screen_mode = 1;
        cursor_kind = 0;
    } else if (screen_mode != 1) {
        draw_unit_bars();
    }
}


/*
 * @00037fa0: a unit shoots at the entry found in the search cell and,
 * when the roll beats the threshold, the target loses its state points.
 */
void shoot_found_entry(void)
{
    int roll;
    struct entry14 *entry;
    struct battle_unit *unit;
    short hit;
    short dist;
    short limit;

    cursor_kind = 1;
    if (left_clicks_taken != 0
        && find_entry_at(view_y + mouse_cell_dy,
                         view_x + mouse_cell_dx, view_z) != 0
        && found_entry->side != active_side
        && !found_entry->bit_6) {
        if (current_unit->time_units >= 25) {
            play_sound(27, 63, 160);
            target_y = view_y + mouse_cell_dy;
            target_x = view_x + mouse_cell_dx;
            target_z = view_z;
            entry = found_entry;
            hide_cursor();
            mouse_on_map = 0;
            hit_anim_left = 4;
            do {
                draw_view_window();
                copy_screen_range(1, screen, screen + 0xb400);
                hit_anim_left--;
            } while (hit_anim_left > 0);
            draw_view_window();
            copy_screen_range(1, screen, screen + 0xb400);
            redraw_mouse_cursor();
            mouse_on_map = 1;
            unpack_picture(icons_picture, screen);
            current_unit->time_units -= 25;
            store_scaled_field();
            dist = setup_line_and_sum(current_x, current_y,
                                      entry->x, entry->y);
            roll = random_upto(55);
            hit = aim_skill + roll - dist / 2;
            unit = entry->source;
            limit = unit->psi_strength + 10;
            if (unit->psi_skill >= 5) {
                limit += unit->psi_skill / 5;
            }
            current_unit->psi_xp++;
            if (hit > limit) {

                if (unit->morale_loss_rate * 10 > unit->morale) {
                    unit->morale = 0;
                } else {
                    unit->morale -= unit->morale_loss_rate * 10;
                }
                roll_unit_state(entry);
                current_unit->psi_xp += 2;
            }
        } else {
            step_result = 1;
        }
    }
    if (right_clicks_taken != 0) {
        screen_mode = 1;
        cursor_kind = 0;
    } else if (screen_mode != 1) {
        draw_unit_bars();
    }
}
