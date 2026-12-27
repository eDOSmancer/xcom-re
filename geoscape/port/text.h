/*
 * Globals of the screen and text routines of GEOSCAPE.EXE. The same text of
 * port/text.c is used for TACTICAL.EXE with its own copy of this file.
 */
#ifndef PORT_TEXT_H
#define PORT_TEXT_H

/* a picture buffer: 8 bytes, a far pointer and padding */
struct surface_slot {
    unsigned char *buffer;      /* near pointer; the selector that follows is
                                   always the one of the data */
    unsigned short selector;
    short unused;
};

extern struct surface_slot DAT_00061834[];
extern unsigned char DAT_00061c98[16];

extern unsigned char DAT_00061ca9[256];

#define shade_table     DAT_00061ca9
#define surface_table   DAT_00061834
#define glyph_colours   DAT_00061c98
#define work_screen     shadow_screen

#endif
