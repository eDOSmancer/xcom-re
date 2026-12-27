#include "game.h"

#define ROUTE_POINTS ((struct spawn_point *)route_records)
#define LINK_COUNT 5    /* the links of a record, 3 bytes each, from byte 4 */
#define LINK_NONE 0xff  /* a link that ends the list */
#define FAR_AWAY 100


/*
 * Leaves no code, but the original starts a new block of instructions where
 * it is called. Inferred: a debugging aid that was empty in the shipped game,
 * like do_nothing.
 */
static void debug_hook(void)
{
}


/*
 * @0001bc60: find the record of route_records on level z that a walk to
 * (x, y) should head for. The five records nearest to the current place are
 * collected first; the one that stands at (x, y) wins, or else the one with
 * the cheapest way to it that has a link the current unit can use.
 * Returns the record's number, or -1.
 * `worst` holds the largest of the five distances, later it tells whether
 * a link of the record can be used.
 */
short find_route_point_near(short x, short y, short z)
{
    short worst;
    struct spawn_point *point;
    short least;
    short k;
    short nearest[LINK_COUNT] = {-1, -1, -1, -1, -1};
    short i;
    short j;
    short result;
    short distances[LINK_COUNT] = {
        FAR_AWAY, FAR_AWAY, FAR_AWAY, FAR_AWAY, FAR_AWAY
    };
    short distance;

    debug_hook();
    result = -1;
    worst = FAR_AWAY;
    point = ROUTE_POINTS;
    i = 0;
    if (route_count > 0) {
        do {
            if (point->level == z) {
                distance = setup_line_and_sum(current_y, current_x,
                        point->y, point->x);
                if (distance < worst) {
                    worst = 0;
                    for (j = 0; j < LINK_COUNT; j++) {
                        if (distances[j] >= worst) {
                            result = j;
                            worst = distances[j];
                        }
                    }
                    distances[result] = distance;
                    nearest[result] = i;
                }
            }
            point++;
            i++;
        } while (i < route_count);
    }
    if (worst != FAR_AWAY) {
        least = FAR_AWAY;
        result = -1;
        for (k = 0; k < LINK_COUNT; k++) {
            point = &ROUTE_POINTS[nearest[k]];
            if (point->y == x && point->x == y) {
                result = nearest[k];
                break;
            }
            if (current_entry->in_group) {
                distance = find_path_2x2(point->y, point->x,
                                    point->level);
            } else {
                distance = find_path(point->y, point->x,
                                    point->level);
            }
            if (distance != 0 && distance < least) {
                worst = 0;
                for (j = 0; j < LINK_COUNT; j++) {
                    if (point->links[j][0] == LINK_NONE) {
                        break;
                    }
                    worst = 1;
                    if ((point->links[j][0] & 1) && !current_unit->bit_1) {
                        worst = 0;
                    }
                    if ((point->links[j][0] & 2) && current_entry->in_group) {
                        worst = 0;
                    } else if (worst != 0) {
                        break;
                    }
                }
                if (worst != 0) {
                    least = distance;
                    result = nearest[k];
                }
            }
        }
    }
    return result;
}
