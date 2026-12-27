#include "game.h"

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 200
#define PICTURE_PITCH 32

/*
 * @00030ee0: draw item kind `item` centred on the mouse. The sizes of the
 * kind are in units of 16 pixels; the clip window is reset to the whole
 * 320 x 200 screen before the picture is drawn from its script.
 */
void draw_item_at_mouse(short item)
{
    struct battle_item_kind *kind;
    short x;
    short y;

    x = mouse_x;
    y = mouse_y;
    kind = item_kinds + item;
    x -= (kind->span_x << 4) / 2;
    y -= (kind->span_y << 4) / 2;
    clip_left = 0;
    clip_right = SCREEN_WIDTH;
    clip_top = 0;
    clip_bottom = SCREEN_HEIGHT;
    draw_picture_clipped(x, y,
                 bigobs_pictures
                 + ((unsigned short *)bigobs_table)[kind->bigob_index],
                 PICTURE_PITCH);
}
