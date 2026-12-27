#include "game.h"

#define DRIVER_RESET        0x101       /* music driver call: shut down */
#define NO_SAMPLE_CARD      3           /* card number that plays no samples */

/*
 * @000484c1: shut the sound down, when SoundInit has set it up. The
 * music driver is called to shut down, then unless the card is number 3
 * the sound is stopped, the DMA back fill and the play mode are reset
 * where they were in use.
 */
void SoundShutDown(void)
{
    if (SoundInitted != 0) {
        Regs.eax = DRIVER_RESET;
        callreal(&Regs);
        if (Config->Card != NO_SAMPLE_CARD) {
            StopSound();
            if (AUTOINITDMA != 0) {
                SetBackFillMode(0);
            }
            if (Stereo != 0) {
                SetPlayMode(0);
            }
        }
    }
}
