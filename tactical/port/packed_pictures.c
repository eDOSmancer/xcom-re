/* flags: -4r -oilrt -oe -s */
#include "game.h"

/*
 * The drawing routines for packed pictures in C. The original is in assembly
 * (0x13b85 to 0x152c3).
 *
 * A packed picture is the row it starts at, then codes from left to right and
 * top to bottom: 0xff ends the picture, 0xfe and a count pass over pixels
 * that stay as they are, any other byte is the colour of one pixel.
 *
 * The four routines for parts of a tile are called only by draw_span_clipped
 * and draw_span_by_mode, which nothing calls.
 */

#define SCREEN_WIDTH    320
#define SKIP_CODE       0xfe
#define END_CODE        0xff
#define SHADES          16      /* the colours come in ramps of 16 */
#define DARKEST         15
#define TILE_WIDTH      32
#define TILE_HEIGHT     40
#define HALF_WIDTH      (TILE_WIDTH / 2)
#define ALL_ROWS        256     /* more than a picture can have */

struct packed_picture {
    unsigned char *data;        /* the next code */
    int width;
    int row;                    /* where its pixel belongs */
    int column;
};

/* a colour made darker by 0 to 16 steps: at most to the end of its ramp */
#define SHADED(colour, shade) \
    ((colour) % SHADES + (shade) > DARKEST ? DARKEST : (colour) + (shade))


/* a colour made darker by 0 to 15 steps, or black from 16 on */
static unsigned char shaded(unsigned char colour, int shade)
{
    if (shade <= 0) {
        return colour;
    }
    if (shade >= SHADES || colour % SHADES + shade >= SHADES) {
        return DARKEST;
    }
    return colour + shade;
}


/*
 * Draw the columns first to last of a tile, from row top up to bottom, with
 * its row 0 at pixels.
 *
 * original bug: the row is compared with top and bottom in even columns only.
 * When a skip ends in an odd column, the next pixel is left out although it
 * is in the first row to be drawn, or drawn although it is below the last.
 */
static void draw_tile_part(unsigned char *pixels, unsigned char *data,
        int shade, int top, int bottom, int first, int last)
{
    int row;
    int column;
    int is_visible;
    unsigned char code;

    row = *data++;
    column = 0;
    is_visible = 0;
    for (;;) {
        if (column % 2 == 0) {
            if (row >= bottom) {
                return;
            }
            is_visible = row >= top;
        }
        code = *data++;
        if (code == END_CODE) {
            return;
        }
        if (code == SKIP_CODE) {
            column += *data++;
        } else {
            if (is_visible && column >= first && column <= last) {
                pixels[row * SCREEN_WIDTH + column] = shaded(code, shade);
            }
            column++;
        }
        while (column >= TILE_WIDTH) {
            column -= TILE_WIDTH;
            row++;
        }
    }
}


/*
 * @00013b85: draw a tile without its rows above top. dst is where its row
 * `shift` goes.
 */
void draw_tile_from_row(unsigned char *dst, unsigned char *image,
    int shade, int top, int shift)
{
    draw_tile_part(dst - shift * SCREEN_WIDTH, image, shade, top, ALL_ROWS,
        0, TILE_WIDTH - 1);
}


/* @00013e65: the same for the rows from top up to bottom */
void draw_tile_rows(unsigned char *dst, unsigned char *image,
    int shade, int top, int bottom, int shift)
{
    if (top < bottom) {
        draw_tile_part(dst - shift * SCREEN_WIDTH, image, shade, top, bottom,
            0, TILE_WIDTH - 1);
    }
}


/* @00014161: the same, only the right half of the tile */
void draw_tile_right_half(unsigned char *dst, unsigned char *image,
    int shade, int top, int bottom, int shift)
{
    if (top < bottom) {
        draw_tile_part(dst - shift * SCREEN_WIDTH, image, shade, top, bottom,
            HALF_WIDTH, TILE_WIDTH - 1);
    }
}


/* @0001448f: the same, only the left half of the tile */
void draw_tile_left_half(unsigned char *dst, unsigned char *image,
    int shade, int top, int bottom, int shift)
{
    if (top < bottom) {
        draw_tile_part(dst - shift * SCREEN_WIDTH, image, shade, top, bottom,
            0, HALF_WIDTH - 1);
    }
}


/*
 * Pass over the rows above the clip window. Returns 0 when the picture
 * ends there.
 */
static int skip_to_window(struct packed_picture *picture)
{
    unsigned char *codes = picture->data;
    int width = picture->width;
    int row = picture->row;
    int column = picture->column;
    unsigned char code;

    while (row < clip_top) {
        code = *codes++;
        if (code == END_CODE) {
            return 0;
        }
        column += code == SKIP_CODE ? *codes++ : 1;
        while (column >= width) {
            column -= width;
            row++;
        }
    }
    picture->data = codes;
    picture->row = row;
    picture->column = column;
    return 1;
}


/*
 * Draw the rest of a picture whose left edge is at x of the screen, inside
 * the clip window. The original takes pixels in twos where it can, which
 * shows at the right edge of a picture and of the window; is_single says that
 * the first pixel is taken alone.
 *
 * original bugs:
 * - The second pixel of a pair is drawn in the row of the first, even if it
 *   belongs to the next one.
 * - It is drawn at the left edge of the window even if the window is empty.
 * - A skip or end code behind the last pixel of a row is forgotten if that
 *   pixel was to be the first of a pair. Its count is then a colour, or the
 *   bytes behind the picture are drawn. This and the first need a picture cut
 *   off at the top by a skip that ends in an odd column.
 * - The lower edge is first looked at after a skip or at the end of a row. A
 *   picture that starts below it is drawn up to there.
 * - The offset of the first row is cut to 16 bits: rows from 205 on start at
 *   the top of the screen again.
 */
static void draw_in_window(struct packed_picture *picture, int x, int shade,
        int is_single)
{
    unsigned char *codes = picture->data;
    unsigned char *pixels;              /* where its column 0 is drawn */
    int width = picture->width;
    int column = picture->column;
    int rows_left = clip_bottom - picture->row;
    int before_window = x - clip_left;
    unsigned int window = clip_right > clip_left ? clip_right - clip_left : 0;
    unsigned int at;                    /* column in the window */
    unsigned char code;

    if (shade < 0) {
        shade = 0;
    } else if (shade > SHADES) {
        shade = SHADES;
    }
    pixels = screen + (unsigned short)(picture->row * SCREEN_WIDTH) + x;
    for (;;) {
        code = *codes++;
        if (code >= SKIP_CODE) {
            if (code == END_CODE) {
                return;
            }
            column += *codes++;
            is_single = column % 2;
        } else {
            at = before_window + column;
            if (at < window) {
                pixels[column] = SHADED(code, shade);
            }
            column++;
            if (is_single) {
                is_single = 0;
            } else if (*codes < SKIP_CODE) {
                code = *codes++;
                at++;
                if (at < window || at == 0) {
                    pixels[column] = SHADED(code, shade);
                }
                column++;
            } else if (column >= width) {
                codes++;                /* the forgotten code */
            }
            if (column < width) {
                continue;
            }
        }
        while (column >= width) {
            column -= width;
            pixels += SCREEN_WIDTH;
            rows_left--;
        }
        if (rows_left <= 0) {
            return;
        }
    }
}


/*
 * @000148bc: draw a picture of any even width with its upper left corner at
 * (column, row) of the screen, inside the clip window.
 */
void draw_picture_clipped(short column, short row, unsigned char *script,
    short width)
{
    struct packed_picture picture;

    picture.width = width;
    picture.row = row + *script++;
    picture.column = 0;
    picture.data = script;
    if (skip_to_window(&picture)) {
        draw_in_window(&picture, column, 0, 0);
    }
}


/*
 * The loop of draw_whole_width. COLOUR is what is drawn for `code`: a macro,
 * so that tiles in full light do not pay for the shading.
 */
#define DRAW_CODES(COLOUR) \
    for (;;) { \
        code = *codes++; \
        if (code < SKIP_CODE) { \
            *pixel++ = (COLOUR); \
            if (pixel < row_end) { \
                continue; \
            } \
        } else if (code == END_CODE) { \
            return; \
        } else { \
            pixel += *codes++; \
        } \
        while (pixel >= row_end) { \
            pixel += SCREEN_WIDTH - TILE_WIDTH; \
            row_end += SCREEN_WIDTH; \
            rows_left--; \
        } \
        if (rows_left <= 0) { \
            return; \
        } \
    }

/*
 * Draw the rest of a tile that is not cut off at the left or right: most
 * are not, and this is faster than draw_in_window. rows_left is how many rows
 * there are down to the lower edge of the window.
 */
static void draw_whole_width(struct packed_picture *tile, int x, int shade,
        int rows_left)
{
    unsigned char *codes = tile->data;
    unsigned char *pixel;
    unsigned char *row_end;             /* behind its last pixel */
    unsigned char code;

    pixel = screen + (unsigned short)(tile->row * SCREEN_WIDTH) + x;
    row_end = pixel + TILE_WIDTH;
    pixel += tile->column;
    if (shade <= 0) {
        DRAW_CODES(code)
    } else if (shade >= SHADES) {
        DRAW_CODES(DARKEST)
    } else {
        DRAW_CODES(SHADED(code, shade))
    }
}


/*
 * @00014bb8: draw a tile, a unit or another picture of that size with its
 * upper left corner at (x, y) of the screen, inside the clip window, and
 * darker by shade.
 */
void draw_tile_clipped(short x, short y, int data, int shade)
{
    struct packed_picture tile;
    unsigned char *codes;

    if (y > clip_bottom || y + TILE_HEIGHT < clip_top || x > clip_right
            || x + TILE_WIDTH < clip_left) {
        return;
    }
    codes = (unsigned char *)data;
    tile.width = TILE_WIDTH;
    tile.row = y + *codes++;
    tile.column = 0;
    tile.data = codes;
    if (!skip_to_window(&tile) || tile.row >= clip_bottom) {
        return;
    }
    if (x >= clip_left && x + TILE_WIDTH <= clip_right) {
        draw_whole_width(&tile, x, shade, clip_bottom - tile.row);
    } else {
        draw_in_window(&tile, x, shade, tile.column % 2);
    }
}
