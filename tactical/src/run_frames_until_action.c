#include "game.h"

/*
 * @0001a540: unpack the picture, then run up to path_step_count frames of
 * the parameter table at path_records (six shorts a frame). Each frame
 * moves the cursor and draws; the loop stops at the first frame that
 * has something to show, after its play_effect call.
 */
void run_frames_until_action(short level)
{
    short *table;
    short frames;
    short left;

    focus_box_size = 0;
    frames = path_step_count;
    path_step_count = 0;
    draw_view_window();
    table = path_records;
    unpack_picture(icons_picture, screen);
    DAT_00073a1c = 1;
    shot_countdown = fire_speed + 1;
    DAT_00073a34 = 1;
    DAT_00091fe0 = 0;
    DAT_00091fdc = 0;
    shot_running = 1;
    for (left = frames; left > 0; left--) {
        if (left == 1) {
            DAT_00073a34 = 0;
        }
        start_x = *table++;
        start_y = *table++;
        start_z = *table++;
        point_x = table[0];
        point_y = table[1];
        point_z = table[2];
        shot_accuracy = 0x37;
        scatter_end_point();
        trace_shot_path(1);
        if (hit_terrain == 0 && hit_unit == 0) {
            continue;
        }
        if (cursor_tile_type == 1 || cursor_tile_type == 2) {
            step_cursor_towards_last();
        }
        play_effect(cursor_x, cursor_y, cursor_z, level,
                     2, 10, 0);
        break;
    }
    DAT_00073a34 = 0;
    shot_running = 0;
}
