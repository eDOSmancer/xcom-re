/* flags: -4r -ox -s */
#include "hw_screen.h"

/*
 * Small arithmetic routines of X-COM in C: random numbers, sine and cosine
 * from a table, fixed point products and square roots. The original is
 * assembly (0x117e4 to 0x12127 of GEOSCAPE.EXE and TACTICAL.EXE).
 *
 * Angles are 16 bit: 0x10000 is a full turn. Sizes are fixed point with 14
 * fractional bits (0x4000 is 1.0).
 */

#define NULL ((void *)0)
#define TABLE_HALF      512             /* entries of the table per quarter */
#define QUARTER_TURN    0x4000
#define TABLE_STEP_BITS 5               /* an entry per 32 angle units */
#define PRODUCT_SHIFT   14              /* fraction bits of the factors */

extern int default_seed; /* @00061028: used when no seed is given */
extern short cos_table[]; /* @0006102c: cosine of 0 to a quarter turn,
                             513 entries, 0x4000 = 1.0 */


/* @00011a46: the next number of a 16 bit pseudo random sequence. `seed`
   points to the generator's state; NULL means the one of the game. The
   state is kept as a 32 bit number but only its low half counts. */
int next_random(int *seed)
{
    unsigned short state;

    if (seed == NULL) {
        seed = &default_seed;
    }
    state = *seed * 41 + 0x49;
    *seed = state;
    return state;
}


/*
 * @00011a8e: start a generator from a 16 bit number, then step it once. The
 * state is made from the number with its two bytes swapped and the new low
 * byte inverted. Nothing calls it: dead.
 */
void seed_random(int *seed, unsigned int number)
{
    unsigned short state;

    if (seed == NULL) {
        seed = &default_seed;
    }
    state = (number & 0xff) << 8 | (~(number >> 8) & 0xff);
    *seed = state;
    *seed = (unsigned short)(state * 41 + 0x49);
}


/* @00011adc: next number of the generator, scaled to 0 .. limit - 1. Nothing
   calls it: dead. */
int random_below(int *seed, unsigned int limit)
{
    unsigned short state;

    if (seed == NULL) {
        seed = &default_seed;
    }
    state = *seed * 41 + 0x49;
    *seed = state;
    return (state * (limit & 0xffff)) >> 16;
}


/*
 * @00011b2a: square root of a 16 bit number, rounded down (8 bit result),
 * found one bit at a time. Nothing calls it: dead.
 */
unsigned int square_root_16(unsigned int number)
{
    unsigned long rest = number & 0xffff;
    unsigned short root = 0;
    int bit;

    for (bit = 0; bit < 8; bit++) {
        unsigned long trial = (unsigned long)root << 16 | QUARTER_TURN;
        unsigned short fits = rest >= trial;

        if (fits) {
            rest -= trial;
        }
        root = root << 1 | fits;
        rest <<= 2;
    }
    return root;
}


/*
 * @00011c41: square root of a 32 bit number, rounded down (16 bit result),
 * found one bit at a time like square_root_16. The remainder has 64 bits
 * here: `high` and `low` are its halves. Nothing calls it: dead.
 */
unsigned int square_root_32(unsigned long number)
{
    unsigned long high = 0;
    unsigned long low = number;
    unsigned short root = 0;
    int bit;

    for (bit = 0; bit < 16; bit++) {
        unsigned short fits = high > root
            || (high == root && low >= (unsigned long)QUARTER_TURN << 16);

        if (fits) {
            if (low < (unsigned long)QUARTER_TURN << 16) {
                high--;
            }
            low -= (unsigned long)QUARTER_TURN << 16;
            high -= root;
        }
        root = root << 1 | fits;
        high = high << 2 | low >> 30;
        low <<= 2;
    }
    return root;
}


/* @000117e8: cosine of a 16 bit angle, 14 bit fraction. The table has one
   quarter turn; the others follow by symmetry. Only called by the
   assembly routines of this file. */
int cosine(short angle)
{
    unsigned short magnitude = angle;
    unsigned short index;

    if (angle < 0) {
        magnitude = -angle;
    }
    index = (unsigned short)(magnitude + (1 << (TABLE_STEP_BITS - 1)))
        >> TABLE_STEP_BITS;
    if (index < TABLE_HALF) {
        return cos_table[index];
    }
    return -cos_table[2 * TABLE_HALF - index];
}


/* @000117e4: sine of a 16 bit angle; the code falls into the cosine. */
int sine(short angle)
{
    return cosine(angle - QUARTER_TURN);
}


/*
 * @0001208e: product of two numbers with 14 bit fractions. Takes the
 * numbers in ax and bx and gives the answer in ax.
 * original bug: when the low half of the full product is 0 the answer is 0
 * and not the high half (the test was meant for a factor of 0).
 */
short fixed_multiply(short a, short b)
{
    long product = (long)a * b;

    if ((short)product == 0) {
        return 0;
    }
    return (unsigned long)product << 2 >> 16;
}


/* @00011827: `value` times the sine of `angle`, with 14 bit fractions. The
   answer is the middle of the 32 bit product, as a signed 16 bit number.
   Nothing calls it: dead. */
int scale_by_sine(int angle, int value)
{
    int sine_value;
    long product;

    if (value == 0) {
        return 0;
    }
    sine_value = sine(angle);
    if (sine_value == 0) {
        return 0;
    }
    product = (long)(short)sine_value * (short)value;
    return (short)((unsigned long)product << 2 >> 16);
}


/* @000120aa: sine of an angle as a signed number. Nothing calls it: dead. */
int sine_signed(int angle)
{
    return (short)sine(angle);
}


/* @000120ca: cosine of an angle as a signed number. Nothing calls it: dead. */
int cosine_signed(int angle)
{
    return (short)cosine(angle);
}


/* turning a point around a centre; the rotation is given by its sine and
   cosine. The positions are in 1/32 of a pixel */
struct rotation {
    unsigned int center_x;              /* +00 */
    unsigned int center_y;              /* +04 */
    int x;                              /* +08: result */
    int y;                              /* +0c: result */
    short sin_value;                    /* +10 */
    short cos_value;                    /* +12 */
};

#define SUBPIXEL_BITS 5


/*
 * @00011fcc: turn the point (x, y) around the centre of `rot` and put the
 * result into rot->x and rot->y and, if `out` is not NULL, also into
 * out[0] and out[1]. All the sums are made with 16 bit numbers, on the
 * positions divided by 32. Nothing calls it: dead.
 */
void rotate_point(struct rotation *rot, unsigned int x, unsigned int y,
    int *out)
{
    short centre_x = rot->center_x >> SUBPIXEL_BITS;
    short centre_y = rot->center_y >> SUBPIXEL_BITS;
    short delta_x = (x >> SUBPIXEL_BITS) - centre_x;
    short delta_y = (y >> SUBPIXEL_BITS) - centre_y;
    short part;
    short result;

    part = fixed_multiply(rot->cos_value, delta_x);
    result = fixed_multiply(rot->sin_value, delta_y) + part + centre_x;
    if (out != NULL) {
        out[0] = result << SUBPIXEL_BITS;
    }
    rot->x = result << SUBPIXEL_BITS;
    part = fixed_multiply(rot->sin_value, delta_x);
    result = fixed_multiply(rot->cos_value, delta_y) - part + centre_y;
    if (out != NULL) {
        out[1] = result << SUBPIXEL_BITS;
    }
    rot->y = result << SUBPIXEL_BITS;
}
