#include "game.h"

#define ROW_BOTTOM 0xad
#define ROW_HEIGHT 0x28
#define MOUSE_LEFT 0x17
#define MOUSE_RIGHT 0x128
#define MOUSE_BOTTOM 200

/*
 * @000347a0: the action menu. The rows of action_rows (kind of action, a
 * percentage or -1, cost, two values) are drawn from the bottom of the
 * screen upwards, each as a panel with its name; the one under the mouse
 * (action_index, -1 for none) has another colour. The text columns depend on
 * the language. A click (left_clicks_taken) on a row starts the mode or action
 * of its kind; one beside the rows, or the other button (right_clicks_taken),
 * leaves the menu.
 */
void run_action_menu(void)
{
    short row;
    short y;
    short line;
    short shade;
    short *entry;
    short x;

    y = mouse_y;
    x = mouse_x;
    action_index = -1;
    if ((x > MOUSE_LEFT) & (x < MOUSE_RIGHT)) {
        action_index = (MOUSE_BOTTOM - y) / ROW_HEIGHT;
        if (action_index >= action_count) {
            action_index = -1;
        }
    }
    for (row = 0; row < action_count; row++) {
        line = ROW_BOTTOM - row * ROW_HEIGHT;
        entry = action_rows[row];
        shade = 1;
        if (action_index == row) {
            shade = 0;
        }
        draw_ring_panel(row, shade * 3 + 11);
        if (language != 0) {
            draw_text(game_text[action_text_ids[entry[0]]], shade, line, 0x20,
                    0);
        } else {
            draw_text(game_text[action_text_ids[entry[0]]], shade, line, 0x28,
                    0);
        }
        if (entry[1] != -1) {
            if (language != 0) {
                draw_text(label_acc, shade, line, 0xab, 0);
            } else {
                draw_text(label_acc, shade, line, 0x96, 0);
            }
            draw_number(entry[1], shade, text_x, 0);
            draw_big_char('%', shade, text_x);
        }
        if (language != 0) {
            draw_text(label_tus_cost, shade, line, 0xf1, 0);
        } else {
            draw_text(label_tus_cost, shade, line, 0xdc, 0);
        }
        draw_number(entry[2], shade, text_x, 0);
    }
    if (left_clicks_taken != 0) {
        if (action_index == -1) {
            if (reselecting != 0) {
                screen_mode = 6;
                DAT_00073a13 = 1;
            } else {
                screen_mode = 1;
            }
            wait_and_set_counters();
        } else {
            switch (action_rows[action_index][0]) {
            case 0:
                screen_mode = 7;
                cursor_kind = 3;
                DAT_00092302 = 0;
                redraw_view = 1;
                mouse_check_due = 1;
                break;
            case 1:
                screen_mode = 5;
                cursor_kind = 4;
                DAT_00092302 = 0;
                redraw_view = 1;
                mouse_check_due = 1;
                break;
            case 2:
                screen_mode = 3;
                cursor_kind = 4;
                redraw_view = 1;
                mouse_check_due = 1;
                break;
            case 3:
                screen_mode = 3;
                cursor_kind = 4;
                redraw_view = 1;
                mouse_check_due = 1;
                break;
            case 4:
            case 5:
            case 6:
                use_action_on_target();
                break;
            case 7:
                charge_action_to_target();
                screen_mode = 1;
                break;
            case 8:
                if (current_unit->time_units < action_rows[action_index][2]) {
                    step_result = 1;
                    screen_mode = 1;
                } else {
                    current_unit->time_units -= action_rows[action_index][2];
                    redraw_view = 0;
                    mouse_check_due = 0;
                    shade_phase = 0;
                    screen_mode = 10;
                }
                break;
            case 9:
                shade_phase = 0;
                entry_just_opened = 1;
                screen_mode = 11;
                break;
            case 10:
                screen_mode = 12;
                cursor_kind = 2;
                redraw_view = 1;
                mouse_check_due = 1;
                DAT_00073a24 = 1;
                break;
            case 11:
                screen_mode = 14;
                redraw_view = 1;
                mouse_check_due = 1;
                break;
            case 12:
                screen_mode = 15;
                redraw_view = 1;
                mouse_check_due = 1;
                break;
            case 13:
                screen_mode = 18;
                redraw_view = 1;
                mouse_check_due = 1;
                break;
            }
        }
        left_clicks_taken = 0;
        right_clicks_taken = 0;
    } else if (right_clicks_taken != 0) {
        screen_mode = 1;
        wait_and_set_counters();
        right_clicks_taken = 0;
    }
}
