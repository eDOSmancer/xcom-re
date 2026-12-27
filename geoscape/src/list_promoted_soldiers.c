#include "game.h"

#define SOLDIERS 250   /* records of soldier.dat */

/*
 * @00034590: list-screen callback. Event 1 sets the layout and lists the
 * soldiers of soldier.dat that have the promoted flag, event 2 draws the
 * titles and a button, event 3 draws one soldier.
 */
void list_promoted_soldiers(unsigned short event, short button)
{
    struct soldier_rec *rec;
    short colour;
    short i;

    switch (event) {
    case 1:
        window_top = 0;
        window_left = 0;
        window_height = 200;
        window_width = 320;
        list_shade = 240;
        list_row_height = 8;
        list_frame_flag = button;
        box_top = 90;
        box_left = 128;
        box_height = 20;
        box_width = 32;
        anim_steps = 20;
        list_first_row_y = 32;
        list_button_y = 176;
        rec = soldierlist;
        for (i = 0; i < SOLDIERS; rec++, i++) {
            if (rec->rank != -1 && rec->promoted != 0) {
                list_items[list_count] = i;
                list_count++;
            }
        }
        load_background_picture(1);
        load_palette_set(1);
        break;
    case 2:
        text_centre_x = 160;
        draw_text(game_text[820], 134, window_top + 8,
                     window_left + 16, 0);
        draw_text(game_text[321], 240, window_top + 32,
                     window_left + 16, 1);
        draw_text(game_text[819], 240, window_top + 32,
                     window_left + 130, 1);
        draw_text(game_text[268], 240, window_top + 32,
                     window_left + 200, 1);
        draw_button(window_top + list_button_y, window_left + 16, 16,
                     window_width - 32, 240, game_text[77]);
        break;
    case 3:
        colour = 139;
        rec = &soldierlist[list_item];
        draw_text(rec->name, colour, list_row_y, window_left + 16, 1);
        draw_text(game_text[328 + rec->rank], colour, list_row_y,
                     window_left + 130, 1);
        build_slot_label(rec->base);
        draw_text(slot_label, colour, list_row_y,
                     window_left + 200, 1);
        break;
    }
}
