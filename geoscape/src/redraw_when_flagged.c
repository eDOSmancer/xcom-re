#include "game.h"

/*
 * @0002a3f0: when redraw_needed is set, the screen is drawn again: four
 * drawing steps, then the picture is copied to the screen and the flag is
 * cleared. The original takes no argument.
 */
void redraw_when_flagged(void)
{
    if (redraw_needed != 0) {
        draw_stats_panel();
        refresh_globe_layers();
        draw_slot_markers();
        draw_slot_panel();
        copy_to_screen(1);
        redraw_needed = 0;
    }
}
