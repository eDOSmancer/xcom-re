#include "game.h"

/*
 * @000188f0: if the active unit current_unit has at least 3 in time_units,
 * copy the origin (current_y, current_x, current_z) into the
 * key slot, mark it with no key, store the ground height of that cell in
 * its last byte, and take 3 from time_units. Returns 1 when it did so.
 */
int set_slot_origin_and_ground(short slot)
{
    struct key_slot *ks;
    int done = 0;

    ks = &key_slots[slot];
    if (current_unit->time_units >= 3) {
        ks->cell[0] = current_y;
        ks->cell[1] = current_x;
        ks->cell[2] = current_z;
        ks->entry_index = -1;
        ks->field_09[2] = cell_ground_level(ks->cell[0],
                                            ks->cell[1],
                                            ks->cell[2]);
        current_unit->time_units -= 3;
        done = 1;
    }
    return done;
}
