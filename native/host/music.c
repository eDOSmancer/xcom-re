/*
 * The AdLib driver of the game (AMUSIC.COM), written again in C: it writes the same values to the same registers in
 * the same order (tests/music.py compares them). The tables of notes and drums are read from the player's own file.
 *
 * A tune: tempo, number of instruments, 24 bytes for each, number of patterns, the patterns, number of tracks, the
 * tracks. Patterns and tracks begin with their length (2 bytes) and 2 more; a track has its channel after that.
 * Inside are MIDI-like events, each followed by the ticks to wait; FE n plays pattern n, FD returns, FF ends.
 */
#include <stdint.h>
#include <string.h>
#include "music.h"

#define DRIVER_BYTES    6109
#define DRIVER_BASE     0x100           /* a .COM file is loaded there; the addresses below are the driver's own */
#define NOTE_PITCH      0x14ed          /* word: chip frequency of a note */
#define NOTE_OCTAVE     0x15c5
#define BEND_STEP       0x163c          /* what one step of pitch bend changes, by note */
#define DRUM_MAP        0x16a9          /* 3 bytes for each drum: sound, note, - */
#define DRUM_SOUNDS     0x1709
#define TRACK_ORDER     0x18a3          /* word: channel 9 comes last */
#define DRIVER_MARK     "MPSMUSIC"

#define VOICES          9
#define CHANNELS        16
#define PATTERNS        256
#define DRUM_CHANNEL    9
#define FIRST_DRUM      35
#define LAST_DRUM       0x1e            /* counted from the first */
#define SOUND_BYTES     24
#define NO_SOUND        0xff
#define FULL            128
#define KEY_ON          0x20

struct voice {
    unsigned char note, channel, sound, key, velocity;  /* note 0: free */
    unsigned short age;
};

struct channel {
    unsigned char sound, status, volume, link;          /* link: another channel that plays the same notes */
    signed char bend;
    unsigned short wait;
    const unsigned char *at, *start, *back;
};

void (*music_write)(int reg, int value);

static const unsigned char modulator[VOICES] = {0, 1, 2, 8, 9, 10, 16, 17, 18};
static const unsigned char carrier[VOICES] = {3, 4, 5, 11, 12, 13, 19, 20, 21};
static unsigned char driver[DRIVER_BASE + DRIVER_BYTES];
static struct voice voices[VOICES];
static struct channel channels[CHANNELS];
static const unsigned char *patterns[PATTERNS], *sounds, *at;
static int loaded, playing, fading, volume, master = FULL, rate = 70, tempo, due, again;

static int word(const unsigned char *p)
{
    return p[0] | p[1] << 8;
}

/* ------------------------------------------------------------ the chip */

static void put(int reg, int value)
{
    music_write(reg & 0xff, value & 0xff);
}

static void set_level(int v, int level)
{
    put(0x40 + carrier[v], ~((short)level / 2) & 0x3f);
}

static void silence(void)
{
    for (int v = 0; v < VOICES; v++) {
        voices[v].sound = NO_SOUND;
        voices[v].note = 0;
        put(0xb0 + v, 0);
        set_level(v, 0);
    }
}

static void reset_chip(void)
{
    for (int r = 1; r <= 0xf5; r++)
        put(r, 0);
    put(4, 0x60);
    put(4, 0x80);
    put(1, 0x20);
    put(0xa8, 1);
    put(8, 0x40);
    put(0xbd, 0xc0);
}

/* ------------------------------------------------------------ notes */

static int pitch(int note, int channel)
{
    int bend = channels[channel].bend, p = word(driver + NOTE_PITCH + 2 * note);

    if (bend > 0)
        p += driver[BEND_STEP + note + 1] * bend;
    else if (bend < 0)
        p -= driver[BEND_STEP + note] * -bend;
    return p & 0xffff;
}

static int octave_bits(int note)
{
    return driver[NOTE_OCTAVE + note] << 2;
}

static void bend(int channel, int value)
{
    channels[channel].bend = value;
    for (int v = 0; v < VOICES; v++)
        if (voices[v].note && voices[v].channel == channel) {
            int p = pitch(voices[v].note, channel);

            put(0xa0 + v, p);
            put(0xb0 + v, p >> 8 | KEY_ON | octave_bits(voices[v].note));
        }
}

/* the first free voice, else the one that has played longest; *same: it has this sound already */
static int take_voice(int sound, int *same)
{
    int oldest = 0, age = 0, v;

    *same = 0;
    for (v = 0; v < VOICES; v++)
        voices[v].age++;
    for (v = 0; v < VOICES; v++) {
        if (voices[v].age > age)
            age = voices[v].age, oldest = v;
        if (!voices[v].note) {
            *same = voices[v].sound == sound;
            break;
        }
    }
    if (v == VOICES)
        v = oldest;
    voices[v].sound = sound;
    voices[v].age = 0;
    return v;
}

static int has_free_voice(void)
{
    for (int v = 0; v < VOICES; v++)
        if (!voices[v].note)
            return 1;
    return 0;
}

static void note(int n, int velocity, int channel)
{
    const unsigned char *s = sounds + (signed char)channels[channel].sound * SOUND_BYTES;
    int sound = channels[channel].sound, v, m, c, p, same;

    n = (n - 1) & 0xff;
    velocity &= 0xff;
    if (channel == DRUM_CHANNEL) {
        int drum = (n + 1 - FIRST_DRUM) & 0xff;

        if (drum > LAST_DRUM)
            return;
        sound = driver[DRUM_MAP + 3 * drum];
        s = driver + DRUM_SOUNDS + SOUND_BYTES * sound;
        n = (driver[DRUM_MAP + 3 * drum + 1] - 1) & 0xff;
        sound = (sound + 0x80) & 0xff;
    }
    if (!velocity) {
        for (v = 0; v < VOICES; v++)
            if (voices[v].note == n && voices[v].channel == channel) {
                voices[v].note = 0;
                put(0xb0 + v, voices[v].key);
            }
        return;
    }
    v = take_voice(sound, &same);
    voices[v].velocity = velocity;
    voices[v].note = n;
    voices[v].channel = channel;
    m = modulator[v];
    c = carrier[v];
    if (!same) {
        put(0x20 + m, s[0]);
        put(0x20 + c, s[1]);
        put(0x40 + m, (-s[2] & 0x3f) | (s[2] & 0xc0));
    }
    put(0xb0 + v, voices[v].key);
    put(0x40 + c, ~((unsigned char)((unsigned short)(velocity * volume) >> 7) >> 1) & 0x3f);
    if (!same) {
        put(0x60 + m, s[4]);
        put(0x60 + c, s[5]);
        put(0x80 + m, s[6]);
        put(0x80 + c, s[7]);
        put(0xe0 + m, s[8]);
        put(0xe0 + c, s[9]);
        put(0xc0 + v, s[10] ^ 1);
    }
    p = pitch(n, channel);
    put(0xa0 + v, p);
    voices[v].key = p >> 8 | octave_bits(n);
    put(0xb0 + v, voices[v].key | KEY_ON);
}

/* ------------------------------------------------------------ the tune */

/* ticks to wait: 7 bits in each byte, the highest bit when more follow */
static int read_wait(void)
{
    int b, n = 0;

    do {
        b = *at++;
        n = n << 7 | (b & 0x7f);
    } while (b & 0x80);
    return n & 0xffff;
}

static void control(struct channel *c, int number, int value)
{
    if (number == 7)
        c->volume = value ? value + 1 : 0;
    else if (number == 0 && value)
        tempo = value * 48 / 60;
    else if (number == 0x7e)
        c->link = value - 1;
    else if (number == 0x7f)
        c->link = 0;
}

/* the events of one channel until it has to wait; the ticks to wait */
static int run_channel(int channel)
{
    struct channel *c = &channels[channel];
    int b, value, wait;

    for (;;) {
        b = *at++;
        if (b == 0xfe) {
            b = *at++;
            c->back = at;
            at = patterns[b];
        } else if (b == 0xfd) {
            at = c->back;
            c->back = NULL;
        } else if (b == 0xff) {
            playing = 0;
            return 0;
        } else {
            if (b >= 0x80) {
                c->status = b;
                b = *at++;
            }
            switch (c->status & 0xf0) {
            case 0x80:
                at++;
                note(b, 0, channel);
                if (c->link)
                    note(b, 0, c->link);
                break;
            case 0x90:
                value = *at++ * c->volume >> 7;
                if (at[-1]) {
                    if (c->link && has_free_voice()) {
                        channels[c->link].sound = c->sound;
                        channels[c->link].bend = c->bend - 1;
                        note(b, value, c->link);
                    }
                    note(b, value, channel);
                } else {
                    note(b, 0, c->link);
                    note(b, 0, channel);
                }
                break;
            case 0xb0:
                control(c, b, *at++);
                break;
            case 0xc0:
                if (b == 0x7e)
                    again = 1;
                else
                    c->sound = b;
                break;
            case 0xe0:
                bend(channel, b - 0x10);
                if (c->link)
                    bend(c->link, c->bend - 1);
                break;
            }
        }
        wait = read_wait();
        if (wait)
            return wait;
    }
}

static void rewind_tune(void)
{
    for (int i = 0; i < CHANNELS; i++) {
        struct channel *c = &channels[i];

        c->bend = 0;
        c->link = 0;
        c->wait = 0;
        c->at = NULL;
        if (c->start) {
            at = c->start;
            c->wait = read_wait();
            c->at = at;
        }
    }
}

static void stop(void)
{
    playing = 0;
    silence();
}

static void play(const unsigned char *tune)
{
    const unsigned char *p = tune + 2 + tune[1] * SOUND_BYTES;
    int n;

    stop();
    fading = 0;
    volume = master;
    for (int i = 0; i < CHANNELS; i++)
        channels[i].start = NULL;
    sounds = tune + 2;
    n = *p++;
    for (int i = 0; i < n; i++, p += word(p))
        patterns[i] = p + 4;
    for (n = *p++; n; n--, p += word(p))
        channels[p[4] & 15].start = p + 5;
    rewind_tune();
    tempo = tune[0] * 24 / 60;
    due = tempo;
    playing = 1;
}

static void set_levels(void)
{
    for (int v = 0; v < VOICES; v++)
        set_level(v, (unsigned short)(voices[v].velocity * volume) >> 7);
}

static void fade_step(void)
{
    if (!fading)
        return;
    if (--volume) {
        set_levels();
    } else {
        stop();
        fading = 0;
        volume = master;
    }
}

static void tick(void)
{
    if (!playing)
        return;
    fade_step();
    due -= tempo;
    if (due > 0)
        return;
    due += rate;
    do {
        again = 0;
        for (int i = 0; i < CHANNELS; i++) {
            int n = word(driver + TRACK_ORDER + 2 * i);
            struct channel *c = &channels[n & 15];

            if (!c->at)
                continue;
            if (!c->wait) {
                at = c->at;
                c->wait = run_channel(n);
                c->at = at;
            }
            c->wait--;
        }
        if (again) {
            rewind_tune();
            for (int v = 0; v < VOICES; v++) {
                voices[v].sound = NO_SOUND;
                voices[v].note = 0;
            }
        }
    } while (again);
}

/* ------------------------------------------------------------ what the game calls */

int music_load(const unsigned char *file, unsigned bytes)
{
    loaded = bytes == DRIVER_BYTES && !memcmp(file + 2, DRIVER_MARK, sizeof DRIVER_MARK);
    if (!loaded)
        return 0;
    memcpy(driver + DRIVER_BASE, file, bytes);
    memset(voices, 0, sizeof voices);
    memset(channels, 0, sizeof channels);
    for (int v = 0; v < VOICES; v++)
        voices[v].sound = NO_SOUND;
    for (int i = 0; i < CHANNELS; i++) {
        channels[i].sound = 0xff;
        channels[i].volume = 0x7f;
    }
    playing = fading = 0;
    volume = master = FULL;
    return 1;
}

void music_call(int number, int value, const unsigned char *tune)
{
    if (!loaded)
        return;
    switch (number) {
    case MUSIC_START:
        playing = 0;
        reset_chip();
        silence();
        break;
    case MUSIC_END:
        if (volume)
            fading = 1;
        silence();
        reset_chip();
        break;
    case MUSIC_TICK:
        tick();
        break;
    case MUSIC_PLAY:
        play(tune);
        break;
    case MUSIC_VOLUME:
        master = volume = value & 0xffff;
        set_levels();
        break;
    case MUSIC_STOP:
        stop();
        break;
    case MUSIC_FADE:
        if (volume)
            fading = 1;
        else
            stop();
        break;
    case MUSIC_RATE:
        rate = value & 0xffff;
        break;
    }
}
