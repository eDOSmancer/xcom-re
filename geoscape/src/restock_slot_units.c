#include "game.h"

#define SLOT_COUNT 50
#define SLOT_KIND_UNIT 2
#define STATE_READY 4         /* work done, the unit takes what it needs */
#define NO_ITEM -1
#define LAST_REAL_ITEM 3      /* kinds above this are simply filled to 100 */
#define FULL 100
#define BULK_KIND 8           /* kind whose stock counts in steps of 50 */
#define BULK_STEP 50

/*
 * @0002bdd0: for every slot in state 4, tops up both of its two stores
 * (the words at +2 and +6 of the unit, of the kinds at +1 and +5) from the
 * stock of the base it stands at. When a store cannot be filled completely
 * the unit is flagged (bit 3 / bit 4) and show_unit_screen is called once.
 * A unit that took nothing goes back to state 0.
 */
void restock_slot_units(void)
{
    short kind;
    short base;
    struct slot_entry *slot;
    short done;
    short item;
    struct unit_rec *unit;
    short i;
    short amount;
    short step;

    for (i = 0, slot = location; i < SLOT_COUNT; i++, slot++) {
        if (slot->kind != SLOT_KIND_UNIT || slot->transfer_state != 0) {
            continue;
        }
        unit = &craftlist[slot->unit];
        if (unit->work_state != STATE_READY) {
            continue;
        }
        base = location[unit->base_slot].unit;
        done = 0;

        kind = unit->weapon_1;
        if (kind != NO_ITEM) {
            if (kind > LAST_REAL_ITEM) {
                if (unit->rounds_1 < FULL) {
                    unit->rounds_1 = FULL;
                    done = 1;
                }
            } else if (unit->rounds_1 < store_items[kind].rounds) {
                item = store_items[kind].linked;
                step = 1;
                if (item == BULK_KIND) {
                    step = BULK_STEP;
                }
                amount = store_items[kind].reload_amount;
                if (baselist[base].stores[item] != 0) {
                    done = 1;
                }
                if (amount > baselist[base].stores[item] * step) {
                    amount = baselist[base].stores[item] * step;
                    if (unit->rounds_1 + amount
                        < store_items[kind].rounds) {
                        if (unit->bit_3 == 0) {
                            show_unit_screen(i, item);
                        }
                        unit->bit_3 = 1;
                    }
                }
                if (unit->rounds_1 + amount > store_items[kind].rounds) {
                    amount = store_items[kind].rounds - unit->rounds_1;
                    unit->bit_3 = 0;
                }
                unit->rounds_1 = amount + unit->rounds_1;
                if (amount != 0) {
                    amount /= step;
                    if (amount == 0) {
                        amount = 1;
                    }
                }
                baselist[base].stores[item] -= amount;
            }
        }

        kind = unit->weapon_2;
        if (done == 0 && kind != NO_ITEM) {
            if (kind > LAST_REAL_ITEM) {
                if (unit->rounds_2 < FULL) {
                    unit->rounds_2 = FULL;
                    done = 1;
                }
            } else if (unit->rounds_2 < store_items[kind].rounds) {
                item = store_items[kind].linked;
                step = 1;
                if (item == BULK_KIND) {
                    step = BULK_STEP;
                }
                amount = store_items[kind].reload_amount;
                if (baselist[base].stores[item] != 0) {
                    done = 1;
                }
                if (amount > baselist[base].stores[item] * step) {
                    amount = baselist[base].stores[item] * step;
                    if (unit->rounds_2 + amount
                        < store_items[kind].rounds) {
                        if (unit->bit_4 == 0) {
                            show_unit_screen(i, item);
                        }
                        unit->bit_4 = 1;
                    }
                }
                if (unit->rounds_2 + amount
                    > store_items[kind].rounds) {
                    amount = store_items[kind].rounds
                        - unit->rounds_2;
                    unit->bit_4 = 0;
                }
                unit->rounds_2 += amount;
                if (amount != 0) {
                    amount /= step;
                    if (amount == 0) {
                        amount = 1;
                    }
                }
                baselist[base].stores[item] -= amount;
            }
        }

        if (done == 0) {
            unit->work_state = 0;
            units_to_restock--;
        }
    }
}
