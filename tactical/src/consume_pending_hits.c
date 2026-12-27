#include "game.h"

#define PENDING_COUNT 20
#define USED_UP (-1)

/*
 * @00035e70: look through the pending hits for one that lies next to the cell
 * (x, y) on level z (one cell of slack in x and y). Such a hit is used up and
 * passed to play_effect with the data of its kind.
 */
void consume_pending_hits(short x, short y, short z)
{
    signed char *rec;
    short i;
    struct battle_item_kind *kind;
    int id;
    short damage;
    struct pending_hit *ph;

    ph = pending_hit_slots;
    for (i = 0; i < PENDING_COUNT; i++, ph++) {
        if (ph->active == 0) {
            continue;
        }
        rec = ph->rec;
        if (rec[3] != z || rec[4] != -1) {
            continue;
        }
        if (x < rec[1] - 1 || x > rec[1] + 1) {
            continue;
        }
        if (y < rec[2] - 1 || y > rec[2] + 1) {
            continue;
        }
        id = rec[0];
        kind = &item_kinds[id];
        ph->active = 0;
        if (rec[0] == USED_UP) {
            continue;
        }
        rec[0] = USED_UP;
        damage = kind->damage;
        play_effect(rec[2], rec[1], rec[3], damage, 2, 5, 0);
    }
}
