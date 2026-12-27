#include "game.h"

/* Height of one strip drawn by the loop, in rows. */
#define STRIP_HEIGHT 0x14

/* Row at which the strips stop. */
#define STRIP_END 0x10e

/*
 * @00044ed0: calls set_slot_angles with the index, then draws strips of
 * STRIP_HEIGHT rows from the row in globe_radius down to STRIP_END. Each
 * strip is drawn by three helpers and copied to the screen with
 * copy_to_screen(1). globe_radius holds the current row during the loop
 * and STRIP_END when it is done.
 */
void draw_strips_to_screen(short index)
{
    short first_row;
    short row;

    set_slot_angles(index);
    first_row = globe_radius;
    strip_row_saved = first_row;
    row = first_row;
    while (row < STRIP_END) {
        globe_radius = row;
        draw_stats_panel();
        refresh_globe_layers();
        draw_slot_markers();
        row += STRIP_HEIGHT;
        copy_to_screen(1);
    }
    globe_radius = STRIP_END;
}
