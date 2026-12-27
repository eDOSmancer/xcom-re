#include "game.h"

#define MARK_COUNT 400

/*
 * @00044c90: step every cell mark once. A mark with step_05 set and kind 2
 * counts count_03 down: count = count / step - 1. When the count is no longer
 * above zero the cell is handed to clear_cell_bit. Every step is cleared.
 */
void step_cell_marks(void)
{
    short i;
    struct cell_mark *mark;

    mark = cell_marks;
    for (i = 0; i < MARK_COUNT; i++) {
        if (mark->step_05 != 0) {
            if (mark->blast_kind == 2) {
                mark->count_03 = mark->count_03 / mark->step_05 - 1;
                if (mark->count_03 <= 0) {
                    clear_cell_bit(mark->y_00, mark->x_01, mark->z_02);
                }
            }
            mark->step_05 = 0;
        }
        mark++;
    }
}
