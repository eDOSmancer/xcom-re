#include "game.h"

/*
 * @00022f10: shows the screen of set `screen`: sets the sound and the
 * pictures of the set, and for set 1 waits for a button click. Ends by
 * clearing start_mode and setting the palette.
 */
void show_screen_set(short screen)
{
    short skip;
    short click;

    skip = 0;
    if (screen < 3) {
        play_sound(0x8a, 0x3f, 0xa0);
    }
    if (screen == 1) {
        draw_box(0, 0, 0xc8, 0x140, 0x8b);
        text_centre_x = 0xa0;
        text_wrap_width = 0x118;
        text_centre_y = 0x5a;
        draw_text(game_text[160], 0x8b, 0x40, 0x50, 0);
        draw_button(0xae, 0x64, 0x12, 0x78, 0x8b, game_text[77]);
        copy_to_screen(1);
        wait_for_flag();
        if (skip == 0) {
            do {
                click = poll_button_click();
            } while (click == 0);
        }
    }
    if (screen < 3) {
        show_intro_picture(3, 0, 0, 0xba);
        show_intro_picture(4, 0, 0x20, 0xf3);
    }
    if (screen == 3) {
        play_sound(0x8b, 0x3f, 0xa0);
        show_intro_picture(0, 0, 5, 0xce);
        show_intro_picture(1, 0x90, 0x58, 0x140);
        show_intro_picture(2, 0x98, 0x42, 0x140);
        show_intro_picture(5, 0, 5, 0x140);
        show_intro_picture(6, 0x9e, 5, 0x140);
    }
    start_mode = 0;
    set_palette_set(0);
    set_palette_set(1);
}
