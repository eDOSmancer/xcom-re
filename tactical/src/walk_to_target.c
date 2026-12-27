#include "game.h"

#define BITS_PER_BYTE 8
#define SMOKE_MARK 2
#define CELL_OBJECT 3   /* byte of a cell: the object that stands in it */

/*
 * @0004a4f0: follows the line that was set up from the cell (x, y, z) until
 * it reaches (x2, y2, z2). Returns 1 when nothing stops the view, otherwise
 * 0. With a range, the line may not have more than 2 * range points, and
 * smoke on the way adds to line_points. An object that stops the view in the
 * last cell does not count.
 */
short walk_to_target(short x, short y, short z, short x2, short y2, short z2,
        short range)
{
    struct cell_mark *mark;
    short prev_x;
    short object_copy;          /* inferred: set and never read */
    int bit;
    int count;
    unsigned char mask;
    int object;
    struct mcd_rec *rec;
    unsigned char *cell;
    int index;
    short prev_y;
    short byte_no;
    short result;
    short go_on;

    result = 1;
    go_on = 1;
    line_points = 0;
    do {
        if (go_on == 0) {
            result = 0;
            break;
        }
        prev_x = x;
        prev_y = y;
        if (step_z_and_test_cell(&z, x, y) == 0) {
            result = 0;
            break;
        }
        if (DAT_000723d0 == 0 || major_is_longer != 0) {
            step_line(&x, &y);
        }
        if (range != 0) {
            if (line_points > 2 * range) {
                result = 0;
                break;
            }
            index = level_cells * z + grid_width * y + x;
            byte_no = index / BITS_PER_BYTE;
            bit = index % BITS_PER_BYTE;
            mask = 1 << bit;
            if ((smoke_bitmap[byte_no] & mask) != 0) {
                mark = find_cell_mark(x, y, z);
                if (mark != NULL && mark->blast_kind == SMOKE_MARK) {
                    count = mark->count_03;
                    line_points += count / 3 * 2;
                }
            }
        }
        if (prev_x != x || prev_y != y) {
            go_on = sight_step_open(x, y, z, go_on, prev_x, prev_y, 0);
        }
        if (go_on == 0) {
            result = 0;
            break;
        }
        cell = cell_address(x, y, z);
        if (cell[CELL_OBJECT] != 0) {
            object = cell[CELL_OBJECT];
            object_copy = object;
            rec = &mcd_records[object];
            if (rec->stop_los != 0) {
                go_on = 0;
            }
        }
    } while (x != x2 || y != y2 || z != z2);
    return result;
}
