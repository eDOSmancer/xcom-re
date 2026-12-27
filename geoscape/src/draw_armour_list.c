#include <string.h>
#include "game.h"

#define SOLDIER_COUNT 250

/*
 * @00040f40: the soldier list panel for one craft, in three steps chosen by
 * `step`. Step 1 sets the layout globals and lists in list_items the
 * soldiers of base selected_base that are not assigned to a craft in
 * action, then counts the soldiers of craft `craft` and loads the picture and
 * palette. Step 2 draws the headings and the bottom button. Step 3 draws one
 * soldier: name, craft with its number, and armour. The start value of
 * colour is
 * inferred: it has no instruction of its own.
 */
void draw_armour_list(unsigned short step, short craft)
{
    char text[20];
    short colour = 0;
    short i;
    struct soldier_rec *soldier;
    int slot;

    switch (step) {
    case 1:
        window_top = 0;
        window_left = 0;
        window_height = 200;
        window_width = 0x140;
        list_shade = 0xdb;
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
            if (soldier->rank != -1 && soldier->base == selected_base) {
                if (soldier->craft != -1) {
                    if (craftlist[location[soldier->craft].unit].work_state
                        != 1) {
                        list_items[list_count] = i;
                        list_count++;
                    }
                } else {
                    list_items[list_count] = i;
                    list_count++;
                }
            }
        }
        count_slot_soldiers(craft);
        load_background_picture(14);
        load_palette_set(5);
        break;
    case 2:
        draw_text(game_text[356], list_shade,
                     window_top + 8,
                     window_left + 0x10, 0);
        draw_text(game_text[321], list_shade,
                     window_top + 0x20,
                     window_left + 0x10, 1);
        draw_text(game_text[338], list_shade,
                     window_top + 0x20,
                     window_left + 0x82, 1);
        draw_text(game_text[357], list_shade,
                     window_top + 0x20,
                     window_left + 0xc8, 1);
        draw_button(window_top + list_button_y, window_left + 0x10, 0x10,
                     window_width - 0x20, list_shade,
                     game_text[77]);
        break;
    case 3:
        colour = 0xdb;
        soldier = &soldierlist[list_item];
        if (soldier->craft != -1) {
            colour = 0xf7;
        }
        if (craft == soldier->craft) {
            colour = 0xd1;
        }
        draw_text(soldier->name, colour,
                     list_row_y, window_left + 0x10, 1);
        slot = soldier->craft;
        if (slot == -1) {
            draw_text(game_text[309], colour,
                         list_row_y,
                         window_left + 0x82, 1);
        } else {
            strcpy(text,
                game_text[unit_kind_table[craftlist[
                    (short)location[soldier->craft].unit].kind].text_index]);
            strcat(text, label_separator);
            strcat(text, format_decimal(location[soldier->craft].value));
            draw_text(text, colour,
                         list_row_y,
                         window_left + 0x82, 1);
        }
        if (soldier->armour != 0) {
            draw_text(game_text[armour_text[soldier->armour]],
                         colour, list_row_y,
                         window_left + 0xc8, 1);
        } else {
            draw_text(game_text[309], colour,
                         list_row_y,
                         window_left + 0xc8, 1);
        }
        break;
    }
}
