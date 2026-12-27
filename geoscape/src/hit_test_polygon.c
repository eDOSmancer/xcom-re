#include "game.h"

#define SCREEN_WIDTH 320
#define LAST_COLUMN 319
#define LAST_ROW 199

/*
 * @00042df0: find out whether the point (find_x, find_y) lies
 * on a polygon of `count` vertices (table at poly_corners); if it does,
 * store `value` in hit_value. Two edge walkers run down from the top
 * vertex and test the span of each scanline that has the wanted y; then
 * the outline is walked edge by edge as well.
 * Quirk of the original: the outline test compares the x of the edge's end
 * vertex, not of the point being walked, with the wanted x.
 * Inferred: the six start values at the declarations and the do loops leave
 * no code of their own, but decide the registers and the stack slots; `yb`
 * serves again as the vertex counter of the outline walk.
 */
void hit_test_polygon(short count, short value)
{
    short yb = 0;
    short max_y;
    short end_x;
    short top;
    short left = 0;
    short x;
    short min_y;
    short hi;
    short end_y = 0;
    short min_x;
    short i;
    short xa = 0;
    short ya;
    short right;
    short right_y = 0;
    short y;
    short left_y = 0;
    short left_x;
    short top_y;
    short edges;
    short xb;
    short right_x;
    short lo;
    short max_x;

    top = 0;
    min_y = max_y = top_y = poly_corners[0].y;
    max_x = poly_corners[0].x;
    min_x = max_x;
    i = 1;
    if (i < count) {
        do {
            if (poly_corners[i].y < top_y) {
                top_y = poly_corners[i].y;
                top = i;
            }
            if (poly_corners[i].x < min_x) {
                min_x = poly_corners[i].x;
            }
            if (poly_corners[i].x > max_x) {
                max_x = poly_corners[i].x;
            }
            if (min_y > poly_corners[i].y) {
                min_y = poly_corners[i].y;
            }
            if (poly_corners[i].y > max_y) {
                max_y = poly_corners[i].y;
            }
            i++;
        } while (i < count);
    }
    if (max_y >= 0 && min_y <= LAST_ROW && max_x >= 0
        && min_x <= LAST_COLUMN) {
        /* the first edge on each side of the top vertex */
        edges = count;
        if (top != 0) {
            left = top - 1;
        } else {
            left = count - 1;
        }
        if (top == count - 1) {
            right = 0;
        } else {
            right = top + 1;
        }
        xb = xa = poly_corners[top].x;
        yb = ya = poly_corners[top].y;
        left_x = poly_corners[left].x;
        left_y = poly_corners[left].y;
        line_setup(xa, ya, left_x, left_y);
        right_x = poly_corners[right].x;
        right_y = poly_corners[right].y;
        line_setup_second(xb, yb, right_x, right_y);
        if (poly_corners[left].y == top_y) {
            xa = left_x;
            ya = left_y;
            if (left == 0) {
                left = count - 1;
            } else {
                left--;
            }
            left_x = poly_corners[left].x;
            left_y = poly_corners[left].y;
            line_setup(xa, ya, left_x, left_y);
            edges--;
        } else if (poly_corners[right].y == top_y) {
            yb = right_y;
            xb = right_x;
            if (right == count - 1) {
                right = 0;
            } else {
                right++;
            }
            right_x = poly_corners[right].x;
            right_y = poly_corners[right].y;
            line_setup_second(xb, yb, right_x, right_y);
            edges--;
        }
        /* one scanline after the other */
        while (edges != 0 && ya <= LAST_ROW) {
            if (ya == find_y && ((xb > 0 && xb < SCREEN_WIDTH)
                                 || (xa > 0 && xa < SCREEN_WIDTH))) {
                if (xa <= xb) {
                    lo = xa;
                    hi = xb;
                } else {
                    lo = xb;
                    hi = xa;
                }
                if (lo < 0) {
                    lo = 0;
                }
                if (hi > LAST_COLUMN) {
                    hi = LAST_COLUMN;
                }
                if (lo <= find_x && hi >= find_x) {
                    hit_value = value;
                }
            }
            while (ya >= left_y) {
                edges--;
                if (edges <= 0) {
                    break;
                }
                xa = left_x;
                if (left == 0) {
                    left = count - 1;
                } else {
                    left--;
                }
                left_x = poly_corners[left].x;
                left_y = poly_corners[left].y;
                line_setup(xa, ya, left_x, left_y);
            }
            while (yb >= right_y) {
                edges--;
                if (edges <= 0) {
                    break;
                }
                xb = right_x;
                if (right == count - 1) {
                    right = 0;
                } else {
                    right++;
                }
                right_x = poly_corners[right].x;
                right_y = poly_corners[right].y;
                line_setup_second(xb, yb, right_x, right_y);
            }
            if (edges <= 0) {
                break;
            }
            for (;;) {
                line_error -= line_minor2;
                if (line_error > 0) {
                    xa += step_x_hi;
                    ya += step_y_hi;
                    if (step_y_hi == 1) {
                        break;
                    }
                } else {
                    line_error += line_major2;
                    xa += step_x_lo;
                    ya += step_y_lo;
                    if (step_y_lo == 1) {
                        break;
                    }
                }
            }
            for (;;) {
                line2_error -= line2_minor2;
                if (line2_error > 0) {
                    xb += line2_step_x_hi;
                    yb += line2_step_y_hi;
                    if (line2_step_y_hi == 1) {
                        break;
                    }
                } else {
                    line2_error += line2_major2;
                    xb += line2_step_x;
                    yb += line2_step_y;
                    if (line2_step_y == 1) {
                        break;
                    }
                }
            }
        }
    }
    /* the outline, edge by edge */
    yb = 0;
    if (yb < count) {
        do {
            x = poly_corners[yb].x;
            y = poly_corners[yb].y;
            if (yb + 1 == count) {
                end_x = poly_corners[0].x;
                end_y = poly_corners[0].y;
            } else {
                end_x = poly_corners[yb + 1].x;
                end_y = poly_corners[yb + 1].y;
            }
            line_setup(x, y, end_x, end_y);
            while (x != end_x || y != end_y) {
                if (y == find_y && end_x == find_x) {
                    hit_value = value;
                }
                line_error -= line_minor2;
                if (line_error > 0) {
                    x += step_x_hi;
                    y += step_y_hi;
                } else {
                    line_error += line_major2;
                    x += step_x_lo;
                    y += step_y_lo;
                }
            }
            yb++;
        } while (yb < count);
    }
}
