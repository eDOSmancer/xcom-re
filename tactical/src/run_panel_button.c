#include "game.h"

/*
 * @00028e90: do what one of the 21 mouse regions of the battle panel stands
 * for (check_mouse_regions passes its number). 1 starts the turn, 2 switches
 * layer_view_mode between 1 and 2, 3, 5 and 15 change screen_mode, 4 goes back
 * to the current unit, 6 to 8 work on the unit (8 marks it first, then looks
 * for the next one, as mark_unit_for_mode does), 9 and 10 go one level down
 * or up and wrap around, 11 and 12 move the unit, 13 and 14 change the
 * marker, 16 opens the options, 17 asks to abort the mission, 18 to 21 set
 * reserve_mode. Buttons that need a current unit do nothing while screen_mode
 * is 0.
 */
void run_panel_button(short button)
{

    step_result = 0;
    switch (button) {
    case 1:
        cursor_kind = 0;
        path_shown = 0;
        start_turn();
        origin_search_done = 0;
        origin_search_fwd_done = 0;
        break;
    case 2:
        layer_view_mode = layer_view_mode + 1;
        if (layer_view_mode == 3) {
            layer_view_mode = 1;
        }
        break;
    case 3:
        mouse_check_due = 0;
        redraw_view = 0;
        saved_screen_mode = screen_mode;
        screen_mode = 8;
        shade_phase = 0;
        break;
    case 4:
        if (screen_mode != 0) {
            set_origin(current_y, current_x, current_z);
        }
        break;
    case 5:
        if (reselecting == 0 && current_unit->has_turret == 0
            && current_entry->bit_6 == 0 && current_entry->is_active != 0) {
            cursor_kind = 0;
            path_shown = 0;
            mouse_check_due = 0;
            redraw_view = 0;
            screen_mode = 2;
            entry_just_opened = 1;
        }
        break;
    case 6:
        if (current_unit->has_turret == 0 && current_entry->bit_6 == 0) {
            step_unit_field_0c();
        }
        break;
    case 7:
        pick_nearest_unit();
        cursor_kind = 0;
        origin_search_done = 0;
        origin_search_fwd_done = 0;
        break;
    case 8:
        if ((screen_mode == 1 || screen_mode == 3 || screen_mode == 5
             || screen_mode == 7) && reselecting == 0) {
            current_unit->is_marked = 1;
            pick_nearest_unit();
        } else if (screen_mode == 0) {
            pick_nearest_unit();
        }
        cursor_kind = 0;
        origin_search_done = 0;
        origin_search_fwd_done = 0;
        break;
    case 9:
        view_z = view_z - 1;
        if (view_z < 0) {
            view_z = grid_levels - 1;
            if (screen_mode != 0 && origin_search_fwd_done == 0) {
                start_origin_searches_forward();
                origin_search_fwd_done = 1;
            }
        } else if (screen_mode != 0 && origin_search_done == 0) {
            start_origin_searches();
            origin_search_done = 1;
        }
        break;
    case 10:
        view_z++;
        if (view_z == grid_levels) {
            view_z = 0;
            if (screen_mode != 0 && origin_search_done == 0) {
                start_origin_searches();
                origin_search_done = 1;
            }
        } else if (screen_mode != 0 && origin_search_fwd_done == 0) {
            start_origin_searches_forward();
            origin_search_fwd_done = 1;
        }
        break;
    case 11:
        try_unit_step();
        origin_search_done = 0;
        origin_search_fwd_done = 0;
        break;
    case 12:
        move_unit_up_one_level();
        origin_search_done = 0;
        origin_search_fwd_done = 0;
        break;
    case 13:
        if (screen_mode == 1) {
            update_marker(0);
        }
        break;
    case 14:
        if (screen_mode == 1) {
            update_marker(1);
        }
        break;
    case 15:
        if (screen_mode == 1 || screen_mode == 3 || screen_mode == 5
            || screen_mode == 7 || screen_mode == 12) {
            mouse_check_due = 0;
            redraw_view = 0;
            saved_screen_mode = screen_mode;
            screen_mode = 9;
        }
        break;
    case 16:
        options_screen();
        break;
    case 17:
        ask_abort_mission();
        break;
    case 18:
        if (screen_mode != 0) {
            reserve_mode = 0;
        }
        break;
    case 19:
        if (screen_mode != 0) {
            reserve_mode = 1;
        }
        break;
    case 20:
        if (screen_mode != 0) {
            reserve_mode = 2;
        }
        break;
    case 21:
        if (screen_mode != 0) {
            reserve_mode = 3;
        }
        break;
    }
}
