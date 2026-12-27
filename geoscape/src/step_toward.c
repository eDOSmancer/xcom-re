#include <stdlib.h>
#include "game.h"

#define HALF_TURN 1440      /* 0x5a0: half of LON_UNITS */
#define POLE 720            /* 0x2d0: a quarter turn, the latitude of a pole */
/* Codes of a step: along one axis, along both. */
#define STEP_STRAIGHT 0x1518
#define STEP_DIAGONAL 0x1d88

#define MIRROR 0x168000     /* 2 * MIRROR_LIMIT */
#define MIRROR_LIMIT 0xb4000

/*
 * @000421d0: one step of a position toward a target on the globe. The step
 * goes the short way round in longitude, and the latitude moves by one unit
 * at most. The code tells which of the two was taken. At a pole the position
 * is put just inside the pole, on the target's longitude.
 */
struct step_result step_toward(short lon, short lat, short target_lon,
                               short target_lat)
{
    struct step_result r;
    short lon_step;
    short dlon;
    short dlat;
    int dlat_term;
    int prod;
    short lat_step;
    int cos_lat;
    int cos_target;

    r.lon = lon;
    r.lat = lat;
    r.code = 0;

    if (lat == POLE || lat == -POLE) {
        r.lon = target_lon;
        if (lat == POLE) {
            r.lat = POLE - 1;
        } else {
            r.lat = -(POLE - 1);
        }
    } else {
        dlon = abs(lon - target_lon);
        if (dlon > HALF_TURN) {
            dlon = LON_UNITS - dlon;
        }
        if (lon < target_lon) {
            if (target_lon - lon < HALF_TURN) {
                lon_step = 1;
            } else {
                lon_step = -1;
            }
        } else {
            if (lon - target_lon < HALF_TURN) {
                lon_step = -1;
            } else {
                lon_step = 1;
            }
        }
        dlat = abs(lat - target_lat);
        if (lat >= 0) {
            cos_lat = cos_table[lat];
        } else {
            cos_lat = sine_table[lat + POLE];
        }
        if (target_lat >= 0) {
            cos_target = cos_table[target_lat];
        } else {
            cos_target = sine_table[target_lat + POLE];
        }
        prod = dlon;
        prod *= cos_target;
        dlat_term = dlat;
        dlat_term <<= 10;
        if (lat < target_lat) {
            lat_step = 1;
        } else if (lat > target_lat) {
            lat_step = -1;
        } else {
            lat_step = 0;
        }
        if (dlon > POLE && HALF_TURN - dlat < dlon) {
            if (abs(lat) >= abs(target_lat)) {
                if (lat_step == 0) {
                    if (lat > 0) {
                        lat_step = 1;
                    } else {
                        lat_step = -1;
                    }
                } else {
                    lat_step = -lat_step;
                }
                if (prod < MIRROR_LIMIT) {
                    prod = MIRROR - prod;
                }
            }
            if (dlat_term < MIRROR_LIMIT) {
                dlat_term = MIRROR - dlat_term;
            }
        }
        if (cos_lat == 0) {
            cos_lat = 1;
        }
        lon_step = (lon_step << 10) / cos_lat;
        if (abs(lon_step) > dlon) {
            if (lon_step < 0) {
                lon_step = -dlon;
            } else {
                lon_step = dlon;
            }
        }
        if (prod > dlat_term) {
            r.code = STEP_STRAIGHT;
            r.lon += lon_step;
            if (prod < 2 * dlat_term) {
                r.lat += lat_step;
                r.code = STEP_DIAGONAL;
            }
        } else {
            r.lat += lat_step;
            r.code = STEP_STRAIGHT;
            if (dlat_term < 2 * prod) {
                r.lon += lon_step;
                r.code = STEP_DIAGONAL;
            }
        }
    }
    if (r.lon >= LON_UNITS) {
        r.lon -= LON_UNITS;
    }
    if (r.lon < 0) {
        r.lon += LON_UNITS;
    }
    if (r.lat == POLE || r.lat == -POLE) {
        r.lon = target_lon;
    }
    return r;
}
