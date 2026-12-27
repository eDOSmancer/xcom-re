#include "game.h"

#define SLOTS 50
#define KIND_CRAFT 2
#define KIND_BASE 3

/*
 * @00043780: decides for each slot of kind 1 on the globe whether it is seen.
 * A craft that is out sees it within 200, a base with detection[2] always
 * within 800; other bases roll against their detection values, lowered or
 * raised by the flight mode (altitude) and the size of the unit. A hidden
 * slot that is found gets a number and is shown, a known one that nobody
 * sees any more is hidden again. Distances and rolls (out of 100) are the
 * plain numbers of the original. The start values at the declarations are
 * inferred.
 */
void update_slot_detection(void)
{
    short range;
    short j = 0;
    short y;
    short index = 0;
    short dist;
    short hit = 0;
    short chance = 0;
    short mode = 0;
    struct slot_entry *slot;
    short i;
    short x = 0;
    struct slot_entry *other;
    short flag;
    struct unit_rec *unit;

    for (i = 0, slot = location; i < SLOTS; i++, slot++) {
        if (slot->kind != 1) {
            continue;
        }
        x = slot->longitude;
        y = slot->latitude;
        unit = &craftlist[slot->unit];
        mode = unit->altitude;
        index = unit_kind_table[unit->kind].field_0e;
        range = 15 * (3 - index);
        flag = hit = 0;
        if (mode == 0) {
            range = -30;
        }
        if (mode == 1) {
            range -= 20;
        }
        if (mode == 2) {
            range -= 10;
        }
        if (mode == 4) {
            range -= 10;
        }
        other = location;
        for (j = 0; j < SLOTS; j++, other++) {
            if (other->kind == KIND_CRAFT && hit == 0) {
                index = other->unit;
                unit = &craftlist[index];
                if (unit->is_at_base == 0) {
                    dist = globe_distance(x, y, other->longitude,
                                          other->latitude);
                    if (dist < 200) {
                        hit = 1;
                    }
                }
            }
            if (other->kind == KIND_BASE) {
                index = other->unit;
                if (baselist[index].detection[2] != 0) {
                    dist = globe_distance(x, y, other->longitude,
                                          other->latitude);
                    if (dist < 800) {
                        flag = hit = 1;
                        break;
                    }
                }
                if (hit == 0) {
                    dist = globe_distance(x, y, other->longitude,
                                          other->latitude);
                    chance = 0;
                    if (dist < 750) {
                        chance = baselist[index].detection[1];
                    }
                    if (dist < 500) {
                        chance = baselist[index].detection[0];
                    }
                    if (chance != 0) {
                        if (slot->is_hidden == 0) {
                            hit = 1;
                        } else {
                            chance = chance * (range + 100) / 100;
                            if (random_upto(100) < chance) {
                                hit = 1;
                            }
                        }
                    }
                }
            }
        }
        if (hit != 0) {
            if (slot->is_hidden != 0) {
                slot->is_hidden = 0;
                unit = &craftlist[slot->unit];
                unit->bit_6 = flag;
                hidden_flying--;
                if (slot->value == 0) {
                    slot->value = next_detect_id;
                    next_detect_id++;
                    show_craft_info(i, 1);
                } else if (slot->bit_2) {
                    show_craft_info(i, 1);
                }
            }
        } else if (slot->is_hidden == 0) {
            hidden_flying++;
            confirm_slot_release(i);
            slot->is_hidden = 1;
            time_steps_left = time_scale;
        }
        if (mode == 0) {
            add_to_second_totals(slot->longitude, slot->latitude, 2);
        } else {
            add_to_second_totals(slot->longitude, slot->latitude, 1);
        }
    }
}
