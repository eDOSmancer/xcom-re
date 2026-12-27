#include "game.h"

#define MAX_PASSES 2

/*
 * @0001dd80: a turn of the current unit that only moves (plan, the
 * plan, is 0). The panel and the picture are drawn, the state of the turn is
 * cleared, the enemies around are counted, then step_unit_move runs for up
 * to two passes. The turn stops early once a pass has done something (mode
 * other than 0 or 4, walk_unit_path run, move_done set) or the unit or its
 * entry is out of the game.
 */
void take_move_turn(void)
{
    short found;
    short done = 0;
    short pass = 0;

    DAT_000726f2 = 1;
    DAT_00073a54 = 1;
    draw_title_panel();
    if (DAT_00071c4c != 0) {
        current_entry->taken_over = 1;
        DAT_000726f2 = 0;
        DAT_00073a54 = 0;
        set_origin(current_y, current_x, current_z);
        draw_view_window();
    }
    unpack_picture(icons_picture, screen);
    copy_to_screen(1);
    time_reserve = 0;
    walk_result = 0;
    reserve_time_units = 0;
    DAT_00075726 = 0;
    DAT_00075728 = 0;
    DAT_00075720 = 0;
    found = count_sector_entries(current_x, current_y, current_z);
    sector_entries = found;
    found = find_nearest_visible_entry();
    visible_count = found;
    if (sector_entries != 0 || visible_count != 0) {
        find_nearest_free_cell();
    }
    current_unit->plan = 0;
    if (sector_entries != 0) {
        if (reserve_time_units != 0) {
            walking = 1;
            done = 1;
            walk_unit_path(walk_target_row, walk_target_col, current_z);
            walking = 0;
        } else {
            walking = 1;
        }
    }
    while (done == 0 && pass < MAX_PASSES) {
        step_unit_move();
        walking = 0;
        if (walk_result != 0 && walk_result != 4) {
            done = 1;
        }
        if (walk_result == 4 || walk_result == 3) {
            if (DAT_00075726 == 0) {
                find_nearest_free_cell();
            }
            if (reserve_time_units != 0) {
                walking = 1;
                walk_unit_path(walk_target_row, walk_target_col, current_z);
                walking = 0;
                done = 1;
            }
        }
        pass++;
        walk_result = 0;
        if (current_unit->move_done != 0) {
            done = 1;
        }
        if (current_unit->health == 0 || current_entry->is_active == 0) {
            break;
        }
    }
    step_result = 0;
}
