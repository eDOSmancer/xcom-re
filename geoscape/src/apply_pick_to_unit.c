#include "game.h"

/*
 * @0003fef0: let the player move items between a base and the craft
 * cur_craft, on the list screen of its slot. A click of kind 1 gives one
 * piece back to the base, if there is room, one of kind 2 takes one from it.
 * Items 0 to 4 are vehicles: 0, 1 and 4 need ammunition of the base too, 30
 * or 8 rounds. Of the other items a craft holds at most 80.
 */
void apply_pick_to_unit(short unit)
{
    short ok;
    short more;
    short total;
    short i;
    short clicked;
    short first;

    more = 1;
    first = 0;
    total = 0;
    for (i = 5; i < 55; i++) {
        total += cur_craft->carried_items[i];
    }
    while (more != 0) {
        run_list_screen(item_list_screen, unit, first);
        first = list_first_row;
        clicked = mark_clicked;
        if (clicked == 1) {
            if (cur_craft->carried_items[picked_item] != 0) {
                if (store_weights[picked_item] > base_score(selected_base)) {
                    show_text_screen(9, 0xf2);
                } else {
                    cur_craft->carried_items[picked_item]--;
                    if (picked_item >= 5) {
                        total -= clicked;
                    }
                    baselist[shown_base].stores[10 + picked_item]++;
                    if (picked_item == 0) {
                        baselist[shown_base].stores[93] += 30;
                    } else if (picked_item == 1) {
                        baselist[shown_base].stores[94] += 8;
                    } else if (picked_item == 4) {
                        baselist[shown_base].stores[95] += 8;
                    }
                }
            }
        }
        if (mark_clicked == 2
            && baselist[shown_base].stores[10 + picked_item] != 0) {
            if (picked_item < 5) {
                if (slot_soldiers + 4 <= cur_craft_type->cargo_space
                    && hwp_total < cur_craft_type->hwp_capacity) {
                    ok = 1;
                    if (picked_item == 0) {
                        if (baselist[shown_base].stores[93] < 30) {
                            show_text_screen(16, 0xf2);
                            ok = 0;
                        } else {
                            baselist[shown_base].stores[93] -= 30;
                        }
                    } else if (picked_item == 1) {
                        if (baselist[shown_base].stores[94] < 8) {
                            show_text_screen(17, 0xf2);
                            ok = 0;
                        } else {
                            baselist[shown_base].stores[94] -= 8;
                        }
                    } else if (picked_item == 4) {
                        if (baselist[shown_base].stores[95] < 8) {
                            show_text_screen(18, 0xf2);
                            ok = 0;
                        } else {
                            baselist[shown_base].stores[95] -= 8;
                        }
                    }
                    if (ok != 0) {
                        cur_craft->carried_items[picked_item]++;
                        baselist[shown_base].stores[10 + picked_item]--;
                    }
                }
            } else {
                if (total == 80) {
                    show_text_screen(11, 0xf2);
                } else {
                    cur_craft->carried_items[picked_item]++;
                    total++;
                    baselist[shown_base].stores[10 + picked_item]--;
                }
            }
        }
        if (picked_button != 0) {
            more = 0;
        }
    }
}
