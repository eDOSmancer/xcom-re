#include "game.h"

#define SOLDIER_COUNT 250
#define LOCATION_COUNT 50
#define ENTRY_COUNT 91
#define ALIEN_COUNT 50
#define LIST_LIMIT 250
#define COLOUR_ROW 0xf2

/* columns of a line */
#define COLUMN_GOES 0xe6
#define COLUMN_OTHER 0x11d


/*
 * @0001fe60: list-screen callback for a transfer between two bases. Event 1
 * sets the layout and lists in list_items the soldiers at the base that are
 * in no craft, the craft that belong to it, the kinds of which it has
 * something and its aliens. Event 2 draws the headings and two buttons.
 * Event 3 draws one line: the name, what stays here, what goes, and what the
 * other base (picked_base) has. `count` takes the numbers of a line in turn.
 */
void transfer_pick_screen(unsigned short event, short arg_2)
{
    char *text;
    struct kind_entry20 *entry;
    short craft;
    short left;
    struct soldier_rec *soldier;
    int count;
    struct astore_rec *alien;
    short n;
    short i;
    int item;

    switch (event) {
    case 1:
        window_top = 0;
        window_left = 0;
        window_height = 200;
        window_width = 0x140;
        list_frame_flag = arg_2;
        list_shade = 0xdb;
        list_button_y = 0xb0;
        list_row_height = 8;
        list_first_row_y = 0x20;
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
                craft = location[i].unit;
                if (craftlist[craft].base_slot == selected_base
                    && craftlist[craft].is_at_base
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
        for (i = 0; i < ALIEN_COUNT; i++, n++) {
            if (alienstore[i].first != 0
                && (short)alienstore[i].base == selected_base
                && list_count < LIST_LIMIT) {
                list_items[list_count] = n;
                list_count++;
            }
        }
        add_pair(200, 2);
        add_pair(212, 3);
        load_background_picture(13);
        load_palette_set(1);
        break;
    case 2:
        text_centre_x = 160;
        draw_text(game_text[148], list_shade, window_top + 8, 0, 0);
        draw_text(game_text[98], list_shade, window_top + 0x16,
            window_left + 10, 1);
        draw_text(game_text[128], list_shade, window_top + 0x16,
            window_width / 2 + window_left - 10, 1);
        draw_text(game_text[149], list_shade, window_top + 0x16, 200, 1);
        draw_text(game_text[854], list_shade, window_top + 0x16, 0x104, 1);
        draw_button(window_top + list_button_y, window_left + 8, 16,
            window_width / 2 - 12, 0xf7, game_text[148]);
        draw_button(window_top + list_button_y,
            window_width / 2 + window_left + 4, 16,
            window_width / 2 - 12, 0xf7, game_text[72]);
        break;
    case 3:
        item = list_item;
        left = window_left;
        left += 10;
        if (item < SOLDIER_COUNT) {
            draw_text(soldierlist[item].name, COLOUR_ROW, list_row_y,
                left, 1);
            count = soldierlist[item].transfer_base != 0;
            print_decimal_at(1 - count, COLOUR_ROW, list_row_y,
                window_width / 2 + window_left + 12, 1);
            print_decimal_at(count, COLOUR_ROW, list_row_y, COLUMN_GOES, 1);
            print_decimal_at(0, COLOUR_ROW, list_row_y, COLUMN_OTHER, 1);
            break;
        }
        item -= SOLDIER_COUNT;
        if (item < LOCATION_COUNT) {
            text = game_text[
                unit_kind_table[craftlist[location[item].unit].kind]
                    .text_index];
            draw_text(text, COLOUR_ROW, list_row_y, left, 1);
            draw_text(transfer_dash, COLOUR_ROW, 0, -1, 1);
            print_decimal(location[item].value, COLOUR_ROW, text_x, 1);
            count = location[item].transfer_state != 0;
            print_decimal_at(1 - count, COLOUR_ROW, list_row_y,
                window_width / 2 + window_left + 12, 1);
            print_decimal_at(count, COLOUR_ROW, list_row_y, COLUMN_GOES, 1);
            print_decimal_at(0, COLOUR_ROW, list_row_y, COLUMN_OTHER, 1);
            break;
        }
        item -= LOCATION_COUNT;
        if (item < ENTRY_COUNT) {
            entry = &purchase_table[item];
            if (entry->kind == 0) {
                text = lookup_graphic(entry->index);
            } else if (entry->kind == 1) {
                text = game_text[unit_kind_table[entry->index].text_index];
            } else {
                text = game_text[entry_kind_text[entry->kind]];
            }
            draw_text(text, COLOUR_ROW, list_row_y, window_left + 10, 1);
            count = entry->quantity;
            count = remaining_count(item, shown_base) - count;
            print_decimal_at(count, COLOUR_ROW, list_row_y,
                window_width / 2 + window_left + 12, 1);
            print_decimal_at(entry->quantity, COLOUR_ROW, list_row_y,
                COLUMN_GOES, 1);
            count = remaining_count(item, picked_base);
            print_decimal_at(count, COLOUR_ROW, list_row_y, COLUMN_OTHER, 1);
            break;
        }
        item -= ENTRY_COUNT;
        alien = &alienstore[item];
        draw_text(game_text[466 + alien->first], COLOUR_ROW, list_row_y, left,
            1);
        draw_text(game_text[477 + alien->second], COLOUR_ROW, list_row_y, -1,
            1);
        count = alien->field_0b != 0;
        print_decimal_at(1 - count, COLOUR_ROW, list_row_y,
            window_width / 2 + window_left + 12, 1);
        print_decimal_at(count, COLOUR_ROW, list_row_y, COLUMN_GOES, 1);
        print_decimal_at(0, COLOUR_ROW, list_row_y, COLUMN_OTHER, 1);
        break;
    }
}
