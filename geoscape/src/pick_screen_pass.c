#include "game.h"

/*
 * @00018050: one pass of the pick screen for base `base`. Finds the slot of
 * the base, draws the screen and waits for a click on a square of the map
 * (returns its number) or on one of the eleven buttons (returns the result
 * of the button's screen, or -1 to leave).
 */
short pick_screen_pass(short base)
{
    unsigned short button;
    short j;
    short at_y;
    short i;
    short square;
    short click;
    short at_x;
    struct slot_entry *entry;
    short found = 0;   /* set by the exits that leave through the loop test */

    entry = location;
    shown_base = base;
    for (i = 0; i < 50; i++) {
        if (entry->kind == 3 && entry->unit == base) {
            selected_base = i;
            break;
        }
        entry++;
    }
    left_clicks_taken = 0;
    init_counters();
    while (found == 0) {
        clear_screen(1);
        draw_base_map(base);
        copy_to_screen(1);
        pick_y = click_y;
        pick_x = click_x;
        left_clicks_taken = take_counter(1);
        right_clicks_taken = take_counter(2);
        click = mouse_button;
        at_x = mouse_x;
        at_y = mouse_y;
        if (click != 0 && at_x >= 0xc0 && at_y >= 0x29
            && at_y < 0x3a) {
            square = (at_x - 0xc0) / 16;
            if (square != base && square < 8
                && baselist[square].unused == 0) {
                box_count = 0;
                return square;
            }
        }
        if (click != 0 && at_x >= 0xc0 && at_y >= 0x3a) {
            button = poll_button_click() - 1;
            init_counters();
            switch (button) {
            case 0:
                if (funds >= 25000) {
                    for (j = 0; j < 8; j++) {
                        if (baselist[j].unused != 0) {
                            pending_action = 2;
                            return -1;
                        }
                    }
                }
                break;
            case 1:
                square = run_base_info_screen(base);
                found = 1;
                break;
            case 2:
                show_pick_screen_until_flag(selected_base);
                break;
            case 3:
                show_base_craft_list();
                break;
            case 4:
                run_facility_screen(base);
                clear_work_screen();
                break;
            case 5:
                project_screen(base);
                break;
            case 6:
                base_screen_loop(base);
                break;
            case 7:
                run_transfer_screen(base);
                break;
            case 8:
                run_purchase_screen(base);
                break;
            case 9:
                sell_base_items(base);
                break;
            case 10:
                square = -1;
                found = 1;
                break;
            }
        }
    }
    box_count = 0;
    return square;
}
