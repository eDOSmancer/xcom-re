#include "game.h"

/*
 * @00029d80: place the entry `self` (not in a group) on the cell of the key
 * slot `index`: that is the cell of the entry the slot names (entry_index), or
 * the cell stored in the slot itself. If another entry already stands there
 * the first of the eight neighbouring cells that test_entry_cell accepts is
 * used instead; when there is none the unit's stun is raised. The slot
 * is freed, and the unit's left_hand or right_hand is set to 255 when the
 * slot's kind table gives 3 or 2 for the slot's hand.
 */
void place_entry_on_slot_cell(short index, struct entry14 *self,
                          struct battle_unit *unit)
{
    short x;
    short z;
    short i;
    short y;
    short r;
    struct entry14 *entry;
    short *nb;
    struct battle_unit *owner;
    unsigned char *row;

    if (self->in_group) {
        return;
    }
    if (key_slots[index].entry_index != -1) {
        entry = &entries[key_slots[index].entry_index];
        y = entry->y;
        x = entry->x;
        z = entry->level;
    } else {
        y = key_slots[index].cell[0];
        x = key_slots[index].cell[1];
        z = key_slots[index].cell[2];
    }
    r = 0;
    for (i = 0, entry = entries; i < 80; i++, entry++) {
        if (entry->is_active && entry->y == y && entry->x == x
                && entry->level == z) {
            r = 1;
            break;
        }
    }
    if (r != 0) {
        list_cell_neighbours(y, x, z);
        for (i = 0, nb = neighbour_cells; i < 8; i++, nb += 4) {
            r = test_entry_cell(y, x, z, nb[3], nb[0], nb[1], nb[2], self);
            if (r == 0) {
        y = nb[0];
                x = nb[1];
                break;
            }
        }
    }
    if (r == 0) {
        self->y = y;
        self->x = x;
        self->is_active = 1;
        self->level = z;
        unit->bit_0 = 0;
        if (key_slots[index].entry_index != -1) {
            entry = &entries[key_slots[index].entry_index];
            owner = entry->source;
            row = slot_rows[owner->torso_part];
            if (row[key_slots[index].hand * 4 + 2] == 3) {
                owner->left_hand = 255;
            }
            if (row[key_slots[index].hand * 4 + 2] == 2) {
                owner->right_hand = 255;
            }
        }
        key_slots[index].kind = -1;
        reset_plane_and_mark_entries();
    } else {
        unit->stun++;
    }
}
