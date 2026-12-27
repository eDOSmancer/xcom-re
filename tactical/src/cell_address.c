#include "game.h"

#define NO_LEVEL 0x10    /* a cell with this level is not reached yet */
#define LIGHT_STEPS 11   /* columns of light_table, by light_block */

/* Parts of a map cell: numbers of terrain records, 0 for none. */
#define WEST_WALL 1
#define NORTH_WALL 2
#define OBJECT 3

/* A share of the light goes past the terrain record. */
#define DIM(share) \
    kind = terrain->light_block; \
    share = table[share][kind];

/* The share goes through one part of a cell, if there is such a part. */
#define PASS(part, share) \
    if (part != 0) { \
        terrain = &mcd_records[part]; \
        DIM(share) \
    }

/* An object is only in the way when it is a big wall. */
#define PASS_BIG_WALL(part, share) \
    if (part != 0) { \
        terrain = &mcd_records[part]; \
        if (terrain->big_wall != 0) { \
            DIM(share) \
        } \
    }

/*
 * @0002e250: address of the 4-byte cell (x, y, z) in the grid at
 * map. Same indexing as grid_cell_address: x varies fastest,
 * then y (step grid_width), then z (step level_cells). No range check.
 */
unsigned char *cell_address(short x, short y, short z)
{
    long *cell;

    cell = map;
    cell += x + y * grid_width + z * level_cells;
    return (unsigned char *)cell;
}


/*
 * @0002e670: spread the level of the grid cell (x, y, z) into the cells below
 * it, then into those above it. A cell without a level (NO_LEVEL) takes the
 * level, which grows by one with each cell; one that has a level takes the
 * average of the two. The spread stops at NO_LEVEL and at a cell whose
 * terrain record is not marked no_floor.
 */
void spread_level_column(short x, short y, short z)
{
    struct mcd_rec *rec;
    short tile;
    signed char *cell;
    signed char *next;
    unsigned char level;
    short k;

    cell = (signed char *)grid_cell_address(x, y, z);
    if (*cell != NO_LEVEL) {
        next = cell - level_cells;
        k = z - 1;
        level = *cell;
        while (k >= 0 && level < NO_LEVEL) {
            tile = *cell_address(x, y, k);
            rec = &mcd_records[tile];
            if (rec->no_floor == 0) {
                break;
            }
            level++;
            if (*next == NO_LEVEL) {
                *next = level;
            } else {
                *next = (*next + level) / 2;
            }
            k--;
            next -= level_cells;
        }
        k = z + 1;
        next = cell + level_cells;
        level = *cell;
        while (k < grid_levels && level < NO_LEVEL) {
            tile = *cell_address(x, y, k - 1);
            rec = &mcd_records[tile];
            if (rec->no_floor == 0) {
                break;
            }
            level++;
            if (*next == NO_LEVEL) {
                *next = level;
            } else {
                *next = (*next + level) / 2;
            }
            k++;
            next += level_cells;
        }
    }
}


/*
 * @0002e820: pass light of the given power from the cell (x, y, z) to its
 * neighbour (to_x, to_y, z) and return what is left of it behind the walls
 * in between. On the way across a corner the power is cut in two halves,
 * one for each of the two cells beside the diagonal, and added up again.
 * The grid level of the first cell takes the light: a cell without a level
 * gets NO_LEVEL less the power, one with a level the average. In the
 * modes 3 to 6 the object in the cell dims the light before that, in the
 * others after it. light_table gives what is left of a power behind a
 * record's light_block.
 */
short pass_light_to_cell(short x, short y, short z, short power, short mode,
                         short to_x, short to_y)
{
    short kind;
    unsigned char *side;
    short low;
    signed char (*table)[LIGHT_STEPS];
    short dy;
    short high;
    signed char *grid;
    unsigned char *corner;
    short left;
    short dx;
    unsigned char *from;
    struct mcd_rec *terrain;
    unsigned char *to;

    table = light_table;
    if (power != 0) {
        dy = y - to_y;
        dx = x - to_x;
        from = cell_address(x, y, z);
        to = cell_address(to_x, to_y, z);
        if (dy == -1 && dx == 0) {
            PASS(to[NORTH_WALL], power)
        } else if (dy == -1 && dx == 1) {
            side = cell_address(to_x + 1, to_y, z);
            high = power / 2;
            if (power % 2 != 0) {
                low = power / 2 + 1;
            } else {
                low = high;
            }
            PASS(to[NORTH_WALL], high)
            PASS(from[WEST_WALL], high)
            corner = cell_address(to_x, to_y - 1, z);
            PASS_BIG_WALL(corner[OBJECT], high)
            PASS(side[WEST_WALL], low)
            PASS(side[NORTH_WALL], low)
            PASS_BIG_WALL(side[OBJECT], low)
            power = high + low;
        } else if (dy == 0 && dx == 1) {
            PASS(from[WEST_WALL], power)
        } else if (dy == 1 && dx == 1) {
            corner = cell_address(to_x + 1, to_y, z);
            side = cell_address(to_x, to_y + 1, z);
            high = power / 2;
            if (power % 2 != 0) {
                low = power / 2 + 1;
            } else {
                low = high;
            }
            PASS(corner[WEST_WALL], high)
            PASS(from[NORTH_WALL], high)
            PASS_BIG_WALL(corner[OBJECT], high)
            PASS(side[NORTH_WALL], low)
            PASS(from[WEST_WALL], low)
            PASS_BIG_WALL(side[OBJECT], low)
            power = high + low;
        } else if (dy == 1 && dx == 0) {
            PASS(from[NORTH_WALL], power)
        } else if (dy == 1 && dx == -1) {
            corner = cell_address(to_x, to_y + 1, z);
            high = power / 2;
            if (power % 2 != 0) {
                low = power / 2 + 1;
            } else {
                low = high;
            }
            PASS(to[WEST_WALL], high)
            PASS(from[NORTH_WALL], high)
            side = cell_address(to_x - 1, to_y, z);
            PASS_BIG_WALL(side[OBJECT], high)
            PASS(corner[NORTH_WALL], low)
            PASS(corner[WEST_WALL], low)
            PASS_BIG_WALL(corner[OBJECT], low)
            power = high + low;
        } else if (dy == 0 && dx == -1) {
            PASS(to[WEST_WALL], power)
        } else {
            side = cell_address(to_x - 1, to_y, z);
            corner = cell_address(to_x, to_y - 1, z);
            high = power / 2;
            if (power % 2 != 0) {
                low = power / 2 + 1;
            } else {
                low = high;
            }
            PASS(to[NORTH_WALL], high)
            PASS(corner[WEST_WALL], high)
            PASS_BIG_WALL(corner[OBJECT], high)
            PASS(to[WEST_WALL], low)
            PASS(side[NORTH_WALL], low)
            PASS_BIG_WALL(side[OBJECT], low)
            power = high + low;
        }
        terrain = &mcd_records[from[OBJECT]];
        kind = terrain->light_block;
        if (mode < 3 || mode == 7) {
            grid = grid_cell_address(x, y, z);
            left = *grid - power;
            if (left < 0) {
                left = 0;
            }
            if (*grid == NO_LEVEL) {
                *grid = left;
            } else {
                *grid = (*grid + (NO_LEVEL - power)) / 2;
            }
            power = table[power][kind];
        } else {
            power = table[power][kind];
            if (power > 0) {
                grid = grid_cell_address(x, y, z);
                left = *grid - power;
                if (left < 0) {
                    left = 0;
                }
                if (*grid == NO_LEVEL) {
                    *grid = left;
                } else {
                    *grid = (*grid + (NO_LEVEL - power)) / 2;
                }
            }
        }
    }
    return power;
}

