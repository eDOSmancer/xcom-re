#include "game.h"

#define AREA_LEFT 0x10
#define AREA_RIGHT 0x130
#define AREA_TOP 8
#define AREA_BOTTOM 0x90
#define ROW_SHIFT 12 /* the y coordinate is moved down by 12 pixels */
#define STEP 32

/*
 * @0003fa40: if the mouse is inside the area (x 16..303, y 8..143), turn it
 * into two diagonal coordinates in steps of 32 pixels (x - 2y counted from
 * 320, x + 2y counted from 288 or 320), stored in mouse_cell_dy/4, and set the
 * flag mouse_on_map. Otherwise the flag is 0.
 */
void locate_mouse_cell(void)
{
    short x;
    short y;

    mouse_on_map = 0;
    if (mouse_x >= AREA_LEFT && mouse_x < AREA_RIGHT &&
        mouse_y >= AREA_TOP && mouse_y < AREA_BOTTOM) {
        x = mouse_x;
        y = mouse_y + ROW_SHIFT;
        mouse_cell_dy = (0x140 - (x - 2 * y)) / STEP;
        if ((x + 2 * y) > 0x120) {
            mouse_cell_dx = ((x + 2 * y) - 0x120) / STEP;
        } else {
            mouse_cell_dx = ((x + 2 * y) - 0x140) / STEP;
        }
        mouse_on_map = 1;
    }
}
