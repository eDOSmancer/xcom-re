#include "game.h"

/*
 * @00010480: kind 1 returns left_clicks and kind 2 returns right_clicks,
 * and each clears its counter. Both also clear click_x and
 * click_y. Any other kind returns 0 and changes nothing.
 */
long take_counter(short kind)
{
    int count;

    if (kind == 1) {
        count = left_clicks;
        left_clicks = 0;
        click_x = 0;
        click_y = 0;
        return count;
    }
    if (kind == 2) {
        count = right_clicks;
        right_clicks = 0;
        click_x = 0;
        click_y = 0;
        return count;
    }
    return 0;
}
