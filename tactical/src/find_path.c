#include "game.h"

#define PATH_STEPS 50
#define STEP_BYTES 4
#define UNUSED_STEP 0xff
#define STEP_RESTART 2

/*
 * @0003b070: searches a path from the cell (current_y, current_x, current_z)
 * to the cell (y, x, z), for a unit of one entry. The first loop puts the
 * nodes into path_nodes_2x2, one neighbour at a time with scan_ring_cells,
 * until the target is reached; it gives up after 50 nodes or when a step is
 * neither possible (0) nor to be tried again from the start (2). Then the
 * steps are made with trace_path to the farthest node that can be reached
 * in one go, and their costs are added. Returns the cost of the path, 0 when
 * there is none.
 *
 * `count` first holds the answer of scan_ring_cells and `result` the cost of
 * one step, and the start values of `rise` and `node` are never read; all
 * this is inferred from the order of the frame slots.
 */
short find_path(short y, short x, short z)
{
    short rise = 0;
    short level = 0;
    short result = 0;
    unsigned char *node = NULL;
    short total = 0;
    unsigned char *last;
    unsigned char *next = path_nodes_2x2[0];
    short count;
    short i = 0;
    short n;

    if (DAT_00071c4c != 0) {
        trace_point(12);
    }
    for (n = 0; n < PATH_STEPS * STEP_BYTES; next++, n++) {
        *next = UNUSED_STEP;
    }
    path_nodes_2x2[0][0] = current_y;
    path_nodes_2x2[0][1] = current_x;
    path_nodes_2x2[0][2] = current_z;
    node = path_nodes_2x2[0];
    for (; i < PATH_STEPS; i++) {
        level = scan_ring_cells(y, x, z, node[0], node[1], node[2]
                + level, current_entry);
        count = level;
        next = node + STEP_BYTES;
        if (count != 0) {
            if (count != STEP_RESTART) {
                break;
            }
            level = 0;
            next[0] = current_y;
            node = next;
            next[1] = current_x;
            next[2] = current_z;
        } else {
            next[0] = neighbour_cells[0];
            next[1] = neighbour_cells[1];
            next[2] = neighbour_cells[2];
            next[3] = neighbour_cells[3];
            node = next;
            if (same_level_target == 0 || DAT_00073a46 != 0) {
                level = count_floorless_above(node[-3], node[-4], node[-2],
                        node[1],
                        node[0], node[2]);
            }
            if (y == neighbour_cells[0] && x == neighbour_cells[1]
                    && z == neighbour_cells[2] + level) {
                break;
            }
        }
    }
    if (i < PATH_STEPS && count == 0) {
        last = node;
        count = i;
        count += 3;
        DAT_0008d534 = path_nodes[0];
        path_nodes[0][0] = current_y;
        path_nodes[0][1] = current_x;
        path_nodes[0][2] = current_z;
        path_length = 0;
        rise = path_length;
        while (DAT_0008d534[0] != y || DAT_0008d534[1] != x
                || DAT_0008d534[2] + rise != z) {
            node = last;
            n = count;
            do {
                /* The cast: this file was compiled without the prototype of
                 * trace_path, so its result was taken as an int. */
                result = ((int (*)(short, short, short, short, short, short,
                        struct entry14 *))trace_path)(DAT_0008d534[0],
                        DAT_0008d534[1], rise + DAT_0008d534[2], node[0],
                        node[1], node[2], current_entry);
                node -= STEP_BYTES;
                n--;
            } while (n != 0 && result == 0);
            if (n == 0) {
                total = n;
                break;
            }
            if (path_length >= PATH_STEPS) {
                break;
            }
            if (same_level_target == 0 || DAT_00073a46 != 0) {
                rise = count_floorless_above(DAT_0008d534[-5],
                        DAT_0008d534[-6],
                        DAT_0008d534[-4], DAT_0008d534[1], DAT_0008d534[0],
                        DAT_0008d534[2]);
            }
            total += result;
        }
        result = total;
    }
    if (DAT_00071c4c != 0) {
        trace_point(13);
    }
    return result;
}
