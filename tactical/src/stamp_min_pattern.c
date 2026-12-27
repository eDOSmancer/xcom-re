#include "game.h"

/* The pattern is 31 x 31 cells, centred on the point it is stamped at. */
#define PATTERN_SIZE 31
#define PATTERN_HALF 15

/*
 * @0002f430: stamp the pattern at stamp_pattern onto the map centred on
 * (x, y). Each cell keeps the smaller of its value and the pattern's, in
 * grid_levels layers that are level_cells apart. The window is clipped to
 * the map, grid_width cells wide and grid_height high; `map` itself walks
 * over it.
 */
void stamp_min_pattern(unsigned char *map, short y, short x)
{
    short left;
    short right;
    short row;
    short layer;
    short col;
    unsigned char *pattern;
    unsigned char *cell;
    short top;
    short bottom;
    short skip;
    short pattern_skip;

    pattern = stamp_pattern;
    if (x - PATTERN_HALF < 0) {
        left = 0;
        pattern += PATTERN_HALF - x;
    } else {
        left = x - PATTERN_HALF;
    }
    if (x + PATTERN_HALF + 1 > grid_width) {
        right = grid_width;
    } else {
        right = x + PATTERN_HALF + 1;
    }
    if (y - PATTERN_HALF < 0) {
        top = 0;
        pattern += (PATTERN_HALF - y) * PATTERN_SIZE;
    } else {
        top = y - PATTERN_HALF;
    }
    if (y + PATTERN_HALF + 1 > grid_height) {
        bottom = grid_height;
    } else {
        bottom = y + PATTERN_HALF + 1;
    }
    pattern_skip = PATTERN_SIZE - (right - left);
    skip = grid_width - (right - left);
    map += top * grid_width + left;
    for (row = top; row < bottom; row++) {
        for (col = left; col < right; col++) {
            cell = map;
            for (layer = 0; layer < grid_levels;
                 layer++, cell += level_cells) {
                if (*pattern < *cell) {
                    *cell = *pattern;
                }
            }
            map++;
            pattern++;
        }
        pattern += pattern_skip;
        map += skip;
    }
}
