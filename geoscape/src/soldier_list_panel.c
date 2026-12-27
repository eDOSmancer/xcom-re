#include <string.h>
#include "game.h"

#define SOLDIER_COUNT 250

/*
 * @00028240: the soldier list panel of one base, in three steps chosen by
 * `step`. Step 1 sets the layout globals and lists in list_items the
 * soldiers of base `base`, then loads the picture and palette. Step 2 draws
 * the headings and the bottom button. Step 3 draws one soldier: name, rank
 * and, in the last column, either the craft with its number or, for a
 * soldier without craft, the text for wounded or for healthy.
 */
void soldier_list_panel(unsigned short step, short base)
{
    char text[20];
    short colour;
    short i;
    short unit;
    int kind;
    struct soldier_rec *soldier;

    switch (step) {
    case 1:
        window_top = 0;
        window_left = 0;
        window_height = 200;
        window_width = 0x140;
        list_shade = 0xf2;
        list_row_height = 8;
        list_frame_flag = 0;
        box_top = 0x5a;
        box_left = 0x80;
        box_height = 0x14;
        box_width = 0x20;
        anim_steps = 0x14;
        list_first_row_y = 0x20;
        list_button_y = 0xb0;
        for (i = 0, soldier = soldierlist; i < SOLDIER_COUNT;
             i++, soldier++) {
            if (soldier->rank != -1 && soldier->base == base) {
                list_items[list_count] = i;
                list_count++;
            }
        }
        load_background_picture(2);
        load_palette_set(3);
        break;
    case 2:
        text_centre_x = 0xa0;
        draw_text(game_text[804], 0xdb, (unsigned char)(window_top + 8),
                     window_left + 0x10, 0);
        draw_text(game_text[321], 0xf2,
            (unsigned char)(window_top + 0x20),
                     window_left + 0x10, 1);
        draw_text(game_text[337], 0xf2,
            (unsigned char)(window_top + 0x20),
                     window_left + 0x82, 1);
        draw_text(game_text[338], 0xf2,
            (unsigned char)(window_top + 0x20),
                     window_left + 0xe8, 1);
        draw_button(window_top + list_button_y, window_left + 0x10, 0x10,
                     window_width - 0x20, 0xdb, game_text[77]);
        break;
    case 3:
        colour = 0xf7;
        soldier = &soldierlist[list_item];
        if (soldier->craft != -1) {
            colour = 0xdb;
        }
        draw_text(soldier->name, (unsigned char)colour,
                     (unsigned char)list_row_y, window_left + 0x10, 1);
        draw_text(game_text[328 + soldier->rank], (unsigned char)colour,
                     (unsigned char)list_row_y, window_left + 0x82, 1);
        if (soldier->craft == -1) {
            if (soldier->recovery_days != 0) {
                draw_text(game_text[339], (unsigned char)colour,
                             (unsigned char)list_row_y,
                             window_left + 0xe8, 1);
            } else {
                draw_text(game_text[309], (unsigned char)colour,
                             (unsigned char)list_row_y,
                             window_left + 0xe8, 1);
            }
        } else {
            unit = location[soldier->craft].unit;
            strcpy(text, game_text[
                unit_kind_table[craftlist[unit].kind].text_index]);
            strcat(text, "-");
            strcat(text, format_decimal(location[soldier->craft].value));
            draw_text(text, (unsigned char)colour,
                         (unsigned char)list_row_y, window_left + 0xe8, 1);
        }
        break;
    }
}
