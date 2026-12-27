#include <conio.h>
#include <string.h>
#include "game.h"

#define SCREEN_WIDTH 320    /* bytes per line of the screen (mode 13h) */
#define KEY_ENTER 0x0d
#define KEY_BACKSPACE 0x08
#define KEY_SPECIAL 0xe1    /* the font has this letter at 0x9e */
#define KEY_SPECIAL_CODE 0x9e
#define BLINK_FIRST 10      /* frames of the first blink phase */
#define BLINK_NEXT 6        /* and of the others */

/*
 * @0003ed40: edits the text buf in place at (x, y) until Enter is pressed.
 * Keys come from kbhit and getch; a character is added while the text is
 * shorter than maxlen - 1. Each frame the field is restored from the
 * background picture_buffer, the text is drawn, and a blinking "*" cursor
 * follows it. small selects the 6-pixel font (8 rows), otherwise the large
 * one (16 rows) measured with large_char_gap.
 * Inferred: the start value of cursor_on, which is set again before the loop.
 */
void read_text_input(char *buf, short y, short x, short maxlen,
                     short colour, short small)
{
    unsigned char *dst;
    unsigned char cursor_on = 1;
    unsigned char key = 0;
    short c;
    short len;
    unsigned char blink;
    int max;
    unsigned char *src;
    short i;
    short r;
    short total;
    short rows;
    short width;

    cursor_on = 1;
    blink = BLINK_FIRST;
    fflush(stdout);
    len = strlen(buf);
    if (small != 0) {
        rows = 8;
        width = (maxlen - 1) * 6 + 6;
    } else {
        width = 9 * (maxlen - 1) + 9;
        rows = 16;
    }
    hide_cursor();
    copy_to_screen(1);
    for (; key != KEY_ENTER; ) {
        if (kbhit()) {
            key = getch();
            if (key == KEY_SPECIAL) {
                key = KEY_SPECIAL_CODE;
            }
            if (key > 0x1f && key < 0xa1) {
                if (len < maxlen - 1) {
                    buf[len] = key;
                    buf[len + 1] = '\0';
                    len++;
                }
            }
            if (key == KEY_BACKSPACE && len > 0) {
                len--;
                buf[len] = '\0';
            }
            wait_retraces(2);
        }
        i = 0;
        total = 0;
        while (buf[i] != '\0') {
            if (small != 0) {
                total += glyph_width(buf[i]);
            } else {
                total += large_char_gap(buf[i]);
            }
            i++;
        }
        if (small != 0) {
            max = maxlen - 1;
            if (total > max * 5 && i > 0) {
                len--;
            }
            buf[len] = '\0';
        } else {
            max = maxlen - 1;
            if (total > max * 9 && i > 0) {
                len--;
            }
            buf[len] = '\0';
        }
        dst = shadow_screen + y * SCREEN_WIDTH + x;
        src = (unsigned char *)picture_buffer + y * SCREEN_WIDTH + x;
        for (r = 0; r < rows; r++) {
            for (c = 0; c < width; c++) {
                *dst++ = *src++;
            }
            dst += SCREEN_WIDTH - width;
            src += SCREEN_WIDTH - width;
        }
        draw_text(buf, colour, y, x, small);
        if (cursor_on != 0) {
            draw_text(cursor_text, colour, 0, -1, small);
            blink--;
            if (blink == 0) {
                cursor_on = 0;
                blink = BLINK_NEXT;
            }
        } else {
            blink--;
            if (blink == 0) {
                cursor_on = 1;
                blink = BLINK_NEXT;
            }
        }
        copy_to_screen(1);
    }
    redraw_cursor();
    copy_to_screen(1);
}
