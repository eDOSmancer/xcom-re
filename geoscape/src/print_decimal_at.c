#include "game.h"

/*
 * @00039e30: prints value at column x, row y of the screen buffer. The
 * four bytes before number_text are cleared first. small is a stack
 * argument that the callee removes (ret 4).
 */
void print_decimal_at(int value, unsigned char colour, short y, short x,
                      short small)
{
    unsigned char *target;

    target = shadow_screen + y * 320 + x;
    prev_chars[0] = 0;
    prev_chars[1] = 0;
    prev_chars[2] = 0;
    prev_chars[3] = 0;
    print_decimal(value, colour, target, small);
}
