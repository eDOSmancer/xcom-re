#include "game.h"

/*
 * @00024570: add amount to the cell totals at (x, y). The first table is
 * only changed when the first lookup finds a cell (-1 means none); the
 * second table always is, at the cell of the second lookup. Both are
 * indexed by the row game_month. add_to_cell_totals does the same with
 * another pair of tables.
 */
void add_to_second_totals(short x, short y, short amount)
{
    short cell;

    cell = find_place(x, y);
    if (cell != -1) {
        alien_stats[game_month][cell] += amount;
    }
    cell = find_region(x, y);
    alien_stats[game_month][16 + cell] += amount;
}
