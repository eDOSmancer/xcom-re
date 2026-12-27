#include "game.h"

/* Bytes per row of the screen buffer. */
#define SCREEN_STRIDE 320

/* The sharp s of the texts and its place in the fonts. */
#define GLYPH_SHARP_S 0xe1
#define FONT_SHARP_S 0x9e

/* Characters up to this one are not drawn. */
#define LAST_CONTROL 0x1f

/*
 * @00039410: draws `text` in shade `colour`. With a wrap width or a centre
 * set, the text is first cut into lines (text_lines): 0 ends it, a newline
 * ends a line, 1 and 2 also change to the large and the small font. A line
 * that gets too wide goes back to its last space. Then the lines are drawn
 * and the y below them is stored. Without these settings the characters are
 * drawn from x, y on, or behind the previous text when x is -1.
 */
void draw_text(char *text, unsigned char colour, unsigned char y, short x,
               unsigned char small)
{
    short font;
    short total;
    short brk_width;
    short overflow;
    short pos;
    unsigned char *cur;
    unsigned char line_small;
    short n;
    short prev_nonspace;
    short done;
    short i;
    unsigned char c;
    short brk;
    short width;
    short line_end;

    if (text_wrap_width != 0 || text_centre_x != 0 || text_centre_y != 0) {
        brk_width = 0;
        pos = 0;
        brk = 0;
        line_end = 0;
        overflow = 0;
        font = small;
        prev_nonspace = 1;
        done = 0;
        prev_chars[3] = prev_chars[2] =
                prev_chars[1] = prev_chars[0] = 0;
        text_lines[0].small = font;
        text_line_index = 0;
        max_char_gap = 0;
        if (text_centre_x != 0) {
            width = 0;
        } else {
            width = x;
        }
        text_cursor = (unsigned char *)text;
        while (done == 0) {
            c = *text_cursor;
            if (c == GLYPH_SHARP_S) {
                c = FONT_SHARP_S;
            }
            pos++;
            if (text_wrap_width != 0 && width + max_char_gap -
                2 >= text_wrap_width) {
                if (brk != 0) {
                    overflow = 1;
                    line_end = 1;
                }
            } else if (c == 0 || c == '\n' || c == 1 || c == 2) {
                line_end = 1;
                brk_width = width;
                brk = pos;
                if (c == 1) {
                    font = 0;
                }
                if (c == 2) {
                    font = 1;
                }
                if (c == 0) {
                    done = 1;
                }
                brk--;
            }
            if (line_end != 0) {
                line_end = 0;
                if (overflow != 0) {
                    do {
                        text_cursor--;
                        pos--;
                    } while (*text_cursor != ' ');
                    overflow = 0;
                }
                text_lines[text_line_index].x = x;
                text_lines[text_line_index].skip = pos - brk;
                prev_chars[0] = 0;
                prev_chars[1] = 0;
                prev_chars[2] = 0;
                prev_chars[3] = 0;
                width = x;
                text_lines[text_line_index].count = brk;
                if (text_centre_x != 0) {
                    text_lines[text_line_index].x = text_centre_x -
                        (brk_width + max_char_gap) / 2;
                    width = 0;
                }
                text_line_index++;
                brk_width = width;
                text_lines[text_line_index].small = font;
                pos = 0;
                brk = 0;
                max_char_gap = 0;
            } else if (c > LAST_CONTROL) {
                if (c == ' ') {
                    if (prev_nonspace != 0) {
                        prev_nonspace = 0;
                        brk = pos - 1;
                        brk_width = width;
                    }
                } else {
                    prev_nonspace = 1;
                }
                if (font != 0) {
                    width += char_width[c];
                } else {
                    width += large_char_gap(c);
                }
            }
            text_cursor++;
        }
        if (text_centre_y != 0) {
            total = 0;
            for (i = 0; i < text_line_index; i++) {
                if (text_lines[i].small != 0) {
                    total += 8;
                } else {
                    total += 16;
                }
            }
            y = text_centre_y - total / 2;
        }
        for (i = 0; i < text_line_index; i++) {
            text_x = shadow_screen + y * SCREEN_STRIDE
                           + text_lines[i].x;
            line_small = text_lines[i].small;
            for (n = 0; n < text_lines[i].count; n++) {
                c = *text;
                if (c == GLYPH_SHARP_S) {
                    c = FONT_SHARP_S;
                }
                if (c > LAST_CONTROL) {
                    if (line_small != 0) {
                        draw_small_char(c, colour, text_x);
                    } else {
                        draw_big_char(c, colour, text_x);
                    }
                }
                text++;
            }
            text += text_lines[i].skip;
            if (text_lines[i].small != 0) {
                y += 8;
            } else {
                y += 16;
            }
            prev_chars[0] = 0;
            prev_chars[1] = 0;
            prev_chars[2] = 0;
            prev_chars[3] = 0;
        }
        text_end_y = y;
    } else {
        if (x != -1) {
            cur = shadow_screen + y * SCREEN_STRIDE + x;
            text_x = cur;
            prev_chars[0] = 0;
            prev_chars[1] = 0;
            prev_chars[2] = 0;
            prev_chars[3] = 0;
        } else {
            cur = text_x;
        }
        while (*text != 0) {
            c = *text;
            if (c == GLYPH_SHARP_S) {
                c = FONT_SHARP_S;
            }
            if (c > LAST_CONTROL) {
                if (small != 0) {
                    draw_small_char(c, colour, text_x);
                } else {
                    draw_big_char(c, colour, text_x);
                }
            } else if (c == '\n') {
                if (small != 0) {
                    cur += 8 * SCREEN_STRIDE;
                } else {
                    cur += 16 * SCREEN_STRIDE;
                }
                text_x = cur;
                prev_chars[0] = 0;
                prev_chars[1] = 0;
                prev_chars[2] = 0;
                prev_chars[3] = 0;
            }
            text++;
        }
    }
    text_wrap_width = 0;
    text_centre_x = 0;
    text_centre_y = 0;
}
