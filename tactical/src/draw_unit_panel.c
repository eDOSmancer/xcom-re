#include "game.h"

/*
 * @00038990: draws the unit panel. set_current_entry gets the argument first;
 * then a nested frame, two texts with the unit's name and a fixed text, and a
 * wait of up to 150 steps while mouse_button stays zero (call_with_low_word
 * with 1 each step). Then the scene is redrawn at the origin and the marker
 * panel is drawn unless active_side is set. The numbers are pixel positions
 * and step counts of the original.
 */
void draw_unit_panel(short arg)
{
    int n;

    set_current_entry(arg);
    draw_nested_frame(12, 30, 120, 260, 0);
    text_centre_x = 160;
    draw_text(current_unit->name + 1, 1, 50, 100, 0);
    text_centre_x = 160;
    text_wrap_width = 200;
    if (current_unit->morale_state == 3) {
        draw_text(game_text[63], 1, 70, 100, 0);
    } else {
        draw_text(game_text[64], 1, 70, 100, 0);
    }
    n = 150;
    copy_to_screen(1);
    while (mouse_button == 0 && n != 0) {
        n--;
        call_with_low_word(1);
    }
    wait_and_set_counters();
    set_origin(current_y, current_x, current_z);
    draw_view_window();
    unpack_picture(icons_picture, screen);
    if (active_side == 0) {
        draw_small_number(layer_view_mode, 0xf, screen + 0xbc68);
        darken_mode_block();
    }
    draw_unit_bars();
    copy_to_screen(1);
}
