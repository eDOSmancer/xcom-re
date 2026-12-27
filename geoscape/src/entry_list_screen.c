#include "game.h"

#define ENTRY_COUNT 91 /* entries of purchase_table */

/*
 * @0001d060: list-screen callback of a screen that lists the entries of
 * purchase_table with the flag set. Step 1 sets the layout, lists the entries
 * and adds two marks, step 2 draws the titles, two totals and two buttons,
 * step 3 draws the name of one entry and two of its numbers.
 */
void entry_list_screen(unsigned short step, short arg)
{
    short i;
    struct kind_entry20 *entry;
    char *text;
    unsigned long total;

    switch (step) {
    case 1:
        window_top = 0;
        window_left = 0;
        window_height = 200;
        window_width = 320;
        list_shade = 219;
        list_row_height = 8;
        list_frame_flag = arg;
        list_first_row_y = 32;
        list_button_y = 176;
        for (i = 0; i < ENTRY_COUNT; i++) {
            if (purchase_table[i].is_listed != 0) {
                list_items[list_count] = i;
                list_count++;
            }
        }
        add_pair(window_width * 3 / 4 + window_left - 6, 2);
        add_pair(window_width * 3 / 4 + window_left + 6, 3);
        load_background_picture(13);
        load_palette_set(1);
        break;
    case 2:
        text_centre_x = 160;
        draw_text(game_text[124], list_shade, window_top + 8, 0, 0);
        draw_text(game_text[125], list_shade, window_top + 24,
                     window_left + 10, 1);
        draw_text(currency_sign, 209, window_top + 24, -1, 1);
        print_decimal(funds, 209, text_x, 1);
        draw_text(game_text[126], list_shade, window_top + 24,
                     window_width / 2 + window_left, 1);
        draw_text(currency_sign, 209, window_top + 24, -1, 1);
        total = sum_entry_products();
        print_decimal(total, 209, text_x, 1);
        draw_text(game_text[98], list_shade, window_top + 32,
                     window_left + 10, 1);
        draw_text(game_text[127], list_shade, window_top + 32,
                     window_width / 2 + window_left - 8, 1);
        draw_text(game_text[128], list_shade, window_top + 32,
                     window_width * 3 / 4 + window_left + 16, 1);
        draw_button(window_top + list_button_y, window_left + 8, 16,
                     window_width / 2 - 12, 219, game_text[77]);
        draw_button(window_top + list_button_y,
                     window_width / 2 + window_left + 4, 16,
                     window_width / 2 - 12, 219, game_text[72]);
        break;
    case 3:
        entry = &purchase_table[list_item];
        if (entry->kind == 0) {
            text = lookup_graphic(entry->index);
        } else if (entry->kind == 1) {
            text = game_text[unit_kind_table[entry->index].text_index];
        } else {
            text = game_text[entry_kind_text[entry->kind]];
        }
        draw_text(text, 219, list_row_y, window_left + 10, 1);
        print_decimal_at(entry->buy_price, 219, list_row_y,
                         window_width / 2 + window_left + 12, 1);
        print_decimal_at(entry->quantity, 219, list_row_y,
                         window_width * 3 / 4 + window_left + 24, 1);
        break;
    }
}
