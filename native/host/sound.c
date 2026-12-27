/*
 * The sound driver under the game's own mixer (newsound.c), which stays in
 * use: it mixes the effects into a ring of 2 KB as for a Sound Blaster with
 * automatic DMA. Here a clock moves the playing position through the ring, and
 * what it passes is given to SDL.
 *
 * Music: the game calls a driver (callreal). music.c is that driver; it writes to an emulated AdLib chip. The ticks do
 * not come from the game but from the sound card's own clock, so that the music goes on evenly while the game loads.
 */
#include <SDL3/SDL.h>
#include <stdlib.h>
#include <string.h>
#include "../third_party/emu8950/emu8950.h"
#include "host.h"
#include "music.h"

#define RING            0x800
#define CAN_AUTO_DMA    0x200           /* answer of AudioCapabilities */
#define SILENCE         0x80
#define LEAD_BYTES      1100            /* silence first, 0.1 s: later delays are not heard */

typedef struct {
    char *sound;
    unsigned short length;
    short *is_playing;
    short frequency;
} __attribute__((packed)) sound_t;

static SDL_AudioStream *stream;
static const unsigned char *ring;       /* playing when not NULL */
static unsigned rate;
static uint64_t started, given;         /* bytes given to SDL since then */
static short semaphore, pending;

#define CHIP_CLOCK      3579545
#define CHIP_RATE       49716           /* samples a second of the chip itself */
#define MUSIC_GAIN      2.8f            /* beside the effects: as loud as in DOSBox-X (Sound Blaster 16) */
#define DRIVERS         "SOUND\\DRIVERS.CAT"
#define ADLIB_DRIVER    3               /* its number in that file */
#define NO_MUSIC_CARD   4

static SDL_AudioStream *music;
static OPL *chip;
static int tick_rate = 70;              /* the driver's ticks a second, as the game's timer gives them: 140 in the intro */

static uint64_t position(void)
{
    return (now_us() - started) * rate / 1000000;
}

static void start(const sound_t *s)
{
    SDL_AudioSpec spec = {SDL_AUDIO_U8, 1, (unsigned short)s->frequency};
    unsigned char silence[LEAD_BYTES];

    ring = (const unsigned char *)s->sound;
    rate = spec.freq;
    started = now_us();
    given = 0;
    if (clock_is_virtual)
        return;
    if (!stream) {
        if (!SDL_InitSubSystem(SDL_INIT_AUDIO))
            return;
        stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
        if (!stream)
            return;
        SDL_ResumeAudioStreamDevice(stream);
    }
    memset(silence, SILENCE, sizeof silence);
    SDL_PutAudioStreamData(stream, silence, sizeof silence);
}

void sound_run(void)
{
    uint64_t now;

    if (!ring)
        return;
    now = position();
    if (now > given + RING)             /* the program stood still */
        given = now - RING;
    while (given < now) {
        unsigned at = given % RING;
        unsigned n = now - given < RING - at ? now - given : RING - at;

        if (stream)
            SDL_PutAudioStreamData(stream, ring + at, n);
        given += n;
    }
}

void sound_close(void)
{
    ring = NULL;
    if (stream)
        SDL_DestroyAudioStream(stream);
    stream = NULL;
    if (music)
        SDL_DestroyAudioStream(music);
    music = NULL;
}

static void write_chip(int reg, int value)
{
    OPL_writeReg(chip, reg, value);
}

/* the next samples, with the driver's ticks between them; runs in SDL's sound thread, which holds the stream */
static void SDLCALL more_music(void *unused, SDL_AudioStream *to, int bytes, int total)
{
    static int left;                    /* samples until the next tick, in 1/tick_rate */
    int16_t samples[512];

    (void)unused, (void)total;
    while (bytes > 0) {
        for (size_t i = 0; i < SDL_arraysize(samples); i++) {
            if (left <= 0) {
                music_call(MUSIC_TICK, 0, NULL);
                left += CHIP_RATE;
            }
            left -= tick_rate;
            samples[i] = OPL_calc(chip);
        }
        SDL_PutAudioStreamData(to, samples, sizeof samples);
        bytes -= sizeof samples;
    }
}

static int open_music(void)
{
    const SDL_AudioSpec spec = {SDL_AUDIO_S16, 1, CHIP_RATE};
    const char *wanted = getenv("XCOM_MUSIC");
    float gain = wanted ? atoi(wanted) / 100.0f : 1.0f;
    uint32_t place[2];
    unsigned char *file, skip;
    FILE *f;
    int ok = 0;

    if (clock_is_virtual || gain <= 0 || !(f = dos_fopen(DRIVERS, "rb")))
        return 0;
    if (!fseek(f, ADLIB_DRIVER * sizeof place, SEEK_SET) && fread(place, sizeof place, 1, f) == 1 && place[1] < 0x10000 &&
        !fseek(f, place[0], SEEK_SET) && fread(&skip, 1, 1, f) == 1 && !fseek(f, skip, SEEK_CUR) && (file = malloc(place[1]))) {
        ok = fread(file, 1, place[1], f) == place[1] && music_load(file, place[1]);
        free(file);
    }
    fclose(f);
    if (!ok || !SDL_InitSubSystem(SDL_INIT_AUDIO))
        return 0;
    if (!chip && !(chip = OPL_new(CHIP_CLOCK, CHIP_RATE)))
        return 0;
    OPL_setChipType(chip, 2);           /* YM3812 */
    music_write = write_chip;
    music = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, more_music, NULL);
    if (!music)
        return 0;
    SDL_SetAudioStreamGain(music, gain * MUSIC_GAIN);
    return 1;
}

short DigPlay(sound_t *s) { start(s); return 1; }
short DigPlayDPMI(sound_t *s) { start(s); return 1; }
void SetDPMIMode(short mode) { (void)mode; }
short AudioCapabilities(void) { return CAN_AUTO_DMA; }
void StopSound(void) { ring = NULL; if (stream) SDL_ClearAudioStream(stream); }
short PostPendingDPMI(sound_t *s) { (void)s; return 0; }
short PostAudioPending(sound_t *s) { (void)s; return 0; }
int PendingStatusDPMI(void) { return 0; }
short AudioPendingStatus(void) { return 0; }
short SetPlayMode(short mode) { (void)mode; return 1; }
char *PendingAddress(void) { return (char *)&pending; }
short *ReportSemaphoreAddress(void) { return &semaphore; }
short SetBackFillMode(short mode) { (void)mode; return 1; }
/* what the DMA controller has left to play, 2047 at the start of the ring */
short ReportDMAC(void) { return ring ? RING - 1 - position() % RING : 0; }
short VerifyDMA(char *buffer, short length) { (void)buffer, (void)length; return 1; }
long RealPtr(void *address) { return (long)address; }
long ConvertAddress(void *address) { return (long)address; }

void NullSound(char *buffer, short length, short value)
{
    memset(buffer, value, (unsigned short)length);
}

/* the music driver, interrupt 66h: the number of the call in eax, a volume in ebx, an address in edx */
int callreal(void *registers)
{
    const struct { uint32_t edi, esi, ebp, reserved, ebx, edx, ecx, eax; } *r = registers;

    if (r->eax == MUSIC_START) {
        unsigned short *card = (unsigned short *)(uintptr_t)r->edx + 4;     /* in the game's settings */

        if (*card != NO_MUSIC_CARD)
            *card = 0;                  /* AdLib, whatever was installed: which file of tunes the game reads */
        if (!music && !open_music())
            return 0;
    }
    if (!music || r->eax == MUSIC_TICK)
        return 0;
    SDL_LockAudioStream(music);
    if (r->eax == MUSIC_RATE && r->ebx)
        tick_rate = r->ebx;
    music_call(r->eax, r->ebx, (const unsigned char *)(uintptr_t)r->edx);
    SDL_UnlockAudioStream(music);
    if (r->eax == MUSIC_START)
        SDL_ResumeAudioStreamDevice(music);
    return 0;
}

/* sample bytes 0..255 become -32..31, so that several can be added */
void ReduceSample(void *samples, int length)
{
    signed char *p = samples;

    for (; length; length--, p++)
        *p = (signed char)(*p - 0x80) >> 2;
}

void dossetmem(void *target, int value, int length) { memset(target, value, length); }

void dosaddstring(void *target, void *samples, int length, void *volume)
{
    signed char *to = target, *from = samples;

    while (length--)
        *to++ += *from++ >> ((int)volume & 31);
}

void dosaddstereostring(void *target, void *samples, int length, void *left, void *right)
{
    signed char *to = target, *from = samples;

    for (; length; length--, from++) {
        *to++ += *from >> ((int)left & 31);
        *to++ += *from >> ((int)right & 31);
    }
}

void dosaddSurroundstring(void *target, void *samples, int length, void *volume)
{
    signed char *to = target, *from = samples;

    for (; length; length--) {
        signed char v = *from++ * (signed char)(int)volume >> 7;

        *to++ += v;
        *to++ += ~v;
    }
}

void dosxormem(void *target, int value, int length)
{
    unsigned char *p = target;

    (void)value;                        /* the original always uses 80h */
    for (length &= ~3; length; length--)
        *p++ ^= 0x80;
}
