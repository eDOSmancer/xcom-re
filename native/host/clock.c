/*
 * Time, the timer chip and its interrupt. There are no threads and no signals:
 * the game reads a variable, a port or the keyboard whenever it waits, and each
 * of these reads calls machine_run, which runs the interrupt routine for the
 * ticks that are due. So a scripted run gives the same result each time.
 */
#include <time.h>
#include <unistd.h>
#include "host.h"

#define CHIP_HZ         1193182u
#define POLL_US         4               /* virtual time of one read in a waiting loop */
#define RETRACE_US      14286           /* 70 pictures a second in mode 13h */
#define RETRACE_LENGTH  1270
#define SPIN            64              /* so many reads in a row without work between them: the game waits */
#define SPIN_US         60
#define LATE_US         200000          /* the program stood still: forget the ticks missed */

typedef void (*handler_t)();

int clock_is_virtual;
static uint64_t virtual_us, start_us;
static handler_t handler;
static unsigned divisor = 0x10000, new_divisor, divisor_bytes, latch;
static uint64_t next_tick;
static int interrupts = 1, in_interrupt;

static uint64_t real_us(void)
{
    struct timespec t;

    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000000ull + t.tv_nsec / 1000;
}

uint64_t now_us(void)
{
    return clock_is_virtual ? virtual_us : real_us() - start_us;
}

void clock_start(void)
{
    start_us = real_us();
}

void clock_spend(unsigned us)
{
    if (clock_is_virtual)
        virtual_us += us;
}

static unsigned tick_us(void)
{
    return (uint64_t)divisor * 1000000 / CHIP_HZ;
}

void machine_run(void)
{
    static uint64_t next_show;
    uint64_t now;

    if (in_interrupt)
        return;
    now = now_us();
    if (now > next_tick + LATE_US)
        next_tick = now;
    while (interrupts && now >= next_tick) {
        next_tick += tick_us();
        script_run(now);
        if (handler) {
            in_interrupt = 1;
            handler();
            in_interrupt = 0;
        }
    }
    if (now >= next_show) {
        next_show = now + RETRACE_US;
        sound_run();
        window_show();
    }
}

/* let time pass, with everything that happens meanwhile */
void clock_wait_until(uint64_t us)
{
    for (;;) {
        uint64_t now = now_us(), next = us < next_tick ? us : next_tick;

        if (now < next) {
            if (clock_is_virtual)
                virtual_us = next;
            else
                usleep(next - now);
        }
        machine_run();
        if (now_us() >= us)
            return;
    }
}

volatile void *native_poll(volatile void *variable)
{
    static uint64_t first;
    static unsigned count;

    if (in_interrupt)
        return variable;
    if (clock_is_virtual) {
        virtual_us += POLL_US;
    } else if (++count >= SPIN) {
        uint64_t now = now_us();

        count = 0;
        if (now - first < SPIN_US && next_tick > now + 100)
            clock_wait_until(next_tick - now > 1000 ? now + 1000 : next_tick);
        first = now_us();
    }
    machine_run();
    return variable;
}

/* the picture beam: bit 3 is set while it returns to the top */
static int retrace_status(void)
{
    static uint64_t last_edge;
    static int last = -1;
    uint64_t now = now_us(), phase = now % RETRACE_US;
    int status = phase < RETRACE_LENGTH ? 8 : 0;
    uint64_t edge = now - phase + (status ? RETRACE_LENGTH : RETRACE_US);

    /* asked twice in the same phase: the game waits for the other one */
    if (status == last && edge == last_edge) {
        clock_wait_until(edge);
        status ^= 8;
        now = edge + 1;
        phase = now % RETRACE_US;
        edge = now - phase + (status ? RETRACE_LENGTH : RETRACE_US);
    }
    last = status;
    last_edge = edge;
    return status;
}

static int dac_index, dac_part;
unsigned char dac[256][3];

static void put_dac(int value)
{
    dac[dac_index][dac_part] = value & 0x3f;
    if (++dac_part == 3) {
        dac_part = 0;
        dac_index = (dac_index + 1) & 0xff;
    }
}

void outb(int port, int value)
{
    value &= 0xff;
    switch (port & 0xffff) {
    case 0x43:
        divisor_bytes = 0;
        latch = 0;
        break;
    case 0x40:                          /* low byte, then high byte */
        if (divisor_bytes++ == 0) {
            new_divisor = value;
        } else {
            divisor = new_divisor | value << 8;
            divisor = divisor ? divisor : 0x10000;
            divisor_bytes = 0;
            next_tick = now_us() + tick_us();
        }
        break;
    case 0x3c7:
    case 0x3c8:
        dac_index = value;
        dac_part = 0;
        break;
    case 0x3c9:
        put_dac(value);
        break;
    }
}

unsigned char inb(int port)
{
    int value;

    switch (port & 0xffff) {
    case 0x40:                          /* the highest count is asked for at the start */
        latch ^= 1;
        return 0xff;
    case 0x3da:
        if (!in_interrupt)
            machine_run();
        return retrace_status();
    case 0x3c9:
        value = dac[dac_index][dac_part];
        if (++dac_part == 3) {
            dac_part = 0;
            dac_index = (dac_index + 1) & 0xff;
        }
        return value;
    }
    return 0;
}

int inp(int port) { return inb(port); }
int outp(int port, int value) { outb(port, value); return value; }
void interrupts_off(void) { interrupts = 0; }
void interrupts_on(void) { interrupts = 1; }

static void bios_tick() { }

handler_t dos_vector(int number)
{
    (void)number;
    return handler ? handler : bios_tick;
}

void set_dos_vector(int number, handler_t to)
{
    (void)number;
    handler = to;
    next_tick = now_us() + tick_us();
}

/* the clock chip: the game reads it until the second changes; here it changes at once */
unsigned long clock_time(void)
{
    static unsigned second;

    second = (second + 1) % 10;
    return second << 8;
}

void set_dos_time(int hour_minute, int second_hundredth)
{
    (void)hour_minute;
    (void)second_hundredth;
}
