#include "game.h"

/*
 * @000244f0: adds amount to two totals of the current row. The first total
 * is found with find_place and is skipped when that gives -1; the second
 * with find_region.
 */
void add_to_cell_totals(short x, short y, short amount)
{
    short index;

    index = find_place(x, y);
    if (index != -1) {
        xcom_stats[game_month][index] += amount;
    }
    index = find_region(x, y);
    xcom_stats[game_month][16 + index] += amount;
}
