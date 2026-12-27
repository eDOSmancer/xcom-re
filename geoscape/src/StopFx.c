#include "game.h"

/*
 * @00049538: stop sound Num. Every buffer slot that plays it is freed:
 * its pointer and counter are cleared and it is marked as not playing.
 */
void StopFx(int Num)
{
    int i;

    for (i = 0; i < MaxSoundBuffers; i++) {
        if (SamplePlaying[i] == Num) {
            Pointers[i] = NULL;
            Counters[i] = 0;
            SamplePlaying[i] = -1;
        }
    }
}
