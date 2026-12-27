#include <conio.h>
#include <string.h>

#include "game.h"

#define SCREEN_WIDTH 320
#define SMALL_CELL 6 /* widest small character cell */
#define LARGE_CELL 9
#define KEY_ENTER 13
#define KEY_BACKSPACE 8
#define KEY_SHARP_S_IN 0xe1 /* the key of the sharp s ... */
#define KEY_SHARP_S_OUT 0x9e /* ... draws the glyph at 0x9e */
#define BLINK_START 10
#define BLINK_PHASE 6

/*
 * @0002c890: edit the string text, at most length - 1 characters long, on
 * the screen at (x, y). Reads keys until Enter, adds printable ones and
 * removes the last one with Backspace, and drops a character that no
 * longer fits the field. Each turn clears the field, draws the text and,
 * while the cursor is on, a "*" after it.
 */
void edit_text_field(char *text, short y, short x, short length, short colour,
        short small)
{
    unsigned char key = 0;
    short width;
    short text_width; /* later the row that is cleared */
    unsigned char cursor_on = 1;
    unsigned char *pixel;
    short height;
    unsigned char blink = BLINK_START;
    short i; /* later the column */
    short count = strlen(text);

    if (small != 0) {
        width = (length - 1) * SMALL_CELL + SMALL_CELL;
        height = 8;
    } else {
        width = (length - 1) * LARGE_CELL + LARGE_CELL;
        height = 16;
    }
    hide_cursor();
    while (key != KEY_ENTER) {
        if (kbhit()) {
            key = getch();
            if (key == KEY_SHARP_S_IN) {
                key = KEY_SHARP_S_OUT;
            }
            if (key > 0x1f && key < 0xa1 && count < length - 1) {
                text[count + 1] = '\0';
                text[count] = key;
                count++;
            }
            if (key == KEY_BACKSPACE && count > 0) {
                count--;
                text[count] = '\0';
            }
            call_with_low_word(2);
        }
        i = 0;
        text_width = 0;
        while (text[i] != '\0') {
            if (small != 0) {
                text_width += glyph_width(text[i]);
            } else {
                text_width += large_char_gap(text[i]);
            }
            i++;
        }
        if (small != 0) {
            if (text_width > (length - 1) * 5 && i > 0) {
                count--;
            }
            text[count] = '\0';
        } else {
            if (text_width > (length - 1) * 9 && i > 0) {
                count--;
            }
            text[count] = '\0';
        }
        pixel = screen + y * SCREEN_WIDTH + x;
        for (text_width = 0; text_width < height; text_width++) {
            for (i = 0; i < width; i++) {
                *pixel++ = 0;
            }
            pixel += SCREEN_WIDTH - width;
        }
        draw_text(text, colour, y, x, small);
        if (cursor_on != 0) {
            draw_text("*", colour, 0, -1, small);
            blink--;
            if (blink == 0) {
                cursor_on = 0;
                blink = BLINK_PHASE;
            }
        } else {
            blink--;
            if (blink == 0) {
                cursor_on = 1;
                blink = BLINK_PHASE;
            }
        }
        copy_to_screen(1);
    }
    redraw_mouse_cursor();
}
