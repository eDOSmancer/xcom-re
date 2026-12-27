#include "game.h"

#define SLOT_COUNT 50
#define SLOT_BASE 3          /* a base of the player */
#define TRANSFER_COUNT 100
#define PROJECT_COUNT 35
#define BASE_COUNT 8
#define MATERIALS 3
#define NO_MATERIAL 0xff
#define FIRST_CRAFT 200      /* graphic ids from here on are craft */
#define FROM_SHOP 0xfd       /* from_base values from here on: bought */

/*
 * @0002a7e0: the work of every hour. Slots of the kinds 5 and 8 count down
 * their time and go away, unless a craft in service is still bound for them;
 * transfers count down, are announced in their last hour and handed over to
 * their base when it is gone; the production projects of every base go on,
 * finished items are stored or put into a hangar, and the player is told
 * when a project ends or lacks materials or money.
 */
void update_hourly(void)
{
    struct slot_entry *slot;
    struct slot_entry *entry;
    struct unit_rec *ship;
    struct base_rec *rec;
    struct production_rec *work;
    short kinds[MATERIALS];     /* items one product needs, or NO_MATERIAL */
    short amounts[MATERIALS];
    short i;
    short j;
    short k;
    short found;
    short done;
    short to;                   /* slot of the base that gets the transfer */
    short base;                 /* number of a base in base.dat */
    short item;
    short craft_slot;
    short craft;
    short project;
    short lacking;              /* 1: a material is short, 2: money */

    for (i = 0, slot = location; i < SLOT_COUNT; i++, slot++) {
        if (slot->kind == 5 || slot->kind == 8) {
            slot->travel_time--;
            if (slot->travel_time == 0) {
                found = 0;
                for (j = 0, entry = location; j < SLOT_COUNT; j++, entry++) {
                    if (entry->kind == 2 && craftlist[entry->unit].active != 0
                        && i == craftlist[entry->unit].slot) {
                        found = 1;
                    }
                }
                if (found == 0) {
                    if (slot->kind == 8) {
                        add_to_second_totals(slot->longitude, slot->latitude,
                            1000);
                    }
                    slot->kind = 0;
                    craftlist[slot->unit].kind = -1;
                } else {
                    slot->travel_time = 3;
                }
            }
        }
    }

    done = 0;
    for (i = 0; i < TRANSFER_COUNT; i++) {
        if (transfer[i].quantity != 0 && transfer[i].hours_left == 1) {
            done = 1;
            break;
        }
    }
    if (done != 0) {
        wait_for_flag();
        done = 0;
        while (done == 0) {
            run_list_screen(transfer_overview_screen, 1, 0);
            if (picked_button != 0) {
                done = 1;
            }
            if (picked_button == 2) {
                time_steps_left = 1;
                time_scale = 1;
            }
            redraw_needed = 1;
        }
    }

    for (k = 0; k < TRANSFER_COUNT; k++) {
        if (transfer[k].quantity == 0) {
            continue;
        }
        if (--transfer[k].hours_left != 0) {
            continue;
        }
        to = transfer[k].to_base;
        base = location[to].unit;
        if (transfer[k].kind == 0) {
            item = transfer[k].item;
            baselist[base].stores[item] += transfer[k].quantity;
        }
        if (transfer[k].kind == 1) {
            if (transfer[k].from_base < FROM_SHOP) {
                craft_slot = transfer[k].item;
                craft = location[craft_slot].unit;
                location[craft_slot].longitude = location[to].longitude;
                location[craft_slot].latitude = location[to].latitude;
                location[craft_slot].transfer_state = 0;
                ship = &craftlist[craft];
                ship->fuel = 0;
                ship->base_slot = to;
                ship->is_at_base = 1;
                ship->is_detached = 0;
            } else {
                for (j = 0; j < transfer[k].quantity; j++) {
                    spawn_unit(transfer[k].item, to);
                }
            }
        }
        if (transfer[k].kind == 2) {
            soldierlist[transfer[k].item].base = to;
            soldierlist[transfer[k].item].transfer_base = 0;
        }
        if (transfer[k].kind == 3) {
            baselist[base].scientists += transfer[k].quantity;
        }
        if (transfer[k].kind == 4) {
            baselist[base].engineers += transfer[k].quantity;
        }
        if (transfer[k].kind == 5) {
            alienstore[transfer[k].item].base = to;
            alienstore[transfer[k].item].field_0b = 0;
        }
        transfer[k].quantity = 0;
    }

    for (base = 0, rec = baselist; base < BASE_COUNT; base++, rec++) {
        if (rec->unused != 0) {
            continue;
        }
        work = &baseproduct[base];
        for (project = 0; project < PROJECT_COUNT; project++) {
            if (work->hours_left[project] == 0) {
                continue;
            }
            work->hours_left[project] -= work->engineers[project];
            if (work->hours_left[project] > 0) {
                continue;
            }
            work->hours_left[project] += product_table[project].engineer_hours;
            if (work->hours_left[project] <= 0) {
                work->hours_left[project] = 1;
            }
            work->made[project]++;
            item = product_table[project].graphic_id;
            if (item < FIRST_CRAFT) {
                baselist[base].stores[item]++;
            } else {
                for (j = 0; j < SLOT_COUNT; j++) {
                    if (location[j].kind == SLOT_BASE
                        && location[j].unit == base) {
                        break;
                    }
                }
                spawn_unit(item - FIRST_CRAFT, j);
            }
            if (work->made[project] < work->ordered[project]) {
                lacking = 0;
                for (i = 0; i < MATERIALS; i++) {
                    kinds[i] = product_table[project].sub_08[i];
                    if (kinds[i] != NO_MATERIAL) {
                        amounts[i] = product_table[project].sub_0b[i];
                        if (baselist[base].stores[kinds[i]] < amounts[i]) {
                            lacking = 1;
                        }
                    } else {
                        amounts[i] = 0;
                    }
                }
                if (funds < product_table[project].unit_cost) {
                    lacking = 2;
                }
                if (lacking != 0) {
                    work->hours_left[project] = 0;
                    work->engineers[project] = 0;
                    work->made[project] = 0;
                    work->ordered[project] = 0;
                    if (lacking == 1) {
                        show_title_screen(0, base, project);
                    } else {
                        show_title_screen(1, base, project);
                    }
                } else {
                    for (i = 0; i < MATERIALS; i++) {
                        if (kinds[i] != NO_MATERIAL) {
                            baselist[base].stores[kinds[i]] -= amounts[i];
                        }
                    }
                    funds -= product_table[project].unit_cost;
                    monthly_purchases[game_month]
                        += product_table[project].unit_cost;
                }
            } else {
                work->hours_left[project] = 0;
                work->engineers[project] = 0;
                work->made[project] = 0;
                work->ordered[project] = 0;
                show_title_screen(2, base, project);
            }
        }
    }
}
