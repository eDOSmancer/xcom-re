#include "game.h"

/*
 * @00039f50: shows a screen: a box, the text game_text of the screen
 * index, a button with the text game_text[77], then waits until a button is
 * clicked. The box table is emptied first.
 */
void show_text_screen(short index, unsigned char colour)
{
    draw_box(20, 32, 160, 256, colour);
    text_centre_x = 160;
    text_wrap_width = 240;
    text_centre_y = 90;
    draw_text(game_text[screen_text_index[index]], colour, 64, 80, 0);
    box_count = 0;
    draw_button(154, 100, 18, 120, colour, game_text[77]);
    copy_to_screen(1);
    wait_for_flag();
    do {
        /* VOID */
    } while (poll_button_click() == 0);
}
