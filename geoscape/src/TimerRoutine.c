#include "game.h"

#define TICK_AMOUNT         0x46        /* taken from TimerCounter per tick */
#define DRIVER_TICK         0x103       /* music driver call on each tick */
#define NO_DRIVER_CARD      4           /* card number with no driver call */
#define NO_SAMPLE_CARD      3           /* card number that plays no samples */
#define BUFFER_BYTES        0x400       /* bytes per sound buffer */
#define BUFFER_TOGGLE       0x400       /* BuffXor bit: the other buffer */

/*
 * @00048bfe: sound timer, called on every timer tick. Once TimerCounter
 * has run down it counts a FootCount step and, unless the card is number
 * 4, makes the driver call 0x103. With a card other than 3 it refills the
 * sound buffer: with auto-init DMA only when no semaphore is set and the
 * buffer is not pending; otherwise when PendingStatus says so. BuffXor
 * flips BUFFER_TOGGLE each time a buffer is posted.
 */
void TimerRoutine(void)
{
    short *AA;

    if (SoundInitted == 0) {
        return;
    }
    TimerCounter -= TICK_AMOUNT;
    if (TimerCounter > 0) {
        return;
    }
    TimerCounter += TICK_AMOUNT;
    FootCount++;
    if (Config->Card != NO_DRIVER_CARD) {
        Regs.eax = DRIVER_TICK;
        callreal(&Regs);
    }
    if (Config->Card == NO_SAMPLE_CARD) {
        return;
    }
    if (AUTOINITDMA == 0) {
        if (*Semaphore != 0) {
            return;
        }
        AA = (short *)PendingAddress();
        if (*AA == 0) {
            BuffXor ^= BUFFER_TOGGLE;
            ProcessAllChannels();
            Sound->sound = (char *)RealPtr(currentbuffer);
            Sound->sound += BuffXor;
            Sound->sndlen = BUFFER_BYTES;
            PostPending(Sound);
        }
        return;
    }
    if (PendingStatus() == 1) {
        ProcessAllChannels();
        Sound->sound = (char *)RealPtr(currentbuffer);
        Sound->sound += BuffXor;
        Sound->sndlen = BUFFER_BYTES;
        PostPending(Sound);
        BuffXor ^= BUFFER_TOGGLE;
    }
}
