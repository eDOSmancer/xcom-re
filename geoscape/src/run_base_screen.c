#include "game.h"

/*
 * @0003aa90: show the list screen for base index `base` (-1 for none).
 * When the list was not left by its flag and the picked slot's unit has
 * a zero at +0x2a, record that slot in slot_index and set pending_action.
 */
void run_base_screen(short base)
{
    shown_base = base;
    wait_for_flag();
    if (base == -1) {
        run_list_screen(draw_craft_list_panel, 0, 0);
    } else {
        run_list_screen(draw_craft_list_panel, 1, 0);
    }
    if (picked_button == 0) {
        if (craftlist[location[picked_item].unit].work_state == 0) {
            slot_index = picked_item;
            pending_action = 1;
        }
    }
    init_counters();
}
