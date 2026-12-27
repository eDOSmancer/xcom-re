#include "game.h"

#define LINK_COUNT 5
#define LINK_USED 8          /* flag: the search has been through this link */
#define MAX_COST 100
#define NO_ROUTE 0xff
#define ROUTE_POINTS ((struct spawn_point *)route_records)

/*
 * @00041690: depth-first search over the links of ROUTE_POINTS from the point
 * `start`, with choose_link_toward giving the next point and its cost. The
 * steps are kept in route_steps and counted in route_last_index. Every time
 * `goal` is reached at a lower cost than the best so far (best_route_cost) the
 * route is copied to the table. The used flag of a point's links is cleared at
 * the start and when the point is left. Returns the best cost, or 0 when there
 * is no route.
 */
short find_route(short start, short goal, unsigned char units, short use_table)
{
    struct route_step *step = (struct route_step *)route_steps;
    struct spawn_point *node = ROUTE_POINTS;
    unsigned char next;
    short k;
    short i;
    unsigned char found = 0;

    if (DAT_00071c4c != 0) {
        trace_point(14);
    }
    step->cost = 0;
    best_route_cost = MAX_COST;
    route_last_index = 0;
    step->node = start;
    for (i = 0; i < route_count; i++, node++) {
        for (k = 0; k < LINK_COUNT; k++) {
            node->links[k][2] &= ~LINK_USED;
        }
    }
    while (route_last_index != -1) {
        next = choose_link_toward(step->node, goal, units, step->cost,
                                  use_table);
        if (next == NO_ROUTE) {
            node = &ROUTE_POINTS[step->node];
            for (k = 0; k < LINK_COUNT; k++) {
                node->links[k][2] &= ~LINK_USED;
            }
            route_last_index--;
            step--;
            route_cost = step->cost;
        } else {
            step++;
            step->cost = route_cost;
            step->node = next;
            route_last_index++;
            if (next == goal) {
                if (route_cost < best_route_cost) {
                    copy_record_bytes_to_table();
                    found = 1;
                }
            }
        }
    }
    if (found == 0) {
        best_route_cost = 0;
    }
    if (DAT_00071c4c != 0) {
        trace_point(15);
    }
    return best_route_cost;
}
