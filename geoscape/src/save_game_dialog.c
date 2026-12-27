#include <string.h>
#include "game.h"

#define SLOT_COUNT 10          /* save slots, buttons 1 to 10 */
#define ROW_HEIGHT 14          /* of the list of save slots */

/* the line of a save slot on the screen */
static short slot_line(short n)
{
    n = n * ROW_HEIGHT + 20;
    return n;
}


/*
 * @00014160: the save game screen. It draws the slot buttons and waits for a
 * click; buttons 1 to 10 save the game into that slot: the game files go to
 * the directory "game_N", and the slot's summary is written to saveinfo.dat.
 */
void save_game_dialog(void)
{
    struct save_info *rec;
    short y;
    short slot;
    char name[24];
    char dir[9] = "game_";

    init_counters();
    load_background_picture(1);
    load_palette_set(7);
    animate_box(0x5a, 0x90, 0x14, 0x20, 0, 0, 0xc8, 0x140, 0x14, 0x86);
    text_centre_x = 0xa0;
    draw_text(game_text[792], 0xf0, 8, 0, 0);
    load_save_infos();
    draw_save_list();
    draw_button(0xac, 0x78, 0x10, 0x50, 0x86, game_text[50]);
    copy_to_screen(1);
    wait_for_flag();
    do {
        y = poll_button_click();
    } while (y == 0);
    if (y != 0 && y < SLOT_COUNT + 1) {
        slot = y;
        rec = &save_slots[slot - 1];
        rec->in_use = 1;
        rec->year = game_year;
        rec->month = game_month;
        rec->day = game_day;
        rec->hours = game_hour;
        rec->minutes = minutes;
        rec->field_26 = 0;
        draw_box(0, 0, 0xc8, 0x140, 0x86);
        draw_save_list();
        text_centre_x = 0xa0;
        draw_text(game_text[792], 0xf0, 8, 0, 0);
        copy_to_screen(1);
        y = slot_line(y);
        read_text_input((char *)&rec->name, y, 0x24, 0x1a, 0x8b, 1);
        strcat(dir, format_decimal(slot));
        save_game_files(dir);
        strcpy(name, dir);
        strcat(name, "/saveinfo.dat");
        save_block_to_file(name, rec, sizeof(struct save_info));
    }
}
