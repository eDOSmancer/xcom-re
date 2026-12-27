#include "game.h"

/*
 * @00023620: result of trace_shot_path, forced to 1 when the cell under the
 * second point (point_x, point_y) is the position of the current
 * unit entry and hit_unit is set.
 */
short cursor_on_current_entry(void)
{
    short result;
    struct cell_point cell;

    result = trace_shot_path(0);
    if (hit_unit != 0) {
        cell = screen_to_cell(point_x, point_y);
        if (cursor_entry->x == cell.x &&
            cursor_entry->y == cell.y) {
            result = 1;
        }
    }
    return result;
}
