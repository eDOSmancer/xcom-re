/* Primitives of the screen routines that C cannot say. */
#ifndef PORT_HW_SPRITES_H
#define PORT_HW_SPRITES_H
#include "hw.h"

/*
 * The processor's 64 by 32 bit division: (high:low) / divisor, with the
 * quotient in 32 bits. Stops with a divide error if high >= divisor.
 */
unsigned long divide_64(unsigned long high, unsigned long low,
                        unsigned long divisor);
#pragma aux divide_64 = "div ecx" parm [edx] [eax] [ecx] value [eax] \
    modify exact [eax edx];

#endif
