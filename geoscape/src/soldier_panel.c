#include "game.h"

#define SOLDIER_COUNT 250

/*
 * @00025190: the soldier list panel, in three steps chosen by `step`.
 * Step 1 sets the layout globals, lists in list_items the soldiers of
 * base selected_base that are not on their way to another base, counts the
 * ones in the psi lab in psi_lab_count, and loads the picture and palette.
 * Step 2 draws the headings, the number `arg` less those in the psi lab,
 * and the button. Step 3 draws one soldier: name, the two ability values
 * and the psi gain.
 */
void soldier_panel(unsigned short step, short arg)
{
    short i;
    short colour;
    struct soldier_rec *soldier;

    switch (step) {
    case 1:

        window_top = 0;
        window_left = 0;
        window_height = 200;
        window_width = 0x140;
        list_shade = 0xdb;
        list_row_height = 8;
        list_frame_flag = 0;

        list_first_row_y = 0x2c;
        list_button_y = 0xac;
        soldier = soldierlist;
        psi_lab_count = 0;

        for (i = 0; i < SOLDIER_COUNT; i++, soldier++) {
            if (soldier->rank != -1
                && soldier->base == selected_base
                && soldier->transfer_base != 1) {
                list_items[list_count] = i;
                if (soldier->in_psi_lab != 0) {
                    psi_lab_count++;
                }
                list_count++;
            }
        }
        load_background_picture(1);
        load_palette_set(8);
        break;
    case 2:
        text_centre_x = 0xa0;
        draw_text(game_text[793], (unsigned char)list_shade,
                     (unsigned char)(window_top + 8), 0, 0);
        draw_text(game_text[794], (unsigned char)list_shade,
                     (unsigned char)(window_top + 0x18), 10, 1);
        print_decimal(arg - psi_lab_count, 0xd1, text_x, 1);
        draw_text(game_text[69], (unsigned char)list_shade,
                     (unsigned char)(window_top + 0x28), 10, 1);
        if (settings.language == 0) {
            draw_text(game_text[795], (unsigned char)list_shade,
                         (unsigned char)(window_top + 0x20), 0x7c, 1);
            draw_text(game_text[796], (unsigned char)list_shade,
                         (unsigned char)(window_top + 0x20), 0xbc, 1);
            draw_text(game_text[798], (unsigned char)list_shade,
                         (unsigned char)(window_top + 0x20), 0x10e, 1);
        } else {
            draw_text(game_text[795], (unsigned char)list_shade,
                         (unsigned char)(window_top + 0x20), 0x64, 1);
            if (settings.language == 1) {
                draw_text(game_text[796], (unsigned char)list_shade,
                             (unsigned char)(window_top + 0x20), 0x9b, 1);
                draw_text(game_text[798], (unsigned char)list_shade,
                         (unsigned char)(window_top + 0x20), 0x10e, 1);
            } else {
                draw_text(game_text[796], (unsigned char)list_shade,
                             (unsigned char)(window_top + 0x20), 0x8e, 1);
                draw_text(game_text[798], (unsigned char)list_shade,
                         (unsigned char)(window_top + 0x20), 0xfa, 1);
            }
        }
        draw_button(0xae, 0x50, 0xe, 0xa0, (unsigned char)list_shade,
                     game_text[77]);
        break;
    case 3:
        colour = 0xf7;
        soldier = &soldierlist[list_item];
        if (soldier->in_psi_lab != 0) {
            colour = 0xd6;
        }
        draw_text(soldier->name, (unsigned char)colour,
                     (unsigned char)list_row_y, 10, 1);
        if (soldier->initial[9] != 0) {
            print_decimal_at(soldier->initial[8], (unsigned char)colour,
                             list_row_y, 0x8c, 1);
        } else {
            draw_text(game_text[52], (unsigned char)colour,
                         (unsigned char)list_row_y, 0x7c, 1);
        }
        print_decimal_at(soldier->initial[9], (unsigned char)colour,
                         list_row_y, 0xcc, 1);
        draw_text("/+", (unsigned char)colour,
                     (unsigned char)list_row_y, -1, 1);
        print_decimal(soldier->psi_gain, (unsigned char)colour, text_x, 1);
        draw_text(game_text[0x119 - soldier->in_psi_lab],
                     (unsigned char)colour, (unsigned char)list_row_y,
                     0x114, 1);
        break;
    }
}
