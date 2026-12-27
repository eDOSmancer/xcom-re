#include "game.h"

/*
 * @0002cc80: walk the second line with a Bresenham error term. Each step
 * moves *x and *y by the steps of the branch taken; it stops after a
 * y step of the error-above-zero branch, or after a step of the other
 * branch whose y step is 1.
 */
void step_second_line(short *x, short *y)
{
    for (;;) {
        line2_error -= line2_minor2;
        if (line2_error > 0) {
            *x += line2_step_x_hi;
            *y += line2_step_y_hi;
            if (line2_step_y_hi != 0) {
                break;
            }
        } else {
            line2_error += line2_major2;
            *x += line2_step_x;
            *y += line2_step_y;
            if (line2_step_y == 1) {
                break;
            }
        }
    }
}
