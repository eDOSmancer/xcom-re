#include "game.h"

/*
 * @00010010: interrupt handler for the FLI timer. Every call counts X; on
 * every second call the vertical blank counter advances. Then the sound
 * timer runs.
 */
void FlicTimerRoutine(void)
{
    X++;
    if ((X & 1) != 0) {
        VblCount++;
    }
    TimerRoutine();
}
