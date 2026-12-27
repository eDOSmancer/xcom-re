#include <string.h>
#include "game.h"

#define SOLDIER_COUNT 250
#define TEXT_LEFT 16         /* columns of the list */
#define RANK_LEFT 130
#define PLACE_LEFT 232


/*
 * @0003f9a0: list panel that puts soldiers on a craft, in three steps. Step 1
 * sets the layout globals and lists the soldiers of the selected base that
 * are free or whose craft has not work_state 1. Step 2 draws the headings,
 * the free and used places and the button. Step 3 draws one soldier: name,
 * rank and his craft or, without craft, the text for wounded or healthy.
 * Inferred, since no instruction shows it: colour has a start value, and the
 * test of the language goes through the loop variable.
 */
void draw_craft_soldiers(unsigned short panel, short soldier_slot)
{
    char text[20];
    short colour = 0;
    short i;
    int kind;
    struct soldier_rec *soldier;

    switch (panel) {
    case 1:
        window_top = 0;
        window_left = 0;
        window_height = 200;
        window_width = 320;
        list_shade = 247;
        list_row_height = 8;
        list_frame_flag = 0;
        box_top = 90;
        box_left = 128;
        box_height = 20;
        box_width = 32;
        anim_steps = 20;
        list_first_row_y = 32;
        list_button_y = 176;
        for (i = 0, soldier = soldierlist; i < SOLDIER_COUNT; i++, soldier++) {
            if (soldier->rank != -1 && soldier->base == selected_base) {
                if (soldier->craft != -1) {
                    kind = location[soldier->craft].unit;
                    if (craftlist[kind].work_state != 1) {
                        list_items[list_count] = i;
                        list_count++;
                    }
                } else {
                    list_items[list_count] = i;
                    list_count++;
                }
            }
        }
        count_slot_soldiers(soldier_slot);
        load_background_picture(2);
        load_palette_set(3);
        break;
    case 2:
        i = settings.language;
        if (i == 0) {
            draw_text(game_text[334], list_shade, window_top + 8,
                      window_left + 16, 0);
            draw_text(unit_text, list_shade, 0, -1, 0);
        } else {
            draw_text(game_text[334], list_shade, window_top + 8,
                      window_left + 32, 1);
            draw_text(unit_text, list_shade, 0, -1, 1);
        }
        draw_text(game_text[335], list_shade, window_top + 24,
                  window_left + 16, 1);
        print_decimal(cur_craft_type->cargo_space - slot_soldiers, 209, text_x,
                      1);
        draw_text(game_text[336], list_shade, window_top + 24,
                  window_left + 130, 1);
        print_decimal(slot_soldiers, 209, text_x, 1);
        draw_text(game_text[321], list_shade, window_top + 32,
                  window_left + 16, 1);
        draw_text(game_text[337], list_shade, window_top + 32,
                  window_left + 130, 1);
        draw_text(game_text[338], list_shade, window_top + 32,
                  window_left + 232, 1);
        draw_button(window_top + list_button_y, window_left + 16, 16,
                    window_width - 32, 219, game_text[77]);
        break;
    case 3:
        colour = 219;
        soldier = &soldierlist[list_item];
        if (soldier->craft != -1) {
            colour = 247;
        }
        if (soldier->craft == soldier_slot) {
            colour = 209;
        }
        draw_text(soldier->name, colour, list_row_y, window_left + 16, 1);
        draw_text(game_text[328 + soldier->rank], colour, list_row_y,
                  window_left + 130, 1);
        if (soldier->craft == -1) {
            if (soldier->recovery_days != 0) {
                draw_text(game_text[339], colour, list_row_y,
                          window_left + 232, 1);
            } else {
                draw_text(game_text[309], colour, list_row_y,
                          window_left + 232, 1);
            }
        } else {
            strcpy(text,
                game_text[unit_kind_table[craftlist[
                    (short)location[soldier->craft].unit].kind].text_index]);
            strcat(text, label_separator);
            strcat(text, format_decimal(location[soldier->craft].value));
            draw_text(text, colour, list_row_y, window_left + 232, 1);
        }
        break;
    }
}
