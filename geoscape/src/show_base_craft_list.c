#include "game.h"

/*
 * @0003e700: "equip craft" of the base selected_base. Drops the craft_before
 * mark of every soldier that has a rank, then lists the craft of the base
 * through draw_craft_list. A pick opens the equipment screen of that craft;
 * button 1 ends the list. The third argument of run_list_screen is 0 the
 * first time and the value of list_first_row read after each call.
 */
void show_base_craft_list(void)
{
    short i;
    short last = 0;
    short listing = 1; /* tested before every pass, never changed */

    clear_screen(1);
    for (i = 0; i < 250; i++) {
        if (soldierlist[i].rank != -1) {
            soldierlist[i].craft_before = -1;
        }
    }
    while (listing) {
        run_list_screen(draw_craft_list, selected_base, last);
        last = list_first_row;
        if (picked_button != 0) {
            if (picked_button != 1) {
                continue;
            }
            break;
        }
        if (picked_item != -1) {
            run_craft_equipment_screen(picked_item);
        }
    }
    clear_screen(1);
}
