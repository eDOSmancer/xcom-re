#include "game.h"

#define MARK_COUNT 400
#define FIRE_MARK 1      /* blast_kind of a burning cell */
#define NOT_BURNABLE 0xff

/*
 * @00043960: step the burning cells. A mark of kind 1 that is not stepped
 * this turn (step_05 == 0) counts fuel_left down. While it is still above zero
 * the fire is passed on, as ignite_cell, to the four side cells (y + 1,
 * y - 1, x + 1, x - 1) unless the wall in between blocks fire. When it
 * reaches zero the mark is cleared, its bit in the cell bitmap is cleared and
 * the object (or else the floor) of the cell is replaced by the terrain
 * record it becomes when destroyed, unless that cannot burn; on the top level
 * an empty floor becomes floor 1.
 */
void burn_cell_marks(void)
{
    short i;
    struct cell_mark *mark = cell_marks;
    struct mcd_rec *terrain = mcd_records;
    unsigned char *cell;
    struct mcd_rec *rec;
    unsigned char y;
    unsigned char x;
    int bit;
    short byte_no;
    unsigned char mask;
    short shift;

    for (i = 0; i < MARK_COUNT; i++, mark++) {
        if (mark->blast_kind == FIRE_MARK && mark->step_05 == 0) {
            mark->fuel_left--;
            if (mark->fuel_left != 0) {
                y = mark->y_00;
                x = mark->x_01;
                if (y + 1 < grid_height) {
                    cell = cell_address(x, y + 1, mark->z_02);
                    if (cell[2] == 0
                        || terrain[cell[2]].block_fire == 0) {
                        ignite_cell(y + 1, x, mark->z_02, mark->count_03);
                    }
                }
                if (y - 1 >= 0) {
                    cell = cell_address(x, y, mark->z_02);
                    if (cell[2] == 0
                        || terrain[cell[2]].block_fire == 0) {
                        ignite_cell(y - 1, x, mark->z_02, mark->count_03);
                    }
                }
                if (x + 1 < grid_width) {
                    cell = cell_address(x + 1, y, mark->z_02);
                    if (cell[1] == 0
                        || terrain[cell[1]].block_fire == 0) {
                        ignite_cell(y, x + 1, mark->z_02, mark->count_03);
                    }
                }
                if (x - 1 >= 0) {
                    cell = cell_address(x, y, mark->z_02);
                    if (cell[1] == 0
                        || terrain[cell[1]].block_fire == 0) {
                        ignite_cell(y, x - 1, mark->z_02, mark->count_03);
                    }
                }
            } else {
                mark->blast_kind = 0;
                bit = mark->y_00 * grid_height + mark->z_02 * level_cells
                    + mark->x_01;
                byte_no = bit / 8;
                mask = 0xfe;
                shift = bit % 8;
                mask <<= shift;
                smoke_bitmap[byte_no] &= mask;
                cell = cell_address(mark->x_01, mark->y_00,
                    mark->z_02);
                if (cell[3] != 0) {
                    rec = &terrain[cell[3]];
                    if (rec->flammable != NOT_BURNABLE
                        && rec->armour != NOT_BURNABLE) {
                        cell[3] = 0;
                        cell[terrain[rec->die_mcd].tile_type]
                            = rec->die_mcd;
                    }
                } else {
                    rec = &terrain[cell[0]];
                    if (rec->flammable != NOT_BURNABLE
                        && rec->armour != NOT_BURNABLE) {
                        cell[0] = 0;
                        cell[terrain[rec->die_mcd].tile_type]
                            = rec->die_mcd;
                    }
                }
                if (mark->z_02 == grid_levels - 1 && cell[0] == 0) {
                    cell[0] = 1;
                }
            }
        }
    }
}
