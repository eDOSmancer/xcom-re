#include "game.h"

#define SLOT_COUNT 50
#define SLOT_KIND_UNIT 2
#define SOLDIER_COUNT 250
#define VEHICLE_KINDS 5
#define COLOUR_SOME 139         /* a value that is not zero */
#define SHADE_LABEL 134
/* Texts of game_text. */
#define TEXT_HEADINGS 265       /* four headings, then the work states */
#define TEXT_WORK_STATE 269

/*
 * @0003ab40: draw one of three panels of the craft list: 1 builds the
 * list of slots and sets the layout, 2 draws the headings and a button,
 * 3 draws one line: the craft's name, its state, its base, and the numbers
 * of weapons, soldiers and vehicles. With `this_base` set only the craft of
 * the base shown are listed.
 */
void draw_craft_list_panel(unsigned short panel, short this_base)
{
    short i;
    short count_a;
    short count_b;
    short total;
    struct soldier_rec *soldier;
    struct slot_entry *slot;
    struct unit_rec *unit;
    short colour;
    int n;

    switch (panel) {
    case 1:
        window_top = 30;
        window_left = 0;
        window_height = 140;
        window_width = 320;
        list_shade = 240;
        list_row_height = 8;
        list_frame_flag = 1;
        box_top = 30;
        box_left = 150;
        box_height = 140;
        box_width = 20;
        anim_steps = 20;
        list_first_row_y = 40;
        list_button_y = 116;

        slot = location;
        for (i = 0; i < SLOT_COUNT; i++, slot++) {
            if (slot->kind != SLOT_KIND_UNIT || slot->transfer_state != 0) {
                continue;
            }
            unit = &craftlist[slot->unit];
            if (unit->work_state == -1) {
                continue;
            }
            if (this_base != 0) {
                if (unit->base_slot == shown_base) {
                    n = list_count;
                    list_items[n] = i;
                    list_count++;
                }
            } else {
                n = list_count;
                list_items[n] = i;
                list_count++;
            }
        }
        load_background_picture(12);
        load_palette_set(5);
        break;
    case 2:
        text_centre_x = 160;
        draw_text(game_text[TEXT_HEADINGS], list_shade, window_top + 16,
                window_left + 14, 0);
        draw_text(game_text[TEXT_HEADINGS + 1], SHADE_LABEL, window_top + 40,
                window_left + 14, 1);
        draw_text(game_text[TEXT_HEADINGS + 2], SHADE_LABEL, window_top + 40,
                window_left + 100, 1);
        draw_text(game_text[TEXT_HEADINGS + 3], SHADE_LABEL, window_top + 40,
                window_left + 165, 1);
        draw_text(game_text[800], SHADE_LABEL, window_top + 32,
                window_left + 242, 1);
        draw_button(window_top + list_button_y, window_left + 16, 16,
                window_width - 32, SHADE_LABEL, game_text[72]);
        break;
    case 3:
        soldier = soldierlist;
        format_unit_text(list_item);
        count_a = 0;
        count_b = 0;
        total = 0;
        draw_text(unit_text, list_shade, list_row_y,
                window_left + 14, 1);
        switch (cur_craft->work_state) {
        case 0:
            draw_text(game_text[TEXT_WORK_STATE], COLOUR_SOME, list_row_y,
                window_left + 100, 1);
            break;
        case 1:
            draw_text(game_text[TEXT_WORK_STATE + 1], list_shade, list_row_y,
                window_left + 100, 1);
            break;
        case 2:
            draw_text(game_text[TEXT_WORK_STATE + 2], list_shade, list_row_y,
                window_left + 100, 1);
            break;
        case 3:
            draw_text(game_text[TEXT_WORK_STATE + 3], list_shade, list_row_y,
                window_left + 100, 1);
            break;
        case 4:
            draw_text(game_text[TEXT_WORK_STATE + 4], list_shade, list_row_y,
                window_left + 100, 1);
            break;
        }
        draw_text(baselist[location[cur_craft->base_slot].unit].name,
                list_shade, list_row_y,
                window_left + 165, 1);
        if (weapon1_id != -1) {
            count_a++;
        }
        if (weapon2_id != -1) {
            count_a++;
        }
        if (count_a != 0) {
            colour = COLOUR_SOME;
        } else {
            colour = list_shade;
        }
        print_decimal_at(count_a, colour, list_row_y, 250, 1);
        draw_small_char('/', list_shade, text_x);
        if (cur_craft_type->cargo_space != 0) {
            for (i = 0; i < SOLDIER_COUNT; i++) {
                if (soldier->rank != -1 && soldier->craft == list_item) {
                    count_b++;
                }
                soldier++;
            }
        }
        if (count_b != 0) {
            colour = COLOUR_SOME;
        } else {
            colour = list_shade;
        }
        print_decimal(count_b, colour, text_x, 1);
        draw_small_char('/', list_shade, text_x);
        if (cur_craft_type->cargo_space != 0) {
            for (i = 0; i < VEHICLE_KINDS; i++) {
                total += cur_craft->carried_items[i];
            }
        }
        if (total != 0) {
            colour = COLOUR_SOME;
        } else {
            colour = list_shade;
        }
        print_decimal(total, colour, text_x, 1);
        break;
    }
}
