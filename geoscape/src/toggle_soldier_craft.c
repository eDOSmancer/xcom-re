#include "game.h"

/*
 * @0003f850: waits for a button while the panel draw_craft_soldiers is shown.
 * For
 * the selected soldier, a click on the craft the soldier is in sends it back
 * to its previous craft (or to none); a click on another craft moves it there
 * if the craft has room. Loops until picked_button is set.
 */
void toggle_soldier_craft(short craft)
{
    short last = 0;
    int selected;

    do {
        run_list_screen(draw_craft_soldiers, craft, last);
        last = list_first_row;
        wait_for_flag();
        selected = picked_item;
        if (selected != -1) {
            if (soldierlist[selected].recovery_days == 0) {
                if (soldierlist[selected].craft == craft) {
                    soldierlist[selected].craft =
                        soldierlist[selected].craft_before;
                    if (craft == soldierlist[selected].craft_before) {
                        soldierlist[selected].craft = -1;
                    }
                } else if (slot_soldiers < cur_craft_type->cargo_space) {
                    soldierlist[selected].craft_before =
                        soldierlist[selected].craft;
                    soldierlist[selected].craft = craft;
                }
            }
        }
    } while (picked_button == 0);
}
