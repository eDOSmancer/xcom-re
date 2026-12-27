#include "game.h"

#define SCREEN_WIDTH 320    /* bytes per row of the screen */
#define SCREEN_ROWS 200
#define VIEW_WIDTH 256      /* the globe is drawn left of the menu */
#define CENTRE_X 128
#define CENTRE_Y 100
#define COLUMN_SHIFT 28     /* CENTRE_X - CENTRE_Y, for columns */

/* Values of chord_mode, see trace_globe_outline. */
#define CHORDS_COLUMNS 0
#define CHORDS_PLAIN 2

/*
 * @0002d5c0: draws the disc of the globe, one chord after the other, with
 * the integer circle algorithm. Pass 0 goes from the top edge down to 45
 * degrees, pass 1 from the middle up to there, pass 2 from the middle down,
 * pass 3 from the bottom edge up. n counts the steps, radius is the other
 * leg. half is half a chord, row the row it stands on, or the column when
 * trace_globe_outline chose columns. The chord through the centre comes
 * after pass 1. The chord is written out twice, as the original has it.
 *
 * Inferred: the start values of pending, start and count_rows_mid, which
 * nothing reads; they only show in the order of the stack slots.
 */
void draw_globe_disc(void)
{
    short count_plain_mid;
    short pending = 0;
    short first_cols_mid;
    short radius;
    short first_rows;
    short first_cols;
    short start = 0;
    short count_rows;
    short count_rows_mid = 0;
    short n;
    short half;
    short first_rows_mid;
    short first_plain;
    short row;
    short pass;
    short start_mid;
    short count_plain;
    short length;
    short count_cols_mid;
    short count_cols;
    short length_mid;
    short add;
    short limit;
    short first_plain_mid;
    int twice;
    short err;

    trace_globe_outline();
    for (pass = 0; pass < 4; pass++) {
        n = 0;
        radius = globe_radius;
        add = 1;
        limit = 2 * radius - 1;
        err = 0;
        pending = 0;
        if (pass == 0) {
            row = CENTRE_Y - radius;
            row--;
        } else if (pass == 1) {
            half = radius;
            row = CENTRE_Y;
        } else if (pass == 2) {
            half = radius;
            row = CENTRE_Y;
        } else {
            row = CENTRE_Y + radius + 1;
        }
        while (n <= radius) {
            if (pass == 0) {
                half = n;
            } else if (pass == 1) {
                row--;
                pending = 1;
            } else if (pass == 2) {
                row++;
                pending = 1;
            } else {
                half = n;
            }
            n++;
            err += add;
            add += 2;
            twice = 2 * err;
            if (limit < twice) {
                radius--;
                err -= limit;
                limit -= 2;
                if (pass == 0) {
                    pending = 1;
                    row++;
                } else if (pass == 1) {
                    half = radius;
                } else if (pass == 2) {
                    half = radius;
                } else {
                    pending = 1;
                    row--;
                }
            }
            /* the chord is complete: draw it */
            if (pending != 0) {
                pending = 0;
                start = CENTRE_X - half;
                length = half * 2 + 1;
                if (chord_mode == CHORDS_PLAIN) {
                    if (row >= 0 && row < SCREEN_ROWS) {
                        first_plain = start;
                        shadow_cursor = shadow_screen;
                        count_plain = length;
                        if (start > 0) {
                            shadow_cursor += SCREEN_WIDTH * row + first_plain;
                        } else {
                            shadow_cursor += SCREEN_WIDTH * row;
                        }
                        draw_globe_chord(row, first_plain, count_plain);
                    }
                } else if (chord_mode != CHORDS_COLUMNS) {
                    if (row >= 0 && row < SCREEN_ROWS) {
                        if (half > CENTRE_X) {
                            first_rows = 0;
                            count_rows = VIEW_WIDTH;
                        } else {
                            first_rows = start;
                            count_rows = length;
                        }
                        shadow_cursor = shadow_screen;
                        shadow_cursor += first_rows + SCREEN_WIDTH * row;
                        draw_globe_chord(row, first_rows, count_rows);
                    }
                } else {
                    if (row >= -COLUMN_SHIFT &&
                            row < SCREEN_ROWS + COLUMN_SHIFT) {
                        if (half >= CENTRE_Y) {
                            first_cols = 0;
                            count_cols = SCREEN_ROWS;
                        } else {
                            count_cols = length;
                            first_cols = CENTRE_Y - half;
                        }
                        shadow_cursor = shadow_screen;
                        shadow_cursor +=
                            row + COLUMN_SHIFT
                            + SCREEN_WIDTH * first_cols;
                        draw_globe_chord(row + COLUMN_SHIFT, first_cols,
                                     count_cols);
                    }
                }
            }
        }
        /* the chord through the centre */
        if (pass == 1) {
            half = globe_radius;
            row = CENTRE_Y;
            start_mid = CENTRE_X - half;
            length_mid = 2 * half + 1;
            if (chord_mode == CHORDS_PLAIN) {
                if (row >= 0 && row < SCREEN_ROWS) {
                    count_plain_mid = length_mid;
                    first_plain_mid = start_mid;
                    shadow_cursor = shadow_screen;
                    if (first_plain_mid > 0) {
                        shadow_cursor += row * SCREEN_WIDTH + start_mid;
                    } else {
                        shadow_cursor += SCREEN_WIDTH * row;
                    }
                    draw_globe_chord(row, first_plain_mid, count_plain_mid);
                }
            } else if (chord_mode != CHORDS_COLUMNS) {
                if (row >= 0 && row < SCREEN_ROWS) {
                    if (half > CENTRE_X) {
                        first_rows_mid = 0;
                        count_rows_mid = VIEW_WIDTH;
                    } else {
                        first_rows_mid = start_mid;
                        count_rows_mid = length_mid;
                    }
                    shadow_cursor = shadow_screen;
                    shadow_cursor += first_rows_mid + SCREEN_WIDTH * row;
                    draw_globe_chord(row, first_rows_mid, count_rows_mid);
                }
            } else {
                if (row >= -COLUMN_SHIFT
                        && row < SCREEN_ROWS + COLUMN_SHIFT) {
                    if (half >= CENTRE_Y) {
                        first_cols_mid = 0;
                        count_cols_mid = SCREEN_ROWS;
                    } else {
                        first_cols_mid = CENTRE_Y - half;
                        count_cols_mid = length_mid;
                    }
                    shadow_cursor = shadow_screen;
                    shadow_cursor +=
                        row + COLUMN_SHIFT
                        + SCREEN_WIDTH * first_cols_mid;
                    draw_globe_chord(COLUMN_SHIFT + row, first_cols_mid,
                                 count_cols_mid);
                }
            }
        }
    }
}
