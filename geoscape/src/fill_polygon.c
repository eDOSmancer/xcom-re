#include "game.h"

/*
 * @0003c850: fill a convex polygon of `count` vertices (table at
 * poly_corners, clipped to the 320 x 200 screen) with a 32 x 32 pattern.
 * Pixel = pattern byte + `shade`; `pattern` selects the tile in the table
 * at texture_data. Two edge walkers run down from the topmost vertex, one
 * along each neighbour chain, and each scanline between them is filled.
 * A span is drawn only when at least one end is inside 0..255 in x (the
 * original does not clip spans that cross the whole area).
 * Inferred, because the stack slots come out right only like this: three
 * locals serve twice (`right_x` also counts the vertices of the first loop,
 * `max_y` is afterwards the index of the left vertex, `top` afterwards the
 * width of the span), four locals have a start value, and the first loop is
 * an if with a do loop.
 */
void fill_polygon(short count, short pattern, short shade)
{
    short edges;
    short x_hi;
    short hi;
    unsigned char *row;
    short top_y;
    short max_y = 0;
    short left_y = 0;
    unsigned char *tile;
    short x_lo;
    short side = 0;
    short span_y;
    short next;
    short min_y;
    short right_y;
    short top;
    short k;
    short lo;
    short min_x;
    unsigned char *src;
    unsigned char *src_end;
    short left_x;
    short right = 0;
    short right_x;
    short max_x;

    top = 0;
    top_y = poly_corners[0].y;
    max_y = top_y;
    min_y = top_y;
    min_x = max_x = poly_corners[0].x;
    right_x = 1;
    if (right_x < count) {
        do {
            if (poly_corners[right_x].y < top_y) {
                top_y = poly_corners[right_x].y;
                top = right_x;
            }
            if (poly_corners[right_x].x < min_x) {
                min_x = poly_corners[right_x].x;
            }
            if (max_x < poly_corners[right_x].x) {
                max_x = poly_corners[right_x].x;
            }
            if (poly_corners[right_x].y < min_y) {
                min_y = poly_corners[right_x].y;
            }
            if (max_y < poly_corners[right_x].y) {
                max_y = poly_corners[right_x].y;
            }
            right_x++;
        } while (right_x < count);
    }
    if (max_y < 0 || min_y > 199 || max_x < 0 || min_x > 255) {
        return;
    }
    /* from here on `max_y` is the vertex the left walker goes to */
    edges = count;
    if (top == 0) {
        max_y = count - 1;
    } else {
        max_y = top - 1;
    }
    if (top == count - 1) {
        right = 0;
    } else {
        right = top + 1;
    }

    /* both walkers start on the top vertex */
    line1_x = poly_corners[top].x;
    line1_y = poly_corners[top].y;
    line2_x = line1_x;
    line2_y = line1_y;
    left_x = poly_corners[max_y].x;
    left_y = poly_corners[max_y].y;
    line_setup(line1_x, line1_y, left_x, left_y);
    right_x = poly_corners[right].x;
    right_y = poly_corners[right].y;
    line_setup_second(line2_x, line2_y, right_x, right_y);

    /* a flat top: that walker takes its next edge at once */
    if (poly_corners[max_y].y == top_y) {
        line1_x = left_x;
        line1_y = left_y;
        if (max_y == 0) {
            max_y = count - 1;
        } else {
            max_y = max_y - 1;
        }
        left_x = poly_corners[max_y].x;
        left_y = poly_corners[max_y].y;
        line_setup(line1_x, line1_y, left_x, left_y);
        edges--;
    } else if (poly_corners[right].y == top_y) {
        line2_y = right_y;
        line2_x = right_x;
        if (right == count - 1) {
            right = 0;
        } else {
            right++;
        }
        right_x = poly_corners[right].x;
        right_y = poly_corners[right].y;
        line_setup_second(line2_x, line2_y, right_x, right_y);
        edges--;
    }

    /* which walker is on the left of the other: sign of a cross product */
    if ((line1_x - left_x) * (line2_y - right_y)
        < (line2_x - right_x) * (line1_y - left_y)) {
        side = 1;
        x_lo = line1_x;
        x_hi = line2_x;
    } else {
        side = 2;
        x_lo = line2_x;
        x_hi = line1_x;
    }

    tile = texture_data;
    tile += pattern * 1024;
    row = shadow_screen;
    row += line1_y * 320;
    while (edges != 0) {
        span_y = line1_y;
        if (side == 1) {
            x_lo = line1_x;
            x_hi = line2_x;
        } else {
            x_lo = line2_x;
            x_hi = line1_x;
        }
        /* a walker that reached its vertex turns to the next edge */
        while (line1_y >= left_y) {
            edges--;
            if (edges <= 0) {
                break;
            }
            line1_x = left_x;
            if (max_y == 0) {
                max_y = count - 1;
            } else {
                max_y--;
            }
            left_x = poly_corners[max_y].x;
            left_y = poly_corners[max_y].y;
            line_setup(line1_x, line1_y, left_x, left_y);
        }
        while (line2_y >= right_y) {
            edges--;
            if (edges <= 0) {
                break;
            }
            line2_x = right_x;
            if (right == count - 1) {
                right = 0;
            } else {
                right++;
            }
            right_x = poly_corners[right].x;
            right_y = poly_corners[right].y;
            line_setup_second(line2_x, line2_y, right_x, right_y);
        }
        if (edges > 0) {
            /* walk both to the next scanline, tracking the span ends */
            for (;;) {
                if (side == 1) {
                    if (line1_x < x_lo) {
                        x_lo = line1_x;
                    }
                } else {
                    if (line1_x > x_hi) {
                        x_hi = line1_x;
                    }
                }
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
            for (;;) {
                if (side == 2) {
                    if (line2_x < x_lo) {
                        x_lo = line2_x;
                    }
                } else {
                    if (line2_x > x_hi) {
                        x_hi = line2_x;
                    }
                }
                line2_error -= line2_minor2;
                if (line2_error > 0) {
                    line2_x += line2_step_x_hi;
                    line2_y += line2_step_y_hi;
                    if (line2_step_y_hi == 1) {
                        break;
                    }
                } else {
                    line2_error += line2_major2;
                    line2_x += line2_step_x;
                    line2_y += line2_step_y;
                    if (line2_step_y == 1) {
                        break;
                    }
                }
            }
        }
        if (span_y >= 0
            && ((x_lo >= 0 && x_lo < 256) || (x_hi >= 0 && x_hi < 256))) {
            if (x_lo <= x_hi) {
                lo = x_lo;
                hi = x_hi;
            } else {
                lo = x_hi;
                hi = x_lo;
            }
            if (lo < 0) {
                lo = 0;
            }
            if (hi > 255) {
                hi = 255;
            }
            top = hi - lo;      /* width of the span */
            shadow_cursor = row + lo;
            src = tile + ((span_y & 31) << 5);
            src_end = src + 32;
            src = src + (lo & 31);
            for (k = 0; top >= k; k++) {
                *shadow_cursor = *src + shade;
                shadow_cursor++;
                src++;
                if (src == src_end) {
                    src -= 32;
                }
            }
        }
        row += 320;
        if (line1_y > 199 || edges <= 0) {
            break;
        }
    }
}
