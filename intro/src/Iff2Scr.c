#include "game.h"

/* The VGA frame buffer (mode 13h) and the bytes of one screen row. */
#define VGA_RAM 0xa0000
#define VGA_ROW 320

/*
 * @00010b4d: decode an IFF/ILBM picture in memory onto the VGA screen.
 * Reads the BMHD, CMAP and BODY chunks (BODY is byte-run compressed) and
 * returns the colour map, or NULL if a chunk is missing. Height is kept
 * in the frame but never read here.
 */
unsigned char *Iff2Scr(unsigned char *si)
{
    unsigned char c; /* declared in the original, unused */
    unsigned char *coladdr;
    unsigned char *tmp;
    unsigned char *sc;
    unsigned char *line;
    short Width;
    short Height; /* declared in the original, unused */
    short Depth;
    unsigned short x;
    unsigned short y;
    signed char a;
    signed char dx;

    coladdr = si;
    tmp = si;
    sc = (unsigned char *)VGA_RAM;
    tmp = FindStr(si, "BMHD");
    if (tmp == NULL) {
        return NULL;
    }
    Width = *tmp++ << 8;
    Width += *tmp++;
    Depth = *tmp++ << 8;
    Depth += *tmp++;
    coladdr = FindStr(si, "CMAP");
    if (coladdr == NULL) {
        return NULL;
    }
    tmp = FindStr(si, "BODY");
    if (tmp == NULL) {
        return NULL;
    }
    for (y = 0; y < Depth; y++) {
        x = 0;
        line = sc;
        sc += VGA_ROW;
        while (x < Width) {
            a = *tmp++;
            if (a >= 0) {
                x += a;
                for (; a >= 0; a--) {
                    *line++ = *tmp++;
                }
            } else if (a < 0) {
                a = -a;
                x += a;
                dx = *tmp++;
                for (; a >= 0; a--) {
                    *line++ = dx;
                }
            }
            x++;
        }
    }
    return coladdr;
}
