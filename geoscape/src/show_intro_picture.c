#include <string.h>
#include "game.h"

#pragma function(strcpy, strcat) /* the original calls both, not inline */

/*
 * @000230c0: shows the intro picture ufointro/pictN.lbm, where N is
 * picture + 1, with the caption game_text[153 + picture] in colour 250 at
 * x, y, wrapped at wrap_width. The palette is loaded with the picture; then
 * the screen waits for the flag or 2000 retraces.
 * The joined path is built and then not used by the loads.
 */
void show_intro_picture(short picture, short y, short x, short wrap_width)
{
    unsigned char palette[776]; /* 768 used; size from the frame */
    char path[32];
    char name[] = "ufointro/pict .lbm";
    short i;

    name[13] = '1' + picture;
    strcpy(path, dir_arg);
    strcat(path, name);
    load_file_to_screen(1, name);
    load_ilbm_palette(palette, name);
    text_wrap_width = wrap_width;
    draw_text(game_text[153 + picture], 250, y, x, 1);
    clear_screen(0);
    set_palette_range(palette, 0, 256);
    copy_to_screen(1);
    wait_for_flag();
    for (i = 0; i < 2000; i++) {
        wait_retraces(1);
        if (mouse_button != 0) {
            break;
        }
    }
}
