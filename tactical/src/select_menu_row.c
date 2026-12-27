#include "game.h"

#define ROW_COUNT 2
#define ROW_HEIGHT 40
#define ROW_TOP 173
#define NO_ROW (-1)

/*
 * @00037a90: draw the two rows of a small menu, the one under the mouse in
 * another colour, and act on a click: row 0 and row 1 start screen modes 14
 * and 15 and count up psi_xp of the current unit, a click elsewhere goes
 * back to mode 1. Row 0 is the lower one. The numbers in the calls are screen
 * positions.
 */
void select_menu_row(void)
{
    short x;
    short rows = ROW_COUNT;
    short selected;
    short row_y;
    short y;
    short i;
    short lit;

    y = mouse_y;
    x = mouse_x;
    selected = NO_ROW;
    if ((x > 23) & (x < 296)) {
        selected = (200 - y) / ROW_HEIGHT;
        if (selected >= ROW_COUNT) {
            selected = NO_ROW;
        }
    }
    for (i = 0; i < rows; i++) {
        row_y = ROW_TOP - ROW_HEIGHT * i;
        lit = 1;
        if (selected == i) {
            lit = 0;
        }
        draw_ring_panel(i, lit * 3 + 11);
        draw_text(game_text[menu_text_ids[i]], lit, row_y, 40, 0);
        draw_text(game_text[40], lit, row_y, 210, 0);
        draw_number(30, lit, text_x, 0);
    }
    if (left_clicks_taken != 0) {
        if (selected != NO_ROW) {
            switch (selected) {
            case 0:
                screen_mode = 14;
                break;
            case 1:
                screen_mode = 15;
                break;
            }
            current_unit->psi_xp++;
        } else {
            screen_mode = 1;
        }
    }
}
