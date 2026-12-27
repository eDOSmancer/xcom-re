#include <string.h>
#include "game.h"

/*
 * @0003c580: the title screen. Shows the buttons and waits for a choice:
 * 1 goes to the save screen (save_game_screen), 2 calls save_game_dialog,
 * 3 shows the screen with the name of the game and waits for a button.
 */
void title_screen(void)
{
    unsigned char colour = 0xf0;
    char label[60];
    short choice;

    load_background_picture(1);
    load_palette_set(1);
    animate_box(0x5a, 0x70, 0x14, 0x20, 0x14, 0x14, 0xa0, 0xd8, 0x14, 0xf0);
    text_centre_x = 0x80;
    draw_text(game_text[316], 0xf0, 0x20, 0x20, 0);
    box_count = 0;
    draw_button(0x3c, 0x26, 0x14, 0xb4, 0xf0, game_text[317]);
    draw_button(0x55, 0x26, 0x14, 0xb4, 0xf0, game_text[318]);
    draw_button(0x6e, 0x26, 0x14, 0xb4, 0xf0, game_text[801]);
    draw_button(0x8c, 0x26, 0x14, 0xb4, 0xf0, game_text[50]);
    copy_to_screen(1);
    wait_for_flag();
    do {
        choice = poll_button_click();
    } while (choice == 0);
    init_counters();
    switch (choice) {
    case 1:
        save_game_screen();
        time_steps_left = time_scale = 1;
        pending_action = 0;
        break;
    case 2:
        save_game_dialog();
        break;
    case 3:
        animate_box(0x5a, 0x70, 0x14, 0x20, 0x14, 0x14, 0xa0, 0xd8, 0x14,
                     colour);
        text_centre_x = 0x80;
        text_wrap_width = 0xc8;
        strcpy(label, game_text[801]);
        strcat(label, "?");
        draw_text(label, colour, 0x46, 0, 0);
        draw_button(0x8c, 0x26, 0x14, 0x32, colour, game_text[280]);
        draw_button(0x8c, 0xa8, 0x14, 0x32, colour, game_text[281]);
        copy_to_screen(1);
        do {
            choice = poll_button_click();
        } while (choice == 0);
        if (choice == 1) {
            main_loop_done = 1;
            start_mode = 0;
        }
        break;
    }
}
