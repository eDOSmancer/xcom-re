#include "game.h"

#define LINE_PIXEL 0xa2 /* pixel value of a drawn line */
/* The projected centre of the globe on the screen. */
#define CENTRE_X 128
#define CENTRE_Y 100
/* The part of the screen that shows the globe, in pixels. */
#define VIEW_W 256
#define VIEW_H 200
#define LINE_BYTES 320 /* from one row of the screen buffer to the next */

/*
 * @0003e1f0: draw the lines of the table globe_lines on the globe. A -1
 * starts a line with two points; any other entry is a further point (lon,
 * lat) that continues the line from the previous one; -2 ends the table.
 * Each segment is projected, skipped when it is off screen, then walked
 * with step_line_point.
 */
void draw_globe_lines(void)
{
    short x1;
    short x0;
    short last_lon;
    short last_lat;
    short y0;
    short y1;
    short visible;
    short *entry;
    short from_lon;
    short from_lat;
    struct globe_point from;
    struct globe_point to;

    entry = globe_lines;
    while (*entry != -2) {
        if (*entry == -1) {
            entry++;
            from_lon = *entry++;
            from_lat = *entry++;
            last_lon = *entry++;
            last_lat = *entry++;
        } else {
            from_lon = last_lon;
            from_lat = last_lat;
            last_lon = *entry++;
            last_lat = *entry++;
        }
        from = project_globe_point(from_lon, from_lat);
        to = project_globe_point(last_lon, last_lat);
        if (from.front == -1) {
            continue;
        }

        visible = 1;
        x0 = from.x + CENTRE_X;
        y0 = from.y + CENTRE_Y;
        x1 = to.x + CENTRE_X;
        y1 = to.y + CENTRE_Y;
        if (x0 < 0 && x1 < 0) {
            visible = 0;
        }
        if (x0 > VIEW_W - 1 && x1 > VIEW_W - 1) {
            visible = 0;
        }
        if (y0 < 0 && y1 < 0) {
            visible = 0;
        }
        if (y0 > VIEW_H - 1 && y1 > VIEW_H - 1) {
            visible = 0;
        }
        if (visible == 0) {
            continue;
        }

        line_setup(x0, y0, x1, y1);
        while (x0 != x1 || y0 != y1) {
            if (x0 >= 0 && x0 < VIEW_W && y0 >= 0 && y0 < VIEW_H) {
                shadow_cursor = shadow_screen;
                shadow_cursor += x0 + LINE_BYTES * y0;
                *shadow_cursor = LINE_PIXEL;
            }
            step_line_point(&x0, &y0);
        }
    }
}
