#include "game.h"

/*
 * @0001ad30: runs over the path_step_count records of path_records and calls
 * trace_shot_path for each. Returns 1 when a record reports a hit, or when the
 * cursor (x, y, z) is the one saved in cursor_x..3a while hit_unit
 * is set. Stops early when hit_terrain or hit_unit is set.
 */
short probe_cursor_records(short x, short y, short z)
{
    short n;
    short *rec;
    short found;
    short hit;

    found = 0;
    DAT_00073a34 = 1;
    rec = path_records;
    for (n = path_step_count; n > 0; n--) {
        if (n == 1) {
            DAT_00073a34 = 0;
        }
        start_x = *rec++;
        start_y = *rec++;
        start_z = *rec++;
        point_x = rec[0];
        point_y = rec[1];
        point_z = rec[2];
        hit = trace_shot_path(0);
        if (DAT_00073a34 == 0) {
            if (hit != 0 || (cursor_x == x && y == cursor_y &&
                             cursor_z == z && hit_unit != 0)) {
                found = 1;
            }
        }
        if (hit_terrain != 0 || hit_unit != 0) {
            break;
        }
    }
    DAT_00073a34 = 0;
    return found;
}
