#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "game.h"

/*
 * @00013ab0: the program's main. argv[1] is the start mode (start_mode),
 * argv[2] the name of the directory copied to data_dir. Runs the start
 * screens, then the main loop until a mode is chosen, and saves the state
 * on exit. Returns the mode.
 */
int main(int argc, char **argv)
{
    FILE *fp;

    quit_flag = 1;
    data_dir[0] = 0;
    dir_arg[0] = 0;
    if (argc > 2) {
        strcpy(dir_arg, argv[2]);
    }
    strcpy(data_dir, dir_arg);
    start_mode = atoi(argv[1]);
    if (start_mode == 1 || start_mode == 0) {
        quit_flag = 0;
    }
    if (start_mode == 0) {
        settings.first_start = 1;
    }
    setup_screens_and_mouse();
    SoundInit();
    srand(time(NULL));
    load_geoscape_data();
    SoundInit2();
    fp = fopen(volume_file_name, volume_file_mode);
    if (fp != NULL) {
        fread(&master_volume, 4, 1, fp);
        fclose(fp);
    } else {
        master_volume = 0x80;
    }
    set_palette_set(1);
    load_background_picture(1);
    clear_screen(1);
    copy_to_screen(1);
    if (start_mode == 0 && quit_flag == 0) {
        choose_language();
        load_language_files();
        settings.first_start = 0;
    }
    load_mission_state();
    set_palette_set(1);
    load_background_picture(1);
    while (quit_flag == 0) {
        if (start_mode == 0) {
            geoscape_music = 0x80;
            start_new_game();
            balance_diplom_records();
            show_month_report();
            quit_flag = run_menu_screen();
        }
        if (quit_flag == 0) {
            start_mode = 0;
            geoscape_main_loop();
            if (start_mode != 0) {
                quit_flag = 1;
            }
        }
    }
    save_mission_state();
    SoundShutDown();
    FUN_0004970a();
    stop_timer_and_cursor();
    wait_retraces(1);
    if (start_mode != 0) {
        start_mode = 2;
    } else {
        set_text_mode();
    }
    return start_mode;
}
