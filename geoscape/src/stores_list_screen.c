#include "game.h"

/*
 * @00021c10: list-screen callback. Event 1 sets the layout and lists the
 * items (96 of them) that the shown base has in stock, event 2 draws the
 * headings and a button, event 3 draws one item: its name, the stock, and a
 * second count that is the stock times a weight (store_weights) divided by 10,
 * with a minimum of 1 for a non-zero result.
 */
void stores_list_screen(unsigned short event, short arg_2)
{
    struct base_rec *base;
    unsigned short count;
    short i;
    char *text;

    switch (event) {
    case 1:
        window_top = 0;
        window_left = 0;
        window_height = 200;
        window_width = 320;
        list_shade = 219;
        list_row_height = 8;
        list_frame_flag = arg_2;
        list_first_row_y = 32;
        list_button_y = 176;
        base = &baselist[shown_base];
        for (i = 0; i < 96; i++) {
            if (base->stores[i] != 0) {
                list_items[list_count] = i;
                list_count++;
            }
        }
        load_background_picture(13);
        load_palette_set(1);
        break;
    case 2:
        text_centre_x = 160;
        draw_text(game_text[135], list_shade, window_top + 8, 0, 0);
        draw_text(game_text[98], list_shade, window_top + 32,
                     window_left + 10, 1);
        draw_text(game_text[128], list_shade, window_top + 32,
                     window_width / 2 + window_left - 8, 1);
        draw_text(game_text[336], list_shade, window_top + 32,
                     window_width * 3 / 4 + window_left, 1);
        draw_button(window_top + list_button_y, 10, 16, 300,
                     list_shade, game_text[77]);
        break;
    case 3:
        text = lookup_graphic(list_item);
        draw_text(text, 219, list_row_y, window_left + 10, 1);
        print_decimal_at(baselist[shown_base].stores[list_item], 219,
                         list_row_y,
                         window_width / 2 + window_left + 12, 1);
        count = baselist[shown_base].stores[list_item]
                * store_weights[list_item];
        if (count < 10) {
            if (count > 0) {
                count = 1;
            }
        } else {
            count = count / 10;
        }
        print_decimal_at(count, 219, list_row_y,
                         window_width * 3 / 4 + window_left + 24, 1);
        break;
    }
}
