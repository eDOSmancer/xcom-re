#include <conio.h>
#include <stdio.h>
#include "game.h"

/*
 * @00045080: main loop of the tactical screen. Reads a key for the
 * sound volume (+ and -), saves the volume to MVOL.DAT, then draws
 * one frame with the animation counters, until battle_ended is set.
 */
void tactical_frame_loop(void)
{
    char key;
    FILE *volume_file;

    do {
        if (kbhit()) {
            key = getch();
            if (key == '+') {
                if (master_volume < 0x80) {
                    master_volume += 0x10;
                }
            } else if (key == '-') {
                if (master_volume > 0) {
                    master_volume -= 0x10;
                }
            }
            SetMasterVolume(master_volume);
            volume_file = fopen("mvol.dat", "wb");
            if (volume_file != NULL) {
                fwrite(&master_volume, 4, 1, volume_file);
                fclose(volume_file);
            }
        }
        ProcessSound();
        if (redraw_view != 0) {
            load_mode_files(1);
            draw_view_window();
            unpack_picture(icons_picture, screen);
            draw_small_number(layer_view_mode, 15, screen + 0xbc68);
            darken_mode_block();
            if (path_shown != 0) {
                copy_tile_transparent(screen + 0xb20, 0);
            }
            if (screen_mode != 0 && screen_mode != 0x11) {
                draw_number_boxes();
                draw_unit_item_panels();
            }
        }
        saved_click_y = click_y;
        saved_click_x = click_x;
        left_clicks_taken = take_counter(1);
        right_clicks_taken = take_counter(2);
        set_origin_from_view_rect();
        run_screen_mode();
        if (step_result != 0) {
            if (result_steps_left == 0) {
                result_steps_left = 0x18;
                pattern_step = 0;
            } else {
                draw_status_band();
                result_steps_left--;
                if (result_steps_left == 0) {
                    step_result = 0;
                }
                if (pattern_step < 11) {
                    pattern_step++;
                }
            }
        }
        if (mouse_check_due != 0) {
            check_mouse_regions();
            locate_mouse_cell();
        }
        copy_to_screen(1);
        anim_frame_phase++;
        if (anim_frame_phase == 8) {
            anim_frame_phase = 0;
        }
        if (hit_anim_left != 0) {
            hit_anim_left--;
        }
        frame_blink = 1 - frame_blink;
        marker_frame++;
        if (marker_frame == 4) {
            marker_frame = 0;
        }
        if (frame_blink != 0) {
            anim_phase++;
            if (anim_phase == 4) {
                anim_phase = 0;
            }
        }
    } while (battle_ended == 0);
}
