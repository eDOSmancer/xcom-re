#include "game.h"

/*
 * @00038da0: run one step of the tactical screen for the mode in
 * screen_mode (0 to 18; 6 does nothing). Most modes set the redraw flags
 * redraw_view and mouse_check_due afterwards, some only the first one.
 */
void run_screen_mode(void)
{
    switch (screen_mode) {
    case 0:
        find_origin_entry_and_refresh();
        redraw_view = 1;
        mouse_check_due = 1;
        break;
    case 1:
        select_entry_at_mouse();
        redraw_view = 1;
        mouse_check_due = 1;
        break;
    case 2:
        show_entry_items(current_index);
        break;
    case 3:
        fire_single_shot();
        redraw_view = 1;
        mouse_check_due = 1;
        break;
    case 4:
        run_action_menu();
        redraw_view = 1;
        break;
    case 5:
        fire_burst();
        redraw_view = 1;
        mouse_check_due = 1;
        break;
    case 7:
        use_item_at_target();
        redraw_view = 1;
        mouse_check_due = 1;
        break;
    case 8:
        load_mode_files(2);
        draw_floor_screen();
        break;
    case 9:
        load_mode_files(3);
        draw_stat_page(current_entry);
        break;
    case 10:
        load_mode_files(4);
        redraw_view = 0;
        draw_nearby_units();
        break;
    case 11:
        load_mode_files(5);
        show_unit_stats();
        break;
    case 12:
        plan_guided_shot();
        redraw_view = 1;
        mouse_check_due = 1;
        break;
    case 13:
        select_menu_row();
        redraw_view = 1;
        mouse_check_due = 1;
        break;
    case 14:
        attack_found_entry();
        redraw_view = 1;
        mouse_check_due = 1;
        break;
    case 15:
        shoot_found_entry();
        redraw_view = 1;
        mouse_check_due = 1;
        break;
    case 16:
        process_mode_entries();
        redraw_view = 1;
        break;
    case 17:
        setup_battle_entries();
        break;
    case 18:
        step_marker();
        redraw_view = 1;
        mouse_check_due = 1;
        break;
    }
}
