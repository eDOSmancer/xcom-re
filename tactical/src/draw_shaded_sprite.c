#include "game.h"

#define SCREEN_WIDTH 320
#define ROW_PIXELS 32      /* the sprite is 32 pixels wide */
#define SKIP_CODE 0xfe     /* followed by a count of pixels to skip */
#define END_CODE 0xff
#define SHADE_LEVELS 16    /* the colours come in ramps of 16 */
#define DARKEST 15         /* last colour of a ramp */

/*
 * @0003e4f0: draws a packed sprite of 32 pixels a row at dst. The first byte
 * of data is the row it starts at (`shift` is taken off again); then 0xfe
 * and a count skips pixels, 0xff ends the sprite, any other byte is one
 * pixel. Rows below `limit` are passed over without drawing. A shade of 1
 * to 15 darkens each colour inside its ramp of 16, not beyond the last one;
 * from 16 on every pixel is drawn in colour 15; 0 and less leaves the
 * colours alone. `amount` is the start row and then a count of columns.
 */
void draw_shaded_sprite(unsigned char *dst, unsigned char *data, short shade,
        short limit, short shift)
{
    short skip;
    short row;
    int amount;
    short code = 0;
    short col;

    amount = *data;
    data++;
    dst = dst + amount * SCREEN_WIDTH - shift * SCREEN_WIDTH;
    row = amount;
    col = 0;
    while (row < limit) {
        code = *data++;
        if (code == END_CODE) {
            break;
        }
        if (code == SKIP_CODE) {
            code = *data++;
            dst += code / ROW_PIXELS * SCREEN_WIDTH;
            amount = code % ROW_PIXELS;
            dst += amount;
            row += code / ROW_PIXELS;
            col += code % ROW_PIXELS;
            if (col >= ROW_PIXELS) {
                col -= ROW_PIXELS;
                row++;
                dst += SCREEN_WIDTH - ROW_PIXELS;
            }
        } else {
            col++;
            dst++;
            if (col == ROW_PIXELS) {
                col = 0;
                row++;
                dst += SCREEN_WIDTH - ROW_PIXELS;
            }
        }
    }
    if (code == END_CODE) {
        return;
    }
    if (shade < SHADE_LEVELS && shade > 0) {
        while (*data != END_CODE) {
            code = *data;
            data++;
            if (code == SKIP_CODE) {
                skip = *data++;
                dst += skip / ROW_PIXELS * SCREEN_WIDTH;
                dst += skip % ROW_PIXELS;
                row += skip / ROW_PIXELS;
                col += skip % ROW_PIXELS;
                if (col >= ROW_PIXELS) {
                    col -= ROW_PIXELS;
                    row++;
                    dst += SCREEN_WIDTH - ROW_PIXELS;
                }
            } else {
                if (shade + (short)(code % SHADE_LEVELS) > DARKEST) {
                    code = DARKEST;
                } else {
                    code += shade;
                }
                col++;
                *dst++ = code;
                if (col == ROW_PIXELS) {
                    dst += SCREEN_WIDTH - ROW_PIXELS;
                    row++;
                    col = 0;
                }
            }
        }
    } else if (shade >= SHADE_LEVELS) {
        while (*data != END_CODE) {
            code = *data++;
            if (code == SKIP_CODE) {
                skip = *data;
                data++;
                dst += skip / ROW_PIXELS * SCREEN_WIDTH;
                dst += skip % ROW_PIXELS;
                row += skip / ROW_PIXELS;
                col += skip % ROW_PIXELS;
                if (col >= ROW_PIXELS) {
                    col -= ROW_PIXELS;
                    row++;
                    dst += SCREEN_WIDTH - ROW_PIXELS;
                }
            } else {
                col++;
                *dst++ = DARKEST;
                if (col == ROW_PIXELS) {
                    dst += SCREEN_WIDTH - ROW_PIXELS;
                    row++;
                    col = 0;
                }
            }
        }
    } else {
        while (*data != END_CODE) {
            code = *data;
            data++;
            if (code == SKIP_CODE) {
                skip = *data;
                data++;
                dst += skip / ROW_PIXELS * SCREEN_WIDTH;
                dst += skip % ROW_PIXELS;
                row += skip / ROW_PIXELS;
                col += skip % ROW_PIXELS;
                if (col >= ROW_PIXELS) {
                    col -= ROW_PIXELS;
                    row++;
                    dst += SCREEN_WIDTH - ROW_PIXELS;
                }
            } else {
                col++;
                *dst++ = code;
                if (col == ROW_PIXELS) {
                    dst += SCREEN_WIDTH - ROW_PIXELS;
                    row++;
                    col = 0;
                }
            }
        }
    }
}
