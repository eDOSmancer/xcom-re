#include "game.h"

/* kind of the craft that the slot `slot` stands for (expanded in place) */
static short craft_kind(int slot)
{
    short u;

    u = location[slot].unit;
    return craftlist[u].kind;
}


/*
 * @0002f570: draw one of three panels of the transfer screen: 1 lists the
 * records of transfer.dat and sets the layout, 2 draws the labels and two
 * buttons, 3 describes one record.
 */
void transfer_overview_screen(unsigned short panel, short value)
{
    short x;
    char *text;
    struct astore_rec *store;
    struct transfer_rec *rec;
    short entry_index;
    short i;

    switch (panel) {
    case 1:
        window_top = 10;
        window_left = 0;
        window_height = 180;
        window_width = 320;
        list_shade = 134;
        list_row_height = 8;
        list_frame_flag = value;
        box_top = 90;
        box_left = 144;
        box_height = 20;
        box_width = 32;
        anim_steps = 20;
        list_first_row_y = 32;
        list_button_y = 156;
        rec = transfer;
        for (i = 0; i < 100; i++, rec++) {
            if (rec->quantity != 0 && rec->hours_left == 1) {
                list_items[list_count] = i;
                list_count++;
            }
        }
        load_background_picture(13);
        load_palette_set(7);
        break;
    case 2:
        text_centre_x = 160;
        draw_text(game_text[857], list_shade, window_top + 8, 0, 0);
        draw_text(game_text[98], list_shade, window_top + 24,
                     window_left + 10, 1);
        draw_text(game_text[128], list_shade, window_top + 24,
                     window_left + 150, 1);
        draw_text(game_text[397], list_shade, window_top + 24,
                     window_left + 205, 1);
        draw_button(window_top + list_button_y, window_left + 8, 16,
                     window_width / 2 - 12, list_shade, game_text[77]);
        draw_button(window_top + list_button_y,
                     window_left + window_width / 2, 16,
                     window_width / 2 - 12, list_shade, game_text[181]);
        break;
    case 3:
        rec = &transfer[list_item];
        if (rec->kind == 0) {
            text = lookup_graphic(rec->item);
            x = window_left + 10;
            draw_text(text, 139, list_row_y, x, 1);
        }
        if (rec->kind == 1) {
            if (rec->from_base != 255) {
                entry_index = craft_kind(rec->item);
            } else {
                entry_index = rec->item;
            }
            text = game_text[unit_kind_table[entry_index].text_index];
            x = window_left + 10;
            draw_text(text, 139, list_row_y, x, 1);
            if (rec->from_base != 255) {
                draw_text(overview_dash, 139, 0, -1, 1);
                print_decimal(location[rec->item].value, 139, text_x, 1);
            }
        }
        if (rec->kind == 2) {
            draw_text(soldierlist[rec->item].name, 139, list_row_y,
                         window_left + 10, 1);
        }
        if (rec->kind == 3) {
            draw_text(game_text[132], 139, list_row_y,
                         window_left + 10, 1);
        }
        if (rec->kind == 4) {
            draw_text(game_text[131], 139, list_row_y,
                         window_left + 10, 1);
        }
        if (rec->kind == 5) {
            store = &alienstore[rec->item];
            draw_text(game_text[466 + store->first], 139, list_row_y,
                         window_left + 10, 1);
            draw_text(game_text[477 + store->second], 139, list_row_y, -1,
                         1);
        }
        print_decimal_at(rec->quantity, 139, list_row_y,
                         window_left + 175, 1);
        draw_text(baselist[location[rec->to_base].unit].name, 139,
                     list_row_y, window_left + 200, 1);
        break;
    }
}

