#include "game.h"

/*
 * @00020540: list-screen callback. Event 1 sets the layout and lists the
 * slot records of kind 3 that do not belong to the base being shown, event 2
 * draws the texts and a button, event 3 draws one record: the name of its
 * base and the name of its region.
 */
void list_other_base_slots(unsigned short event, short arg_2)
{
    struct slot_entry *rec;
    short region;
    short i;

    switch (event) {
    case 1:
        list_frame_flag = arg_2;
        window_top = 30;
        window_left = 20;
        window_height = 140;
        list_button_y = 116;
        window_width = 280;
        list_shade = 214;
        list_row_height = 8;
        list_first_row_y = 42;
        rec = location;
        for (i = 0; i < 50; i++, rec++) {
            if (rec->kind == 3 && rec->unit != shown_base) {
                list_items[list_count] = i;
                list_count++;
            }
        }
        load_background_picture(13);
        load_palette_set(5);
        break;
    case 2:
        text_centre_x = 160;
        draw_text(game_text[150], list_shade, window_top + 8, 0, 0);
        draw_text(game_text[151], list_shade, window_top + 24,
                     window_left + 10, 1);
        draw_text(currency_sign, 209, window_top + 24, -1, 1);
        print_decimal(funds, 209, text_x, 1);
        draw_text(game_text[69], list_shade, window_top + 34,
                     window_left + 8, 0);
        draw_text(game_text[70], list_shade, window_top + 34,
                     window_width / 2 + window_left, 0);
        draw_button(window_top + list_button_y, window_left + 8, 16,
                     window_width - 16, list_shade, game_text[72]);
        break;
    case 3:
        rec = &location[list_item];
        draw_text(baselist[rec->unit].name, 242, list_row_y,
                     window_left + 10, 1);
        region = find_region(rec->longitude, rec->latitude);
        draw_text(game_text[region_text_id[region]],
                     list_shade, list_row_y,
                     window_left + window_width / 2, 1);
        break;
    }
}
