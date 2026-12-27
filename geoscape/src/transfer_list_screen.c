#include "game.h"

#define TRANSFER_COUNT 100 /* records of transfer.dat */

/* kinds of transfer_rec.kind */
#define XFER_ITEM 0
#define XFER_CRAFT 1
#define XFER_SOLDIER 2
#define XFER_SCIENTISTS 3
#define XFER_ENGINEERS 4
#define XFER_ALIEN 5

/*
 * @0001e5c0: list-screen callback of the transfers that arrive at base
 * selected_base. Step 1 sets the layout and lists those transfers, step 2
 * draws the titles and a button, step 3 draws one transfer: what is
 * carried (item, craft, soldier, staff or alien), the quantity and the
 * hours left.
 */
void transfer_list_screen(unsigned short step, short arg)
{
    struct transfer_rec *rec;
    short i;
    short entry_index;
    short craft;
    struct astore_rec *alien;
    char *text;

    switch (step) {
    case 1:
        window_top = 10;
        window_left = 16;
        window_height = 180;
        window_width = 288;
        list_shade = 247;
        list_row_height = 8;
        list_frame_flag = arg;
        box_top = 90;
        box_left = 144;
        box_height = 20;
        box_width = 32;
        anim_steps = 20;
        list_first_row_y = 32;
        list_button_y = 156;
        rec = transfer;
        for (i = 0; i < TRANSFER_COUNT; i++, rec++) {
            if (rec->quantity != 0 && rec->to_base == selected_base) {
                list_items[list_count] = i;
                list_count++;
            }
        }
        load_background_picture(13);
        load_palette_set(7);
        break;
    case 2:
        text_centre_x = 160;
        draw_text(game_text[142], list_shade, window_top + 8, 0, 0);
        draw_text(game_text[98], list_shade, window_top + 24,
                     window_left + 10, 1);
        draw_text(game_text[128], list_shade, window_top + 24,
                     window_left + 125, 1);
        draw_text(game_text[143], list_shade, window_top + 24,
                     window_left + 170, 1);
        draw_button(window_top + list_button_y, window_left + 8, 16,
                     window_width - 16, list_shade, game_text[77]);
        break;
    case 3:
        rec = &transfer[list_item];
        if (rec->kind == XFER_ITEM) {
            text = lookup_graphic(rec->item);
            draw_text(text, 219, list_row_y, window_left + 10, 1);
        }
        if (rec->kind == XFER_CRAFT) {
            if (rec->from_base != 255) {
                craft = location[rec->item].unit;
                entry_index = craftlist[craft].kind;
            } else {
                entry_index = rec->item;
            }
            text = game_text[unit_kind_table[entry_index].text_index];
            draw_text(text, 219, list_row_y, window_left + 10, 1);
            if (rec->from_base != 255) {
                draw_text(transfer_dash, 219, 0, -1, 1);
                print_decimal(location[rec->item].value, 219, text_x, 1);
            }
        }
        if (rec->kind == XFER_SOLDIER) {
            draw_text(soldierlist[rec->item].name, 219, list_row_y,
                         window_left + 10, 1);
        }
        if (rec->kind == XFER_SCIENTISTS) {
            draw_text(game_text[132], 219, list_row_y,
                         window_left + 10, 1);
        }
        if (rec->kind == XFER_ENGINEERS) {
            draw_text(game_text[131], 219, list_row_y,
                         window_left + 10, 1);
        }
        if (rec->kind == XFER_ALIEN) {
            alien = &alienstore[rec->item];
            draw_text(game_text[466 + alien->first], 219, list_row_y,
                         window_left + 10, 1);
            draw_text(game_text[477 + alien->second], 219, list_row_y,
                         -1, 1);
        }
        print_decimal_at(rec->quantity, 219, list_row_y,
                         window_left + 165, 1);
        print_decimal_at(rec->hours_left, 219, list_row_y,
                         window_left + 220, 1);
        break;
    }
}
