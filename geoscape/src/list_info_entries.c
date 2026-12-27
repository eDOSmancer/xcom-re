#include <string.h>
#include "game.h"

#define INFO_ENTRIES 116   /* records of up_table */
#define ENTRY_KNOWN 2      /* flag: the player may read the entry */

/*
 * @000452f0: list-screen callback for one group of entries. Event 1
 * sets the layout and lists the records of up_table that belong to the
 * group and have bit 1 of their flags, event 2 draws a title and a button,
 * event 3 draws the text of one record, taken from a table that depends on
 * the group.
 */
void list_info_entries(unsigned short event, short group)
{
    struct info_entry *rec;
    char *text;
    short odd;
    short i;

    switch (event) {
    case 1:
        window_top = 10;
        window_left = 32;
        window_height = 180;
        window_width = 256;
        list_shade = 240;
        list_row_height = 8;
        list_frame_flag = 0;
        box_top = 0;
        box_left = 257;
        box_height = 12;
        box_width = 62;
        anim_steps = 20;
        list_first_row_y = 32;
        list_button_y = 156;
        rec = up_table;
        for (i = 0; i < INFO_ENTRIES; i++, rec++) {
            if (rec->group == group && (rec->flags & ENTRY_KNOWN) != 0) {
                list_items[list_count] = i;
                list_count++;
            }
        }
        load_background_picture(1);
        if (palette_set != 1) {
            palette_set = 1;
            set_palette_range(palette_sets, 224, 16);
        }
        break;
    case 2:
        text_centre_x = 160;
        draw_text(game_text[412], 139, window_top + 16,
                     window_left + 14, 0);
        draw_button(window_top + list_button_y, window_left + 16, 16,
                     window_width - 32, list_shade, game_text[77]);
        break;
    case 3:
        rec = &up_table[list_item];
        switch (group) {
        case 0:
            if (list_item < 5) {
                text = game_text[unit_kind_table[list_item].text_index];
            } else {
                text = game_text[store_items[list_item - 5].text_index];
            }
            break;
        case 1:
            text = game_text[526 + rec->value];
            break;
        case 2:
        case 3:
            if (rec->value > 99) {
                text = game_text[253 + rec->value];
            } else {
                text = lookup_graphic(rec->value + 15);
            }
            break;
        case 4:
            text = game_text[facility_table[rec->value].text_index];
            break;
        case 5:
            odd = rec->value % 2;
            strcpy(label_buffer,
                   game_text[kind_pair_text[rec->value / 2]]);
            if (odd != 0) {
                strcat(label_buffer, game_text[413]);
            }
            text = label_buffer;
            break;
        case 6:
            if (rec->value > 99) {
                text = game_text[299 + rec->value];
            } else {
                text = game_text[559 + rec->value];
            }
            break;
        case 7:
            text = game_text[kind_text_id[rec->value]];
            break;
        case 8:
            text = game_text[690 + rec->value];
            break;
        }
        text_centre_x = 160;
        draw_text(text, 134, list_row_y, window_left + 14, 1);
        break;
    }
}
