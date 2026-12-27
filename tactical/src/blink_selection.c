#include "game.h"

/*
 * @00040b70: blink the marker of the active unit. Each call flips the
 * phase blink_phase and draws the marker from the draw script
 * marker_draw_script at the given row and column, moved by the unit's offsets;
 * nothing happens while screen_mode is zero or DAT_00073a46 is set.
 */
void blink_selection(short row, short column)
{
    short offset;

    if (screen_mode == 0 || DAT_00073a46 != 0) {
        return;
    }
    blink_phase ^= 1;
    row += (32 - blink_phase) - 13; /* 32: the phase counts from 32 down */
    row += current_unit->height;
    column += 11;
    if (current_unit->is_kneeling != 0) {
        offset = current_unit->base_height + current_unit->kneel_height + 6;
    } else {
        offset = current_unit->base_height + current_unit->stand_height;
    }
    row -= offset;
    draw_picture_clipped(column, row, marker_draw_script, 10);
}
