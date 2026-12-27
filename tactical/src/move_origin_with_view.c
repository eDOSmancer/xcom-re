#include "game.h"

/*
 * @00042f30: when the view saved_click_y (x) and saved_click_x (y) lies in
 * its window (x 16 to 179, y 48 to 267), move the origin view_y and
 * view_x by a quarter of the distance from the window's corner.
 */
void move_origin_with_view(void)
{
    if (saved_click_y > 15 && saved_click_y < 180 &&
        saved_click_x > 47 && saved_click_x < 268) {
        view_y -= 18 - (saved_click_y - 16) / 4;
        view_x -= 27 - (saved_click_x - 48) / 4;
    }
}
