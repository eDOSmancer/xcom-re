/* flags: -4r -oaxet -s */
#include "game.h"
#include "text.h"

/*
 * Letters of the two fonts, drawn straight into a picture 320 bytes wide.
 * A glyph has one byte per pixel; 0 is transparent, any other value g gives
 * the pixel 3 * g + colour (modulo 256). Also two copies of rows of words
 * that nothing calls.
 */

#define SCREEN_WIDTH    320
#define SMALL_WIDTH     8
#define SMALL_HEIGHT    9
#define LARGE_SIZE      16
#define BLOCK_ROWS      0x78
#define BLOCK_WORDS     0x70
#define BLOCK_LOW_MASK  0xffff          /* 16 bits of the pointer wrap alone */


/*
 * @000147c7: copy rows of words, `words` of them in each of `rows` rows (0
 * means 65536 rows), upwards or, if backwards is not 0, downwards in
 * memory. After each row both pointers move by -step bytes (more, as they
 * have already moved over the row). Dead: nothing calls it.
 */
void copy_word_rows(void *source, void *target, unsigned short rows,
                    int words, int step, int backwards)
{
    unsigned short *from;
    unsigned short *to;
    int direction;
    int count;

    from = source;
    to = target;
    direction = (backwards != 0) ? -1 : 1;
    do {
        for (count = words; count != 0; count--) {
            *to = *from;
            from += direction;
            to += direction;
        }
        from = (unsigned short *)((unsigned char *)from - step);
        to = (unsigned short *)((unsigned char *)to - step);
        rows--;
    } while (rows != 0);
}


/*
 * @000147fc: copy a block of 0x78 rows of 0x70 words from the picture at
 * `source` to the picture at `target`, both 320 bytes wide. Dead: nothing
 * calls it; the two last words of the call are not used (the routine
 * removes them from the stack).
 *
 * original bug: the pointers move to the next row with 16-bit additions,
 * so the 64K block that they lie in never changes.
 */
void copy_block(unsigned char *target, unsigned char *source,
                int unused_3, int unused_4, int unused_5, int unused_6)
{
    unsigned long from;
    unsigned long to;
    int rows;
    int words;

    from = (unsigned long)source;
    to = (unsigned long)target;
    for (rows = BLOCK_ROWS; rows != 0; rows--) {
        for (words = BLOCK_WORDS; words != 0; words--) {
            *(unsigned short *)to = *(unsigned short *)from;
            from += 2;
            to += 2;
        }
        from = (from & ~(unsigned long)BLOCK_LOW_MASK)
            | ((from + SCREEN_WIDTH - 2 * BLOCK_WORDS) & BLOCK_LOW_MASK);
        to = (to & ~(unsigned long)BLOCK_LOW_MASK)
            | ((to + SCREEN_WIDTH - 2 * BLOCK_WORDS) & BLOCK_LOW_MASK);
    }
}


static void draw_glyph_block(unsigned char *glyph, unsigned char *target,
                             int colour, int width, int height)
{
    int row;
    int column;

    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            if (*glyph != 0) {
                *target = (unsigned char)(3 * *glyph + colour);
            }
            glyph++;
            target++;
        }
        target += SCREEN_WIDTH - width;
    }
}


/* @0001483c: a glyph of 8 by 9 pixels */
void draw_small_glyph(void *glyph, void *target, int colour)
{
    draw_glyph_block(glyph, target, colour, SMALL_WIDTH, SMALL_HEIGHT);
}


/* @0001487c: a glyph of 16 by 16 pixels. Dead: nothing calls it. */
void draw_large_glyph(void *glyph, void *target, int colour)
{
    draw_glyph_block(glyph, target, colour, LARGE_SIZE, LARGE_SIZE);
}
