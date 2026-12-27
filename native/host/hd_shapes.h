/*
 * Pictures without a master, boxes and lines in high resolution (hd_shapes.c).
 * They follow the palette of the moment. Coordinates are original pixels.
 */
#ifndef NATIVE_HD_SHAPES_H
#define NATIVE_HD_SHAPES_H

#include "hd.h"

/* a picture of w x h bytes, with smooth edges instead of squares; mask (or NULL): 0 where it is transparent.
   With hd_palette NULL its master is shown, if there is one, in the light and the colours of the palette of the moment */
void hd_note_picture(struct hd_surface *s, const unsigned char *pixels, const unsigned char *mask, int w, int h, int x, int y,
                     struct hd_rect clip);
/* the same as exact squares, for what is made of upright lines and boxes */
void hd_note_squares(struct hd_surface *s, const unsigned char *pixels, const unsigned char *mask, int w, int h, int x, int y,
                     struct hd_rect clip);
/* either of them, for pictures that are different all the time: only the last ones are remembered */
void hd_note_passing(struct hd_surface *s, int is_smooth, const unsigned char *pixels, const unsigned char *mask, int w, int h,
                     int x, int y, struct hd_rect clip);
/* draw_button: light above and left, dark below and right, `colour` + 2 inside; the inside too */
void hd_note_button(struct hd_surface *s, struct hd_rect box, int colour);
/* draw_box: a round bar of 5 pixels, `colour` + 2 at its edges; not the inside */
void hd_note_frame(struct hd_surface *s, struct hd_rect box, int colour);
/* a line between two pixels; width in original pixels */
void hd_note_line(struct hd_surface *s, int x0, int y0, int x1, int y1, double width, int colour, struct hd_rect clip);

/* for other files that draw */
uint32_t hd_mix(uint32_t a, uint32_t b, int part);                      /* part of b, 0 to 256 */
uint32_t hd_between(const uint32_t *colours, double colour);            /* a colour between two of the palette */

#endif
