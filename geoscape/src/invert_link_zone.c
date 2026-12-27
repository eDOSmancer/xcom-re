#include "game.h"

/* Bytes per line of the screen (mode 13h). */
#define SCREEN_WIDTH 320

/*
 * @00030aa0: reverse the pixels of the rectangle of the screen of a
 * link: each pixel becomes 0xa8 minus its value. The x fields of
 * the table are lines and its y fields columns, as in click_links.
 */
void invert_link_zone(struct link_rec *link)
{
    short top;
    short left;
    short index;
    short row;
    short col;
    short rows;
    short cols;
    unsigned char *pixel;
    short i;
    short j;

    top = link->win_top;
    left = link->win_left;
    index = link->field_1a + 1;
    row = link_hit_zones[index].line_from;
    rows = link_hit_zones[index].line_to - row;
    col = link_hit_zones[index].column_from;
    cols = link_hit_zones[index].column_to - col;
    pixel = shadow_screen;
    row += top;
    col += left;
    pixel += row * SCREEN_WIDTH + col;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            *pixel = 0x58 - *pixel + 0x50;
            pixel++;
        }
        pixel += SCREEN_WIDTH - cols;
    }
}
