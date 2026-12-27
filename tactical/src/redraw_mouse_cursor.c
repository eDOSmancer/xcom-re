#include "game.h"

/*
 * @000101f0: redraw the cursor at the position held in mouse_x/de8,
 * offset by cursor_hotspot_x/dfc, when mouse_off is 0. The position drawn
 * is copied to last_mouse_x/df4. If cursor_hidden is -1 the cursor is drawn
 * once more and cursor_hidden is then cleared. The meaning of the flags is
 * not known.
 */
void redraw_mouse_cursor(void)
{
    if (mouse_off == 0 && cursor_hidden == -1) {
        last_mouse_x = mouse_x;
        last_mouse_y = mouse_y;
        draw_cursor(&active_mouse_setup, mouse_x + cursor_hotspot_x,
                    mouse_y + cursor_hotspot_y, DAT_00070cb0);
        cursor_hidden = 0;
        return;
    }
    if (mouse_off == 0) {
        last_mouse_x = mouse_x;
        last_mouse_y = mouse_y;
        draw_cursor(&active_mouse_setup, mouse_x + cursor_hotspot_x,
                    mouse_y + cursor_hotspot_y, DAT_00070cb0);
    }
}
