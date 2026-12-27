#include "game.h"

/* Longitude and latitude are in 1/8 degree, LON_UNITS to a turn. */
#define HALF_TURN (LON_UNITS / 2)
#define LAT_60 480 /* 60 degrees */
#define LAT_75 600 /* 75 degrees */
#define LAT_85 680 /* 85 degrees */

/*
 * @0003e0c0: how far lon is from the longitude of the last call, the short
 * way round the globe, mapped to a band 0..8 (more distance, higher band).
 * Latitudes above 60 degrees move the band towards 4. The parameter lon is
 * reused: it holds the distance, then the band. The last longitude is
 * written back unchanged.
 */
short lon_band(short lon, short lat)
{
    short last;

    last = time_longitude;
    if (last > lon) {
        if ((last - lon) > HALF_TURN) {
            lon += LON_UNITS;
            lon = lon - last;
        } else {
            lon = last - lon;
        }
    } else {
        if ((lon - last) > HALF_TURN) {
            lon = (last + LON_UNITS) - lon;
        } else {
            lon = lon - last;
        }
    }

    if (lon < 500) { /* 62.5 degrees */
        lon = 0;
    } else if (lon < 600) {
        lon = 1;
    } else if (lon < 660) {
        lon = 2;
    } else if (lon < 710) {
        lon = 3;
    } else if (lon < 730) {
        lon = 4;
    } else if (lon < 780) {
        lon = 5;
    } else if (lon < 840) {
        lon = 6;
    } else if (lon < 940) {
        lon = 7;
    } else {
        lon = 8;
    }

    if (lat < 0) {
        lat = -lat;
    }
    if (lon < 4) {
        if (lat > LAT_60) {
            lon++;
        }
        if (lat > LAT_75 && lon < 4) {
            lon++;
        }
        if (lat > LAT_85 && lon < 4) {
            lon++;
        }
    }
    if (lon > 4) {
        if (lat > LAT_60) {
            lon--;
        }
        if (lat > LAT_75 && lon > 4) {
            lon--;
        }
        if (lat > LAT_85 && lon > 4) {
            lon--;
        }
    }
    time_longitude = last;
    return lon;
}
