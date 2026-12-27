#include "game.h"

/*
 * @00013cd0: the menu screen with a title, three buttons and five items.
 * Button 1 shows the item list and waits for one item; button 2 is a
 * sub-screen (save_game_screen); button 3 leaves the menu with a result of 1.
 * Returns 1 when button 3 was chosen, else 0.
 */
short run_menu_screen(void)
{
    short again = 1;
    short done = 0;
    short choice;
    short item;
    short button_height = 0x14;

    while (again != 0) {
        play_sound(0x8c, 0x3f, 0xa0);
        load_background_picture(1);
        load_palette_set(1);
        clear_screen(1);
        animate_box(0x5a, 0x90, button_height, 0x20, button_height, 0x20,
                     0xa0,
                     0x100, button_height, 0x86);
        text_centre_x = 0xa0;
        draw_text(game_text[780], 0x8b, 0x2d, 0, 0);
        draw_button(0x5a, 0x40, button_height, 0xc0, 0x86, game_text[781]);
        draw_button(0x76, 0x40, button_height, 0xc0, 0x86, game_text[782]);
        draw_button(0x92, 0x40, button_height, 0xc0, 0x86, game_text[802]);
        copy_to_screen(1);
        wait_for_flag();
        choice = 0;
        while (choice == 0) {
            choice = poll_button_click();
        }
        if (choice == 1) {
            clear_screen(1);
            load_background_picture(1);
            load_palette_set(1);
            animate_box(0x5a, 0x40, button_height, 0xc0, 0xa, 0x40, 0xb4,
                         0xc0, button_height, 0x86);
            text_centre_x = 0xa0;
            draw_text(game_text[783], 0x8b, 0x1e, 0, 1);
            draw_button(0x37, 0x50, 0x12, 0xa0, 0x86, game_text[784]);
            draw_button(0x50, 0x50, 0x12, 0xa0, 0x86, game_text[785]);
            draw_button(0x69, 0x50, 0x12, 0xa0, 0x86, game_text[786]);
            draw_button(0x82, 0x50, 0x12, 0xa0, 0x86, game_text[787]);
            draw_button(0x9b, 0x50, 0x12, 0xa0, 0x86, game_text[788]);
            copy_to_screen(1);
            wait_for_flag();
            do {
                item = poll_button_click();
            } while (item == 0);
            difficulty = item - 1;
            again = 0;
        }
        if (choice == 2) {
            again = save_game_screen();
            if (again == 0) {
                pending_action = 0;
            }
            if (main_loop_done != 0) {
                done = 1;
            }
        }
        if (choice == 3) {
            done = 1;
            break;
        }
    }
    return done;
}
