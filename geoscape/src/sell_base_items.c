#include "game.h"

#define ITEM_COUNT 91        /* entries of purchase_table */
#define SLOT_COUNT 50
#define SOLDIER_COUNT 250
#define UNIT_STORES 55       /* stores of a unit that go to the base */
#define MARKED 2             /* transfer_base or transfer_state: sold */

/*
 * @000335d0: sale screen of a base. The list lets the player mark soldiers
 * (rows below 250), slots of location (the next 50) and a number of each
 * kind of purchase_table. sales_value is the value of what is marked. On
 * button 1 the value is added to funds and what is marked leaves the base:
 * the stores of a sold craft go back to the base and its soldiers get no
 * craft. Button 2 leaves without a sale. All marks are cleared at the end.
 */
void sell_base_items(short base)
{
    short first;
    short running;
    short i;
    short index;
    short item;
    short j;
    struct slot_entry *slot;
    struct unit_rec *unit;
    struct soldier_rec *soldier;
    struct kind_entry20 *entry;

    first = 0;
    running = 1;
    sales_value = 0;
    clear_screen(1);
    shown_base = base;
    for (i = 0; i < ITEM_COUNT; i++) {
        purchase_table[i].quantity = 0;
    }
    while (running != 0) {
        run_list_screen(sell_list_screen, 0, first);
        first = list_first_row;
        if (picked_button == 2) {
            break;
        }
        if (picked_button == 1) {
            funds += sales_value;
            for (j = 0, slot = location; j < SLOT_COUNT; j++, slot++) {
                if (slot->kind == MARKED && slot->transfer_state == MARKED) {
                    slot->kind = 0;
                    unit = &craftlist[slot->unit];
                    unit->kind = -1;
                    for (item = 0, soldier = soldierlist;
                         item < SOLDIER_COUNT; item++, soldier++) {
                        if (soldier->rank != -1 && soldier->craft == j) {
                            soldier->craft = -1;
                        }
                    }
                    for (index = 0; index < UNIT_STORES; index++) {
                        baselist[shown_base].stores[10 + index] +=
                            unit->carried_items[index];
                    }
                }
            }
            for (item = 0, soldier = soldierlist; item < SOLDIER_COUNT;
                 item++, soldier++) {
                if (soldier->rank != -1 && soldier->transfer_base == MARKED) {
                    soldier->rank = -1;
                }
            }
            baselist[base].scientists -= purchase_table[1].quantity;
            baselist[base].engineers -= purchase_table[2].quantity;
            for (j = 0, entry = purchase_table; j < ITEM_COUNT; j++, entry++) {
                if (entry->kind == 0 && entry->quantity != 0) {
                    baselist[base].stores[entry->index] -= entry->quantity;
                }
            }
            running = 0;
        } else if (mark_clicked != 0) {
            index = picked_item - SOLDIER_COUNT;
            item = picked_item - (SOLDIER_COUNT + SLOT_COUNT);
            if (mark_clicked == 1) {
                if (picked_item < SOLDIER_COUNT) {
                    soldierlist[picked_item].transfer_base = MARKED;
                } else {
                    picked_item = index;
                    if (picked_item < SLOT_COUNT) {
                        location[picked_item].transfer_state = MARKED;
                    } else {
                        picked_item = item;
                        if (purchase_table[picked_item].quantity
                            < remaining_count(picked_item, shown_base)) {
                            purchase_table[picked_item].quantity++;
                            sales_value +=
                                purchase_table[picked_item].sell_price;
                        }
                    }
                }
            } else {
                if (picked_item < SOLDIER_COUNT) {
                    soldierlist[picked_item].transfer_base = 0;
                } else {
                    picked_item = index;
                    if (picked_item < SLOT_COUNT) {
                        location[picked_item].transfer_state = 0;
                    } else {
                        picked_item = item;
                        if (purchase_table[picked_item].quantity != 0) {
                            purchase_table[picked_item].quantity--;
                            sales_value -=
                                purchase_table[picked_item].sell_price;
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < SOLDIER_COUNT; i++) {
        if (soldierlist[i].transfer_base == MARKED) {
            soldierlist[i].transfer_base = 0;
        }
    }
    for (i = 0; i < SLOT_COUNT; i++) {
        if (location[i].transfer_state == MARKED) {
            location[i].transfer_state = 0;
        }
    }
    clear_screen(1);
}
