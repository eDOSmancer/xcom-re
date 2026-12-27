#include <stdlib.h>
#include "game.h"

#define LINK_COUNT 5
#define NO_LINK 0xff
#define FAR_AWAY 200
#define LAST_POINT 0xfa        /* above: 0xfb to 0xfe, a side of the block */
#define LAST_SIDE 0xfe
#define ROUTE_POINTS ((struct spawn_point *)route_records)

static struct spawn_point *point_at(short index)
{
    return &ROUTE_POINTS[index];
}


/*
 * @00033790: connects link `link` of the route point `slot`, whose code says
 * at which side of its block it leaves (0xfc to 0xfe, and 0xfb), to a point
 * of the block that lies against that side. Such a point needs a link with
 * the opposite code, and the one with the smallest distance along the common
 * edge is taken. Both links then get the other point and the sum of the two
 * costs. When there is none, the link is closed (NO_LINK).
 *
 * That the closing part takes the points through point_at is inferred: with
 * plain addresses some registers there differ from the original.
 */
void join_route_points(short slot, short link, short code)
{
    short low_2;
    short next;
    short own_block;
    short across;
    short k;
    short low;
    short high;
    short edge;
    short block;
    short i;
    short cost;
    short edge_2;
    short high_2;
    short pos;
    short best_point;
    struct spawn_point *to;
    unsigned char *bounds;
    struct spawn_point *from;
    short best;
    short best_link;
    struct spawn_point *point;

    best = FAR_AWAY;
    own_block = ROUTE_POINTS[slot].block;
    bounds = block_bounds;
    if (code == 0xfe || code == 0xfc) {
        low = block_bounds[own_block * 4 + 1];
        high = block_bounds[own_block * 4 + 3];
        across = ROUTE_POINTS[slot].x;
        if (code == 0xfe) {
            edge = block_bounds[own_block * 4] - 1;
        } else {
            edge = block_bounds[own_block * 4 + 2] + 1;
        }
    } else {
        low = block_bounds[own_block * 4];
        high = block_bounds[own_block * 4 + 2];
        across = ROUTE_POINTS[slot].y;
        if (code == 0xfd) {
            edge = block_bounds[own_block * 4 + 3] + 1;
        } else {
            edge = block_bounds[own_block * 4 + 1] - 1;
        }
    }
    for (block = 0; block < rect_entry_count; block++, bounds += 4) {
        if (block != own_block) {
            if (code == 0xfe || code == 0xfc) {
                low_2 = bounds[1];
                high_2 = bounds[3];
                if (code == 0xfe) {
                    edge_2 = bounds[2];
                } else {
                    edge_2 = bounds[0];
                }
            } else {
                low_2 = bounds[0];
                high_2 = bounds[2];
                if (code == 0xfd) {
                    edge_2 = bounds[1];
                } else {
                    edge_2 = bounds[3];
                }
            }
            if (edge_2 == edge && high_2 > low && low_2 < high) {
                point = ROUTE_POINTS;
                for (i = 0; i < route_count; i++, point++) {
                    if (point->block == block) {
                        if (code == 0xfe || code == 0xfc) {
                            pos = point->x;
                        } else {
                            pos = point->y;
                        }
                        if (pos >= low && pos <= high
                            && across >= low_2 && across <= high_2) {
                            for (k = 0; k < LINK_COUNT; k++) {
                                next = point->links[k][0];
                                if (next > LAST_POINT && next < NO_LINK) {
                                    next += 2;
                                    if (next > LAST_SIDE) {
                                        next -= 4;
                                    }
                                    if (next == code
                                        && abs(pos - across) < best) {
                                        best_point = i;
                                        best_link = k;
                                        best = abs(pos - across);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (best < FAR_AWAY) {
        from = point_at(slot);
        to = point_at(best_point);
        cost = from->links[link][1] + to->links[best_link][1];
        from->links[link][0] = best_point;
        from->links[link][1] = cost;
        to->links[best_link][0] = slot;
        to->links[best_link][1] = cost;
    } else {
        ROUTE_POINTS[slot].links[link][0] = NO_LINK;
    }
}
