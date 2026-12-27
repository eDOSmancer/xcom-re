#include "game.h"

#define ENTRY_COUNT 80
#define LIST_SIZE 250
#define MORALE_BONUS 15

/*
 * @00015770: set the battle up before the first turn. The title panel is
 * drawn twice, every entry gets its unit's move_done cleared, and the
 * entries that count are made current once. Then, in two passes, every
 * unit that has not been done yet is made current, rolled in the first
 * pass, and given the panel that its morale_state asks for.
 */
void setup_battle_entries(void)
{
    short count;
    struct entry14 *entry;
    short i;
    short k;

    count = 0;
    entry = entries;
    DAT_00073a46 = 1;
    no_op(10);
    hide_cursor();
    mouse_on_map = 0;
    reserve_mode = 0;
    clear_screen(1);
    draw_title_panel();
    unpack_picture(icons_picture, screen);
    copy_to_screen(1);
    clear_screen(1);
    draw_title_panel();
    unpack_picture(icons_picture, screen);
    copy_to_screen(1);
    for (i = 0; i < LIST_SIZE; i++) {
        node_entry_count[i] = -1;
    }
    active_side = 0;
    for (i = 0; i < ENTRY_COUNT; i++, entry++) {
        entry->source->move_done = 0;
        if (entry->side == 0 && entry->is_active) {
            if (entry->in_group) {
                if (entry->part == 0) {
                    set_current_entry(i);
                    refresh_unit_view();
                }
            } else {
                set_current_entry(i);
                refresh_unit_view();
            }
        }
        if (entry->side == 1 && entry->is_active
                && (!entry->in_group || entry->part == 0)) {
            count++;
        }
    }
    active_side = 1;
    if ((turn_number > 10 && count <= 2) || turn_number > 20) {
        late_battle = 1;
        for (k = 0, entry = entries; k < ENTRY_COUNT; k++, entry++) {
            entry->turns_counted = 0;
            entry->taken_over = 1;
        }
    }
    if (DAT_00071c4c != 0) {
        for (k = 0; k < ENTRY_COUNT; k++) {
            entries[k].taken_over = 1;
        }
    }
    for (side_index = 0; side_index < 2; side_index++) {
        for (i = 0, entry = entries; i < ENTRY_COUNT; i++, entry++) {
            if (entry->is_active && entry->side == 1
                    && (!entry->in_group || entry->part == 0)
                    && entry->source->move_done == 0) {
                clear_entry_bit7();
                set_current_entry(i);
                refresh_unit_view();
                if (side_index == 0) {
                    roll_unit_state(current_entry);
                }
                if (current_unit->morale_state != 0 && !current_entry->bit_6) {
                    DAT_000726f2 = 1;
                    DAT_00073a54 = 1;
                    collect_entries_in_range();
                    if (current_entry->taken_over) {
                        set_origin(current_y, current_x, current_z);
                        draw_view_window();
                    }
                    if (DAT_00073a54 != 0) {
                        draw_title_panel();
                    }
                    unpack_picture(icons_picture, screen);
                    copy_to_screen(1);
                    if (current_unit->morale_state == 1) {
                        refresh_unit_panel(current_index);
                    } else if (current_unit->morale_state == 2) {
                        redraw_unit_view(current_index);
                    } else if (current_unit->morale_state == 3) {
                        shoot_with_unit(current_index);
                    }
                    current_unit->move_done = 1;
                    current_unit->morale += MORALE_BONUS;
                } else {
                    begin_unit_turn();
                }
            }
        }
    }
    if (mission_state.mission_mode == 1) {
        run_side_two_turn();
    }
    redraw_mouse_cursor();
    mouse_on_map = 1;
    unpack_picture(icons_picture, screen);
    step_result = 0;
    left_clicks_taken = 0;
    right_clicks_taken = 0;
    DAT_00073a46 = 0;
    no_op(11);
    if (DAT_00071c4c != 0) {
        screen_mode = 0;
        active_side = 1;
        pick_nearest_unit();
    } else {
        start_turn();
    }
}
