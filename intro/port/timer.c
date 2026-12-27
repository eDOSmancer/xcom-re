/* flags: -4r -ox -s -ms */
#include "game.h"
#include "hw.h"

/*
 * The timer module of INTRO.EXE in C. The original is in assembly (0x11060 to
 * 0x111e7). It runs the timer interrupt faster than the BIOS expects, calls a
 * routine of the program on each tick and the BIOS on every fourth.
 */

#define TIMER_COUNT     0x40            /* timer chip: channel 0 */
#define TIMER_CONTROL   0x43
#define LATCH_CHANNEL_0 0x00
#define SQUARE_WAVE     0x36            /* channel 0, both bytes, mode 3 */
#define IRQ_CONTROL     0x20
#define IRQ_MASK        0x21
#define END_OF_IRQ      0x20
#define TIMER_VECTOR    8
#define SAMPLES         0x10000L
#define TICKS_PER_BIOS  4

extern INTERRUPT_HANDLER bios_timer; /* @00020764 */
extern unsigned int ticks; /* @0002076a: since the BIOS was called */
extern unsigned short bios_rate; /* @0002076e: divisor found at the start */
extern unsigned short timer_rate; /* @00020770: divisor of the program */
extern void (*timer_routine)(void); /* @00020772 */

/* set the divisor of the timer chip, with all interrupts masked meanwhile */
static void set_rate(unsigned short rate)
{
    interrupts_off();
    outb(IRQ_MASK, 0xff);
    outb(TIMER_CONTROL, SQUARE_WAVE);
    outb(TIMER_COUNT, rate & 0xff);
    outb(TIMER_COUNT, rate >> 8);
    outb(IRQ_MASK, 0);
    interrupts_on();
}

/* @000111a5: the timer interrupt */
void __interrupt __far timer_interrupt(void)
{
    ticks++;
    timer_routine();
    if (ticks == TICKS_PER_BIOS) {
        bios_timer();
        ticks = 0;
    }
    outb(IRQ_CONTROL, END_OF_IRQ);
}

/*
 * @00011060: call routine on each timer tick, with rate as the divisor of the
 * timer chip. The divisor in use before is taken to be the highest count seen
 * in 65536 readings.
 */
void InstallTimerInterrupt(void *routine, int rate)
{
    unsigned short count;
    unsigned short highest;
    long i;

    timer_rate = rate;
    timer_routine = (void (*)(void))routine;
    ticks = 0;
    highest = 0;
    for (i = 0; i < SAMPLES; i++) {
        interrupts_off();
        outb(TIMER_CONTROL, LATCH_CHANNEL_0);
        count = inb(TIMER_COUNT);
        count |= inb(TIMER_COUNT) << 8;
        interrupts_on();
        if (count > highest) {
            highest = count;
        }
    }
    bios_rate = highest;
    bios_timer = dos_vector(TIMER_VECTOR);
    set_rate(timer_rate);
    set_dos_vector(TIMER_VECTOR, timer_interrupt);
}

/* @00011191: two decimal digits, one in each half of a byte, as a number */
unsigned char from_bcd(unsigned char digits)
{
    return (digits >> 4) * 10 + (digits & 0xf);
}

/*
 * @00011112: put the timer back as it was. The BIOS clock ran wrong meanwhile,
 * so DOS gets the time of the clock chip, read just after a second has passed.
 */
void RemoveTimerInterrupt(void)
{
    unsigned long start;
    unsigned long now;

    set_rate(bios_rate);
    set_dos_vector(TIMER_VECTOR, bios_timer);
    start = clock_time();
    do {
        now = clock_time();
    } while (((now ^ start) & 0xff00) == 0);
    set_dos_time(from_bcd(now >> 24) << 8 | from_bcd(now >> 16),
        from_bcd(now >> 8) << 8);
}
