#include "game.h"

/*
 * @0002cad0: one step along a line with an error term kept in line_error.
 * The error goes down by line_minor2 each step. While it stays above zero
 * the point moves by (step_x_hi, step_y_hi); otherwise the error is
 * raised by line_major2 and the point moves by (step_x_lo, step_y_lo).
 */
void step_line_point(short *x, short *y)
{
    short step_y;

    line_error = line_error - line_minor2;
    if (line_error > 0) {
        *x += step_x_hi;
        step_y = step_y_hi;
    } else {
        line_error = line_error + line_major2;
        *x += step_x_lo;
        step_y = step_y_lo;
    }
    *y += step_y;
}
