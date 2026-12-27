#include "game.h"

#define BOX_RADIUS 16      /* half the size of the box, in pixels */
#define STEPS 10           /* the box is drawn STEPS times */

/*
 * @00020830: draw the box of clip_right .. clip_top around (x, y),
 * clipped to the screen (0x90 rows, 0x140 columns), and ten steps of
 * drawing along it. Nothing happens while focus_box_size is 0 or the mode
 * attack_table_kind is 1 or 2.
 */
void draw_focus_box(short x, short y, short arg_3, short arg_4, short arg_5)
{
    short i;
    short count;

    if (focus_box_size == 0 || attack_table_kind == 1
            || attack_table_kind == 2) {
        return;
    }
    clip_top = x - BOX_RADIUS;
    clip_bottom = x + BOX_RADIUS;
    clip_left = y - BOX_RADIUS;
    clip_right = y + BOX_RADIUS;
    if (clip_top < 0) {
        clip_top = 0;
    }
    if (clip_left < 0) {
        clip_left = 0;
    }
    if (clip_bottom > 0x90) {
        clip_bottom = 0x90;
    }
    if (clip_right > 0x140) {
        clip_right = 0x140;
    }
    count = focus_box_size * 10 + 16;
    for (i = 0; i < STEPS; i++) {
        save_block_from_screen(clip_top, clip_left, clip_bottom,
            clip_right);
        draw_picture_clipped(y - BOX_RADIUS, x - BOX_RADIUS,
                smoke_pictures + smoke_table[count], 32);
        draw_cell_list(focus_box_cells, 15, arg_3, arg_4, arg_5);
        call_with_low_word((8 - fire_speed) / 2);
        copy_rect_to_screen(clip_left, clip_top, clip_right, clip_bottom);
        copy_block_to_screen();
        count++;
    }
}
