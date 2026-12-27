#include "game.h"

#define ACTION_COST 1 /* column of action_table: time units of the action */
#define NO_TARGET 0xff

/*
 * @00025330: carry out the chosen action of the key slot at the target
 * cell (throw or use): pay the time units, turn the unit, run the action
 * (the picture icons_picture of the panel is drawn around it), then put the
 * slot on the cell, note its ground level and redraw the screen. Nothing
 * is done when a click is waiting (right_clicks_taken) or the unit has not
 * enough time units (result code 1).
 */
void use_item_at_target(void)
{
    short saved_y;
    unsigned char *row;
    short saved_z;
    short saved_x;
    short turned;
    short kind;

    DAT_000922f0 = 0;
    DAT_000922ee = 0;
    if (right_clicks_taken != 0) {
        screen_mode = 1;
        cursor_kind = 0;
    } else if (left_clicks_taken != 0 && mouse_on_map != 0) {
        if (current_unit->time_units
                < action_table[action_index][ACTION_COST]) {
            step_result = 1;
            draw_unit_bars();
            return;
        }
        turned = turn_entry_towards_point();
        if (current_unit->time_units
                < action_table[action_index][ACTION_COST]) {
            step_result = 1;
        }
        if (turned != 0 && step_result == 0) {
            show_unit_marks = 1;
            set_screen_position(current_entry);
            unit_load_limit = current_unit->load_limit;
            ramp_rate = item_kinds[current_key_slot->kind].weight;
            if (set_second_point_and_run(view_y + mouse_cell_dy,
                                         view_x + mouse_cell_dx,
                                         view_z) != 0) {
                current_unit->time_units -=
                    action_table[action_index][ACTION_COST];
                unpack_picture(icons_picture, screen);
                draw_small_number(layer_view_mode, 15, screen + 0xbc68);
                darken_mode_block();
                draw_small_number(layer_view_mode, 15, screen + 0xbc68);
                darken_mode_block();
                shot_countdown = fire_speed;
                kind = item_kinds[current_key_slot->kind].floorob_index;
                floorob_picture = floorob_pictures + floorob_table[kind];
                saved_y = view_y;
                saved_x = view_x;
                saved_z = view_z;
                ramp_step = 0;
                mouse_on_map = 0;
                draw_view_window();
                DAT_00073a1c = 1;
                DAT_00073a56 = 1;
                shot_accuracy = action_table[action_index][0];
                scatter_end_point();
                attack_damage = action_table[action_index][2];
                attack_table_kind = action_table[action_index][3];
                shot_sound = 0x31;
                trace_shot_path(1);
                play_sound(0x1e, 0x3f, 0xa0);
                view_y = saved_y;
                view_x = saved_x;
                view_z = saved_z;
                show_unit_marks = 0;
                current_key_slot->entry_index = NO_TARGET;
                if (cursor_tile_type == 1 || cursor_tile_type == 2) {
                    step_cursor_towards_last();
                }
                current_key_slot->cell[0] = cursor_y;
                current_key_slot->cell[1] = cursor_x;
                current_key_slot->cell[2] = cursor_z;
                if (item_kinds[current_key_slot->kind].trigger_mode != 0) {
                    current_key_slot->field_09[0] = current_index;
                }
                update_column_level(cursor_y, cursor_x, cursor_z);
                current_key_slot->field_09[2] = cell_ground_level(
                    current_key_slot->cell[0], current_key_slot->cell[1],
                    current_key_slot->cell[2]);

                kind = current_unit->torso_part;
                row = slot_rows[kind];
                if (row[current_key_slot->hand * 4 + 2]
                        == 3) {
                    current_unit->left_hand = 0xff;
                }
                if (row[current_key_slot->hand * 4 + 2]
                        == 2) {
                    current_unit->right_hand = 0xff;
                }
                current_unit->throwing_xp++;
                screen_mode = 1;
                cursor_kind = 0;
                if (current_key_slot->kind == 0x1b) {
                    DAT_000922f0 = 1;
                }
                if (DAT_000922f0 != 0) {
                    fill_byte_plane();
                }
                if (DAT_000922ee != 0) {
                    reset_plane_and_mark_entries();
                }
                refresh_unit_view();
                draw_view_window();
                unpack_picture(icons_picture, screen);
                draw_small_number(layer_view_mode, 15, screen + 0xbc68);
                darken_mode_block();
                copy_screen_range(1, screen, screen + 0xb400);
                reselect_current_entry();
                if (current_unit->health == 0 || !current_entry->is_active) {
                    screen_mode = 0;
                    cursor_kind = 0;
                    right_clicks_taken = 0;
                    left_clicks_taken = 0;
                }
                unpack_picture(icons_picture, screen);
                draw_small_number(layer_view_mode, 15, screen + 0xbc68);
                darken_mode_block();
                draw_number_boxes();
                if (path_shown != 0) {
                    copy_tile_transparent(screen + 0xa10, 0);
                }
                if (DAT_000726f0 != 0) {
                    copy_tile_transparent(screen + 0xb10, 1);
                }
                draw_unit_item_panels();
                draw_unit_bars();
                calc_unit_modifiers();
            }
            show_unit_marks = 0;
        }
    }
    draw_unit_bars();
}
