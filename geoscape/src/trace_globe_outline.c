#include "game.h"

#define POINTS 20                /* points of the outline */
#define NO_POINT (-10000)        /* a point that is not on the visible side */
#define ROWS 200
#define COLUMNS 320

/* Record the point di of the line on row (or column) si: the first one
   goes to the first table, the next one to the second. edge_stage is 1
   until a second point has been noted, then 2. */
#define NOTE_EDGE(lo, hi, step_a, step_b) \
    do { \
        if (lo[si] == NO_POINT) { \
            lo[si] = di; \
        } else { \
            if (edge_stage == 1) { \
                if (step_a == 1 || step_b == 1) { \
                    hi[si - 1] = lo[si - 1]; \
                } else { \
                    hi[si + 1] = lo[si + 1]; \
                } \
            } \
            if (hi[si] == NO_POINT) { \
                hi[si] = di; \
                edge_stage = 2; \
            } \
        } \
    } while (0)
#define NOTE_ROW() \
    NOTE_EDGE(row_first, row_second, step_y_hi, step_y_lo)
#define NOTE_COLUMN() \
    NOTE_EDGE(col_first, col_second, step_x_hi, step_x_lo)

/*
 * @0002d980: finds the outline of the visible half of the globe for the
 * longitude time_longitude and the latitude globe_lat. POINTS points of
 * the great circle between the two halves are projected (outline_points);
 * points on the side that is not seen are NO_POINT. The lines between them
 * are then walked with the line stepper, and the first and the second point
 * met are noted for each row (row_first, row_second) when the outline
 * is higher than wide, else for each column (col_first, col_second).
 * chord_mode tells which: 1 rows, 0 columns, 2 none, straight above a
 * pole. DAT_0006c308 is a flag from the direction of the centre, for the
 * side of the outline. Some counters serve twice: idx also searches the
 * first point, and count_fwd counts the points while they are projected.
 */
void trace_globe_outline(void)
{
    struct point3 centre;
    struct point16 projected;
    short reached;
    short i;
    short max_y;
    short idx;
    short di;
    short lon;
    short lowest_2;
    short j;
    short prev_x;
    short cur_x;
    short start_2;
    short prev_y;
    short count_fwd;
    short cur_y;
    short last_3;
    short min_x;
    short lat;
    short start;
    short last_2;
    short dir;
    short count;
    short n;
    short max_x;
    short pass;
    short min_y;
    short last;
    short lowest;
    short si;

    setup_globe_angles();
    centre = globe_point_3d(time_longitude, globe_lat);
    centre_x = centre.x;
    centre_y = centre.y;
    centre_z = centre.z;
    if (centre_z != globe_radius && centre_z != -globe_radius) {
        for (i = 0; i < ROWS; i++) {
            row_first[i] = NO_POINT;
        }
        for (i = 0; i < ROWS; i++) {
            row_second[i] = NO_POINT;
        }
        for (i = 0; i < COLUMNS; i++) {
            col_first[i] = NO_POINT;
        }
        for (i = 0; i < COLUMNS; i++) {
            col_second[i] = NO_POINT;
        }
        for (i = 0; i < POINTS; i++) {
            for (j = 0; j < 2; j++) {
                outline_points[i][j] = NO_POINT;
            }
        }

        /* project the points of the rim, 144 steps apart, the near half of the
           longitude first and the far half back */
        max_y = max_x = -globe_radius;
        min_x = min_y = globe_radius;
        count_fwd = 0;
        lon = time_longitude + 720;
        if (lon > LON_UNITS) {
            lon -= LON_UNITS;
        }
        for (lat = -720; lat <= 720; lat += 144) {
            projected = project_point(lon, lat);
            if (projected.x != NO_POINT) {
                outline_points[count_fwd][0] = projected.x + 128;
                outline_points[count_fwd][1] = projected.y + 100;
                if (max_x < projected.x) {
                    max_x = projected.x;
                }
                if (projected.x < min_x) {
                    min_x = projected.x;
                }
                if (max_y < projected.y) {
                    max_y = projected.y;
                }
                if (min_y > projected.y) {
                    min_y = projected.y;
                }
            }
            count_fwd++;
        }
        lon += 1440;
        if (lon > LON_UNITS) {
            lon -= LON_UNITS;
        }
        for (j = 576; j >= -576; j -= 144) {
            projected = project_point(lon, j);
            if (projected.x != NO_POINT) {
                outline_points[count_fwd][0] = projected.x + 128;
                outline_points[count_fwd][1] = projected.y + 100;
                if (max_x < projected.x) {
                    max_x = projected.x;
                }
                if (projected.x < min_x) {
                    min_x = projected.x;
                }
                if (max_y < projected.y) {
                    max_y = projected.y;
                }
                if (min_y > projected.y) {
                    min_y = projected.y;
                }
            }
            count_fwd++;
        }

        if (max_y - min_y > max_x - min_x) {
            /* more rows than columns: the table is by row */
            chord_mode = 1;
            start = -1;
            lowest = 320;
            for (idx = 0; idx < POINTS; idx++) {
                if (outline_points[idx][0] != NO_POINT
                      && lowest > outline_points[idx][0]) {
                    start = idx;
                    lowest = outline_points[idx][0];
                }
            }
            edge_stage = 1;
            /* walk the way with more points that can be seen */
            count = 0;
            i = start;
            while (outline_points[i][0] != NO_POINT && count < POINTS) {
                i++;
                if (i == POINTS) {
                    i = 0;
                }
                count++;
            }
            count_fwd = count;
            count = 0;
            i = start;
            while (outline_points[i][0] != NO_POINT && count < POINTS) {
                i--;
                if (i == -1) {
                    i = POINTS - 1;
                }
                count++;
            }
            if (count < count_fwd) {
                dir = -1;
            } else {
                dir = 1;
            }
            for (pass = 0; pass < 2; pass++) {
                cur_x = outline_points[start][0];
                cur_y = outline_points[start][1];
                idx = start;
                n = POINTS;
                while (n != 0) {
                    prev_x = cur_x;
                    prev_y = cur_y;
                    di = prev_x;
                    si = prev_y;
                    idx += dir;
                    if (idx == -1) {
                        idx = POINTS - 1;
                    } else if (idx == POINTS) {
                        idx = 0;
                    }
                    if (outline_points[idx][0] == NO_POINT) {
                        /* a point that cannot be seen: the line goes on to the
                           point before the gap and leaves the table */
                        idx -= dir;
                        if (idx == -1) {
                            idx = POINTS - 1;
                        } else if (idx == POINTS) {
                            idx = 0;
                        }
                        idx -= dir;
                        if (idx == -1) {
                            idx = POINTS - 1;
                        } else if (idx == POINTS) {
                            idx = 0;
                        }
                        cur_x = outline_points[idx][0];
                        cur_y = outline_points[idx][1];
                        last = si;
                        if (pass == 1 && n == POINTS) {
                            last = NO_POINT;
                        }
                        line_setup(cur_x, cur_y, prev_x, prev_y);
                        if (step_y_hi != 0 || step_y_lo != 0) {
                            while (si >= 0 && si < 200) {
                                if (si != last) {
                                    NOTE_ROW();
                                }
                                line_error -= line_minor2;
                                last = si;
                                if (line_error > 0) {
                                    di += step_x_hi;
                                    si += step_y_hi;
                                } else {
                                    line_error += line_major2;
                                    di += step_x_lo;
                                    si += step_y_lo;
                                }
                            }
                        }
                        break;
                    }
                    cur_x = outline_points[idx][0];
                    cur_y = outline_points[idx][1];
                    /* draw only a line that crosses the table */
                    if ((prev_y >= 0 && prev_y < 200)
                          || (cur_y >= 0 && cur_y < 200)
                          || (prev_y < 0 && cur_y > 199)
                          || (prev_y > 199 && cur_y < 0)) {
                        last = si;
                        if (pass == 1 && n == POINTS) {
                            last = NO_POINT;
                        }
                        line_setup(prev_x, prev_y, cur_x, cur_y);
                        reached = 0;
                        while (reached == 0 || si == cur_y) {
                            if (si >= 0 && si < 200 && si != last) {
                                NOTE_ROW();
                            }
                            last = si;
                            line_error -= line_minor2;
                            if (line_error > 0) {
                                di += step_x_hi;
                                si += step_y_hi;
                            } else {
                                line_error += line_major2;
                                di += step_x_lo;
                                si += step_y_lo;
                            }
                            if (reached != 0) {
                                break;
                            }
                            if (si == cur_y) {
                                reached = 1;
                            }
                        }
                    }
                    n--;
                }
                if (dir == 1) {
                    dir = -1;
                } else {
                    dir = 1;
                }
            }
        } else {
            /* more columns than rows: the table is by column */
            chord_mode = 0;
            start_2 = -1;
            lowest_2 = 200;
            for (idx = 0; idx < POINTS; idx++) {
                if (outline_points[idx][1] != NO_POINT
                      && lowest_2 > outline_points[idx][1]) {
                    start_2 = idx;
                    lowest_2 = outline_points[idx][1];
                }
            }
            edge_stage = 1;
            /* walk the way with more points that can be seen */
            count = 0;
            i = start_2;
            while (outline_points[i][0] != NO_POINT && count < POINTS) {
                i++;
                if (i == POINTS) {
                    i = 0;
                }
                count++;
            }
            count_fwd = count;
            count = 0;
            i = start_2;
            while (outline_points[i][0] != NO_POINT && count < POINTS) {
                i--;
                if (i == -1) {
                    i = POINTS - 1;
                }
                count++;
            }
            if (count < count_fwd) {
                dir = -1;
            } else {
                dir = 1;
            }
            for (pass = 0; pass < 2; pass++) {
                cur_x = outline_points[start_2][0];
                cur_y = outline_points[start_2][1];
                idx = start_2;
                n = POINTS;
                while (n != 0) {
                    prev_x = cur_x;
                    prev_y = cur_y;
                    di = prev_y;
                    si = prev_x;
                    idx += dir;
                    if (idx == -1) {
                        idx = POINTS - 1;
                    } else if (idx == POINTS) {
                        idx = 0;
                    }
                    if (outline_points[idx][0] == NO_POINT) {
                        /* a point that cannot be seen: the line goes on to the
                           point before the gap and leaves the table */
                        idx -= dir;
                        if (idx == -1) {
                            idx = POINTS - 1;
                        } else if (idx == POINTS) {
                            idx = 0;
                        }
                        idx -= dir;
                        if (idx == -1) {
                            idx = POINTS - 1;
                        } else if (idx == POINTS) {
                            idx = 0;
                        }
                        cur_x = outline_points[idx][0];
                        cur_y = outline_points[idx][1];
                        last_3 = si;
                        if (pass == 1 && n == POINTS) {
                            last_3 = NO_POINT;
                        }
                        line_setup(cur_x, cur_y, prev_x, prev_y);
                        if (step_x_hi != 0 || step_x_lo != 0) {
                            while (si >= 0 && si < 320) {
                                if (si != last_3) {
                                    NOTE_COLUMN();
                                }
                                line_error -= line_minor2;
                                last_3 = si;
                                if (line_error > 0) {
                                    si += step_x_hi;
                                    di += step_y_hi;
                                } else {
                                    line_error += line_major2;
                                    si += step_x_lo;
                                    di += step_y_lo;
                                }
                            }
                        }
                        break;
                    }
                    cur_x = outline_points[idx][0];
                    cur_y = outline_points[idx][1];
                    /* draw only a line that crosses the table */
                    if ((prev_x >= 0 && prev_x < 320)
                          || (cur_x >= 0 && cur_x < 320)
                          || (prev_x < 0 && cur_x > 319)
                          || (prev_x > 319 && cur_x < 0)) {
                        last_2 = si;
                        if (pass == 1 && n == POINTS) {
                            last_2 = NO_POINT;
                        }
                        line_setup(prev_x, prev_y, cur_x, cur_y);
                        reached = 0;
                        while (reached == 0 || si == cur_x) {
                            if (si >= 0 && si < 320 && si != last_2) {
                                NOTE_COLUMN();
                            }
                            last_2 = si;
                            line_error -= line_minor2;
                            if (line_error > 0) {
                                si += step_x_hi;
                                di += step_y_hi;
                            } else {
                                line_error += line_major2;
                                si += step_x_lo;
                                di += step_y_lo;
                            }
                            if (reached != 0) {
                                break;
                            }
                            if (si == cur_x) {
                                reached = 1;
                            }
                        }
                    }
                    n--;
                }
                if (dir == 1) {
                    dir = -1;
                } else {
                    dir = 1;
                }
            }
        }
        if (chord_mode != 0) {
            if (edge_stage == 1) {
                if (centre_x > 0) {
                    DAT_0006c308 = 1;
                } else {
                    DAT_0006c308 = 0;
                }
            } else if (centre_z > 0) {
                DAT_0006c308 = 1;
            } else {
                DAT_0006c308 = 0;
            }
        } else if (edge_stage == 1) {
            if (centre_y > 0) {
                DAT_0006c308 = 1;
            } else {
                DAT_0006c308 = 0;
            }
        } else if (centre_z > 0) {
            DAT_0006c308 = 1;
        } else {
            DAT_0006c308 = 0;
        }
    } else {
        /* straight above a pole: the whole disc is seen */
        chord_mode = 2;
        if (centre_z < 0) {
            DAT_0006c308 = 1;
        } else {
            DAT_0006c308 = 0;
        }
    }
}
