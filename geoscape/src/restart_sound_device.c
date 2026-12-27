#include "game.h"

#define NO_SAMPLE_CARD      3           /* card number that plays no samples */
#define SOUND_BUFFER_BYTES  0xc00       /* 3 KB DMA buffer */
#define SILENCE             0x80        /* silence in 8-bit sound */

/*
 * @000495f2: restart the sound device, unless the card is number 3: stop
 * the sound, fill the 3 KB buffer with silence and open the device again.
 */
void restart_sound_device(void)
{
    if (Config->Card != NO_SAMPLE_CARD) {
        StopSound();
        NullSound(Buffer, SOUND_BUFFER_BYTES, SILENCE);
        open_sound_device();
    }
}
