#include "game.h"

#define SOLDIER_COUNT 250
#define LOCATION_COUNT 50
#define ENTRY_COUNT 91
#define LIST_LIMIT 250
#define COLOUR_ROW 0xdb


/*
 * @00033a40: list-screen callback for selling items and sacking personnel
 * (the texts are 'VALUE OF SALES', 'FUNDS', 'Sell/Sack' and 'Value').
 * Event 1 sets the layout and lists in list_items the soldiers at the base
 * that are in no craft, the craft that belong to it and the kinds of which
 * it has something. Event 2 draws the headings, two totals and two buttons.
 * Event 3 draws one line: the name and three columns.
 */
void sell_list_screen(unsigned short event, short arg_2)
{
    short n;
    short column_b = 0;
    short left = 0;
    char *text;
    short column_a = 0;
    int result;
    short column_c = 0;
    int item;
    short i;
    unsigned char flag;
    struct soldier_rec *soldier;
    struct kind_entry20 *entry = NULL;

    switch (event) {
    case 1:
        window_top = 0;
        window_left = 0;
        window_height = 200;
        window_width = 0x140;
        list_shade = 0xdb;
        list_frame_flag = arg_2;
        list_row_height = 8;
        list_first_row_y = 0x24;
        list_button_y = 0xb0;
        for (n = 0, soldier = soldierlist; n < SOLDIER_COUNT;
             n++, soldier++) {
            if (soldier->rank != -1 && soldier->craft == -1
                && soldier->transfer_base != 1
                && soldier->base == selected_base && list_count < LIST_LIMIT) {
                list_items[list_count] = n;
                list_count++;
            }
        }
        for (i = 0; i < LOCATION_COUNT; i++, n++) {
            if (location[i].kind == 2 && location[i].transfer_state != 1) {
                if (craftlist[(short)location[i].unit].base_slot
                        == selected_base
                    && list_count < LIST_LIMIT) {
                    list_items[list_count] = n;
                    list_count++;
                }
            }
        }
        for (i = 0; i < ENTRY_COUNT; i++, n++) {
            if (remaining_count(i, shown_base) != 0
                && list_count < LIST_LIMIT) {
                list_items[list_count] = n;
                list_count++;
            }
        }
        add_pair(196, 2);
        add_pair(208, 3);
        load_background_picture(13);
        load_palette_set(1);
        break;
    case 2:
        text_centre_x = 160;
        if (settings.language == 0) {
            draw_text(game_text[231], list_shade, window_top + 8, 0, 0);
        } else {
            draw_text(game_text[231], list_shade, window_top + 8, 0, 1);
        }
        draw_text(game_text[232], list_shade, window_top + 0x18, 10, 1);
        draw_text(sell_currency_sign, list_shade, 0, -1, 1);
        print_decimal(sales_value, list_shade, text_x, 1);
        draw_text(game_text[233], list_shade, window_top + 0x18, 200, 1);
        draw_text(sell_currency_sign, list_shade, 0, -1, 1);
        print_decimal(funds, list_shade, text_x, 1);
        draw_text(game_text[98], list_shade, window_top + 0x20, 10, 1);
        draw_text(game_text[128], list_shade, window_top + 0x20, 0x8c, 1);
        draw_text(game_text[234], list_shade, window_top + 0x20, 0xb8, 1);
        draw_text(game_text[235], list_shade, window_top + 0x20, 0x118,
                     1);
        draw_button(window_top + list_button_y, window_left + 8, 16,
                     window_width / 2 - 12, list_shade, game_text[234]);
        draw_button(window_top + list_button_y,
                     window_width / 2 + window_left + 4, 16,
                     window_width / 2 - 12, list_shade, game_text[72]);
        break;
    case 3:
        column_a = 0xa6;
        column_b = 0xe4;
        column_c = 0x100;
        item = list_item;
        left = window_left;
        left += 10;
        if (item < SOLDIER_COUNT) {
            draw_text(soldierlist[item].name, COLOUR_ROW, list_row_y,
                         left, 1);
            flag = soldierlist[item].transfer_base != 0;
            print_decimal_at(1 - flag, COLOUR_ROW, list_row_y, column_a, 1);
            print_decimal_at(flag, COLOUR_ROW, list_row_y, column_b, 1);
            draw_text(DAT_00060770, COLOUR_ROW, list_row_y, column_c, 1);
            break;
        }
        item -= SOLDIER_COUNT;
        if (item < LOCATION_COUNT) {
            text = game_text[
                unit_kind_table[craftlist[location[item].unit].kind]
                    .text_index];
            draw_text(text, COLOUR_ROW, list_row_y, left, 1);
            draw_text(sell_dash, COLOUR_ROW, 0, -1, 1);
            print_decimal(location[item].value, COLOUR_ROW, text_x, 1);
            flag = location[item].transfer_state != 0;
            print_decimal_at(1 - flag, COLOUR_ROW, list_row_y, column_a, 1);
            print_decimal_at(flag, COLOUR_ROW, list_row_y, column_b, 1);
            draw_text(DAT_00060770, COLOUR_ROW, list_row_y, column_c, 1);
            break;
        }
        item -= LOCATION_COUNT;
        entry = &purchase_table[item];
        if (entry->kind == 0) {
            text = lookup_graphic(entry->index);
        } else if (entry->kind == 1) {
            text = game_text[unit_kind_table[entry->index].text_index];
        } else {
            text = game_text[entry_kind_text[entry->kind]];
        }
        draw_text(text, COLOUR_ROW, list_row_y, window_left + 10, 1);
        result = remaining_count(item, shown_base) - entry->quantity;
        print_decimal_at(result, COLOUR_ROW, list_row_y, column_a, 1);
        print_decimal_at(entry->quantity, COLOUR_ROW, list_row_y, column_b,
                         1);
        draw_text(sell_currency_sign, COLOUR_ROW, list_row_y, column_c, 1);
        print_decimal(entry->sell_price, COLOUR_ROW, text_x, 1);
        break;
    }
}
