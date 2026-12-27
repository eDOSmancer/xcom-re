#include "game.h"

/*
 * @0004c5c8: choose the sample slot to reuse. Among the slots whose sample
 * is in no buffer, it takes the one with the highest SampleAge (on a tie,
 * the later slot) and resets that age to 0. Returns -1 when every slot is
 * in a buffer.
 */
int FindSampleSlot(void)
{
    int i;
    int j;
    int k;
    int Age;

    Age = 0;
    j = -1;
    for (i = 0; MaxSoundBuffers > i; i++) {
        if (SampleAge[i] >= Age) {
            for (k = 0; NumBuffers > k; k++) {
                if (BufferPlaying[k] == i) {
                    break;
                }
            }
            if (NumBuffers == k) {
                Age = SampleAge[i];
                j = i;
            }
        }
    }
    if (j != -1) {
        SampleAge[j] = 0;
    }
    return j;
}
