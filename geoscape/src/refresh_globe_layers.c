#include "game.h"

/*
 * @0002a430: refreshes the globe layers. It runs draw_globe_disc, stores the
 * square of globe_radius in globe_radius_squared and calls
 * draw_world_polygon for every index from 0 to 665. When detail_layers is
 * set, draw_globe_lines is called above 90 in globe_radius, draw_map_labels
 * above 120 and draw_cities above 180.
 */
void refresh_globe_layers(void)
{
    short i;

    draw_globe_disc();
    globe_radius_squared = globe_radius * globe_radius;
    for (i = 0; i < 666; i++) {
        draw_world_polygon(i);
    }
    if (detail_layers != 0) {
        if (globe_radius > 90) {
            draw_globe_lines();
        }
        if (globe_radius > 120) {
            draw_map_labels();
        }
        if (globe_radius > 180) {
            draw_cities();
        }
    }
}
