#include "game.h"

/*
 * @0001acf0: show the screen for entry `index`: a picture, a box with the
 * entry's text line and two buttons, then wait for a button press and
 * return the press when it is button 1 and the flag is set, else 0.
 */
short show_entry_screen(short index)
{
    short flag = 1;
    short pressed = 0;
    short row = 0x1e;
    short colour = 0xf2;
    short button;
    char *text;

    load_background_picture(5);
    load_palette_set(2);
    draw_box(0x1e, 0x2d, 0x8c, 0xe6, (unsigned char)colour);
    draw_button(0x91, 0x3d, 0x10, 0x53, 0xf7, game_text[92]);
    draw_button(0x91, 0xb0, 0x10, 0x53, 0xf7, game_text[50]);
    text = get_entry_label(index);
    text_centre_y = 0x50;
    text_centre_x = 0xa0;
    text_wrap_width = 0xbe;
    draw_text(text, colour, (unsigned char)(row + 10), 0x3d, 0);
    copy_to_screen(1);
    do {
        button = poll_button_click();
    } while (button == 0);
    if (flag != 0) {
        if (button == 1) {
            pressed = button;
        }
    }
    return pressed;
}
