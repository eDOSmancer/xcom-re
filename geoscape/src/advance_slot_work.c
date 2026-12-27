#include "game.h"

/*
 * @0002bba0: advances the work of the first 50 slots. A slot in state 2 with
 * no flag set and a unit in state 3 gets its work counted up; when the work
 * reaches the limit in fuel_limit_table the unit goes to state 4 and the two
 * counters units_to_restock and units_timed_out are updated. Slots that wait
 * for a base count the base's DAT_d8 down instead.
 */
void advance_slot_work(void)
{
    struct slot_entry *slot;
    struct unit_rec *unit;
    struct base_rec *base;
    short work;
    short i;

    for (i = 0, slot = location; i < 50; i++, slot++) {
        if (slot->kind == 2 && slot->transfer_state == 0) {
            unit = &craftlist[slot->unit];
            if (unit->work_state == 3) {
                work = unit->kind;
                if (work == 0 || work == 3) {
                    unit->fuel += 50;
                    if (unit->fuel >= fuel_limit_table[work * 14]) {
                        units_timed_out--;
                        unit->fuel = fuel_limit_table[work * 14];
                        unit->work_state = 4;
                        units_to_restock++;
                    }
                } else {
                    base = &baselist[location[unit->base_slot].unit];
                    if (base->stores[60] == 0) {
                        if (unit->is_waiting_stock == 0) {
                            show_unit_screen(i, 60);
                        }
                        unit->is_waiting_stock = 1;
                    } else {
                        base->stores[60]--;
                        unit->fuel += 5;
                        if (unit->fuel >= fuel_limit_table[work * 14]) {
                            unit->is_waiting_stock = 0;
                            unit->fuel = fuel_limit_table[work * 14];
                            unit->work_state = 4;
                            units_timed_out--;
                            units_to_restock++;
                        }
                    }
                }
            }
        }
    }
}
