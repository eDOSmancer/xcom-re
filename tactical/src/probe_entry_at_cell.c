#include "game.h"

#define TILE_UNITS 16   /* x and y points are in 16ths of a cell */
#define TILE_MIDDLE 8
#define LEVEL_UNITS 24  /* heights are in 24ths of a level */
#define MODE_GROUP 5    /* find_entry_at_cursor: any part of a group */
#define MODE_3 3        /* last_ys of screen_mode */
#define MODE_5 5
#define NEXT_ROW (grid_width * 4)  /* four bytes for each cell */
#define SAMPLES 5

/*
 * @000457d0: aims at the cell (row, col) on level k: looks for the point of
 * it that the shot can reach and leaves it in point_x, point_y, point_z.
 * An entry found there (other than the selected one, in the two aiming
 * modes) is probed first at the middle of its cell at five heights (half
 * way up the body, a quarter below and above that, bottom and top), then at
 * four points around it, radius of its unit away. Without an entry the
 * object, the two walls of the cell, the walls it shares with the next row
 * and column, and last the cell itself are probed. Returns the last answer
 * of the probe, 0 when nothing was hit.
 */
short probe_entry_at_cell(short row, short col, short k)
{
    short last_y;
    short levels[SAMPLES];
    short top;
    short hit;
    short x;
    unsigned char *cell;
    short bottom;
    short y;
    short j;
    short i;
    short ys[SAMPLES];
    short xs[SAMPLES];
    struct battle_unit *unit;
    short found;

    found = find_entry_at(row, col, k);
    if (!(reselecting == 0 && (screen_mode == MODE_3 || screen_mode == MODE_5)
            && current_entry == found_entry) && found != 0) {
        unit = found_entry->source;
        x = found_entry->x * TILE_UNITS + TILE_MIDDLE;
        y = TILE_MIDDLE + found_entry->y * TILE_UNITS;
        xs[0] = x;
        xs[1] = x + unit->radius;
        xs[2] = x - unit->radius;
        xs[3] = x;
        xs[4] = x;
        ys[0] = y;
        ys[1] = y;
        ys[2] = y;
        ys[3] = y + unit->radius;
        last_y = y - unit->radius;
        ys[4] = last_y;
        top = LEVEL_UNITS - 1 - unit->base_height;
        if (unit->is_kneeling) {
            bottom = top - unit->kneel_height;
        } else {
            bottom = top - unit->stand_height;
        }
        top += unit->height;
        bottom += unit->height;
        bottom += k * LEVEL_UNITS;
        top += k * LEVEL_UNITS;
        levels[0] = (bottom + top) / 2;
        levels[1] = (bottom - levels[0]) / 2 + levels[0];
        levels[2] = levels[0] - (levels[0] - top) / 2;
        levels[3] = bottom;
        levels[4] = top;

        point_x = xs[0];
        point_y = ys[0];
        for (i = 0; i < SAMPLES; i++) {
            point_z = levels[i];
            hit = find_entry_at_cursor(MODE_GROUP);
            if (hit != 0) {
                break;
            }
        }
        if (hit == 0) {
            for (i = 0; i < SAMPLES; i++) {
                point_z = levels[i];
                for (j = 1; j < SAMPLES; j++) {
                    point_x = xs[j];
                    point_y = ys[j];
                    hit = find_entry_at_cursor(MODE_GROUP);
                    if (hit != 0) {
                        break;
                    }
                }
                if (hit != 0) {
                    break;
                }
            }
        }
        return hit;
    }
    cell = cell_address(col, row, k);
    if (cell[3] != 0) {
        return probe_object_layers(row, col, k);
    }
    if (cell[1] != 0) {
        return probe_west_wall_layers(row, col, k);
    }
    if (cell[2] != 0) {
        return probe_north_wall_layers(row, col, k);
    }
    if (row + 1 < grid_height && cell[NEXT_ROW + 2] != 0) {
        return probe_north_wall_layers(row + 1, col, k);
    }
    if (col + 1 < grid_width && cell[5] != 0) {
        return probe_west_wall_layers(row, col + 1, k);
    }
    return probe_cell_points(row, col, k);
}
