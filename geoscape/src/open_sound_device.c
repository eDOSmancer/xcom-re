#include "game.h"

/*
 * @00047f6f: open the sound device for the card in sound.cfg. Stops the
 * sound, sets the DPMI mode unless the card is number 2, then fills the
 * DMA buffer with silence and sets the back fill and play modes the card
 * can use. Ends by starting Sound on the driver.
 */
void open_sound_device(void)
{
    /* a local the original keeps: its stack slot is in the frame, unread */
    int unused;

    StopSound();
    if (Config->Card != 2) {
        SetDPMIMode(1);
    }
    AUTOINITDMA = 0;
    DMALOAD = 0;
    BuffXor = 0;
    Sound->sndlen = 0x400;
    Sound->sound = (char *)RealPtr(currentbuffer);
    Sound->frequency = 0x2b11;
    NullSound(currentbuffer, 0x800, 0x80);
    SetBackFillMode(0);
    Stereo = 0;
    if (AudioCapabilities() & 0x200) {
        AUTOINITDMA = 1;
        DMALOAD = 0x400;
        Sound->sndlen = 0x800;
        SetBackFillMode(1);
    }
    SetPlayMode(0);
    if (AudioCapabilities() & 0x80) {
        SetPlayMode(1);
        Stereo = 1;
    }
    Semaphore = ReportSemaphoreAddress();
    if (Config->Card == 2) {
        DigPlay(Sound);
    } else {
        DigPlayDPMI(Sound);
    }
}
