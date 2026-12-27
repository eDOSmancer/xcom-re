#include "game.h"

#define MARK_COUNT 400

/*
 * @00044240: for each cell mark of kind 1 (blast_kind == 1), looks at the four
 * cells next to it (y + 1, y - 1, x + 1, x - 1) and the cell below. A side
 * cell on the map is passed to add_cell_mark with half the mark's count and
 * the code 2 unless its byte 2 (y) or byte 1 (x) names a terrain record that
 * blocks smoke; the cell below only when it has no floor.
 */
void spread_marks_to_neighbours(void)
{
    unsigned char x;
    unsigned char y;
    short i;
    struct cell_mark *mark;
    unsigned char *cell;
    struct mcd_rec *rec;

    for (i = 0, mark = cell_marks; i < MARK_COUNT; i++, mark++) {
        if (mark->blast_kind == 1) {
            y = mark->y_00;
            x = mark->x_01;
            if (y + 1 < grid_height) {
                cell = cell_address(x, y + 1, mark->z_02);
                if (cell[2] == 0
                        || (rec = &mcd_records[cell[2]])->block_smoke == 0) {
                    add_cell_mark(y + 1, x, mark->z_02,
                            mark->count_03 / 2, 2);
                }
            }
            if (y - 1 >= 0) {
                cell = cell_address(x, y, mark->z_02);
                if (cell[2] == 0
                        || (rec = &mcd_records[cell[2]])->block_smoke == 0) {
                    add_cell_mark(y - 1, x, mark->z_02,
                            mark->count_03 / 2, 2);
                }
            }
            if (x + 1 < grid_width) {
                cell = cell_address(x + 1, y, mark->z_02);
                if (cell[1] == 0
                        || (rec = &mcd_records[cell[1]])->block_smoke == 0) {
                    add_cell_mark(y, x + 1, mark->z_02,
                            mark->count_03 / 2, 2);
                }
            }
            if (x - 1 >= 0) {
                cell = cell_address(x, y, mark->z_02);
                if (cell[1] == 0
                        || (rec = &mcd_records[cell[1]])->block_smoke == 0) {
                    add_cell_mark(y, x - 1, mark->z_02,
                            mark->count_03 / 2, 2);
                }
            }
            if (mark->z_02 - 1 >= 0) {
                cell = cell_address(x, y, mark->z_02 - 1);
                if ((rec = &mcd_records[cell[0]])->no_floor != 0) {
                    add_cell_mark(y, x, mark->z_02 - 1,
                            mark->count_03 / 2, 2);
                }
            }
        }
    }
}
