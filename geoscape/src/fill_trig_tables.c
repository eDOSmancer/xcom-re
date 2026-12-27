#include <math.h>
#include "game.h"

#define PI 3.141592654
#define ENTRIES (LON_UNITS + 1)
#define STEP 0.125                    /* degrees from one entry to the next */
#define PER_DEGREE 0.005555555555555555 /* 1 / 180 */
#define ONE 1024                      /* 1.0 in the tables */

/*
 * @0002c530: fills the sine and the cosine table, LON_UNITS entries to the
 * turn. The angle counts to 360 in steps of 1/8 degree. Each value is
 * rounded. After that the entries of the quarter turns are meant to be set
 * exactly, but the tests compare the angle in degrees with the numbers of
 * the entries, so only the test for 0 is ever true.
 */
void fill_trig_tables(void)
{
    double pi = PI;
    double rad;
    short sine;
    double value;
    short cosine;
    short i;
    double angle;

    angle = 0.0;
    for (i = 0; i < ENTRIES; i++) {
        rad = angle * PER_DEGREE * pi;
        value = sin(rad);
        value *= 1024.0;
        sine = value;
        if (value - sine > 0.5 || value - sine < -0.5) {
            if (value > 0.0) {
                sine++;
            } else {
                sine--;
            }
        }
        if (angle == 0.0) {
            sine = 0;
        }
        if (angle == 720.0) {
            sine = ONE;
        }
        if (angle == 1440.0) {
            sine = 0;
        }
        if (angle == 2160.0) {
            sine = -ONE;
        }
        if (angle == 2880.0) {
            sine = 0;
        }
        sine_table[i] = sine;
        angle += STEP;
    }

    angle = 0.0;
    for (i = 0; i < ENTRIES; i++) {
        rad = angle * PER_DEGREE * pi;
        value = cos(rad);
        value *= 1024.0;
        cosine = value;
        if (value - cosine > 0.5 || value - cosine < -0.5) {
            if (value > 0.0) {
                cosine++;
            } else {
                cosine--;
            }
        }
        if (angle == 0.0) {
            cosine = ONE;
        }
        if (angle == 720.0) {
            cosine = 0;
        }
        if (angle == 1440.0) {
            cosine = -ONE;
        }
        if (angle == 2160.0) {
            cosine = 0;
        }
        if (angle == 2880.0) {
            cosine = ONE;
        }
        cos_table[i] = cosine;
        angle += STEP;
    }
}
