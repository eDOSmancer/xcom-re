#include "game.h"

#define CELL_PIXELS 16    /* screen pixels per map cell */
#define LEVEL_PIXELS 24   /* screen pixels per level of height */
#define UNIT_OFFSET 27    /* added to the height of the position (0x1b) */

/*
 * @00018540: put the map position y, x, z of self on the screen. The
 * screen position goes to start_y (y) and start_x (x), the height
 * to start_z. The position is then moved by a direction-dependent
 * table: the in-group table when the current entry (current_entry) is in a
 * group, the other one otherwise. Returns what check_plus_around_unit returns.
 */
short place_entry_on_screen(struct entry14 *self, short y, short x, short z)
{
    short dir;

    dir = offset_direction(y, x, self->y, self->x);
    start_x = x * CELL_PIXELS;
    start_y = y * CELL_PIXELS;
    start_z = z * LEVEL_PIXELS;
    start_z += cell_ground_level(y, x, z);
    start_z -= current_unit->stand_height;
    start_z += UNIT_OFFSET;
    start_z -= current_unit->base_height;
    if (current_entry->in_group != 0) {
        start_y += screen_dy_index[dir];
        start_x += screen_dx_index[dir];
    } else {
        start_x += screen_dx_facing[dir];
        start_y += screen_dy_facing[dir];
    }
    return check_plus_around_unit(self);
}
