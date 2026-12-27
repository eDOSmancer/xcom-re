#include "game.h"

/*
 * @00019840: list-screen callback. Event 1 sets the layout and lists the
 * facilities marked buildable, event 2 draws a title and a
 * button, clears 8 strips of the shadow screen and, when the mouse is over a
 * square of the base, shows the name of the facility there; event 3 draws
 * the name of one facility.
 */
void list_buildable_facilities(unsigned short event, short arg_2)
{
    unsigned char *p;
    struct facility_rec *rec;
    short i;
    short strip;
    short row;
    short col;
    short x;
    short y;
    short facility;

    switch (event) {
    case 1:
        window_top = 40;
        window_left = 192;
        window_height = 160;
        window_width = 128;
        list_shade = 214;
        list_row_height = 8;
        list_frame_flag = 1 - arg_2;
        box_top = 104;
        box_left = 192;
        box_height = 16;
        box_width = 128;
        anim_steps = 15;
        list_first_row_y = 16;
        list_button_y = 136;
        rec = facility_table;
        for (i = 0; i < 17; i++, rec++) {
            if (rec->buildable != 0 && i != 0) {
                list_items[list_count] = i;
                list_count++;
            }
        }
        load_background_picture(5);
        load_palette_set(7);
        break;
    case 2:
        p = shadow_screen;
        text_centre_x = 256;
        draw_text(game_text[78], 209, window_top + 8, -1, 0);
        draw_button(window_top + list_button_y, window_left + 8, 16,
                     window_width - 16, list_shade, game_text[77]);
        for (strip = 0; strip < 8; strip++) {
            for (i = 0; i < 160; i++) {
                *p++ = 0;
            }
            p += 160;
        }
        draw_base_grid(shown_base);
        x = mouse_x;
        y = mouse_y;
        if (x < 192 && y > 8) {
            col = x / 32;
            row = (y - 8) / 32;
            facility = baselist[shown_base].module[row][col];
            if (facility != -1) {
                if (facility > 16) {
                    facility = 16;
                }
                draw_text(game_text[facility_table[facility].text_index],
                             214, 0, 0, 1);
            }
        }
        break;
    case 3:
        draw_text(game_text[facility_table[list_item].text_index],
                     list_shade, list_row_y, window_left + 10, 1);
        break;
    }
}
