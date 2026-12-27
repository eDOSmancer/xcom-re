#include "game.h"

#define BAND_LENGTH 22   /* the band along the first diagonal: x + y */
#define BAND_ABOVE 2     /* how far y - x may lie above the view's */
#define BAND_BELOW 21    /* and below it */

/*
 * @000286c0: 1 if the map cell x, y lies in the slanted band of cells that
 * the view shows, 0 otherwise.
 */
short is_in_scan_band(short x, short y)
{
    short found = 0;

    if (x + y >= view_y + view_x && x + y < view_y + view_x + BAND_LENGTH
        && y - x <= view_x - view_y + BAND_ABOVE
        && y - x > view_x - view_y - BAND_BELOW) {
        found = 1;
    }
    return found;
}
