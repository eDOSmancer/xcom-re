#include <string.h>
#include "game.h"

/*
 * @0002c280: save-game screen. Draws the ten slot names, waits for a
 * click on a slot (1 to 10) and writes the slot's saveinfo: the name is
 * kept, the rest comes from missdat/saveinfo.dat, then game_N/saveinfo.dat
 * is written.
 */
void choose_save_slot(void)
{
    char name[28];
    short slot = 0;
    char file[24];
    char path[9] = "game_";
    short lang_flag;

    data_dir[0] = 0;
    while (mouse_button != 0)
        ; /* VOID: wait for the interrupt */
    left_clicks_taken = take_counter(1);
    take_counter(2);
    left_clicks_taken = 0;
    right_clicks_taken = 0;
    draw_box(0, 0, 200, 320, 0);
    text_centre_x = 160;
    lang_flag = (language != 0);
    draw_text(game_text[87], 240, 8, 0, (unsigned char)lang_flag);
    load_save_infos();
    draw_save_slot_list();
    draw_button(172, 120, 16, 80, 129, game_text[88]);
    copy_to_screen(1);
    while (mouse_button != 0)
        ; /* VOID: wait for the interrupt */
    left_clicks_taken = take_counter(1);
    take_counter(2);
    left_clicks_taken = 0;
    right_clicks_taken = 0;
    while (slot == 0)
        slot = click_box_under_mouse();
    if (slot != 0 && slot < 11) {
        strcpy(name, save_slots[slot - 1].name);
        load_data_file(&save_slots[slot - 1], "missdat/saveinfo.dat");
        strcpy(save_slots[slot - 1].name, name);
        save_slots[slot - 1].in_use = 1;
        save_slots[slot - 1].in_battle = 1;
        draw_save_slot_list();
        text_centre_x = 160;
        draw_text(game_text[87], 240, 8, 0, (unsigned char)lang_flag);
        copy_to_screen(1);
        edit_text_field(save_slots[slot - 1].name, slot * 14 + 20, 36, 26, 16,
                    1);
        strcat(path, format_decimal(slot));
        save_battle_files(path);
        strcpy(file, path);
        strcat(file, "/saveinfo.dat");
        save_block_to_file(file, &save_slots[slot - 1], 40);
    }
}
