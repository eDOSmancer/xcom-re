#include "game.h"

/* the record of a slot */
static struct slot_entry *location_at(int slot)
{
    return &location[slot];
}


/*
 * @0003e7c0: draw one of three panels of a screen: 1 lists the slots of
 * the base and sets the layout, 2 draws the labels and a button, 3 draws one
 * line: the craft, its state, and its weapons, soldiers and tanks.
 */
void draw_craft_list(unsigned short panel, short base)
{
    short i;
    short count_a = 0;
    short total = 0;
    short count_c;
    struct entry_1c *entry;
    struct unit_rec *unit;
    struct slot_entry *slot;
    struct soldier_rec *soldier;
    int u;

    switch (panel) {
    case 1:
        window_top = 0;
        window_left = 0;
        window_height = 200;
        window_width = 320;
        list_shade = 242;
        list_row_height = 8;
        list_frame_flag = 0;
        box_top = 0;
        box_left = 257;
        box_height = 12;
        box_width = 62;
        anim_steps = 20;
        list_first_row_y = 50;
        list_button_y = 176;
        slot = location;
        for (i = 0; i < 50; i++, slot++) {
            if (slot->kind == 2) {
                u = slot->unit;
                unit = &craftlist[u];
                if (unit->work_state != -1 && base == unit->base_slot) {
                    list_items[list_count] = i;
                    list_count++;
                }
            }
        }
        load_background_picture(14);
        load_palette_set(4);
        break;
    case 2:
        draw_text(game_text[319], list_shade, window_top + 8,
                  window_left + 16, 0);
        draw_text(game_text[320], list_shade, window_top + 24,
                  window_left + 16, 0);
        draw_text(baselist[shown_base].name, list_shade, 0, -1,
                  0);
        draw_text(game_text[321], list_shade, window_top + 40,
                  window_left + 16, 1);
        draw_text(game_text[322], list_shade, window_top + 40,
                  window_left + 110, 1);
        draw_text(game_text[643], list_shade, window_top + 40,
                  window_left + 160, 1);
        draw_text(game_text[644], list_shade, window_top + 40,
                  window_left + 210, 1);
        draw_text(game_text[645], list_shade, window_top + 40,
                  window_left + 268, 1);
        draw_button(window_top + list_button_y, window_left + 16, 16,
                  288, 219, game_text[77]);
        break;
    case 3:
        slot = location_at(list_item);
        unit = &craftlist[slot->unit];
        entry = &unit_kind_table[unit->kind];
        count_a = 0;
        count_c = 0;
        soldier = soldierlist;
        total = 0;
        draw_text(game_text[unit_kind_table[unit->kind].text_index], 219,
                  list_row_y, window_left + 16, 1);
        draw_text(label_separator, 219, 0, -1, 1);
        print_decimal(slot->value, 219, text_x, 1);
        switch (unit->work_state) {
        case 0:
            draw_text(game_text[269], 219, list_row_y, window_left + 110, 1);
            break;
        case 1:
            draw_text(game_text[270], 219, list_row_y, window_left + 110, 1);
            break;
        case 2:
            draw_text(game_text[271], 219, list_row_y, window_left + 110, 1);
            break;
        case 3:
            draw_text(game_text[272], 219, list_row_y, window_left + 110, 1);
            break;
        case 4:
            draw_text(game_text[273], 219, list_row_y, window_left + 110, 1);
            break;
        }
        if (unit->weapon_1 != -1) {
            count_a++;
        }
        if (unit->weapon_2 != -1) {
            count_a++;
        }
        print_decimal_at(count_a, 219, list_row_y, window_left + 175, 1);
        draw_small_char('/', 219, text_x);
        print_decimal(entry->weapon_pods, 219, text_x, 1);
        if (entry->cargo_space != 0) {
            for (i = 0; i < 250; i++) {
                if (soldier->rank != -1 && soldier->craft == list_item) {
                    count_c++;
                }
                soldier++;
            }
        }
        print_decimal_at(count_c, 219, list_row_y, window_left + 222, 1);
        if (entry->cargo_space != 0) {
            for (i = 0; i < 5; i++) {
                total += unit->carried_items[i];
            }
        }
        print_decimal_at(total, 219, list_row_y, window_left + 268, 1);
        break;
    }
}
