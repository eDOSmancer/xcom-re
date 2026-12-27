#include "game.h"

#define CARGO_KINDS 55 /* byte counters of a craft */
#define STORE_FIRST 10 /* first base store that holds them */


/*
 * @00034b70: loads craft from the stock of their base (mode 2: every craft
 * of the slot). A craft takes what the base has, at most the amount it asks
 * for; three kinds also use up a second store, 30 or 8 of it for each. When
 * something was short, a screen names it and waits for a click.
 * Inferred from the registers (no store in the code): the start value of
 * `short_c`.
 */
void load_craft_cargo(void)
{
    short base_unit;
    short short_a;
    short i;
    short short_c = 0;
    short y;
    short short_cargo;             /* 1 when a kind was short */
    short own_craft;
    short short_b;
    struct unit_rec *craft;
    short slot;
    short j;
    struct base_rec *base;

    slot = mission_state.first_slot;
    short_cargo = 0;
    short_a = 0;
    short_b = 0;
    short_c = 0;
    if (mission_state.mission_mode == 2) {
        base_unit = location[slot].unit;
    } else {
        own_craft = location[slot].unit;
        slot = craftlist[own_craft].base_slot;
        base_unit = location[slot].unit;
    }
    if (mission_state.mission_outcome < 2) {
        if (mission_state.mission_mode == 2) {
            base = &baselist[base_unit];
            for (i = 0; i < 50; i++) {
                if (location[i].kind == 2) {
                    craft = &craftlist[location[i].unit];
                    if (craft->base_slot == slot && craft->work_state != 1
                        && craft->work_state != -1) {
                        for (j = 0; j < CARGO_KINDS; j++) {
                            if (base->stores[STORE_FIRST + j]
                                < craft->carried_items[j]) {
                                craft->carried_items[j]
                                    = base->stores[STORE_FIRST + j];
                                base->stores[STORE_FIRST + j] = 0;
                                short_cargo = 1;
                            } else {
                                base->stores[STORE_FIRST + j]
                                    -= craft->carried_items[j];
                            }
                        }
                        if (craft->carried_items[0] != 0) {
                            if (base->stores[93]
                                < 30 * craft->carried_items[0]) {
                                base->stores[10] += craft->carried_items[0];
                                short_a = 1;
                                craft->carried_items[0]
                                    = base->stores[93] / 30;
                                base->stores[10] -= craft->carried_items[0];
                            }
                            base->stores[93] -= craft->carried_items[0] * 30;
                        }
                        if (craft->carried_items[1] != 0) {
                            if (base->stores[94]
                                < 8 * craft->carried_items[1]) {
                                base->stores[11] += craft->carried_items[1];
                                short_b = 1;
                                craft->carried_items[1] = base->stores[94] / 8;
                                base->stores[11] -= craft->carried_items[1];
                            }
                            base->stores[94] -= craft->carried_items[1] * 8;
                        }
                        if (craft->carried_items[4] != 0) {
                            if (base->stores[95]
                                < 8 * craft->carried_items[4]) {
                                base->stores[14] += craft->carried_items[4];
                                short_c = 1;
                                craft->carried_items[4] = base->stores[95] / 8;
                                base->stores[14] -= craft->carried_items[4];
                            }
                            base->stores[95] -= craft->carried_items[4] * 8;
                        }
                    }
                }
            }
        } else {
            craft = &craftlist[own_craft];
            base = &baselist[base_unit];
            for (j = 0; j < CARGO_KINDS; j++) {
                if (base->stores[STORE_FIRST + j] < craft->carried_items[j]) {
                    craft->carried_items[j] = base->stores[STORE_FIRST + j];
                    base->stores[STORE_FIRST + j] = 0;
                    short_cargo = 1;
                } else {
                    base->stores[STORE_FIRST + j] -= craft->carried_items[j];
                }
            }
            if (craft->carried_items[0] != 0) {
                if (base->stores[93] < 30 * craft->carried_items[0]) {
                    base->stores[10] += craft->carried_items[0];
                    short_a = 1;
                    craft->carried_items[0] = base->stores[93] / 30;
                    base->stores[10] -= craft->carried_items[0];
                }
                base->stores[93] -= craft->carried_items[0] * 30;
            }
            if (craft->carried_items[1] != 0) {
                if (base->stores[94] < 8 * craft->carried_items[1]) {
                    base->stores[11] += craft->carried_items[1];
                    short_b = 1;
                    craft->carried_items[1] = base->stores[94] / 8;
                    base->stores[11] -= craft->carried_items[1];
                }
                base->stores[94] -= craft->carried_items[1] * 8;
            }
            if (craft->carried_items[4] != 0) {
                if (base->stores[95] < 8 * craft->carried_items[4]) {
                    base->stores[14] += craft->carried_items[4];
                    short_c = 1;
                    craft->carried_items[4] = base->stores[95] / 8;
                    base->stores[14] -= craft->carried_items[4];
                }
                base->stores[95] -= craft->carried_items[4] * 8;
            }
        }
    }
    if (short_cargo != 0 || short_a != 0 || short_b != 0 || short_c != 0) {
        draw_box(0, 0, 0xc8, 0x140, 0xf0);
        y = 0x14;
        if (short_cargo != 0) {
            text_centre_x = 0xa0;
            text_wrap_width = 0xf0;
            draw_text(game_text[912], 0x86, y, 0x50, 0);
            y += 0x20;
        }
        if (short_a != 0) {
            text_centre_x = 0xa0;
            text_wrap_width = 0xf0;
            draw_text(game_text[909], 0x86, y, 0x50, 0);
            y += 0x20;
        }
        if (short_b != 0) {
            text_centre_x = 0xa0;
            text_wrap_width = 0xf0;
            draw_text(game_text[910], 0x86, y, 0x50, 0);
            y += 0x20;
        }
        if (short_c != 0) {
            text_centre_x = 0xa0;
            text_wrap_width = 0xf0;
            draw_text(game_text[911], 0x86, y, 0x50, 0);
        }
        draw_button(0xae, 0x64, 0x12, 0x78, 0x86, game_text[77]);
        copy_to_screen(1);
        wait_for_flag();
        while (poll_button_click() == 0) {
            ;
        }
    }
}

