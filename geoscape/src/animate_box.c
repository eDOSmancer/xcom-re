#include "game.h"

/*
 * @00025630: moves a box in `steps` steps from the first place and size
 * to the last: for each step it draws the box in colour and shows its
 * rectangle. The mouse is hidden while this runs.
 */
void animate_box(short first_top, short first_left, short first_height,
                 short first_width, short last_top, short last_left,
                 short last_height, short last_width, short steps,
                 short colour)
{
    short step;
    short top;
    short left;
    short height;
    short width;

    play_sound(0, 0x3f, 0xa0);
    hide_cursor();
    for (step = 0; step <= steps; step++) {
        top = first_top + (last_top - first_top) * step / steps;
        left = first_left + (last_left - first_left) * step / steps;
        width = first_width + (last_width - first_width) * step / steps;
        height = first_height + (last_height - first_height) * step / steps;
        draw_box(top, left, height, width, (unsigned char)colour);
        show_rectangle(left, top, (short)(left + width),
                       (short)(top + height));
    }
    redraw_cursor();
}
