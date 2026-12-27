#include "game.h"

/*
 * @0001a2d0: list-screen callback. Event 1 sets the layout and collects the
 * records of research_table that the current base can still use, event 2 draws
 * a title and a button, event 3 draws one line. The loop over the astore
 * records starts from a copy of the table pointer, as the original does.
 */
void list_table22_screen(unsigned short event, short arg_2)
{
    struct table22 *rec;
    struct astore_rec *first_store;
    struct astore_rec *store;
    short i;
    short j;
    int base;
    char *text;

    switch (event) {
    case 1:
        window_top = 30;
        window_left = 45;
        window_height = 140;
        window_width = 230;
        list_frame_flag = arg_2;
        rec = research_table;
        list_shade = 219;
        list_row_height = 8;
        list_first_row_y = 16;
        list_button_y = 116;
        for (i = 0; i < 96; rec++, i++) {
            if ((rec->flags_0a & 1) == 0 && (rec->flags_12 & 1) != 0
                && baseprojects[base = shown_base].entry[i] == 0) {
                if (rec->item_02 != 0) {
                    if (baselist[base].stores[rec->item_02] != 0) {
                        list_items[list_count] = i;
                        list_count++;
                    }
                } else if (rec->first_03 != 0) {
                    first_store = alienstore;
                    store = first_store;
                    for (j = 0; j < 50; j++, store++) {
                        if (store->first != 0 && store->base == selected_base
                            && store->first == rec->first_03
                            && store->second == rec->second_04) {
                            list_items[list_count] = i;
                            rec->slot_05 = j;
                            list_count++;
                            break;
                        }
                    }
                } else {
                    list_items[list_count] = i;
                    list_count++;
                }
            }
        }
        load_background_picture(5);
        load_palette_set(2);
        break;
    case 2:
        text_centre_x = 160;
        draw_text(game_text[87], list_shade, window_top + 8,
                     window_left + 8, 1);
        draw_button(window_top + list_button_y, window_left + 8, 16,
                     window_width - 16, 247, game_text[77]);
        break;
    case 3:
        text = get_entry_label(list_item);
        text_centre_x = 160;
        draw_text(text, 209, list_row_y, window_left + 10, 1);
        break;
    }
}
