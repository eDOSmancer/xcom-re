#include "game.h"

/*
 * @00011c83: status of the pending sound transfer, as a small code:
 * 0 nothing pending, 1 a transfer finished, 2 busy. Without auto-init DMA
 * the card's own status is read; with it the DMA controller's transfer
 * count is compared with DMALOAD. The limit 0x400 comes from the original
 * and its meaning is not known.
 */
int PendingStatus(void)
{
    int pend;
    int count;

    if (AUTOINITDMA != 0) {
        pend = 2;
        count = (unsigned short)ReportDMAC();
        if (DMALOAD != 0 && DMALOAD > count) {
            pend = 1;
            DMALOAD = 0;
        } else if (DMALOAD == 0 && count >= 0x400) {
            pend = 1;
            DMALOAD = 0x400;
        }
    } else {
        if (Config->Card == 2) {
            pend = AudioPendingStatus() & 0xff;
        } else {
            pend = PendingStatusDPMI() & 0xff;
        }
    }
    return pend;
}
