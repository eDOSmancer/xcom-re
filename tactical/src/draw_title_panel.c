#include <string.h>

#include "game.h"

/* The original expands strcpy in place. */
#pragma intrinsic(strcpy, strcat)

#define PANEL_HEIGHT 0x90
#define PANEL_WIDTH 0x140 /* the full 320 pixel screen width */
#define PANEL_COLOUR 6
#define TEXT_CENTRE_X 0xa0
#define TEXT_Y 0x48
#define SCREEN_BYTES 0xb400 /* 320 x 144 */

/*
 * @00036fb0: on the first call, copy the directory name from dir_arg
 * into data_dir and load the title picture into load_buffer. Then draw
 * the panel box, set the text origin and print the panel text. The last
 * step is copy_screen_range on the first SCREEN_BYTES of the screen buffer.
 */
void draw_title_panel(void)
{
    if (title_loaded == 0) {
        strcpy(data_dir, dir_arg);
        load_data_file(load_buffer, "ufograph/tac00.scr");
        title_loaded = 1;
    }
    draw_box(0, 0, PANEL_HEIGHT, PANEL_WIDTH, PANEL_COLOUR);
    text_centre_x = TEXT_CENTRE_X;
    draw_text(game_text[55], 1, TEXT_Y, 0, 0);
    copy_screen_range(1, screen, screen + SCREEN_BYTES);
}
