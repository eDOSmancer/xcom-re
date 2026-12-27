#include "game.h"

#define REGIONS 11          /* the twelfth is left out here */
#define CITY 3              /* the kind of place that is a city */
#define SPOTS 10
#define NO_SPOT -1
#define FIRST_CITY 0x2d9    /* texts with the names of the cities */
#define NO_POINT -10000     /* projection result on the far side */
#define CENTRE_X 128        /* the centre of the globe on the screen */
#define CENTRE_Y 100
#define VIEW_W 256          /* the part of the screen with the globe */
#define VIEW_H 200
#define LINE_BYTES 320      /* from one row of the screen to the next */
#define DOT_COLOUR 0xb
#define RIM_COLOUR 0xe
#define NAME_COLOUR 0x8b

/*
 * @0003e450: draw the cities on the globe: a dot of 3 x 3 pixels, with
 * another colour in the middle, and the name below it for each city on the
 * near side. Regions 1 and 2 have no cities, and -1 ends the list of a
 * region. The names are counted through the regions.
 */
void draw_cities(void)
{
    short sy;
    struct point16 p;
    short region;
    short sx;
    short spot;
    short lat;
    short dy;
    short lon;
    short dx;
    short name;

    for (name = FIRST_CITY, region = 0; region < REGIONS; region++) {
        for (spot = 0; spot < SPOTS; spot++) {
            if (region == 1 || region == 2) {
                break;
            }
            lon = place_spots[region][CITY][spot].lon;
            lat = place_spots[region][CITY][spot].lat;
            if (lon == NO_SPOT) {
                break;
            }
            p = project_point_rounded(lon, lat);
            if (p.x != NO_POINT) {
                sx = p.x + CENTRE_X;
                sy = p.y + CENTRE_Y;
                if (sx >= -40 && sx <= 300 && sy >= -40 && sy <= 240) {
                    shadow_cursor = shadow_screen;
                    shadow_cursor += (sx - 1) + LINE_BYTES * (sy - 1);
                    for (dy = -1; dy < 2;
                         shadow_cursor += LINE_BYTES - 3, dy++) {
                        for (dx = -1; dx < 2; shadow_cursor++, dx++) {
                            if (sx + dx >= 0 && sx + dx < VIEW_W
                                && sy + dy >= 0 && sy + dy < VIEW_H) {
                                if (dy == 0 && dx == 0) {
                                    *shadow_cursor = DOT_COLOUR;
                                } else {
                                    *shadow_cursor = RIM_COLOUR;
                                }
                            }
                        }
                    }
                    sy += 2;
                    text_centre_x = sx;
                    draw_text_centred(game_text[name], NAME_COLOUR, sy, sx);
                }
            }
            name++;
        }
    }
}
