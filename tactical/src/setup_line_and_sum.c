#include "game.h"

/*
 * @0002f370: sets up the line from (x0, y0) to (x1, y1) with
 * setup_line, then returns minor + 2 * major, read back from the two
 * step counts it left in line_minor_dist and line_major_dist.
 */
short setup_line_and_sum(short x0, short y0, short x1, short y1)
{
    setup_line(x0, y0, x1, y1);
    return (line_minor_dist + line_major_dist * 2) / 2;
}
