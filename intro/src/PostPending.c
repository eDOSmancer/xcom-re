#include "game.h"

/*
 * @00011c32: queue a sound for playback. Nothing is done while the DMA
 * channel auto-initialises; otherwise the card in Config decides which of
 * the two posting routines is used.
 */
void PostPending(SNDSTRUC *snd)
{
    if (AUTOINITDMA == 0) {
        if (Config->Card == 2) {
            PostAudioPending(snd);
        } else {
            PostPendingDPMI(snd);
        }
    }
}
