#include <string.h>
#include "game.h"

#define SOLDIER_COUNT 250
#define SLOT_COUNT 50
#define ITEM_COUNT 91        /* entries of purchase_table */
#define ALIEN_COUNT 50
#define GRID 6
#define CONTAINMENT 8        /* module that holds aliens */
#define UNDER_WAY 1          /* transfer_base, transfer_state or field_0b */
#define MARKED 2             /* the same: chosen on this screen */

/*
 * @0001f280: sends soldiers, craft, stores and aliens from base `base` to
 * another one. The player first picks that base (`target`), then marks what
 * to send on the list of transfer_pick_screen; the free space of the target
 * for soldiers, craft and stores is counted down here. The first button
 * shows the cost, and after a yes every marked thing gets a transfer record
 * with the hours that the way takes. At the end all marks that are left are
 * taken away. Inferred: the names of the locals; `destination` is a copy of
 * `target` that the original keeps too.
 * Fault of the original: `text` is too short for the German text 852 (32
 * characters) with a base name of 8 or more. From 12 characters on the end
 * of the text lands in `target`, which lies behind it on the stack, and the
 * goods go to another slot. The order of the declarations keeps `target` in
 * that place.
 */
void run_transfer_screen(short base)
{
    short hours;
    short left;
    short has_containment;
    short quarters;
    short alien_pick;
    short stores;
    short top;
    struct transfer_rec *rec;
    short first;
    int distance;
    char text[40];
    short choice;
    short col;
    int cost;
    short slot_pick;
    short weight;
    short destination;
    short width;
    short target;
    short running;
    short height;
    short hangars;
    short small;
    short item_pick;
    short i;
    short j;
    short unit;
    short row;

    running = 1;
    first = 0;
    clear_screen(1);
    shown_base = base;
    for (i = 0; i < ITEM_COUNT; i++) {
        purchase_table[i].quantity = 0;
    }
    while (running != 0) {
        run_list_screen(list_other_base_slots, 0, 0);
        if (picked_button == 1) {
            break;
        }
        target = picked_item;
        picked_base = location[picked_item].unit;
        hangars = count_free_hangars(target);
        quarters = base_totals(target);
        stores = base_score(target);
        has_containment = 0;
        for (row = 0; row < GRID; row++) {
            for (col = 0; col < GRID; col++) {
                if (baselist[picked_base].module[row][col] == CONTAINMENT
                    && baselist[picked_base].days_left[row][col] == 0) {
                    has_containment = 1;
                    break;
                }
            }
            if (has_containment != 0) {
                break;
            }
        }
        wait_for_flag();
        while (running != 0) {
            run_list_screen(transfer_pick_screen, 0, first);
            first = list_first_row;
            if (picked_button == 2) {
                running = 0;
                break;
            }
            if (picked_button == 1) {
                cost = transfer_cost(base, target);
                wait_for_flag();
                top = 60;
                left = 0;
                height = 80;
                width = 320;
                load_background_picture(13);
                load_palette_set(7);
                draw_box(top, left, height, width, 0xd6);
                if (settings.language == 0) {
                    text_centre_x = 130;
                    small = 0;
                } else {
                    text_centre_x = 140;
                    small = 1;
                }
                strcpy(text, game_text[852]);
                strcat(text, baselist[picked_base].name);
                text_centre_x = 160;
                draw_text(text, 0xdb, top + 15, left + 10, small);
                draw_text(game_text[152], 0xdb, top + 35, left + 110, 0);
                draw_text("$", 0xf2, top + 35, left + 170, 0);
                print_decimal(cost, 0xf2, text_x, 0);
                box_count = 0;
                draw_button(top + height - 25, left + 16, 16, width / 2 - 32,
                    0xf7, game_text[77]);
                draw_button(top + height - 25, left + width / 2 + 16, 16,
                    width / 2 - 32, 0xf7, game_text[50]);
                copy_to_screen(1);
                do {
                    choice = poll_button_click();
                } while (choice == 0);
                if (choice == 1) {
                    if (cost > funds) {
                        show_text_screen(6, 0xf2);
                    } else {
                        funds -= cost;
                        destination = target;
                        distance = globe_distance(
                            location[selected_base].longitude,
                            location[selected_base].latitude,
                            location[destination].longitude,
                            location[destination].latitude);
                        distance *= 5;
                        hours = distance / 1000 + 6;
                        for (i = 0; i < SOLDIER_COUNT; i++) {
                            if (soldierlist[i].rank != -1
                                && soldierlist[i].transfer_base == MARKED) {
                                soldierlist[i].transfer_base = UNDER_WAY;
                                rec = find_transfer_record();
                                if (rec != NULL) {
                                    rec->from_base = selected_base;
                                    rec->to_base = destination;
                                    rec->hours_left = hours;
                                    rec->kind = 2;
                                    rec->item = i;
                                    rec->quantity = 1;
                                    soldierlist[i].in_psi_lab = 0;
                                    soldierlist[i].base = -1;
                                } else {
                                    soldierlist[i].transfer_base = 0;
                                }
                            }
                        }
                        for (i = 0; i < SLOT_COUNT; i++) {
                            if (location[i].transfer_state == MARKED
                                && location[i].kind != 0) {
                                location[i].transfer_state = UNDER_WAY;
                                rec = find_transfer_record();
                                if (rec != NULL) {
                                    rec->from_base = selected_base;
                                    rec->to_base = destination;
                                    rec->hours_left = hours;
                                    rec->kind = 1;
                                    rec->item = i;
                                    rec->quantity = 1;
                                    unit = location[i].unit;
                                    craftlist[unit].base_slot = -1;
                                    for (j = 0; j < SOLDIER_COUNT; j++) {
                                        if (soldierlist[j].rank != -1
                                            && soldierlist[j].craft == i) {
                                            soldierlist[j].transfer_base
                                                = UNDER_WAY;
                                            rec = find_transfer_record();
                                            if (rec != NULL) {
                                                rec->from_base = selected_base;
                                                rec->to_base = destination;
                                                rec->hours_left = hours;
                                                rec->kind = 2;
                                                rec->item = j;
                                                rec->quantity = 1;
                                                soldierlist[j].in_psi_lab = 0;
                                                soldierlist[j].base = -1;
                                            } else {
                                                soldierlist[j].transfer_base
                                                    = 0;
                                                soldierlist[j].craft = -1;
                                            }
                                        }
                                    }
                                } else {
                                    location[i].transfer_state = 0;
                                }
                            }
                        }
                        for (i = 0; i < ITEM_COUNT; i++) {
                            if (purchase_table[i].quantity != 0) {
                                rec = find_transfer_record();
                                if (rec != NULL) {
                                    rec->from_base = selected_base;
                                    rec->to_base = destination;
                                    rec->hours_left = hours;
                                    rec->kind = purchase_table[i].kind;
                                    rec->item = purchase_table[i].index;
                                    rec->quantity = purchase_table[i].quantity;
                                    reduce_unit_counter(i,
                                        purchase_table[i].quantity,
                                        shown_base);
                                }
                            }
                        }
                        for (i = 0; i < ALIEN_COUNT; i++) {
                            if (alienstore[i].field_0b == MARKED
                                && alienstore[i].first != 0) {
                                alienstore[i].field_0b = UNDER_WAY;
                                rec = find_transfer_record();
                                if (rec != NULL) {
                                    rec->kind = 5;
                                    rec->item = i;
                                    rec->quantity = 1;
                                    rec->from_base = selected_base;
                                    rec->to_base = destination;
                                    rec->hours_left = hours;
                                    alienstore[i].base = 0xff;
                                } else {
                                    alienstore[i].field_0b = 0;
                                }
                            }
                        }
                        for (i = 0; i < ITEM_COUNT; i++) {
                            purchase_table[i].quantity = 0;
                        }
                    }
                }
            } else if (mark_clicked != 0) {
                slot_pick = picked_item - SOLDIER_COUNT;
                item_pick = picked_item - (SOLDIER_COUNT + SLOT_COUNT);
                alien_pick = picked_item
                    - (SOLDIER_COUNT + SLOT_COUNT + ITEM_COUNT);
                if (mark_clicked == 1) {
                    if (picked_item < SOLDIER_COUNT) {
                        if (quarters != 0) {
                            soldierlist[picked_item].transfer_base = MARKED;
                            quarters--;
                        } else {
                            show_text_screen(4, 0xf2);
                        }
                    } else {
                        picked_item = slot_pick;
                        if (picked_item < SLOT_COUNT) {
                            if (hangars != 0) {
                                if (count_craft_soldiers(picked_item)
                                    <= quarters) {
                                    hangars--;
                                    location[picked_item].transfer_state =
                                        MARKED;
                                    quarters -=
                                        count_craft_soldiers(picked_item);
                                } else {
                                    show_text_screen(15, 0xf2);
                                }
                            } else {
                                show_text_screen(2, 0xf2);
                            }
                        } else {
                            picked_item = item_pick;
                            if (picked_item < ITEM_COUNT) {
                                if (purchase_table[picked_item].quantity
                                    < remaining_count(picked_item,
                                        shown_base)) {
                                    if (picked_item == 1
                                        || picked_item == 2) {
                                        if (quarters != 0) {
                                            purchase_table[
                                                picked_item].quantity++;
                                            quarters--;
                                        } else {
                                            show_text_screen(4, 0xf2);
                                        }
                                    } else {
                                        weight = store_weights[
                                            purchase_table[picked_item].index];
                                        if (weight <= stores) {
                                            stores -= weight;
                                            purchase_table[
                                                picked_item].quantity++;
                                        } else {
                                            show_text_screen(9, 0xf2);
                                        }
                                    }
                                }
                            } else {
                                picked_item = alien_pick;
                                if (has_containment != 0) {
                                    alienstore[picked_item].field_0b = MARKED;
                                } else {
                                    show_text_screen(14, 0xf2);
                                }
                            }
                        }
                    }
                } else {
                    if (picked_item < SOLDIER_COUNT) {
                        soldierlist[picked_item].transfer_base = 0;
                        quarters++;
                    } else {
                        picked_item = slot_pick;
                        if (picked_item < SLOT_COUNT) {
                            hangars++;
                            location[picked_item].transfer_state = 0;
                            quarters += count_craft_soldiers(picked_item);
                        } else {
                            picked_item = item_pick;
                            if (picked_item < ITEM_COUNT) {
                                if (purchase_table[picked_item].quantity
                                    != 0) {
                                    if (picked_item == 1
                                        || picked_item == 2) {
                                        quarters++;
                                    } else {
                                        stores += store_weights[
                                            purchase_table[picked_item].index];
                                    }
                                    purchase_table[picked_item].quantity--;
                                }
                            } else {
                                picked_item = alien_pick;
                                if (picked_item < ALIEN_COUNT) {
                                    alienstore[picked_item].field_0b = 0;
                                }
                            }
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
    for (i = 0; i < ALIEN_COUNT; i++) {
        if (alienstore[i].field_0b == MARKED) {
            alienstore[i].field_0b = 0;
        }
    }
    clear_screen(1);
}
