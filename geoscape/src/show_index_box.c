#include <string.h>
#include "game.h"

/*
 * @0002f300: shows a box with a text built from the entries index and
 * index + 1 of the table at research_table, and waits for a click or a key.
 * Only the indexes 4, 6, 8, 10 and 12 show a box, and not when bit 0 of
 * the entry's flags_0a is set.
 */
void show_index_box(short index)
{
    char text[200];

    if (index == 4 || index == 6 || index == 8 || index == 10
        || index == 12) {
        if ((research_table[index + 1].flags_0a & 1) == 0) {
            load_background_picture(5);
            load_palette_set(1);
            strcpy(text, game_text[43]);
            strcat(text, get_entry_label(index + 1));
            strcat(text, game_text[917]);
            strcat(text, get_entry_label(index));
            draw_box(10, 16, 180, 288, 240);
            text_centre_x = 160;
            text_centre_y = 90;
            text_wrap_width = 268;
            draw_text(text, 240, 32, 0, 0);
            draw_button(150, 80, 18, 160, 134, game_text[77]);
            copy_to_screen(1);
            wait_for_flag();
            while (poll_button_click() == 0) {
                ; /* VOID */
            }
        }
    }
}
