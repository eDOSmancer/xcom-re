#include "game.h"

/*
 * @00042780: draw the screen of the floors: the background, the distance
 * between the floor in floor_level and the one selected in view_z,
 * and the floors from the top down to the selected one. Mouse clicks in
 * the arrows step the selected floor; a click in the exit box, or a pending
 * right_clicks_taken, sets the redraw flag and the next mode
 * saved_screen_mode. The animation counter shade_phase cycles through 0 to 2.
 */
void draw_floor_screen(void)
{
    short row;

    clear_screen(1);
    unpack_picture(scanbord_picture, screen);
    if (floor_level >= view_z) {
        print_number_at(floor_level - view_z, 64, 74, 281, 0);
    } else {
        print_number_at(view_z - floor_level, 64, 74, 281, 0);
    }
    for (row = grid_levels - 1; row >= view_z; row--) {
        draw_floor_tiles(row);
        draw_floor_cells(row);
    }
    if (left_clicks_taken != 0) {
        move_origin_with_view();
        if (saved_click_y > 59 && saved_click_y < 109
                && saved_click_x > 20 && saved_click_x < 44) {
            if (saved_click_y < 84) {
                view_z--;
                if (view_z < 0) {
                    view_z = grid_levels - 1;
                }
            } else {
                view_z++;
                if (view_z == grid_levels) {
                    view_z = 0;
                }
            }
        }
        if (saved_click_x >= 275 && saved_click_x <= 306
                && saved_click_y >= 146 && saved_click_y < 176) {
            redraw_view = 1;
            screen_mode = saved_screen_mode;
        }
    }
    if (right_clicks_taken != 0) {
        redraw_view = 1;
        screen_mode = saved_screen_mode;
    }
    shade_phase++;
    if (shade_phase == 3) {
        shade_phase = 0;
    }
}
