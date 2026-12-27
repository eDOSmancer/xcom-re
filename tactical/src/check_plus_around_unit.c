#include "game.h"

#define TILE_UNITS 16   /* x and y points are in 16ths of a cell */
#define TILE_MIDDLE 8
#define LEVEL_UNITS 24  /* heights are in 24ths of a level */
#define MODE_GROUP 5    /* find_entry_at_cursor: any part of a group */
#define SAMPLES 5
#define ABOVE_FEET 4

/*
 * @00046200: looks for the entry of self with the point point_x, point_y,
 * point_z: first just above its feet at the middle of its cell and at four
 * points around it (radius of its unit away), then at the middle of the cell
 * half way up the body and a quarter below and above that. The search ends
 * at the first point where find_entry_at_cursor finds an entry; returns its
 * last answer.
 */
short check_plus_around_unit(struct entry14 *self)
{
    short level;
    short levels[SAMPLES];
    short i;
    short hit;
    short top;
    short bottom;
    short x;
    short ys[SAMPLES];
    short y;
    short xs[SAMPLES];
    struct battle_unit *unit;

    level = self->level;
    unit = self->source;
    x = self->x * TILE_UNITS + TILE_MIDDLE;
    y = self->y * TILE_UNITS + TILE_MIDDLE;
    xs[0] = x;
    xs[1] = x + unit->radius;
    xs[2] = x - unit->radius;
    xs[3] = x;
    xs[4] = x;
    ys[0] = y;
    ys[1] = y;
    ys[2] = y;
    ys[3] = y + unit->radius;
    ys[4] = y - unit->radius;
    top = LEVEL_UNITS - 1 - unit->base_height;
    if (unit->is_kneeling) {
        bottom = top - unit->kneel_height;
    } else {
        bottom = top - unit->stand_height;
    }
    top += unit->height;
    bottom += unit->height;
    bottom += level * LEVEL_UNITS;
    top += level * LEVEL_UNITS;
    levels[0] = (bottom + top) / 2;
    levels[1] = (bottom - levels[0]) / 2 + levels[0];
    levels[2] = levels[0] - (levels[0] - top) / 2;
    levels[3] = bottom;
    levels[4] = top;
    point_z = bottom + ABOVE_FEET;
    for (i = 0; i < SAMPLES; i++) {
        point_x = xs[i];
        point_y = ys[i];
        hit = find_entry_at_cursor(MODE_GROUP);
        if (hit != 0) {
            break;
        }
    }
    if (hit == 0) {
        point_x = xs[0];
        point_y = ys[0];
        point_z = levels[0];
        hit = find_entry_at_cursor(MODE_GROUP);
        if (hit == 0) {
            point_z = levels[1];
            hit = find_entry_at_cursor(MODE_GROUP);
            if (hit == 0) {
                point_z = levels[2];
                hit = find_entry_at_cursor(MODE_GROUP);
            }
        }
    }
    return hit;
}
