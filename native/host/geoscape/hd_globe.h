/*
 * The globe in high resolution (hd_globe.c), from the data and the view of the
 * game: what it draws is noted, not the pixels.
 */
#ifndef NATIVE_HD_GLOBE_H
#define NATIVE_HD_GLOBE_H

#include "../hd.h"

void hd_note_globe(struct hd_surface *s);               /* sea, land and borders, before the game draws them */
void hd_note_cities(struct hd_surface *s);              /* without their names, which are letters */
void hd_note_markers(struct hd_surface *s, int colour_offset);  /* bases, craft, UFOs */

#endif
