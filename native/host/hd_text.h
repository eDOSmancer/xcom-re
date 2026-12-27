/*
 * The letters of the game in high resolution: smooth outlines, made by program
 * from the game's own small pictures of them (hd_text.c). Widths and places are
 * those of the game, the colours too: a pixel of value v is colour + v, and all
 * between two of them is a mixture of both.
 *
 * To note a letter that the game draws with draw_small_glyph (8 x 9 bytes) or
 * draw_large_glyph (16 x 16), beside the drawing into `explained`:
 *
 *      hd_note_glyph(&work, glyph, 8, 9, x, y, hd_whole, colour);
 *
 * Below the letter there must be notes too (a picture, a box: hd_note_box),
 * or the square pixels of the small letter look out behind its round corners.
 *
 * The values: 1 the letter, 2 half of it at its corners, 3 a quarter, 4 the
 * dark edge around it, 5 the corners of the edge, 0 nothing. A font of one
 * colour (the digits 3 x 5 of the battle's panel) has only 1: give colour - 1.
 */
#ifndef NATIVE_HD_TEXT_H
#define NATIVE_HD_TEXT_H

#include "hd.h"

void hd_note_glyph(struct hd_surface *s, const unsigned char *glyph, int w, int h, int x, int y, struct hd_rect clip,
                   int colour);

#endif
