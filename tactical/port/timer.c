/* flags: -4r -ox -s */
#include "hw_screen.h"

/*
 * The timer of X-COM in C: it makes the clock chip run faster than the BIOS
 * expects and puts the game's interrupt routine in place of the BIOS one.
 * The original is assembly (0x12502 to 0x12637 of GEOSCAPE.EXE and
 * TACTICAL.EXE), with the interrupt routine (0x12638).
 */

#define TIMER_COUNT     0x40            /* timer chip: channel 0 */
#define TIMER_CONTROL   0x43
#define LATCH_CHANNEL_0 0x00
#define SQUARE_WAVE     0x36            /* channel 0, both bytes, mode 3 */
#define IRQ_CONTROL     0x20
#define END_OF_IRQ      0x20
#define TICKS_PER_BIOS  4
#define IRQ_MASK        0x21
#define TIMER_VECTOR    8
#define SAMPLES         0x10000L
#define GAME_RATE       0x4295          /* divisor: about 70 ticks a second */

extern INTERRUPT_HANDLER bios_timer; /* @00071b2a: the vector found at the
                                        start */
extern unsigned short bios_rate; /* @00071b28: divisor found at the start */
extern volatile unsigned int ticks; /* @00071b30: counted by the interrupt */

/* routines of the game, found by name (their addresses differ per program) */
extern void TimerRoutine(void);         /* the sound's tick */
extern void poll_mouse(void);           /* reads the mouse, moves the cursor */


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


/*
 * @00012638: the timer interrupt, about 70 times a second. It counts the
 * tick, runs the sound and the mouse of the game, and on every fourth tick
 * calls the BIOS routine that was in place before, so that the clock of the
 * BIOS keeps its speed.
 */
void __interrupt __far timer_interrupt(void)
{
    es_from_ds();
    ticks++;
    TimerRoutine();
    poll_mouse();
    if ((ticks % TICKS_PER_BIOS) == 0) {
        bios_timer();
    }
    outb(IRQ_CONTROL, END_OF_IRQ);
}


/*
 * @00012502: run timer_interrupt on every tick of the faster clock. The
 * divisor in use before is taken to be the highest count seen in 65536
 * readings.
 */
void install_timer(void)
{
    unsigned short count;
    unsigned short highest;
    long i;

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
    set_rate(GAME_RATE);
    set_dos_vector(TIMER_VECTOR, timer_interrupt);
}


/* @00012624: two decimal digits, one in each half of a byte, as a number. */
unsigned char from_bcd(unsigned char digits)
{
    return (digits >> 4) * 10 + (digits & 0xf);
}


/*
 * @000125a5: put the timer back as it was. The BIOS clock ran wrong
 * meanwhile, so DOS gets the time of the clock chip, read just after a
 * second has passed.
 */
void remove_timer(void)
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
