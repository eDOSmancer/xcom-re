#include "game.h"

#define STRIDE 320           /* bytes from one row of the screen to the next */
#define AXIS_COLOUR 0x11
#define GRID_COLOUR 0x1a
#define GRAPH_COLOUR 0x21
#define MONTHS 12
#define FIRST_REGION 16
#define LAST_REGION 31

/*
 * @00026040: draws a chart on the shadow screen: the two axes from the point
 * left/bottom, a grid when has_grid is set, numbers (mode 1) or names of
 * countries (mode 2) at the vertical axis, months or names under the other
 * one, and then the sums of the regions in alien_stats, month after month,
 * as a line or, when as_bars is 1, as bars. One step of an axis is
 * unit * scale / 100 pixels. Faults of the original: with bars `value` also
 * counts the pixels of a bar, so that in mode 1 the next bar gets that
 * number; the line of mode 2 ends at a `value` that nothing has set; and the
 * first month name compares game_month with MONTHS before the 1 is added.
 * Nothing in the program calls it. Inferred: the names of the parameters and
 * locals.
 */
void draw_chart(unsigned short x_scale, unsigned short y_scale,
    unsigned short x_unit, unsigned short y_unit, unsigned short width,
    unsigned short height, short left, short bottom, unsigned short mode,
    short has_grid, short as_bars, unsigned char colour)
{
    unsigned short columns;
    unsigned short rows;
    short i;
    short j;
    short entry;
    short count;
    short value;
    short previous;
    short label_x;
    short label_y;
    short tick_x;
    short x0;
    short y0;
    short x1;
    short y1;
    short y;

    columns = width / (x_unit * x_scale / 100);
    rows = height / (y_unit * y_scale / 100);
    shadow_cursor = shadow_screen + left + bottom * STRIDE;
    for (i = 0; i < width; i++) {
        *shadow_cursor++ = AXIS_COLOUR;
    }
    shadow_cursor = shadow_screen + left + bottom * STRIDE;
    for (i = 0; i < height; i++) {
        *shadow_cursor = AXIS_COLOUR;
        shadow_cursor -= STRIDE;
    }
    if (has_grid != 0) {
        for (i = 1; i <= columns; i++) {
            shadow_cursor = shadow_screen + left
                + i * (width / columns) + bottom * STRIDE;
            for (j = 0; j <= height; j++) {
                *shadow_cursor = GRID_COLOUR;
                shadow_cursor -= STRIDE;
            }
        }
        for (i = 1; i <= rows; i++) {
            shadow_cursor = shadow_screen + left
                + (bottom - i * (height / rows)) * STRIDE;
            for (j = 0; j < width; j++) {
                *shadow_cursor = GRID_COLOUR;
                shadow_cursor++;
            }
        }
    }

    label_x = left;
    label_y = bottom;
    if (as_bars == 1) {
        label_y -= height / rows / 2;
    }
    switch (mode) {
    case 1:
        label_x -= 8;
        label_y -= 4;
        break;
    case 2:
        entry = 0;
        label_x -= 19;
        break;
    }
    for (i = 0; i < rows; i++) {
        switch (mode) {
        case 1:
            print_decimal_at(i * y_unit, colour, label_y, label_x, 1);
            break;
        case 2:
            text_centre_x = label_x;
            draw_text(game_text[diplom_table[entry].name], colour, label_y, -1,
                1);
            entry++;
            break;
        }
        label_y -= height / rows;
    }

    tick_x = left;
    if (as_bars == 1) {
        tick_x += width / columns / 2;
    }
    label_y = bottom + 8;
    switch (mode) {
    case 1:
        entry = game_month + 1;
        if (game_month == MONTHS) {
            entry = 0;
        }
        break;
    case 2:
        entry = 0;
        break;
    }
    for (i = 0; i < columns; i++) {
        switch (mode) {
        case 1:
            text_centre_x = tick_x;
            draw_text(game_text[month_text_index[entry]], colour, label_y, -1,
                1);
            entry++;
            if (entry == MONTHS) {
                entry = 0;
            }
            break;
        case 2:
            text_centre_x = tick_x;
            draw_text(game_text[diplom_table[entry].name], colour, label_y, -1,
                1);
            entry++;
            break;
        }
        tick_x += width / columns;
    }

    switch (mode) {
    case 1:
        entry = game_month + 1;
        if (entry == MONTHS) {
            entry = 0;
        }
        value = 0;
        for (j = FIRST_REGION; j < LAST_REGION; j++) {
            value += alien_stats[entry][j];
        }
        break;
    case 2:
        entry = game_month + 1;
        if (entry == MONTHS) {
            entry = 0;
        }
        break;
    }
    if (as_bars == 0) {
        count = columns - 1;
    } else {
        count = columns;
    }
    for (i = 0; i < count; i++) {
        switch (mode) {
        case 1:
            previous = value;
            entry++;
            if (entry == MONTHS) {
                entry = 0;
            }
            value = 0;
            for (j = FIRST_REGION; j < LAST_REGION; j++) {
                value += alien_stats[entry][j];
            }
            break;
        case 2:
            previous = 0;
            for (j = FIRST_REGION; j < LAST_REGION; j++) {
                previous += alien_stats[entry][j];
            }
            entry++;
            if (entry == MONTHS) {
                entry = 0;
            }
            break;
        }
        if (as_bars == 0) {
            x0 = i * width / columns + left;
            y0 = bottom - previous * y_scale / 100;
            x1 = (i + 1) * width / columns + left;
            y1 = bottom - value * y_scale / 100;
            line_setup(x0, y0, x1, y1);
            while (x0 != x1 || y0 != y1) {
                shadow_cursor = shadow_screen + x0 + y0 * STRIDE;
                *shadow_cursor = GRAPH_COLOUR;
                step_line_point(&x0, &y0);
            }
        } else {
            x0 = i * width / columns + left;
            y0 = bottom - previous * y_scale / 100;
            x1 = (i + 1) * width / columns + left;
            for (y = bottom; y >= y0; y--) {
                for (value = x0; value < x1; value++) {
                    shadow_cursor = shadow_screen + value + y * STRIDE;
                    *shadow_cursor = GRAPH_COLOUR;
                }
            }
        }
    }
}
