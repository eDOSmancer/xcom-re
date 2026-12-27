#include "game.h"

/*
 * @000120a6: sound timer, called on every timer tick. Once TimerCounter
 * has run down by 0x8c it counts a FootCount step and, with a sound card
 * other than 3, sets the driver up (register call 0x103 unless the card
 * is 4). Then it refills the sound buffer: with auto-init DMA only when
 * no semaphore is set and the buffer is not pending; otherwise when
 * PendingStatus says so. BuffXor flips bit 10 (0x400) of its own value
 * each time a buffer is posted.
 */
void TimerRoutine(void)
{
    short *AA;

    if (SoundInitted == 0) {
        return;
    }
    TimerCounter -= 0x8c; /* 0x8c: amount per tick */
    if (TimerCounter > 0) {
        return;
    }
    TimerCounter += 0x8c;
    FootCount++;
    if (Config->Card != 4) { /* card number 4: no driver call */
        Regs.eax = 0x103; /* driver function 0x103 */
        callreal(&Regs);
    }
    if (Config->Card == 3) { /* card number 3 */
        return;
    }
    if (AUTOINITDMA == 0) {
        if (*Semaphore != 0) {
            return;
        }
        AA = (short *)PendingAddress();
        if (*AA == 0) {
            BuffXor ^= 0x400; /* bit 10 */
            ProcessAllChannels();
            Sound->sound = (char *)RealPtr(currentbuffer);
            Sound->sound += BuffXor;
            Sound->sndlen = 0x400; /* 0x400 bytes per buffer */
            PostPending(Sound);
        }
        return;
    }
    if (PendingStatus() == 1) {
        ProcessAllChannels();
        Sound->sound = (char *)RealPtr(currentbuffer);
        Sound->sound += BuffXor;
        Sound->sndlen = 0x400; /* 0x400 bytes per buffer */
        PostPending(Sound);
        BuffXor ^= 0x400;
    }
}
