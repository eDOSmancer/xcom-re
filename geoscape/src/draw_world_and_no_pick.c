#include "game.h"

/*
 * @00042cb0: draw the world entries for the given rotation and tilt, then
 * report whether no entry is selected (hit_value is -1).
 */
short draw_world_and_no_pick(short rotation, short tilt)
{
    int none = 0;

    draw_world_entries(rotation, tilt);
    if (hit_value == -1) {
        none = 1;
    }
    return none;
}
