#include <stdlib.h>
#include "game.h"

#define NO_LINK 0xff
#define LINK_COUNT 5
#define LINK_USED 8          /* flag: this link has been tried */
#define LINK_UNITS 7         /* flags: which units may use the link */
#define FAR_AWAY 500
#define MODE_HOLD 0x11
#define MODE_HOLD_2 9
#define LEVEL_WEIGHT 4
#define ROUTE_POINTS ((struct spawn_point *)route_records)

/*
 * @00041840: from the point `from` of ROUTE_POINTS, picks the link that leads
 * closest to the point `to`. A link is left out, and marked as used, when its
 * cost and `spent` together are above best_route_cost, when node_entry_count
 * has entries counted at its target (only with use_table; the count is made
 * here when it is still -1), when `units` lacks one of its unit flags, or when
 * its target is already on the route route_steps. The distance is half of
 * twice the larger map difference plus the smaller one, plus four times the
 * difference in level. Returns the point that the best link leads to, or
 * NO_LINK; the link is marked, and `spent` plus its cost is left in
 * route_cost.
 *
 * `dist` holding the second difference first is inferred from the order of
 * the frame slots.
 */
unsigned char choose_link_toward(unsigned char from, unsigned char to,
    unsigned char units, short spent, short use_table)
{
    unsigned char best = NO_LINK;
    short dy;
    short dx;
    short best_i;
    short k;
    short target;
    unsigned char *step;
    struct spawn_point *node = &ROUTE_POINTS[from];
    short i;
    short dist;
    unsigned short seen;
    short best_dist = FAR_AWAY;
    struct spawn_point *next;
    unsigned char flags;
    short ok;

    if (from == to || route_last_index == MODE_HOLD
            || (face_search_active != 0 && route_last_index == MODE_HOLD_2)) {
        return NO_LINK;
    }
    for (i = 0; i < LINK_COUNT; i++) {
        if (node->links[i][0] != NO_LINK) {
            flags = node->links[i][2];
            if ((flags & LINK_USED) == 0) {
                if (spent + node->links[i][1] > best_route_cost) {
                    node->links[i][2] |= LINK_USED;
                } else {
                    ok = 1;
                    if (use_table != 0) {
                        if (node_entry_count[node->links[i][0]] == -1) {
                            next = &ROUTE_POINTS[node->links[i][0]];
                            seen = count_sector_entries(next->x,
                                    next->y, next->level);
                            node_entry_count[node->links[i][0]] = seen;
                        }
                        if (node_entry_count[node->links[i][0]] > 0) {
                            node->links[i][2] |= LINK_USED;
                            ok = 0;
                        }
                    }
                    flags &= LINK_UNITS;
                    if (flags != 0 && (units & flags) != flags) {
                        node->links[i][2] |= LINK_USED;
                        continue;
                    }
                    if (ok != 0) {
                        target = node->links[i][0];
                        step = route_steps;
                        for (k = 0; k <= route_last_index; k++, step += 4) {
                            if (target == *step) {
                                node->links[i][2] |= LINK_USED;
                                ok = 0;
                                break;
                            }
                        }
                        if (ok != 0) {
                            dx = abs(ROUTE_POINTS[target].y
                                    - ROUTE_POINTS[to].y);
                            dist = abs(ROUTE_POINTS[target].x
                                    - ROUTE_POINTS[to].x);
                            dy = dist;
                            if (dx > dy) {
                                dx *= 2;
                                dist = dx + dy;
                            } else {
                                dy *= 2;
                                dist = dx + dy;
                            }
                            dist /= 2;
                            dist += abs(ROUTE_POINTS[target].level
                                    - ROUTE_POINTS[to].level)
                                    * LEVEL_WEIGHT;
                            if (dist < best_dist) {
                                best_i = i;
                                best_dist = dist;
                                best = target;
                            }
                        }
                    }
                }
            }
        }
    }
    if (best != NO_LINK) {
        route_cost = node->links[best_i][1] + spent;
        node->links[best_i][2] |= LINK_USED;
    }
    return best;
}
