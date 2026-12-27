#include "game.h"

#define PATH_STEPS 50
#define STEP_BYTES 4
#define UNUSED_STEP 0xff
#define STEP_RESTART 2

/*
 * @0003cce0: find_path for a unit of four entries: one step is chosen by
 * scan_ring_cells_2x2 (four entries, self[0..3]) and the steps made with
 * trace_large_path to the farthest node that can be reached in one go. The
 * nodes go to path_nodes_2x2 (y, x, level and one byte more each). Returns the
 * cost of the path, 0 when there is none.
 *
 * `count` first holds the answer of scan_ring_cells_2x2. A cell found leaves 0
 * in it, which is also the difference of level when none is counted.
 */
short find_path_2x2(short y, short x, short z)
{
    short count;
    short rise = 0;
    short level;
    short result = 0;
    short total = 0;
    unsigned char *node;
    unsigned char *next = path_nodes_2x2[0];
    unsigned char *last = NULL;
    short i = 0;
    short n;

    for (n = 0; n < PATH_STEPS * STEP_BYTES; next++, n++) {
        *next = UNUSED_STEP;
    }
    path_nodes_2x2[0][0] = current_y;
    path_nodes_2x2[0][1] = current_x;
    path_nodes_2x2[0][2] = current_z;
    node = path_nodes_2x2[0];
    for (; i < PATH_STEPS; i++) {
        level = scan_ring_cells_2x2(y, x, z, node[0], node[1], node[2],
                current_entry);
        count = level;
        next = node + STEP_BYTES;
        if (count != 0) {
            if (count != STEP_RESTART) {
                break;
            }
            next[0] = current_y;
            node = next;
            next[1] = current_x;
            next[2] = current_z;
        } else {
            level = count;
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
        DAT_0008d534 = path_nodes[0];
        path_nodes[0][0] = current_y;
        path_nodes[0][1] = current_x;
        path_nodes[0][2] = current_z;
        path_nodes[0][5] = 0;
        count = i + 3;
        path_length = 0;
        rise = 0;
        while (DAT_0008d534[0] != y || DAT_0008d534[1] != x
                || rise + DAT_0008d534[2] != z) {
            node = last;
            n = count;
            do {
                result = trace_large_path(DAT_0008d534[0], DAT_0008d534[1],
                        rise + DAT_0008d534[2], node[0], node[1], node[2],
                        current_entry);
                node -= STEP_BYTES;
                n--;
            } while (n != 0 && result == 0);
            if (n == 0) {
                total = n;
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
    return result;
}
