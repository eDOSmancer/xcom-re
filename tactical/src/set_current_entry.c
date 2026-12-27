#include "game.h"

/*
 * @00039210: make the entry entries[index] the current one. A member of
 * a group of four neighbouring entries steps back to the first of the group
 * (index minus its part). Calls calc_unit_modifiers when side is zero.
 */
void set_current_entry(short index)
{
    struct entry14 *entry;

    current_index = index;
    current_entry = &entries[index];
    entry = current_entry;
    if (entry->in_group != 0) {
        index -= entry->part;
        current_entry = &entries[index];
        current_index = index;
    }
    current_y = current_entry->y;
    current_unit = current_entry->source;
    current_x = current_entry->x;
    current_z = current_entry->level;
    if (current_entry->side == 0) {
        calc_unit_modifiers();
    }
}
