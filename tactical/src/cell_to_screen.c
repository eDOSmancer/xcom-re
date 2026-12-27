#include "game.h"

/* Size of a map cell on the screen, in pixels, and the picture's offset. */
#define CELL_W 16
#define CELL_H 8
#define CELL_TOP 7

/*
 * @00023540: screen position of the map cell (x, y), isometric: x grows
 * with the columns and falls with the rows; grid_height shifts it so that
 * the first row starts at a positive x. The picture of a cell starts
 * CELL_TOP pixels below the cell's top corner.
 */
struct screen_point cell_to_screen(short x, short y)
{
    struct screen_point p;

    p.x = x * CELL_W - y * CELL_W + grid_height * CELL_W;
    p.y = x * CELL_H + y * CELL_H + CELL_TOP;
    return p;
}
