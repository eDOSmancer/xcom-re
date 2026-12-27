#include "game.h"

#define ENTRY_COUNT 80

/*
 * @000358f0: the unit current_unit uses the action action_index on the cell
 * (target_cell_y, target_cell_x). The entry on that cell, on the level of the
 * cursor and not of the current mode, that can be seen from the unit
 * (test_line_between_entries) is the target: the panel is shown, the cost is
 * taken from the unit's time_units and, when a roll of 100 is not above the
 * chance of the action, the hit is recorded in attack_damage/18/1a and
 * cursor_entry and the unit turns towards the target (apply_damage gets a
 * code of the four directions). step_result is 1 when the unit cannot pay.
 */
void use_action_on_target(void)
{
    short i;
    short direction;
    short turn;
    struct entry14 *entry = entries;

    get_facing_neighbour();
    offset_direction(current_y, current_x, target_cell_y, target_cell_x);
    if (current_unit->time_units < action_table[action_index][1]) {
        step_result = 1;
    } else {
        for (i = 0; i < ENTRY_COUNT; i++, entry++) {
            if (entry->is_active
                    && entry->y == target_cell_y
                    && entry->x == target_cell_x
                    && entry->level == current_entry->level
                    && entry->side != active_side
                    && test_line_between_entries(entry) != 0) {
                play_sound(26, 63, 160);
                target_y = target_cell_y;
                target_x = target_cell_x;
                target_z = current_entry->level;
                unpack_picture(icons_picture, screen);
                draw_small_number(layer_view_mode, 15, screen + 0xbc68);
                darken_mode_block();
                for (hit_anim_left = 4; hit_anim_left > 0; hit_anim_left--) {
                    draw_view_window();
                    if (hit_anim_left == 4) {
                        copy_to_screen(1);
                    } else {
                        copy_screen_range(1, screen, screen + 0xb400);
                    }
                }
                draw_view_window();
                copy_screen_range(1, screen, screen + 0xb400);
                current_unit->time_units -= action_table[action_index][1];
                if (action_table[action_index][0] >= random_upto(100)) {
                    attack_damage = action_table[action_index][2];
                    attack_table_kind = action_table[action_index][3];
                    cursor_entry = entry;
                    marked_index = i;
                    direction = entry->source->facing
                            - current_unit->facing;
                    if (direction < 0) {
                        direction += 8;
                    }
                    direction = direction / 2;
                    if (direction == 0) {
                        turn = 3;
                    }
                    if (direction == 1) {
                        turn = 2;
                    }
                    if (direction == 2) {
                        turn = 0;
                    }
                    if (direction == 3) {
                        turn = 1;
                    }
                    apply_damage(turn, 1);
                }
                refresh_unit_view();
                draw_view_window();
                copy_screen_range(1, screen, screen + 0xb400);
                break;
            }
        }
    }
    screen_mode = 1;
}
