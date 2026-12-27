#include "game.h"

#define VIEW_WIDTH 320
#define VIEW_HEIGHT 144

/*
 * @00028190: store the shot in flight as the first overlay record and, every
 * fire_speed calls, draw the part of the view around it again. (y, x) is the
 * map cell of the shot, (sub_y, sub_x) its place in the cell in sixteenths,
 * height its height in pixels and kind the picture. center_x and center_y are
 * the place of the cell on the screen. If DAT_00073a1c is set, the whole view
 * is drawn once instead. sub_x
 * is used again as a scratch variable, as in the original.
 */
void draw_flying_shot(short sub_y, short sub_x, short height, short kind,
                         short y, short x)
{
    struct overlay_entry *rec;
    short center_y;
    short is_upper;
    short down;
    short column;
    short origin_y;
    short origin_x;
    short across;
    short center_x;

    rec = overlay_ring;
    down = (sub_x + sub_y) / 2;
    column = 16 + sub_y - sub_x;
    is_upper = down < 8;
    rec->key_08 = kind;
    rec->row_04 = down + height;
    rec->col_02 = column;
    rec->key_0a = y;
    rec->key_00 = is_upper;
    rec->key_0c = x;
    sub_x = down + 23;
    rec->row_06 = sub_x;
    shot_countdown--;
    if (shot_countdown == 0) {
        shot_countdown = fire_speed;
        sub_x = y - view_y;
        across = x - view_x;
        origin_y = -32 + (sub_x + across) * 8;
        origin_x = 288 - sub_x * 16 + across * 16;
        center_x = origin_x + column;
        clip_left = center_x - 16 - fire_speed * 4;
        clip_right = center_x + 16 + fire_speed * 4;
        center_y = down + origin_y;
        clip_top = center_y + height - 8 - fire_speed * 2;
        clip_bottom = center_y + 31 + fire_speed * 2;
        if (clip_top < 0) {
            clip_top = 0;
        }
        if (clip_bottom > VIEW_HEIGHT) {
            clip_bottom = VIEW_HEIGHT;
        }
        if (clip_left < 0) {
            clip_left = 0;
        }
        if (clip_right > VIEW_WIDTH) {
            clip_right = VIEW_WIDTH;
        }
        if (DAT_00073a1c != 0) {
            draw_view_window();
            copy_rect_to_screen(0, 0, VIEW_WIDTH, VIEW_HEIGHT);
            DAT_00073a1c = 0;
        } else {
            draw_view_cells(0, 0);
            copy_rect_to_screen(clip_left, clip_top, clip_right, clip_bottom);
        }
    }
}
