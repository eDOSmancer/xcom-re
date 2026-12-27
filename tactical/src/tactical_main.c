#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "game.h"

/* The original expands strcpy in place. */
#pragma intrinsic(strcpy)

/*
 * @0002f7f0: the program's main routine. It runs only when its first
 * argument is 1; an optional second argument is the directory name. Set up
 * the screens, sound and files, read the mission and save summaries, start a
 * new battle or resume the saved one, run the frame loop, then shut down.
 */
void tactical_main(int argc, char **argv)
{
    struct save_info info;
    char direct[28];
    short mode;

    mode = atoi(argv[1]);
    if (mode == 1) {
        dir_arg[0] = '\0';
        data_dir[0] = '\0';
        if (argc > 2) {
            strcpy(dir_arg, argv[2]);
        }
        setup_battle_screens();
        SoundInit();
        load_battle_files();
        data_dir[0] = '\0';
        load_data_file(mission_state.mission_data, "missdat/mission.dat");
        language = mission_state.saved_language;
        load_language_text();
        read_option_file();
        srand(time(NULL));
        view_y = 10;
        view_x = 10;
        view_z = 3;
        data_dir[0] = '\0';
        load_data_file(&info, "missdat/saveinfo.dat");
        if (info.in_battle != 0) {
            data_dir[0] = '\0';
            load_data_file(direct, "missdat/direct.dat");
            load_battle_map_files(direct);
            load_unit_files();
            active_side = 0;
            DAT_00073a46 = 0;
            pick_nearest_unit();
            clear_screen(1);
            copy_to_screen(1);
        } else {
            load_battle_map();
        }
        SoundInit2();
        clip_top = 0;
        clip_bottom = 200;
        clip_left = 0;
        clip_right = 320;
        if (info.in_battle == 0) {
            run_inventory_screen();
            start_turn();
            start_turn();
            reset_plane_and_mark_entries();
        }
        tactical_frame_loop();
        SoundShutDown();
        stop_timer_and_cursor();
        call_with_low_word(1);
    }
}
