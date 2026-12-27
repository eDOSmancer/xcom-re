#include "game.h"

/*
 * @000209a0: subtract amount from one counter of a unit record (base.dat,
 * baselist). The entry of purchase_table chooses the counter: kind 0 is
 * a word of the stores, kind 3 the scientists, kind 4 the engineers.
 */
void reduce_unit_counter(short entry, short amount, short unit)
{
    struct kind_entry20 *e;
    struct base_rec *u;

    e = &purchase_table[entry];
    if (e->kind == 0) {
        u = &baselist[unit];
        u->stores[e->index] -= amount;
        return;
    }
    if (e->kind == 3) {
        u = &baselist[unit];
        u->scientists -= amount;
        return;
    }
    if (e->kind == 4) {
        u = &baselist[unit];
        u->engineers -= amount;
    }
}
