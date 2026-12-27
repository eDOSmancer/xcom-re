#include "game.h"

/*
 * @0002cc00: repeat the steps of step_line_point (inlined here) until a step
 * moves y by 1. The error term line_error and the step values are kept in
 * globals; x and y are the position, moved on at every step.
 */
void walk_line_points(short *x, short *y)
{
    for (;;) {
        line_error = line_error - line_minor2;
        if (line_error > 0) {
            *x += step_x_hi;
            *y += step_y_hi;
            if (step_y_hi == 1) {
                break;
            }
        } else {
            line_error = line_error + line_major2;
            *x += step_x_lo;
            *y += step_y_lo;
            if (step_y_lo == 1) {
                break;
            }
        }
    }
}
