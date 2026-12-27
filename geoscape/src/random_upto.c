#include <stdlib.h>

#include "game.h"

/*
 * @00025590: a random number from 0 to max, both included. Besides rand() and
 * next_random(), the mouse position is mixed in. The sum wraps at 16 bits.
 */
unsigned short random_upto(unsigned short max)
{
    int divisor;
    int result;
    unsigned short roll;

    divisor = max + 1;
    if (divisor == 0) {
        result = 0;
    } else {
        roll = rand();
        roll *= mouse_y + 1;
        roll += mouse_x;
        roll += next_random(&random_seed);
        result = roll % divisor;
    }
    return result;
}
