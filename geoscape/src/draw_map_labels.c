#include "game.h"

#define LABEL_COUNT 16
#define LABEL_COLOUR 0xf0 /* 240 */
#define GLOBE_CENTRE_X 0x80 /* 128 */
#define GLOBE_CENTRE_Y 0x64 /* 100 */

/*
 * @0003e390: draw the name of each labelled place that is on the globe and
 * inside the screen, centred on it. The screen clip is x -40..300 and
 * y -40..240. The table is read as a stream of (lon, lat, name) shorts.
 */
void draw_map_labels(void)
{
    short i;
    short *field;
    struct globe_point pt;
    short lon;
    short lat;
    short name;
    short sx;
    short sy;

    field = &map_labels[0].lon;
    for (i = 0; i < LABEL_COUNT; i++) {
        lon = *field++;
        lat = *field++;
        name = *field++;
        pt = project_globe_point(lon, lat);
        if (pt.front != -1) {
            sx = pt.x + GLOBE_CENTRE_X;
            sy = pt.y + GLOBE_CENTRE_Y;
            if (sx >= -40 && sx <= 300 && sy >= -40 && sy <= 240) {
                text_centre_x = sx;
                draw_text_centred((unsigned char *)game_text[name],
                             LABEL_COLOUR, sy, sx);
            }
        }
    }
}
