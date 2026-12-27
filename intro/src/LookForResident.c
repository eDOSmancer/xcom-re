#include "game.h"

/*
 * @00012394: find the sample slot that holds sample Num resident. Returns
 * its index, or -1 when no slot holds it.
 */
short LookForResident(int Num)
{
    int i;

    for (i = 0; MaxSoundBuffers > i; i++) {
        if (SampleResident[i] == Num) {
            return i;
        }
    }
    return -1;
}
