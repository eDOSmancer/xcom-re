#include "game.h"

/*
 * @00030990: does the list of cover entries at list (4 bytes each: x, y,
 * kind, unused, ended by 0xff) hold every cell of item kind `kind`'s grid?
 * Returns 1 when every cell is covered by some entry, 0 otherwise.
 */
short grid_covered(short kind, short entry, unsigned char *list)
{
    short list_x;
    short first_y;
    short first_x;
    short list_y;
    short rows;
    short cells;
    short dx;
    short cols;
    short dy;
    unsigned char *first;

    cols = item_kinds[kind].span_y;
    rows = item_kinds[kind].span_x;
    cells = cols * rows;
    first = list + entry * 4;
    first_x = first[0];
    first_y = first[1];
    if (first[2] == 2 || first[2] == 3) {
        return 1;
    }
    while (list[0] != 0xff) {
        list_x = list[0];
        list_y = list[1];
        if ((list_x >= first_x) & (list_y >= first_y)) {
            for (dy = 0; dy < rows; dy++) {
                for (dx = 0; dx < cols; dx++) {
                    if ((list_x == first_x + dx * 2)
                        & (list_y == first_y + dy)) {
                        if (--cells == 0) {
                            return 1;
                        }
                    }
                }
            }
        }
        list += 4;
    }
    return 0;
}
