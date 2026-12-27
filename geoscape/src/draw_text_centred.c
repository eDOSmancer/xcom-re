#include "game.h"

#define GLYPH_W 8
#define GLYPH_H 9
#define GLYPH_BYTES 72 /* GLYPH_W * GLYPH_H */
#define SCREEN_STRIDE 320
#define CLIP_W 256
#define CLIP_H 200

/*
 * @00039a30: draw a string in the small font, centred on text_centre_x and
 * with its top row at y. A glyph pixel is the colour minus one plus its
 * value, so the colour is a shade offset and pixel 0 is left alone.
 * Control codes take no width and are not drawn; 0xe1 is drawn as 0x9e.
 * Pixels outside x 0..255 and y 0..199 are not written. Leaves text_cursor
 * past the end of the text and text_centre_x at 0. The x argument is
 * overwritten by the centring before it is used. `row` first holds the
 * width of the text, then counts glyph rows.
 */
void draw_text_centred(unsigned char *text, unsigned char colour, short y,
                       short x)
{
    short row;
    unsigned char ch;
    short gx;
    unsigned char *dst;
    unsigned char pixel;
    short gy;
    short col;
    unsigned char *glyph;
    short done;
    short width;

    text_cursor = text;
    done = 0;
    row = 0;
    while (done == 0) {
        ch = *text_cursor;
        if (ch == '\0') {
            prev_chars[0] = ch;
            prev_chars[1] = ch;
            prev_chars[2] = ch;
            prev_chars[3] = ch;
            done = 1;
            x = text_centre_x - row / 2;
        } else if (ch > 0x1f) {
            if (ch == 0xe1) {
                ch = 0x9e;
            }
            row += char_width[ch];
        }
        text_cursor++;
    }

    colour--;
    while (*text != '\0') {
        gx = x;
        gy = y;
        ch = *text;
        if (ch == 0xe1) {
            ch = 0x9e;
        }
        glyph = small_font + (ch - '!') * GLYPH_BYTES;
        dst = shadow_screen + gx + gy * SCREEN_STRIDE;
        if (ch != ' ') {
            for (row = 0; row < GLYPH_H; row++) {
                for (col = 0; col < GLYPH_W; col++) {
                    pixel = *glyph;
                    glyph++;
                    if (pixel != 0 && gx >= 0 && gx < CLIP_W
                        && gy >= 0 && gy < CLIP_H) {
                        *dst = colour + pixel;
                    }
                    dst++;
                    gx++;
                }
                dst += SCREEN_STRIDE - GLYPH_W;
                gy++;
                gx -= GLYPH_W;
            }
        }
        width = char_width[ch];
        x += width;
        text++;
    }
    text_centre_x = 0;
}
