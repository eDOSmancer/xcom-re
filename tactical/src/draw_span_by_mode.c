#include "game.h"

/*
 * @0003f440: draws a strip of an image at pixel, clipped at the top of the
 * screen: the rows above the screen are skipped by raising rows. Mode 0 to
 * 3 selects the drawing routine; nothing is drawn when rows reach 40.
 */
void draw_span_by_mode(unsigned char *pixel, short index, unsigned char *image,
        unsigned short *offsets, short arg_5, short rows, short arg_7,
        short mode, short row)
{
    int above;
    int rest;

    offsets += index;
    image += *offsets;
    arg_7 += row;
    if ((int)pixel - row * 320 < (int)screen) {
        above = screen - pixel + row * 320;
        rest = above % 320;
        above = above / 320;
        if (rest != 0) {
            above++;
        }
        if (above > 40) {
            above = 40;
        }
        if (rows < above) {
            rows = above;
        }
    }
    if (rows < 40) {
        if (mode == 0) {
            draw_tile_from_row(pixel, image, arg_5, rows, row);
        } else if (mode == 1) {
            draw_tile_left_half(pixel, image, arg_5, rows, arg_7, row);
        } else if (mode == 2) {
            draw_tile_right_half(pixel, image, arg_5, rows, arg_7, row);
        } else {
            draw_tile_rows(pixel, image, arg_5, rows, arg_7, row);
        }
    }
}
