#include <string.h>
#include "game.h"

/*
 * @0002c280: build the text of the unit screen for unit index and graphic
 * code into a 220-byte buffer, show the picture and the two text boxes,
 * then wait for the player's choice. A choice of 2 sets two flags.
 */
void show_unit_screen(short unit, short code)
{
    char text[220];
    char *graphic;
    short choice;
    short slot;
    short panel;

    choice = 0;
    graphic = lookup_graphic(code);
    format_unit_text(unit);
    slot = location[cur_craft->base_slot].unit;
    panel = 0xf0;
    strcpy(text, game_text[193]);
    strcat(text, graphic);
    if (code == 0x3c) {
        strcat(text, game_text[194]);
    } else {
        strcat(text, game_text[195]);
    }
    strcat(text, unit_text);
    strcat(text, game_text[196]);
    strcat(text, baselist[slot].name);
    load_background_picture(0xc);
    load_palette_set(5);
    draw_box(0x14, 0x20, 0xa0, 0x100, (unsigned char)panel);
    text_centre_x = 0xa0;
    text_wrap_width = 0xf0;
    text_centre_y = 0x5a;
    draw_text(text, (unsigned char)panel, 0x40, 0x50, 0);
    draw_button(0x96, 0x30, 0x12, 0x64, 0x86, game_text[77]);
    draw_button(0x96, 0xac, 0x12, 0x64, 0x86, game_text[181]);
    copy_to_screen(1);
    wait_for_flag();
    while (choice == 0) {
        choice = poll_button_click();
    }
    if (choice == 2) {
        time_scale = 1;
        time_steps_left = 1;
    }
}
