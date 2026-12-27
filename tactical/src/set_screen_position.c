#include "game.h"

/*
 * @00023460: works out where the map position pos is on the screen. A cell
 * is 16 pixels across and a height step is 24 (the 0x1b is a fixed offset
 * of the original). The unit at pos->field_04 adds its offsets, and a
 * table entry picked by its facing or its sector moves x and y. The results
 * go to start_y (x), start_x (y) and start_z (height).
 */
void set_screen_position(struct entry14 *pos)
{
    struct battle_unit *unit;
    short index;
    short depth;

    unit = pos->source;
    depth = pos->level * 24;
    start_x = pos->x * 16;
    start_y = pos->y * 16;
    start_z = depth + unit->height;
    if (unit->is_kneeling != 0) {
        start_z -= unit->kneel_height;
    } else {
        start_z -= unit->stand_height;
    }
    start_z += 0x1b;
    start_z -= unit->base_height;
    if (unit->has_turret != 0) {
        index = unit->facing + unit->turn_offset;
        if (index > 7) {
            index -= 8;
        }
        start_y += screen_dy_index[index];
        start_x += screen_dx_index[index];
    } else if (pos->in_group != 0) {
        start_y += screen_dy_index[unit->facing];
        start_x += screen_dx_index[unit->facing];
    } else {
        start_x += screen_dx_facing[unit->facing];
        start_y += screen_dy_facing[unit->facing];
    }
}
