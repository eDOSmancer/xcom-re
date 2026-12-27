#include <string.h>
#include "game.h"

/* the graphic number of a picture */
static short picture_graphic(short picture)
{
    return product_table[picture].graphic_id;
}


/*
 * @0002b500: builds the title of a screen in a 120-byte buffer: the text of
 * the screen, the graphic name of the entry, the text game_text[179] and the
 * name of the base record, joined with strcat. The buffer is drawn in a box
 * with the button text, then the screen waits for a button.
 */
void show_title_screen(short screen, short base, short picture)
{
    unsigned short colour = 0xf0;
    char *name;
    char text[120];

    name = game_text[screen + 175];
    strcpy(text, name);
    name = lookup_graphic(picture_graphic(picture));
    strcat(text, name);
    strcat(text, game_text[179]);
    strcat(text, baselist[base].name);
    load_background_picture(0x11);
    load_palette_set(7);
    draw_box(0x14, 0x20, 0xa0, 0x100, (unsigned char)colour);
    text_centre_x = 0xa0;
    text_wrap_width = 0xf0;
    text_centre_y = 0x5a;
    draw_text(text, colour, 0x40, 0x50, 0);
    draw_button(0x9a, 0x64, 0x12, 0x78, 0x86, game_text[77]);
    copy_to_screen(1);
    wait_for_flag();
    while (poll_button_click() == 0) {
        /* VOID */
    }
    time_scale = 1;
    time_steps_left = 1;
    redraw_needed = 1;
}
