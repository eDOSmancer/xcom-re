#include "game.h"

#define CODE_STOP (-0x18) /* a cell of this height stops the column */
#define ENTRY_COUNT 80
#define SLOT_COUNT 170

/*
 * @00027060: bring everything in the cell (y, x, z) up to the level it
 * belongs on. Goes up the column, one level at a time, while the terrain
 * record is marked no_floor and does not have the height CODE_STOP; the
 * object of a cell (byte 3) counts before its floor (byte 0). If it went up
 * at all, the level reached and the height of the terrain there are written
 * into the units that stand in the cell and into the slots of the items that
 * lie in it. Units of four entries are left out.
 */
void update_column_level(short y, short x, short z)
{
    struct key_slot *entry;
    short moved;
    short i;
    short level;
    struct entry14 *slot;
    unsigned char *cell;
    struct mcd_rec *record;
    struct battle_unit *unit;

    cell = cell_address(x, y, z);
    record = &mcd_records[cell[0]];
    moved = 0;
    level = z;
    while (record->no_floor != 0 && level < grid_levels - 1
           && record->t_level != CODE_STOP) {
        cell = cell_address(x, y, level + 1);
        record = &mcd_records[cell[0]];
        if (cell[3] != 0) {
            record = &mcd_records[cell[3]];
        }
        if (record->t_level != CODE_STOP) {
            moved = 1;
            level += moved;
        }
    }
    if (moved != 0) {
        cell = cell_address(x, y, level);
        record = &mcd_records[cell[0]];
        if (cell[3] != 0) {
            record = &mcd_records[cell[3]];
        }
        slot = entries;
        for (i = 0; i < ENTRY_COUNT; i++, slot++) {
            if (slot->is_active != 0 && slot->y == y && slot->x == x
                && z == slot->level) {
                unit = slot->source;
                if (unit->bit_1 == 0 && slot->in_group == 0) {
                    slot->level = level;
                    unit->height = record->t_level;
                    if (slot == current_entry) {
                        current_z = level;
                    }
                }
            }
        }
        entry = key_slots;
        for (i = 0; i < SLOT_COUNT; i++, entry++) {
            if (entry->kind != -1 && entry->entry_index == -1
                && entry->cell[0] == y && x == entry->cell[1]
                && entry->cell[2] == z) {
                entry->cell[2] = level;
                entry->field_09[2] = record->t_level;
            }
        }
    }
}
