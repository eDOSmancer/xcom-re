#include "game.h"

/* Parts of a map cell: numbers of terrain records, 0 for none. */
#define WEST_WALL 1
#define NORTH_WALL 2
#define OBJECT 3

/* What the terrain record takes off a share of the blast. */
#define TAKE_OFF(share) \
    if (use_smoke != 0) { \
        share -= terrain->smoke_block; \
    } else { \
        share -= 2 * terrain->he_block; \
    }

/* The same, and the share does not go below 0. */
#define ABSORB(share) \
    TAKE_OFF(share) \
    if (share < 0) { \
        share = 0; \
    }

/* The share goes through one part of a cell, if there is such a part. */
#define PASS(part, share) \
    if (part != 0) { \
        terrain = &mcd_records[part]; \
        ABSORB(share) \
    }

/* An object is only in the way when it is a big wall. */
#define PASS_BIG_WALL(part, share) \
    if (part != 0) { \
        terrain = &mcd_records[part]; \
        if (terrain->big_wall != 0) { \
            ABSORB(share) \
        } \
    }

/*
 * @00021e10: pass a blast from the cell (ax, ay, z) to its neighbour
 * (bx, by, z) and return what is left of its power behind the walls in
 * between. On the way across a corner the power is cut in two halves, one
 * for each of the two cells beside the diagonal, and added up again. The
 * power is noted in the grid when it is higher than before, and what stands
 * in the first cell takes its part off. use_smoke picks smoke_block
 * instead of twice he_block as the resistance.
 * The start values of side and from are inferred: only the stack slots of
 * the original ask for them.
 */
short blast_through_cell(short ax, short ay, short z, short power, short bx,
                         short by)
{
    short high;
    short dy;
    short dx;
    unsigned char *to;
    unsigned char *corner;
    short low;
    unsigned char *side = NULL;
    struct mcd_rec *terrain;
    unsigned char *from = NULL;
    unsigned char *grid;

    if (power != 0) {
        dy = ay - by;
        dx = ax - bx;
        from = cell_address(ax, ay, z);
        to = cell_address(bx, by, z);
        if (dy == -1 && dx == 0) {
            PASS(to[NORTH_WALL], power)
        } else if (dy == -1 && dx == 1) {
            corner = cell_address(bx + 1, by, z);
            high = power / 2;
            if (power % 2 != 0) {
                low = power / 2 + 1;
            } else {
                low = high;
            }
            PASS(to[NORTH_WALL], high)
            PASS(from[WEST_WALL], high)
            side = cell_address(bx, by - 1, z);
            PASS_BIG_WALL(side[OBJECT], high)
            PASS(corner[WEST_WALL], low)
            PASS(corner[NORTH_WALL], low)
            PASS_BIG_WALL(corner[OBJECT], low)
            power = high + low;
        } else if (dy == 0 && dx == 1) {
            PASS(from[WEST_WALL], power)
        } else if (dy == 1 && dx == 1) {
            side = cell_address(bx + 1, by, z);
            corner = cell_address(bx, by + 1, z);
            high = power / 2;
            if (power % 2 != 0) {
                low = power / 2 + 1;
            } else {
                low = high;
            }
            PASS(side[WEST_WALL], high)
            PASS(from[NORTH_WALL], high)
            PASS_BIG_WALL(side[OBJECT], high)
            PASS(corner[NORTH_WALL], low)
            PASS(from[WEST_WALL], low)
            PASS_BIG_WALL(corner[OBJECT], low)
            power = low + high;
        } else if (dy == 1 && dx == 0) {
            if (from[NORTH_WALL] != 0) {
                terrain = &mcd_records[from[NORTH_WALL]];
                TAKE_OFF(power)
            }
            if (power < 0) {
                power = 0;
            }
        } else if (dy == 1 && dx == -1) {
            corner = cell_address(bx, by + 1, z);
            low = power / 2;
            if (power % 2 != 0) {
                high = power / 2 + 1;
            } else {
                high = low;
            }
            PASS(to[WEST_WALL], low)
            PASS(from[NORTH_WALL], low)
            side = cell_address(bx - 1, by, z);
            PASS_BIG_WALL(side[OBJECT], low)
            PASS(corner[NORTH_WALL], high)
            PASS(corner[WEST_WALL], high)
            PASS_BIG_WALL(corner[OBJECT], high)
            power = high + low;
        } else if (dy == 0 && dx == -1) {
            PASS(to[WEST_WALL], power)
        } else {
            corner = cell_address(bx - 1, by, z);
            side = cell_address(bx, by - 1, z);
            high = power / 2;
            if (power % 2 != 0) {
                low = power / 2 + 1;
            } else {
                low = high;
            }
            PASS(to[NORTH_WALL], high)
            PASS(side[WEST_WALL], high)
            PASS_BIG_WALL(side[OBJECT], high)
            PASS(to[WEST_WALL], low)
            PASS(corner[NORTH_WALL], low)
            PASS_BIG_WALL(corner[OBJECT], low)
            power = low + high;
        }
        terrain = &mcd_records[from[OBJECT]];
        grid = (unsigned char *)grid_cell_address(ax, ay, z);
        if (power > *grid) {
            *grid = power;
        }
        ABSORB(power)
    }
    return power;
}
