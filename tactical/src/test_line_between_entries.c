#include "game.h"

#define TILE_UNITS      16      /* positions are in 16ths of a cell, + 8 */
#define LEVEL_UNITS     24      /* one level of height is 24 */
#define HEIGHT_OFFSET   25      /* added to the height of a position */

/*
 * @000463b0: store the screen position and height of the current entry
 * current_entry (a grouped entry is handed to set_screen_position instead)
 * and of
 * the entry pos, then test the line between them with find_entry_at_cursor
 * in mode 5. testing_line is 1 while the test runs. Returns the result of
 * the test.
 */
short test_line_between_entries(struct entry14 *pos)
{
    struct entry14 *cur;
    struct battle_unit *unit;
    short result;

    cur = current_entry;
    testing_line = 1;
    if (cur->in_group != 0) {
        set_screen_position(cur);
    } else {
        start_x = cur->x * TILE_UNITS + 8;
        start_y = TILE_UNITS * cur->y + 8;
        start_z = LEVEL_UNITS * cur->level + current_unit->height;
        if (current_unit->is_kneeling != 0) {
            start_z -= current_unit->kneel_height;
        } else {
            start_z -= current_unit->stand_height;
        }
        start_z = start_z + HEIGHT_OFFSET;
        start_z -= current_unit->base_height;
    }
    unit = pos->source;
    point_x = pos->x * TILE_UNITS + 8;
    point_y = TILE_UNITS * pos->y + 8;
    point_z = pos->level * LEVEL_UNITS + unit->height;
    if (unit->is_kneeling != 0) {
        point_z -= unit->kneel_height;
    } else {
        point_z -= unit->stand_height;
    }
    point_z += HEIGHT_OFFSET;
    point_z -= unit->base_height;
    result = find_entry_at_cursor(5);
    testing_line = 0;
    return result;
}
