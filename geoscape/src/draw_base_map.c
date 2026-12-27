#include "game.h"

/*
 * @000182e0: the base map: the name of the base and its region, the mouse
 * over the grid of squares (with the module there, if any), then the eleven
 * buttons of the screen. Called with the number of the base.
 */
void draw_base_map(short base)
{
    short colour = 0xd6;
    short module = -1;
    short cell_x;
    short cell_y;
    short at_x;
    short at_y;
    struct slot_entry *entry;

    entry = &location[selected_base];
    draw_text(baselist[base].name, 0xf2, 0, 0xc1, 0);
    cell_y = find_region(entry->longitude, entry->latitude);
    draw_text(game_text[region_text_id[cell_y]], 0xf7, 0x10,
                 0xc2, 1);
    draw_text(game_text[57], 0xdb, 0x18, 0xc2, 1);
    print_decimal(funds, 0xdb, text_x, 1);
    draw_base_grid(base);
    at_x = mouse_x;
    at_y = mouse_y;
    if (at_x < 0xc0 && at_y > 7) {
        cell_x = at_x / 32;
        cell_y = (at_y - 8) / 32;
        module = baselist[base].module[cell_y][cell_x];
        if (module != -1) {
            if (module > 0x10) {
                module = 0x10;
            }
            draw_text(game_text[
                             facility_table[module].text_index],
                         0xdb, 0, 0, 1);
        }
    }
    draw_cell_row(0x29, 0xc0, base);
    box_count = 0;
    draw_button(0x3a, 0xc0, 0xc, 0x80, (unsigned char)colour, game_text[58]);
    draw_button(0x47, 0xc0, 0xc, 0x80, (unsigned char)colour, game_text[59]);
    draw_button(0x54, 0xc0, 0xc, 0x80, (unsigned char)colour, game_text[821]);
    draw_button(0x61, 0xc0, 0xc, 0x80, (unsigned char)colour, game_text[60]);
    draw_button(0x6e, 0xc0, 0xc, 0x80, (unsigned char)colour, game_text[61]);
    draw_button(0x7b, 0xc0, 0xc, 0x80, (unsigned char)colour, game_text[62]);
    draw_button(0x88, 0xc0, 0xc, 0x80, (unsigned char)colour, game_text[63]);
    draw_button(0x95, 0xc0, 0xc, 0x80, (unsigned char)colour, game_text[64]);
    draw_button(0xa2, 0xc0, 0xc, 0x80, (unsigned char)colour, game_text[65]);
    draw_button(0xaf, 0xc0, 0xc, 0x80, (unsigned char)colour, game_text[66]);
    draw_button(0xbc, 0xc0, 0xc, 0x80, (unsigned char)colour, game_text[67]);
    if (left_clicks_taken != 0 && module != -1) {
        dismantle_facility(cell_y, cell_x);
    }
}
