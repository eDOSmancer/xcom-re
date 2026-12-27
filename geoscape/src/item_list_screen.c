#include "game.h"

#define ITEM_COUNT 52 /* items 10 to 61 of the stores (stores[i + 10]) */
#define FIRST_STORE 10

/*
 * @000401e0: list-screen callback of the purchase screen for one slot.
 * Step 1 sets the layout, adds the two buttons (marks) and lists the items
 * that the base holds or that the unit carries, step 2 draws the titles and
 * two counts, step 3 draws the name of one item, the stock of the base and
 * the number carried.
 */
void item_list_screen(unsigned short step, short slot)
{
    short kind;
    short colour;
    short indent;
    struct base_rec *base;
    short i;
    char *text;
    short allowed;
    short carried;

    switch (step) {
    case 1:
        window_top = 0;
        window_left = 0;
        window_height = 200;
        window_width = 320;
        list_shade = 242;
        list_row_height = 8;
        list_frame_flag = 0;
        box_top = 90;
        box_left = 128;
        box_height = 20;
        box_width = 32;
        anim_steps = 20;
        list_first_row_y = 32;
        list_button_y = 176;
        add_pair(210, 0);
        add_pair(221, 1);
        base = &baselist[shown_base];
        for (i = 0; i < ITEM_COUNT; i++) {
            if (base->stores[i + FIRST_STORE] != 0
                || cur_craft->carried_items[i] != 0) {
                kind = item_list_kinds[i];
                if (kind > 1 && kind < 6 && i != 50) {
                    allowed = 1;
                    if (i >= 39 && i <= 56
                        && mission_state.item_known[i - 39] == 0) {
                        allowed = 0;
                    }
                    if (allowed != 0) {
                        list_items[list_count] = i;
                        list_count++;
                    }
                }
            }
        }
        count_slot_soldiers(slot);
        load_background_picture(4);
        load_palette_set(3);
        break;
    case 2:
        draw_text(game_text[340], list_shade, window_top + 8,
                     window_left + 16, 0);
        draw_text(unit_text, list_shade, 0, -1, 0);
        draw_text(game_text[335], list_shade, window_top + 24,
                     window_left + 16, 1);
        print_decimal(cur_craft_type->cargo_space - slot_soldiers, 209, text_x,
                      1);
        draw_text(game_text[336], list_shade, window_top + 24,
                     window_left + 130, 1);
        print_decimal(slot_soldiers, 209, text_x, 1);
        draw_text(game_text[98], list_shade, window_top + 32,
                     window_left + 16, 1);
        draw_text(game_text[135], list_shade, window_top + 32,
                     window_left + 160, 1);
        draw_button(window_top + list_button_y, window_left + 16, 16,
                     window_width - 32, list_shade, game_text[77]);
        break;
    case 3:
        colour = 219;
        indent = 0;
        if (item_list_kinds[list_item] == 4) {
            colour = 247;
            indent = 8;
        }
        carried = cur_craft->carried_items[list_item];
        if (carried != 0) {
            colour = 209;
        }
        text = (char *)lookup_graphic(list_item + FIRST_STORE);
        draw_text(text, (unsigned char)colour, list_row_y,
                     indent + (window_left + 16), 1);
        print_decimal_at(baselist[shown_base].stores[list_item + FIRST_STORE],
                         (unsigned char)colour, list_row_y,
                         window_left + 170, 1);
        print_decimal_at(carried, (unsigned char)colour, list_row_y,
                         window_left + 255, 1);
        break;
    }
}
