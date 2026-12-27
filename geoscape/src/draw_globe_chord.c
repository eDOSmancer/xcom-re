#include "game.h"

#define NO_POINT (-10000)   /* the outline does not cross this line */
#define FADE_STEPS 15       /* shades on each side of an edge */
#define DARK 192
#define MIDDLE 208
#define BRIGHT 223
#define VIEW_WIDTH 256      /* the globe is drawn left of the menu */
#define SCREEN_WIDTH 320    /* bytes per row of the screen */

/* One pixel, then on to the next one of the row or of the column. */
#define ACROSS \
    *shadow_cursor++ = shade
#define DOWN \
    *shadow_cursor = shade; \
    shadow_cursor += SCREEN_WIDTH

/* Draw with one shade as far as `bound`, but not beyond `end`. */
#define FILL(bound, end, PIXEL) \
    for (; x < bound && x < end; x++) { \
        PIXEL; \
    }

/* The same, but the shade changes (shade++ or shade--) every `step` pixels. */
#define FADE(bound, end, PIXEL, CHANGE) \
    for (; x < bound && x < end; x++) { \
        PIXEL; \
        part++; \
        if (part == step) { \
            CHANGE; \
            part = 0; \
        } \
    }

/*
 * @0003d090: draws one chord of the globe's disc at shadow_cursor, a row or,
 * when chord_mode is 0, a column. It starts at `first`; `last` comes in as
 * its length and becomes its end. One half of the globe is dark, one
 * is bright, with FADE_STEPS shades on either side of each edge between them.
 * trace_globe_outline has noted the edges of each line:
 * row_first and row_second by row, col_first and col_second
 * by column. DAT_0006c308 tells whether the chord starts bright. A line
 * without an edge gets one shade, which depends on the direction of the
 * centre. In chord_mode 2, straight above a pole, both ends fade.
 * step is the width of one shade, part the pixels already drawn with it.
 *
 * Inferred: most branches have variables of their own, which only shows in
 * the order of the stack slots. The original gives one bright chord without
 * an edge the shade MIDDLE where its three sisters have DARK.
 */
void draw_globe_chord(short line, short first, short last)
{
    short fade_end_pole;
    short part;
    short fade_end_1_cols_bright;
    short fade_end_1_rows_dark;
    short fade_end_2_cols_dark;
    short plain_end_2_cols_bright;
    short edge_2_rows_dark;
    short middle_cols;
    short middle_pole;
    short edge_1_cols;
    short x;
    short middle_rows;
    short plain_end_1_rows;
    short plain_end_2_rows_bright;
    short edge_2_cols_bright;
    short edge_1_rows;
    short fade_end_2_cols_bright;
    short edge_2_rows_bright;
    short step;
    short fade_end_1_rows_bright;
    short shade;
    short fade_end_2_rows_dark;
    short plain_end_pole_dark;
    short plain_end_pole_bright;
    short edge_2_cols_dark;
    short fade_end_1_cols_dark;
    short plain_end_2_cols_dark;
    short plain_end_1_cols;
    short fade_end_2_rows_bright;
    short plain_end_2_rows_dark;

    step = globe_radius / 90;
    last += first;
    if (chord_mode == 2) {
        if (DAT_0006c308 != 0) {
            if (first < 0) {
                x = 0;
            } else {
                x = first;
            }
            middle_pole = (last + first) / 2;
            fade_end_pole = first + step * FADE_STEPS;
            shade = (x - first) / step + MIDDLE;
            part = (x - first) % step;
            FADE(fade_end_pole, middle_pole, ACROSS, shade++)
            plain_end_pole_bright = last - step * FADE_STEPS;
            shade = BRIGHT;
            FILL(plain_end_pole_bright, VIEW_WIDTH, ACROSS)
            if (x < plain_end_pole_bright) {
                shadow_cursor += plain_end_pole_bright - x;
                x = plain_end_pole_bright;
            }
            shade = (last - x) / step + MIDDLE;
            part = (last - x) % step;
            FADE(last, VIEW_WIDTH, ACROSS, shade--)
        } else {
            if (first < 0) {
                x = 0;
            } else {
                x = first;
            }
            middle_pole = (last + first) / 2;
            fade_end_pole = first + step * FADE_STEPS;
            shade = MIDDLE - (x - first) / step;
            part = (x - first) % step;
            FADE(fade_end_pole, middle_pole, ACROSS, shade--)
            plain_end_pole_dark = last - step * FADE_STEPS;
            shade = DARK;
            FILL(plain_end_pole_dark, VIEW_WIDTH, ACROSS)
            shade = MIDDLE - (last - x) / step;
            part = step - (last - x) % step;
            if (part == step) {
                part = 0;
            }
            FADE(last, VIEW_WIDTH, ACROSS, shade++)
        }
    } else if (chord_mode != 0) {
        if (DAT_0006c308 != 0) {
            if (row_first[line] == NO_POINT) {
                if (edge_stage == 1) {
                    if (centre_x > 0) {
                        if (centre_z > 0) {
                            shade = BRIGHT;
                        } else {
                            shade = DARK;
                        }
                    } else {
                        if (centre_z > 0) {
                            shade = DARK;
                        } else {
                            shade = BRIGHT;
                        }
                    }
                } else {
                    shade = BRIGHT;
                }
                if (first < 0) {
                    x = 0;
                } else {
                    x = first;
                }
                for (; x < last; x++) {
                    ACROSS;
                }
            } else {
                edge_1_rows = row_first[line];
                if (row_second[line] != NO_POINT) {
                    middle_rows = (row_second[line] + edge_1_rows) / 2;
                    if (last < middle_rows) {
                        middle_rows = last;
                    }
                } else {
                    middle_rows = last;
                }
                plain_end_1_rows = edge_1_rows - step * FADE_STEPS;
                shade = BRIGHT;
                if (first < 0) {
                    x = 0;
                } else {
                    x = first;
                }
                FILL(plain_end_1_rows, middle_rows, ACROSS)
                shade = (edge_1_rows - x) / step + MIDDLE - 1;
                part = step - (edge_1_rows - x) % step;
                if (part == step) {
                    part = 0;
                }
                FADE(edge_1_rows, middle_rows, ACROSS, shade--)
                shade = MIDDLE - 1 - (x - edge_1_rows) / step;
                part = (x - edge_1_rows) % step;
                fade_end_1_rows_bright = edge_1_rows + step * FADE_STEPS;
                FADE(fade_end_1_rows_bright, middle_rows, ACROSS, shade--)
                shade = DARK;
                if (row_second[line] != NO_POINT) {
                    edge_2_rows_bright = row_second[line];
                    plain_end_2_rows_bright = edge_2_rows_bright
                        - step * FADE_STEPS;
                    FILL(plain_end_2_rows_bright, last, ACROSS)
                    shade = MIDDLE - (edge_2_rows_bright - x) / step;
                    part = step - (edge_2_rows_bright - x) % step;
                    if (part == step) {
                        part = 0;
                    }
                    FADE(edge_2_rows_bright, last, ACROSS, shade++)
                    shade = (x - edge_2_rows_bright) / step + MIDDLE;
                    part = (x - edge_2_rows_bright) % step;
                    fade_end_2_rows_bright = edge_2_rows_bright
                        + step * FADE_STEPS;
                    FADE(fade_end_2_rows_bright, last, ACROSS, shade++)
                    shade = BRIGHT;
                    for (; x < last; x++) {
                        ACROSS;
                    }
                } else {
                    for (; x < last; x++) {
                        ACROSS;
                    }
                }
            }
        } else {
            if (row_first[line] == NO_POINT) {
                if (edge_stage == 1) {
                    if (centre_x > 0) {
                        if (centre_z > 0) {
                            shade = DARK;
                        } else {
                            shade = BRIGHT;
                        }
                    } else {
                        if (centre_z > 0) {
                            shade = BRIGHT;
                        } else {
                            shade = DARK;
                        }
                    }
                } else {
                    shade = DARK;
                }
                if (first < 0) {
                    x = 0;
                } else {
                    x = first;
                }
                for (; x < last; x++) {
                    ACROSS;
                }
            } else {
                edge_1_rows = row_first[line];
                if (row_second[line] != NO_POINT) {
                    middle_rows = (row_second[line] + edge_1_rows) / 2;
                    if (last < middle_rows) {
                        middle_rows = last;
                    }
                } else {
                    middle_rows = last;
                }
                plain_end_1_rows = edge_1_rows - step * FADE_STEPS;
                shade = DARK;
                if (first < 0) {
                    x = 0;
                } else {
                    x = first;
                }
                FILL(plain_end_1_rows, middle_rows, ACROSS)
                shade = MIDDLE - (edge_1_rows - x) / step;
                part = step - (edge_1_rows - x) % step;
                if (part == step) {
                    shade++;
                    part = 0;
                }
                FADE(edge_1_rows, middle_rows, ACROSS, shade++)
                shade = (x - edge_1_rows) / step + MIDDLE;
                part = (x - edge_1_rows) % step;
                fade_end_1_rows_dark = edge_1_rows + step * FADE_STEPS;
                FADE(fade_end_1_rows_dark, middle_rows, ACROSS, shade++)
                shade = BRIGHT;
                if (row_second[line] != NO_POINT) {
                    edge_2_rows_dark = row_second[line];
                    plain_end_2_rows_dark = edge_2_rows_dark
                        - step * FADE_STEPS;
                    FILL(plain_end_2_rows_dark, last, ACROSS)
                    shade = (edge_2_rows_dark - x) / step + MIDDLE - 1;
                    part = step - (edge_2_rows_dark - x) % step;
                    if (part == step) {
                        part = 0;
                    }
                    FADE(edge_2_rows_dark, last, ACROSS, shade--)
                    shade = MIDDLE - (x - edge_2_rows_dark) / step;
                    part = (x - edge_2_rows_dark) % step;
                    fade_end_2_rows_dark = edge_2_rows_dark
                        + step * FADE_STEPS;
                    FADE(fade_end_2_rows_dark, last, ACROSS, shade--)
                    shade = DARK;
                    for (; x < last; x++) {
                        ACROSS;
                    }
                } else {
                    for (; x < last; x++) {
                        ACROSS;
                    }
                }
            }
        }
    } else {
        if (DAT_0006c308 != 0) {
            if (col_first[line] == NO_POINT) {
                if (edge_stage == 1) {
                    if (centre_y > 0) {
                        if (centre_z > 0) {
                            shade = BRIGHT;
                        } else {
                            shade = DARK;
                        }
                    } else {
                        if (centre_z > 0) {
                            shade = MIDDLE;
                        } else {
                            shade = BRIGHT;
                        }
                    }
                } else {
                    shade = BRIGHT;
                }
                if (first < 0) {
                    x = 0;
                } else {
                    x = first;
                }
                for (; x < last; x++) {
                    DOWN;
                }
            } else {
                edge_1_cols = col_first[line];
                if (col_second[line] != NO_POINT) {
                    middle_cols = (col_second[line] + edge_1_cols) / 2;
                    if (last < middle_cols) {
                        middle_cols = last;
                    }
                } else {
                    middle_cols = last;
                }
                plain_end_1_cols = edge_1_cols - step * FADE_STEPS;
                shade = BRIGHT;
                if (first < 0) {
                    x = 0;
                } else {
                    x = first;
                }
                FILL(plain_end_1_cols, middle_cols, DOWN)
                shade = (edge_1_cols - x) / step + MIDDLE - 1;
                part = step - (edge_1_cols - x) % step;
                if (part == step) {
                    part = 0;
                }
                FADE(edge_1_cols, middle_cols, DOWN, shade--)
                shade = MIDDLE - 1 - (x - edge_1_cols) / step;
                part = (x - edge_1_cols) % step;
                fade_end_1_cols_bright = edge_1_cols + step * FADE_STEPS;
                FADE(fade_end_1_cols_bright, middle_cols, DOWN, shade--)
                shade = DARK;
                if (col_second[line] != NO_POINT) {
                    edge_2_cols_bright = col_second[line];
                    plain_end_2_cols_bright = edge_2_cols_bright
                        - step * FADE_STEPS;
                    FILL(plain_end_2_cols_bright, last, DOWN)
                    shade = MIDDLE - (edge_2_cols_bright - x) / step;
                    part = step - (edge_2_cols_bright - x) % step;
                    if (part == step) {
                        part = 0;
                    }
                    FADE(edge_2_cols_bright, last, DOWN, shade++)
                    shade = (x - edge_2_cols_bright) / step + MIDDLE;
                    part = (x - edge_2_cols_bright) % step;
                    fade_end_2_cols_bright = edge_2_cols_bright
                        + step * FADE_STEPS;
                    FADE(fade_end_2_cols_bright, last, DOWN, shade++)
                    shade = BRIGHT;
                    for (; x < last; x++) {
                        DOWN;
                    }
                } else {
                    for (; x < last; x++) {
                        DOWN;
                    }
                }
            }
        } else {
            if (col_first[line] == NO_POINT) {
                if (edge_stage == 1) {
                    if (centre_y > 0) {
                        if (centre_z > 0) {
                            shade = DARK;
                        } else {
                            shade = BRIGHT;
                        }
                    } else {
                        if (centre_z > 0) {
                            shade = BRIGHT;
                        } else {
                            shade = DARK;
                        }
                    }
                } else {
                    shade = DARK;
                }
                if (first < 0) {
                    x = 0;
                } else {
                    x = first;
                }
                for (; x < last; x++) {
                    DOWN;
                }
            } else {
                edge_1_cols = col_first[line];
                if (col_second[line] != NO_POINT) {
                    middle_cols = (col_second[line] + edge_1_cols) / 2;
                    if (last < middle_cols) {
                        middle_cols = last;
                    }
                } else {
                    middle_cols = last;
                }
                plain_end_1_cols = edge_1_cols - step * FADE_STEPS;
                shade = DARK;
                if (first < 0) {
                    x = 0;
                } else {
                    x = first;
                }
                FILL(plain_end_1_cols, middle_cols, DOWN)
                shade = MIDDLE - (edge_1_cols - x) / step;
                part = step - (edge_1_cols - x) % step;
                if (part == step) {
                    part = 0;
                }
                FADE(edge_1_cols, middle_cols, DOWN, shade++)
                shade = (x - edge_1_cols) / step + MIDDLE;
                part = (x - edge_1_cols) % step;
                fade_end_1_cols_dark = edge_1_cols + step * FADE_STEPS;
                FADE(fade_end_1_cols_dark, middle_cols, DOWN, shade++)
                shade = BRIGHT;
                if (col_second[line] != NO_POINT) {
                    edge_2_cols_dark = col_second[line];
                    plain_end_2_cols_dark = edge_2_cols_dark
                        - step * FADE_STEPS;
                    FILL(plain_end_2_cols_dark, last, DOWN)
                    shade = (edge_2_cols_dark - x) / step + MIDDLE - 1;
                    part = step - (edge_2_cols_dark - x) % step;
                    if (part == step) {
                        part = 0;
                    }
                    FADE(edge_2_cols_dark, last, DOWN, shade--)
                    shade = MIDDLE - (x - edge_2_cols_dark) / step;
                    part = (x - edge_2_cols_dark) % step;
                    fade_end_2_cols_dark = edge_2_cols_dark
                        + step * FADE_STEPS;
                    FADE(fade_end_2_cols_dark, last, DOWN, shade--)
                    shade = DARK;
                    for (; x < last; x++) {
                        DOWN;
                    }
                } else {
                    for (; x < last; x++) {
                        DOWN;
                    }
                }
            }
        }
    }
}
