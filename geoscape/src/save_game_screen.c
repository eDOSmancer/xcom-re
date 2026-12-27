#include <string.h>
#include "game.h"

/*
 * @00013f90: the save screen. Shows the save slots and waits for a click.
 * A click on a used slot (1 to 10) saves the game to that slot, with the
 * name "game_" and the slot number. Returns 1 when the last button (11) was
 * clicked.
 */
short save_game_screen(void)
{
    char name[9] = "game_";
    short click;
    short result;

    init_counters();
    load_background_picture(1);
    load_palette_set(7);
    result = 0;
    animate_box(0x5a, 0x90, 0x14, 0x20, 0, 0, 0xc8, 0x140, 0x14, 0x86);
    data_dir[0] = 0;
    text_centre_x = 0xa0;
    draw_text(game_text[791], 0xf0, 8, 0, 0);
    load_save_infos();
    draw_save_list();
    draw_button(0xac, 0x78, 0x10, 0x50, 0x86, game_text[50]);
    copy_to_screen(1);
    wait_for_flag();
    click = 0;
    while (click == 0) {
        click = poll_button_click();
    }
    if (click != 0 && click < 11 && save_slots[click - 1].in_use != 0) {
        strcat(name, format_decimal(click));
        load_game_files(name);
        if (save_slots[click - 1].field_26 != 0) {
            main_loop_done = 1;
            start_mode = 1;
            save_block_to_file(saveinfo_file_name, &save_slots[click - 1],
                0x28);
            save_block_to_file(direct_file_name, name, 9);
        }
    }
    if (click == 11) {
        result = 1;
    }
    strcpy(data_dir, dir_arg);
    return result;
}
