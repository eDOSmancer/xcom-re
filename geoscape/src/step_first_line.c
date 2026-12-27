#include "game.h"

/*
 * @0003cf70: walk the first line with a Bresenham error term, moving the
 * point (line1_y, line1_x), up to and including the next step whose
 * minor step is 1. A step taken with the error above zero moves by the first
 * pair of steps, otherwise by the second pair.
 */
void step_first_line(void)
{
    for (;;) {
        line_error -= line_minor2;
        if (line_error > 0) {
            line1_x += step_x_hi;
            line1_y += step_y_hi;
            if (step_y_hi == 1) {
                break;
            }
        } else {
            line_error += line_major2;
            line1_x += step_x_lo;
            line1_y += step_y_lo;
            if (step_y_lo == 1) {
                break;
            }
        }
    }
}
