#include "game.h"

#define ENTRY_COUNT 80
#define KIND_COUNT 7      /* kinds of unit tried in turn for one entry */
#define LAST_KIND 6
#define MAX_CHOICES 30
#define RANDOM_FIELD_0A 7
/* flags_13 of a spawn point */
#define SPAWN_NEEDS_SPECIAL 1  /* only for a unit with bit_1 */
#define SPAWN_NOT_IN_GROUP 2
#define SPAWN_TAKEN 8          /* chosen in this pass */
#define NO_SLOT (-1)
#define NO_VALUE 0xff

/*
 * @00033b20: puts each free entry (position -1) of the unit table on a
 * place from the 24-byte list. The kinds from the entry's table are tried in
 * turn; the list is searched for unused places of that kind, one of them is
 * picked at random and its position is copied to the entry (and to the
 * other three of a group). When the entry belongs to a unit that is on its
 * way in (side), it is also registered with the key slots. If no kind
 * fits the entry loses its bit_1 (and the three of its group).
 */
void place_entries_on_spawn_points(void)
{
    unsigned char choice[MAX_CHOICES];
    struct entry14 *entry = entries;
    struct battle_unit *unit;
    struct spawn_point *point = (struct spawn_point *)route_records;
    struct key_slot *ks;
    short n;
    short key;
    short pick;
    short ok;
    short count;
    short i;
    short kind;
    short e;

    for (count = 0; count < route_count; count++, point++) {
        point->flags_13 &= ~SPAWN_TAKEN;
    }
    for (e = 0; e < ENTRY_COUNT; e++, entry++) {
        if (!entry->is_active || entry->y != NO_SLOT
            || (entry->in_group && entry->part != 0)) {
            continue;
        }
        unit = entry->source;
        for (n = 0; n < KIND_COUNT; n++) {
            if (entry->side == 0) {
                kind = kinds_by_unit_type[8][n];
            } else {
                kind = kinds_by_unit_type[unit->rank][n];
            }
            if (unit->field_2b != 0) {
                kind = 0;
                n = LAST_KIND;
            }
            count = 0;
            point = (struct spawn_point *)route_records;
            for (i = 0; i < route_count; i++, point++) {
                if (point->in_use != 0 && point->fit_kind == kind
                    && !(point->flags_13 & SPAWN_TAKEN)) {
                    ok = 1;
                    if ((point->flags_13 & SPAWN_NEEDS_SPECIAL)
                        && !unit->bit_1) {
                        ok = 0;
                    }
                    if ((!(point->flags_13 & SPAWN_NOT_IN_GROUP)
                         || !entry->in_group) && ok
                        && point->in_use != 0 && count < MAX_CHOICES) {
                        choice[count++] = i;
                    }
                }
            }
            if (count != 0) {
                pick = choice[random_upto(count - 1)];
                point = (struct spawn_point *)route_records + pick;
                point->flags_13 += SPAWN_TAKEN;
                entry->y = point->y;
                entry->x = point->x;
                entry->level = point->level;
                if (entry->in_group) {
                    entry[1].y = point->y;
                    entry[1].x = point->x + 1;
                    entry[1].level = point->level;
                    entry[2].y = point->y + 1;
                    entry[2].x = point->x;
                    entry[2].level = point->level;
                    entry[3].y = point->y + 1;
                    entry[3].x = point->x + 1;
                    entry[3].level = point->level;
                }
                unit->facing = random_upto(RANDOM_FIELD_0A);
                if (entry->side >= 1 && DAT_00073a48 == 1) {
                    if (kind == 0) {
                        unit->field_2b = 1;
                    }
                    unit->route_index = NO_VALUE;
                    unit->route_pos = pick;
                    set_current_entry(e);
                    unit->route_index = pick_unit_record(e);
                    key = rate_key_slots();
                    if (key != -1) {
                        if ((ks = &key_slots[key])->hand != 0) {
                            mark_slot_for_current_entry(key);
                        }
                        if ((short)slot_is_linked(key) == 0) {
                            give_key_slot(key);
                        }
                    } else {
                        key = find_key_slot_with_field_33();
                        if (key != -1 && find_linked_slot(key) != -1) {
                            mark_slot_for_current_entry(key);
                            if ((short)slot_is_linked(key) == 0) {
                                give_key_slot(key);
                            }
                        }
                    }
                }
                break;
            }
            if (n == LAST_KIND) {
                entry->is_active = 0;
                if (entry->in_group) {
                    entry[1].is_active = 0;
                    entry[2].is_active = 0;
                    entry[3].is_active = 0;
                }
            }
        }
    }
}
