#include "game.h"

#define NO_SAMPLE_CARD      3           /* card number that plays no samples */

/*
 * @000495b8: stop the sound, unless the card is number 3, and set the play
 * mode back to mono.
 */
void stop_sound_device(void)
{
    if (Config->Card != NO_SAMPLE_CARD) {
        StopSound();
        SetPlayMode(0);
    }
}
