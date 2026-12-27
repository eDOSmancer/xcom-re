#include "game.h"

/*
 * @00025a90: with reselecting set, picks the best entry again as long as
 * the current unit may act and the entry is not yet the current one.
 * Returns 1 when the choice changed at least once.
 */
short reselect_current_entry(void)
{
    int result;
    short sel;
    short ready;

    no_op(0x12);
    reselecting = 1;
    ready = collect_entries_in_range();
    result = 0;
    if (!(current_entry->bit_6 != 0 && current_entry->side == 1 &&
          DAT_00073a48 == 1) && ready != 0) {
        sel = pick_best_entry();
        if (current_unit->bit_0 != 0 && sel != current_index) {
            current_unit->bit_0 = 0;
        }
        while (sel != current_index && current_unit->health != 0 &&
               current_entry->is_active != 0) {
            current_unit->bit_0 = 0;
            if (start_unit_attack(sel) == 0) {
                break;
            }
            sel = pick_best_entry();
            result = 1;
        }
    }
    reselecting = 0;
    no_op(0x13);
    return result;
}
