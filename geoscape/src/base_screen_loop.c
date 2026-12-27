#include "game.h"

/*
 * @0001ae10: the production screens. Shows the projects of base `base`
 * (production_list_screen) and the list of items that can be made
 * (draw_base_panel) until picked_button is 2. A
 * pick in the item list is stored in the production record of the base; an
 * item that needs a hangar is refused when none is free.
 */
void base_screen_loop(short base)
{
    short ok;
    short item_first;
    unsigned short value;
    int hours;
    short soldier_first;
    short pick;

    clear_screen(1);
    soldier_first = 0;
    item_first = 0;
    shown_base = base;
    for (;;) {
        run_list_screen(production_list_screen, 0, soldier_first);
        soldier_first = list_first_row;
        wait_for_flag();
        if (picked_button == 2) {
            break;
        }
        if (picked_button == 1) {
            for (;;) {
                run_list_screen(draw_base_panel, 0, item_first);
                pick = picked_item;
                item_first = list_first_row;
                ok = 1;
                if (pick != -1) {
                    if (product_table[pick].graphic_id >= 200
                        && count_free_hangars(selected_base) == 0) {
                        show_text_screen(0, 0xf2);
                        ok = 0;
                    }
                    if (ok != 0 && confirm_production(base, pick) != 0) {
                        value = product_table[pick].engineer_hours;
                        hours = value;
                        baseproduct[base].hours_left[pick] = hours;
                        production_setup_screen(base, pick, 1);
                    }
                }
                if (picked_button == 1) {
                    break;
                }
            }
        } else if (picked_item != -1) {
            production_setup_screen(base, picked_item, 0);
        }
    }
    clear_screen(1);
}
