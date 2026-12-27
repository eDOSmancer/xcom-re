#include <string.h>
#include "game.h"

#define SLIDER_MAX 5 /* the stored options run the other way round */

/*
 * @0002bd10: options screen. Loads the five option words into the sliders,
 * draws the texts and sliders and waits for a click: box 1 leaves, box 2
 * saves a game first. The slider values are stored back to the options.
 */
void options_screen(void)
{
    short done = 0;
    short click;

    wait_for_flag();
    scroll_speed_box[1] = SLIDER_MAX - scroll_speed;
    fire_speed_box[1] = fire_speed - 1;
    xcom_move_box[1] = SLIDER_MAX - xcom_move_speed;
    alien_move_box[1] = SLIDER_MAX - alien_move_speed;
    scroll_type_box[1] = scroll_type;
    while (done == 0) {
        saved_click_y = click_y;
        saved_click_x = click_x;
        left_clicks_taken = take_counter(1);
        right_clicks_taken = take_counter(2);
        if (title_loaded == 0) {
            strcpy(data_dir, dir_arg);
            load_data_file(load_buffer, "ufograph/tac00.scr");
            title_loaded = 1;
        }
        draw_box(0, 0, 200, 320, 6);
        text_centre_x = 160;
        draw_text(game_text[78], 1, 16, 0, 0);
        draw_text(game_text[79], 1, 32, 16, 1);
        draw_option_box(scroll_speed_box, 42, 16, 1);
        draw_text(game_text[80], 1, 32, 150, 1);
        draw_text(game_text[81], 1, 45, 182, 1);
        draw_text(game_text[82], 1, 61, 182, 1);
        draw_option_box(scroll_type_box, 42, 150, 1);
        draw_text(game_text[83], 1, 74, 16, 1);
        draw_option_box(fire_speed_box, 84, 16, 1);
        draw_text(game_text[84], 1, 106, 16, 1);
        draw_option_box(xcom_move_box, 116, 16, 1);
        draw_text(game_text[85], 1, 138, 16, 1);
        draw_option_box(alien_move_box, 148, 16, 1);
        box_count = 0;
        draw_button(174, 16, 16, 120, 1, game_text[77]);
        draw_button(174, 184, 16, 120, 1, game_text[86]);
        copy_to_screen(1);
        click = click_box_under_mouse();
        if (click == 1) {
            done = 1;
        }
        if (click == 2) {
            choose_save_slot();
            break;
        }
    }
    scroll_speed = SLIDER_MAX - scroll_speed_box[1];
    fire_speed = fire_speed_box[1] + 1;
    xcom_move_speed = SLIDER_MAX - xcom_move_box[1];
    move_speed = xcom_move_speed;
    alien_move_speed = SLIDER_MAX - alien_move_box[1];
    scroll_type = scroll_type_box[1];
    mouse_check_due = 0;
    init_counters();
}
