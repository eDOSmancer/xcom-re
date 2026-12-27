#include "game.h"

/*
 * @00014720: when start_mode is set, save the game files into missdat.
 * When pending_action is 3, also write the summary saveinfo.dat there.
 * Most fields of the summary are not known.
 */
void save_mission_state(void)
{
    struct save_info info;

    if (start_mode != 0) {
        save_game_files("missdat");
        if (pending_action == 3) { /* 3: the summary is due */
            info.in_use = 0;
            info.name = 0;
            info.year = game_year;
            info.month = game_month;
            info.day = game_day;
            info.hours = game_hour;
            info.minutes = minutes;
            info.field_26 = 0;
            save_block_to_file("missdat/saveinfo.dat", &info,
                               sizeof(info));
        }
    }
}
