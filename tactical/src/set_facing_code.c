#include "game.h"

/*
 * @00023680: turns the step (x, y) into a turn code for attack_side. The
 * step falls into one of 8 sectors; the facing of the current unit (field
 * 0x0a) is taken off the sector, the result is wrapped to 0..7 and halved.
 * Codes 0 to 3 map to 0, 2, 3 and 1; any other value keeps the old code.
 */
void set_facing_code(short x, short y)
{
    struct battle_unit *unit;
    short facing;
    short sector;
    short turn;

    unit = cursor_entry->source;
    facing = unit->facing;
    if (x > 8) {
        if (y > 8) {
            if (y > x) {
                sector = 4;
            } else {
                sector = 3;
            }
        } else if (y + x - 8 < 8) {
            sector = 1;
        } else {
            sector = 2;
        }
    } else if (y > 8) {
        if (y - 8 + x < 8) {
            sector = 6;
        } else {
            sector = 5;
        }
    } else if (y > x) {
        sector = 7;
    } else {
        sector = 0;
    }
    turn = sector - facing;
    if (turn < 0) {
        turn += 8;
    }
    turn = turn / 2;
    if (turn == 0) {
        attack_side = 0;
    }
    if (turn == 1) {
        attack_side = 2;
    }
    if (turn == 2) {
        attack_side = 3;
    }
    if (turn == 3) {
        attack_side = 1;
    }
}
