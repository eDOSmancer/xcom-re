#include <string.h>
#include "game.h"

/*
 * @00015400: after a saved game was loaded (start_mode is set when the game
 * files were saved to missdat), reread the mission file and its name list,
 * then set up the mode given by mission_mode.
 */
void load_mission_state(void)
{
    if (start_mode != 0) {
        data_dir[0] = 0;
        load_data_file(&mission_state, mission_data_file);
        strcpy(data_dir, dir_arg);
        settings.language = mission_state.saved_language;
    }
    load_language_files();
    if (start_mode != 0) {
        load_game_files(missdat_dir);
        if (geoscape_music == 0x92) {
            geoscape_music = 0x80;
        } else {
            geoscape_music = 0x92;
        }
        load_data_file(&mission_state, mission_data_file);
        if (mission_state.mission_mode == 4) {
            if (mission_state.mission_outcome > 1) {
                show_screen_set(2);
                start_mode = 0;
                return;
            }
            build_mission_grid();
            quit_flag = 1;
            return;
        }
        if (mission_state.mission_mode == 5) {
            if (mission_state.mission_outcome != 1) {
                show_screen_set(2);
                start_mode = 0;
                return;
            }
            show_screen_set(3);
            start_mode = 0;
            return;
        }
        apply_mission_result();
        if (main_loop_done == 0) {
            show_mission_report();
            promote_soldiers();
            load_craft_cargo();
        }
        pending_action = 0;
    }
}
