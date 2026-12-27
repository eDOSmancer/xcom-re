#include "game.h"

/*
 * @0001caf0: purchase screen of base `base`. Runs the list screen until the
 * player leaves it; the pick changes the count of one entry of purchase_table
 * (kinds 1, 0 and 2 to 4 each have a limit), and leaving with picked_button
 * set to 1 pays for the counted entries and hands them over: kind 1 into
 * free slots of lease, kind 2 as transfers with a stored item, the
 * others as one transfer each. The search for a free slot of lease looks at
 * lease[item] in each of its 30 rounds, not at lease[k]: a fault of the
 * original. That the full count 0xff clears ok, and that the soldiers have a
 * counter of their own (made), is inferred.
 */
void run_purchase_screen(short base)
{
    short pick;
    short count_c;
    short item;
    short i;
    short limit_a;
    short count;
    short sum_b;
    short running;
    struct transfer_rec *rec;
    short limit_c;
    short k;
    short limit_b;
    unsigned char ok;
    int total;
    short count_a;
    short made;

    running = 1;
    pick = 0;
    limit_a = count_free_hangars(selected_base);
    count_a = 0;
    count_c = 0;
    limit_b = base_score(selected_base);
    sum_b = 0;
    limit_c = base_totals(selected_base);
    clear_screen(1);
    shown_base = base;
    for (i = 0; i < 91; i++) {
        purchase_table[i].quantity = 0;
    }
    while (running != 0) {
        run_list_screen(entry_list_screen, 0, pick);
        pick = list_first_row;
        if (picked_button != 0) {
            running = 0;
            if (picked_button == 1) {
                total = sum_entry_products();
                if (total > funds) {
                    show_text_screen(6, 0xf2);
                } else {
                    funds -= total;
                    monthly_purchases[game_month] += total;
                    for (i = 0; i < 91; i++) {
                        if (purchase_table[i].quantity == 0) {
                            continue;
                        }
                        if (purchase_table[i].kind == 1) {
                            for (item = 0;
                                 item < purchase_table[i].quantity; item++) {
                                for (k = 0; k < 30; k++) {
                                    if (lease[item].field_00 == 0) {
                                        lease[item].field_00 = 0x24;
                                        lease[item].price
                                            = purchase_table[i].buy_price;
                                        break;
                                    }
                                }
                            }
                        }
                        if (purchase_table[i].kind == 2) {
                            count = purchase_table[i].quantity;
                            for (made = 0; made < count; made++) {
                                rec = find_transfer_record();
                                if (rec == NULL) {
                                    show_text_screen(7, 0xf2);
                                    break;
                                }
                                item = make_soldier();
                                if (item == -1) {
                                    show_text_screen(8, 0xf2);
                                } else {
                                    rec->to_base = selected_base;
                                    rec->from_base = 0xff;
                                    rec->hours_left
                                        = purchase_table[i].hours_left;
                                    rec->kind = purchase_table[i].kind;
                                    rec->quantity = 1;
                                    rec->item = item;
                                }
                            }
                        } else {
                            rec = find_transfer_record();
                            if (rec != NULL) {
                                rec->to_base = selected_base;
                                rec->from_base = 0xff;
                                rec->hours_left = purchase_table[i].hours_left;
                                rec->kind = purchase_table[i].kind;
                                rec->item = purchase_table[i].index;
                                rec->quantity = purchase_table[i].quantity;
                            }
                        }
                    }
                }
            }
        } else if (mark_clicked != 0) {
            if (mark_clicked == 1) {
                ok = 1;
                if (purchase_table[picked_item].kind == 1
                    && count_a >= limit_a) {
                    show_text_screen(1, 0xf2);
                    ok = 0;
                }
                if (purchase_table[picked_item].kind == 0
                    && sum_b >= limit_b) {
                    show_text_screen(9, 0xf2);
                    ok = 0;
                }
                if (purchase_table[picked_item].kind > 1
                    && purchase_table[picked_item].kind < 5
                    && count_c >= limit_c) {
                    show_text_screen(10, 0xf2);
                    ok = 0;
                }
                if (purchase_table[picked_item].quantity == 0xff) {
                    ok = 0;
                }
                if (ok) {
                    purchase_table[picked_item].quantity++;
                    if ((int)sum_entry_products() > funds) {
                        show_text_screen(6, 0xf2);
                        purchase_table[picked_item].quantity--;
                    } else {
                        if (purchase_table[picked_item].kind == 1) {
                            count_a++;
                        }
                        if (purchase_table[picked_item].kind == 0) {
                            sum_b += store_weights[
                                purchase_table[picked_item].index];
                        }
                        if (purchase_table[picked_item].kind > 1) {
                            count_c++;
                        }
                    }
                }
            } else {
                if (purchase_table[picked_item].quantity != 0) {
                    purchase_table[picked_item].quantity--;
                    if (purchase_table[picked_item].kind == 1) {
                        count_a--;
                    }
                    if (purchase_table[picked_item].kind == 0) {
                        sum_b -=
                            store_weights[purchase_table[picked_item].index];
                    }
                    if (purchase_table[picked_item].kind > 1) {
                        count_c--;
                    }
                }
            }
        }
    }
    clear_screen(1);
}
