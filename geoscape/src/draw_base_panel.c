#include "game.h"

#define LIST_SIZE 35 /* entries of the list and of a production record */

/*
 * @0001b780: draws one of the three panels of the base screen. Mode 1 lays
 * out the frame and fills list_items with the numbers of the entries
 * without production, counted in list_count. Mode 2 draws the labels
 * and the bar of the panel; mode 3 draws the name of the soldier shown and
 * its kind. Other modes do nothing.
 */
void draw_base_panel(short mode, short value)
{
    short i;
    short kind;
    char *text;

    switch (mode) {
    case 1:
        window_top = 30;
        window_left = 0;
        window_height = 140;
        window_width = 320;
        list_shade = 242;
        list_row_height = 8;
        list_frame_flag = value;
        list_first_row_y = 32;
        list_button_y = 116;
        for (i = 0; i < LIST_SIZE; i++) {
            if (baseproduct[shown_base].hours_left[i] == 0
                && product_table[i].flag_10 == 0) {
                list_items[list_count] = i;
                list_count++;
            }
        }
        load_background_picture(0x11);
        load_palette_set(7);
        break;
    case 2:
        text_centre_x = 0xa0;
        draw_text(game_text[105], list_shade,
                     (unsigned char)(window_top + 8), 0, 0);
        draw_text(game_text[98], list_shade,
                     (unsigned char)(window_top + 0x18),
                     window_left + 10, 1);
        draw_text(game_text[106], list_shade,
                     (unsigned char)(window_top + 0x18),
                     window_width / 2 + window_left + 6, 1);
        draw_button((short)(window_top + list_button_y), window_left + 8,
                     0x10, window_width - 0x10, 0xdb, game_text[77]);
        break;
    case 3:
        text = lookup_graphic(product_table[list_item].graphic_id);
        draw_text(text, 0xd1, list_row_y, window_left + 10, 1);
        if ((short)product_table[list_item].graphic_id < 200) {
            kind = graphic_kind[product_table[list_item].graphic_id];
        } else {
            kind = 12;
        }
        draw_text(game_text[kind_text_index[kind]], 0xd1,
                     list_row_y, window_width / 2 + window_left + 6, 1);
        break;
    }
}
