#include "game.h"

/*
 * @00025fa0: walk the list entry_list (ended by -1). For each entry whose
 * unit has a non-zero byte at +0d, whose entry has is_active set and
 * for which can_unit_attack answers non-zero, take the value
 * (byte +0c * byte +10) / byte +19 of the unit and keep the entry with the
 * largest value. The current unit (current_unit) is then compared with that
 * value: if it is not larger, the winning entry's unit gets its counter at
 * +50 raised, unless the entry's side is set. Returns the entry chosen.
 */
short pick_best_entry(void)
{
    short best;
    short best_value;

    short *p;
    struct entry14 *entry;
    struct battle_unit *unit;

    best = -1;
    best_value = -1;
    p = entry_list;
    while (*p != -1) {
        entry = &entries[*p];
        unit = entry->source;
        if (unit->health > 0 && entry->is_active != 0
            && can_unit_attack(*p) != 0) {
            if (unit->time_units * unit->reactions / unit->max_time_units
                > best_value) {
                best_value = unit->time_units * unit->reactions
                    / unit->max_time_units;
                best = *p;
            }
        }
        p++;
    }
    if (current_unit->time_units * current_unit->reactions
        / current_unit->max_time_units > best_value) {
        best = current_index;
    } else if (entries[best].side == 0) {
        unit = entries[best].source;
        unit->reactions_xp++;
    }
    return best;
}
