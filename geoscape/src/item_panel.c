#include "game.h"

/*
 * @00040810: the stock panel of the base screen, in three steps chosen by
 * `step`. Step 1 sets the layout globals (`arg` goes to list_frame_flag),
 * lists
 * the stores of the base that are not 0 in list_items and loads the
 * picture and palette. Step 2 draws the five labels and the bottom button.
 * Step 3 draws the name and the stock of the item list_item, and the stock
 * of the item linked to it, if there is one.
 */
void item_panel(unsigned short step, short arg)
{
    short i;
    short linked;
    struct base_rec *rec;

    switch (step) {
    case 1:
        window_top = 0x14;
        window_left = 0x32;
        window_height = 0xa0;
        window_width = 0xdc;
        list_shade = 0xf7;
        list_row_height = 8;
        box_top = 0x40;
        list_frame_flag = arg;
        box_left = 0x32;
        box_height = 0x12;
        box_width = 0xdc;
        anim_steps = 0x14;
        list_first_row_y = 0x28;
        list_button_y = 0x88;
        rec = &baselist[shown_base];
        for (i = 0; i < 6; i++) {
            if (rec->stores[i] != 0) {
                list_items[list_count] = i;
                list_count++;
            }
        }
        load_background_picture(14);
        load_palette_set(5);
        break;
    case 2:
        text_centre_x = 0xa0;
        draw_text(game_text[346], (unsigned char)list_shade,
                     (unsigned char)(window_top + 8),
                     window_left + 0x10, 0);
        draw_text(game_text[347], (unsigned char)list_shade,
                     (unsigned char)(window_top + 0x18),
                     window_left + 0x91, 1);
        draw_text(game_text[348], (unsigned char)list_shade,
                     (unsigned char)(window_top + 0x20),
                     window_left + 0x10, 1);
        draw_text(game_text[128], (unsigned char)list_shade,
                     (unsigned char)(window_top + 0x20),
                     window_left + 0x5f, 1);
        draw_text(game_text[349], (unsigned char)list_shade,
                     (unsigned char)(window_top + 0x20),
                     window_left + 0x91, 1);
        draw_button(window_top + list_button_y, window_left + 0x28, 0x10,
                     0x8c, (unsigned char)list_shade, game_text[50]);
        break;
    case 3:
        linked = store_items[list_item].linked;
        draw_text(game_text[store_items[list_item].text_index],
                     0xdb, (unsigned char)list_row_y,
                     window_left + 0x10, 1);
        print_decimal_at(baselist[shown_base].stores[list_item], 0xdb,
                         list_row_y, window_left + 0x6e, 1);
        if (linked != 0) {
            print_decimal_at(baselist[shown_base].stores[linked], 0xdb,
                             list_row_y, window_left + 0xa0, 1);
        } else {
            draw_text(game_text[350], 0xdb, (unsigned char)list_row_y,
                         window_left + 0xa0, 1);
        }
        break;
    }
}
