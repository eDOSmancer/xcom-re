#include "game.h"

#define LINE_BYTES 320
#define PANEL_X 257     /* first column of the buttons right of the globe */
#define BUTTON_LINES 12 /* from one button to the next */
#define BUTTON_WIDTH 63
#define PIXEL_SUM 0x1f1 /* old and new value of an inverted pixel */

/*
 * @0003a530: one step of the geoscape screen. While pending_action is 0 it
 * handles a click at (pick_x, pick_y): on the button column it
 * inverts the button, waits, and opens the screen of that button; on the
 * globe it runs the action of the slot picked there. Then it runs the
 * state that pending_action asks for.
 */
void geoscape_step(void)
{
    short button;
    short row;
    short col;
    short v;

    if (pending_action == 0) {
        if (pick_x >= PANEL_X) {
            button = pick_y / BUTTON_LINES;
            if (button < 5) {
                shadow_cursor = shadow_screen
                    + button * BUTTON_LINES * LINE_BYTES + PANEL_X;
                for (row = 0; row < BUTTON_LINES - 1; row++) {
                    for (col = 0; col < BUTTON_WIDTH; col++) {
                        v = PIXEL_SUM - *shadow_cursor;
                        *shadow_cursor = v;
                        shadow_cursor++;
                    }
                    shadow_cursor += LINE_BYTES - BUTTON_WIDTH;
                }
                copy_to_screen(1);
                wait_retraces(10);
                while (mouse_button != 0) {
                    /* VOID */
                }
            }
            switch (button) {
            case 0:
                run_base_screen(-1);
                break;
            case 1:
                run_pick_loop();
                break;
            case 2:
                toggle_pages_screen();
                break;
            case 3:
                show_button_menu();
                break;
            case 4:
                title_screen();
                break;
            case 5:
                show_ledger();
                break;
            }
        } else {
            pick_slot_at(pick_x, pick_y);
            if (picked_slot != -1) {
                switch (location[picked_slot].kind) {
                case 1:
                case 5:
                case 6:
                    show_craft_info(picked_slot, 0);
                    break;
                case 2:
                    unit_action_screen(picked_slot);
                    break;
                case 3:
                    run_base_screen(picked_slot);
                    break;
                case 4:
                case 7:
                case 8:
                    draw_slot_members(picked_slot);
                    break;
                }
            }
        }
    }
    if (pending_action == 1) {
        send_craft();
    }
    if (pending_action == 2) {
        build_base(0);
    }
    if (pending_action == 4) {
        build_base(1);
    }
}
