#include "game.h"

/*
 * @00040650: give the unit `unit` one of the stock of picked_item at the
 * base being shown; mode 1 and mode 2 each add to their own counter
 * (weapon1_id or weapon2_id) and record the change in the unit being
 * formatted. Then format the unit's text. Nothing happens when no item is
 * picked; without stock the text is only formatted.
 */
void give_stock_to_unit(short unit, short mode)
{
    short craft;
    short kind;
    struct base_rec *base;

    base = &baselist[shown_base];
    run_list_screen(item_panel, 1, 0);
    if (picked_item == -1) {
        return;
    }
    if (base->stores[picked_item] != 0) {
        base->stores[picked_item]--;
        craft = location[unit].unit;
        if (craftlist[craft].work_state == 0) {
            craftlist[craft].work_state = 4;
            units_to_restock++;
        }
        if (mode == 1) {
            if (weapon1_id != -1) {
                base->stores[weapon1_id]++;
                kind = store_items[weapon1_id].linked;
                if (kind == 8) {
                    weapon1_rounds /= 50;
                }
                if (kind != 0) {
                    base->stores[kind] += weapon1_rounds;
                }
            }
            cur_craft->rounds_1 = 0;
            cur_craft->weapon_1 = picked_item;
        } else {
            if (weapon2_id != -1) {
                base->stores[weapon2_id]++;
                kind = store_items[weapon2_id].linked;
                if (kind == 8) {
                    weapon2_rounds /= 50;
                }
                if (kind != 0) {
                    base->stores[kind] += weapon2_rounds;
                }
            }
            cur_craft->rounds_2 = 0;
            cur_craft->weapon_2 = picked_item;
        }
    }
    format_unit_text(unit);
}
