#include "game.h"

#define CELL_MARK_COUNT 400

/*
 * @00044ab0: choose one entry of cell_marks. The first entry with blast_kind
 * clear is returned if there is one. Otherwise the entry with the lowest
 * fuel_left among those with blast_kind set is chosen; an entry with blast_kind
 * clear, met first, takes over with its count_03, and then the lowest
 * count_03 among those with blast_kind clear wins. Returns the entry chosen.
 */
struct cell_mark *pick_cell_mark(void)
{
    struct cell_mark *cell;
    struct cell_mark *best;
    short found;
    short n;
    short low;
    short want_set;

    cell = cell_marks;
    found = 0;
    for (n = 0; n < CELL_MARK_COUNT; n++, cell++) {
        if (cell->blast_kind == 0) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        cell = cell_marks;
        want_set = 1;
        low = 0xff; /* larger than any fuel_left or count_03 value */
        best = cell_marks;
        for (n = 0; n < CELL_MARK_COUNT; n++, cell++) {
            if (cell->blast_kind == 1) {
                if (want_set != 0 && low > cell->fuel_left) {
                    low = cell->fuel_left;
                    best = cell;
                }
            } else {
                if (want_set != 0) {
                    best = cell;
                    low = cell->count_03;
                    want_set = 0;
                } else if (low > cell->count_03) {
                    low = cell->count_03;
                    best = cell;
                }
            }
        }
        cell = best;
    }
    return cell;
}
