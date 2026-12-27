/* flags: -4r -oaxet */
#include <string.h>
#include "game.h"
#include "names_sprites.h"

#define SCREEN_WIDTH    320
#define FRAME_RINGS     5       /* lines of the frame, one inside the other */
#define FRAME_THICKNESS 5       /* columns and lines the frame takes */

/*
 * @00013284: draw a frame of 5 lines of different colours into the shadow
 * screen, a box of height lines and width columns with its top left corner
 * at (left, top), then copy the picture of the sheet (the background) over the
 * inside of it. Seen from the outside, the lines are colour + 2, + 1, + 0,
 * + 1 and + 2 (8 bit arithmetic). Of the colour only the low 8 bits count.
 *
 * The routine is made for boxes of at least 13 by 13: it counts with 16 bit
 * numbers, and a count of 0 makes a loop run 65536 times. Of the position
 * only the low 16 bits of top * 320 count.
 * original bug: it loads colour + 8 into registers as a fill colour and
 * never uses it. The inside is copied in a head of up to 3 bytes (up to the
 * next multiple of 4 in the shadow screen), double words and a tail; if the
 * inside is less than 3 columns wide that goes wrong, which is why the
 * code below copies the width in one piece.
 */
void draw_box(int top, int left, int height, int width, unsigned char colour)
{
    unsigned char *pixel;
    unsigned char *source;
    unsigned char ring_colour;
    unsigned short across;
    unsigned short down;
    unsigned short inner_width;
    unsigned char rows;
    int ring;
    int count;

    pixel = SHADOW_SCREEN + left + (unsigned short)(top * SCREEN_WIDTH);
    source = BACKGROUND + left + (unsigned short)(top * SCREEN_WIDTH);
    for (ring = 0; ring < FRAME_RINGS; ring++) {
        if (ring < 2) {
            ring_colour = (unsigned char)colour + 2 - ring;
        } else {
            ring_colour = (unsigned char)colour + ring - 2;
        }
        across = width - 1 - 2 * ring;
        down = height - 1 - 2 * ring;
        /* top edge to the right, right edge down */
        for (count = across; count != 0; count--) {
            *pixel++ = ring_colour;
        }
        count = down;
        do {
            *pixel = ring_colour;
            pixel += SCREEN_WIDTH;
        } while ((unsigned short)--count != 0);
        /* bottom edge to the left, left edge up */
        for (count = across; count != 0; count--) {
            *pixel-- = ring_colour;
        }
        count = down;
        do {
            *pixel = ring_colour;
            pixel -= SCREEN_WIDTH;
        } while ((unsigned short)--count != 0);
        pixel += SCREEN_WIDTH + 1;
    }
    source += FRAME_THICKNESS * SCREEN_WIDTH + FRAME_THICKNESS;
    inner_width = width - 2 * FRAME_THICKNESS;
    rows = height - 2 * FRAME_THICKNESS;
    do {
        memcpy(pixel, source, inner_width);
        pixel += SCREEN_WIDTH;
        source += SCREEN_WIDTH;
    } while (--rows != 0);
}
