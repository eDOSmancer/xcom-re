#include "game.h"

#define CELL_SIZE 16
#define CELL_CENTRE 8   /* the probe starts at the centre of the cell */
#define PROBE_POINTS 9  /* the centre and eight points around it */

/*
 * @00045c90: probes the cell of the 16-pixel grid at (row, col): the centre
 * first, then eight points around it, in the order of the offset tables. The
 * position of each point goes to point_x (x) and point_y (y); the
 * probe find_entry_at_cursor is called at each one and the search stops at the
 * first nonzero answer. point_z gets 24 * k + 23 before the search
 * starts. Returns the last answer.
 */
short probe_cell_points(short row, short col, short k)
{
    unsigned char point;
    int dx;
    short hit;
    short base_x = CELL_SIZE * col + CELL_CENTRE;
    short base_y = CELL_SIZE * row + CELL_CENTRE;

    point_z = 24 * k + 23;
    for (point = 0; point < PROBE_POINTS; point++) {
        dx = probe_dx[point];
        point_x = base_x + dx;
        point_y = base_y + probe_dy[point];
        hit = find_entry_at_cursor(0);
        if (hit != 0) {
            break;
        }
    }
    return hit;
}
