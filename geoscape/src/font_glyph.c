#include <conio.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "game.h"

#define GLYPHS 83            /* glyphs in a font */
#define NO_GLYPH 0xff        /* the font has no such character */
#define OPEN_QUOTE 0x40      /* glyph numbers of the two quotation marks */
#define CLOSE_QUOTE 0x41
#define RGB_BYTES 3          /* red, green, blue: one byte each */
#define PALETTE_BYTES 768    /* 256 colours of RGB_BYTES */
#define FADE_FULL 64         /* brightness 64 is the full colour */
#define COLOUR_MAX 63        /* the largest one */
#define COLOUR_BITS 6        /* the DAC takes 6-bit values */
#define INPUT_STATUS_1 0x3da /* VGA: bit 3 is set during the retrace */
#define RETRACE_BIT 8
#define ID_LEN 4             /* letters of an IFF chunk name */
#define BMHD_KNOWN 11        /* bytes of a BMHD chunk that are kept */
/* The low 26 bits of a colour value: all of it. The original masks it so. */
#define DAC_VALUE(c) ((unsigned int)(c) << COLOUR_BITS >> COLOUR_BITS)
/* A colour value at a brightness of level / FADE_FULL. */
#define SCALE(c, level) ((c) * (level) >> COLOUR_BITS)


/*
 * @000107b0: the data of glyph n of a font: width and height, two bytes
 * each, high byte first, and then the picture.
 */
unsigned char *font_glyph(int font, int n)
{
    struct font *f = &font_table[font];

    return &f->data[f->offsets[n]];
}


/*
 * @000107e0: the height of the tallest glyph of a font.
 */
unsigned int font_max_height(int font)
{
    unsigned int height = 0;
    int i;
    struct font *f = &font_table[font];
    int *offsets = f->offsets;
    unsigned char *data = f->data;
    unsigned char *glyph;
    unsigned int h;

    for (i = 0; i < GLYPHS; i++) {
        glyph = &data[offsets[i]];
        h = (glyph[2] << 8) + glyph[3];
        if (height <= h) {
            height = h;
        }
    }
    return height;
}


/*
 * @00010840: the line height of a font.
 */
unsigned int font_height(int font)
{
    return font_table[font].height;
}


/* The glyph number of a character. Quotation marks open and close in turn. */
static unsigned char glyph_number(unsigned char c)
{
    if (c == '"') {
        quote_is_open = !quote_is_open;
        if (quote_is_open) {
            return OPEN_QUOTE;
        }
        return CLOSE_QUOTE;
    }
    return glyph_of_char[c];
}


/*
 * @00010870: the width of a character with the gap after it; 1 if the font
 * does not have it.
 */
int font_char_width(unsigned char c, int font)
{
    unsigned int n = glyph_number(c);
    unsigned char *glyph;

    if (n != NO_GLYPH) {
        glyph = font_glyph(font, n);
        return (glyph[0] << 8) + glyph[1] + 1;
    }
    return 1;
}


/*
 * @000108f0: the width of a text in a font.
 */
unsigned int font_text_width(char *text, int font)
{
    int width = 0;
    int i;

    for (i = 0; text[i]; i++) {
        width += font_char_width(text[i], font);
    }
    return width;
}


/*
 * @00010920: draw a text in the middle of the surface's width. Returns the
 * x after the last character.
 */
int draw_font_text_centred(struct surface *surface, int y, char *text,
    int font, unsigned char *colours)
{
    int x = surface->width / 2 - font_text_width(text, font) / 2;

    return draw_font_text(surface, x, y, text, font, colours);
}


/*
 * @00010960: draw a text at x, y, with the plain colours if colours is
 * NULL. Characters that the font does not have are left out. Returns the x
 * after the last character.
 */
int draw_font_text(struct surface *surface, int x, int y, char *text, int font,
    unsigned char *colours)
{
    unsigned int n;
    unsigned char *glyph;
    int i;
    int width;

    if (font_table[font].offsets != NULL) {
        for (i = 0; text[i]; i++) {
            n = glyph_number(text[i]);
            if (n != NO_GLYPH) {
                glyph = font_glyph(font, n);
                if (colours == NULL) {
                    draw_glyph(surface, x, y, glyph, plain_colours);
                } else {
                    draw_glyph(surface, x, y, glyph, colours);
                }
                width = (glyph[0] << 8) + glyph[1] + 1;
                x += width;
            }
        }
    }
    return x;
}


/*
 * @00010a60: read a whole file into buf, its size taken from the file
 * system. Returns 0 if the file exists and was read in full, -1 otherwise.
 */
int read_whole_file(void *buf, const char *name)
{
    struct stat st;
    FILE *fp = NULL;
    int result = -1;

    if (stat(name, &st) == 0 && (fp = fopen(name, "rb")) != NULL) {
        if (fread(buf, st.st_size, 1, fp) == 1) {
            result = 0;
        }
        fclose(fp);
    }
    return result;
}


/*
 * @00010ac0: wait for the end of the vertical retrace, count times.
 */
void wait_retrace(int count)
{
    while (count--) {
        while ((inp(INPUT_STATUS_1) & RETRACE_BIT) == 0)
            ; /* VOID */
        while ((inp(INPUT_STATUS_1) & RETRACE_BIT) != 0)
            ; /* VOID */
    }
}


/* Set count colours from first on. */
static void put_palette_range(unsigned char *rgb, unsigned int first,
    unsigned int count)
{
    unsigned int i;

    for (i = 0; i < count; i++) {
        set_palette_entry(first + i, &rgb[i * RGB_BYTES]);
    }
}


/*
 * @00010af0: fade count colours in, from brightness start to the full one
 * in steps of step, one step per retrace.
 */
void fade_palette(unsigned char *rgb, unsigned int first, unsigned int count,
    unsigned int step, unsigned int start)
{
    unsigned char buf[PALETTE_BYTES];
    unsigned int level;
    unsigned int i;

    for (level = start; level < FADE_FULL; level += step) {
        for (i = 0; i < count; i++) {
            buf[i * RGB_BYTES + 0] =
                SCALE(DAC_VALUE(rgb[i * RGB_BYTES + 0]), level);
            buf[i * RGB_BYTES + 1] =
                SCALE(DAC_VALUE(rgb[i * RGB_BYTES + 1]), level);
            buf[i * RGB_BYTES + 2] =
                SCALE(DAC_VALUE(rgb[i * RGB_BYTES + 2]), level);
        }
        wait_retrace(1);
        put_palette_range(buf, first, count);
    }
    wait_retrace(1);
    put_palette_range(rgb, first, count);
}


/*
 * @00010c60: fade count colours down in steps of step, one step per
 * retrace, until limit is taken off the full brightness.
 */
void fade_down_to(unsigned char *rgb, unsigned int first,
    unsigned int count, unsigned int step, unsigned int limit)
{
    unsigned char buf[PALETTE_BYTES];
    unsigned int level;
    unsigned int i;

    for (i = 0; i < PALETTE_BYTES; i++) {
        buf[i] = rgb[i];
    }
    for (level = 0; level < limit; level += step) {
        for (i = 0; i < count; i++) {
            buf[i * RGB_BYTES + 0] =
                SCALE(rgb[i * RGB_BYTES + 0], COLOUR_MAX - level);
            buf[i * RGB_BYTES + 1] =
                SCALE(rgb[i * RGB_BYTES + 1], COLOUR_MAX - level);
            buf[i * RGB_BYTES + 2] =
                SCALE(rgb[i * RGB_BYTES + 2], COLOUR_MAX - level);
        }
        wait_retrace(1);
        put_palette_range(buf, first, count);
    }
}


/*
 * @00010de0: fade count colours in from black in steps of step, one step
 * per retrace.
 */
void fade_palette_in(unsigned char *rgb, unsigned int first,
    unsigned int count, unsigned int step)
{
    unsigned char buf[PALETTE_BYTES];
    unsigned int level;
    unsigned int i;
    unsigned int j;

    for (j = 0; j < PALETTE_BYTES; j++) {
        buf[j] = 0;
    }
    for (level = 0; level < FADE_FULL; level += step) {
        for (i = 0; i < count; i++) {
            buf[i * RGB_BYTES + 0] =
                SCALE(DAC_VALUE(rgb[i * RGB_BYTES + 0]), level);
            buf[i * RGB_BYTES + 1] =
                SCALE(DAC_VALUE(rgb[i * RGB_BYTES + 1]), level);
            buf[i * RGB_BYTES + 2] =
                SCALE(DAC_VALUE(rgb[i * RGB_BYTES + 2]), level);
        }
        wait_retrace(1);
        put_palette_range(buf, first, count);
    }
    wait_retrace(1);
    put_palette_range(rgb, first, count);
}


/*
 * @00010f80: fade count colours out to black in steps of step, one step
 * per retrace; start is what the first step takes off the brightness.
 */
void fade_palette_out(unsigned char *rgb, unsigned int first,
    unsigned int count, unsigned int step, unsigned int start)
{
    unsigned char buf[PALETTE_BYTES];
    unsigned int level;
    unsigned int i;

    for (level = start; level < FADE_FULL; level += step) {
        for (i = 0; i < count; i++) {
            buf[i * RGB_BYTES + 0] =
                SCALE(DAC_VALUE(rgb[i * RGB_BYTES + 0]), COLOUR_MAX - level);
            buf[i * RGB_BYTES + 1] =
                SCALE(DAC_VALUE(rgb[i * RGB_BYTES + 1]), COLOUR_MAX - level);
            buf[i * RGB_BYTES + 2] =
                SCALE(DAC_VALUE(rgb[i * RGB_BYTES + 2]), COLOUR_MAX - level);
        }
        wait_retrace(1);
        put_palette_range(buf, first, count);
    }
    for (i = 0; i < PALETTE_BYTES; i++) {
        buf[i] = 0;
    }
    wait_retrace(1);
    put_palette_range(buf, first, count);
}


/*
 * @00011140: wait for the start of the vertical retrace, count times.
 */
void wait_retrace_start(int count)
{
    while (count--) {
        while ((inp(INPUT_STATUS_1) & RETRACE_BIT) != 0)
            ; /* VOID */
        while ((inp(INPUT_STATUS_1) & RETRACE_BIT) == 0)
            ; /* VOID */
    }
}


/*
 * @00011170: set count palette entries from first on, taking their RGB
 * triples from rgb in order.
 */
void set_palette_range(unsigned char *rgb, unsigned int first,
    unsigned int count)
{
    unsigned int i;

    for (i = 0; i < count; i++) {
        set_palette_entry(first + i, rgb);
        rgb += RGB_BYTES;
    }
}


/*
 * @000111a0: read four characters from the stream into buf and terminate
 * the string with a NUL at buf[4]. Returns the start of buf.
 */
char *read_four_chars(char *buf, FILE *stream)
{
    char *start = buf;

    *buf++ = fgetc(stream);
    *buf++ = fgetc(stream);
    *buf++ = fgetc(stream);
    *buf++ = fgetc(stream);
    *buf = '\0';
    return start;
}


/*
 * @000111f0: read a 32-bit number, high byte first.
 */
unsigned long read_be_long(FILE *stream)
{
    char bytes[ID_LEN + 1];

    read_four_chars(bytes, stream);
    return ((unsigned long)(unsigned char)bytes[0] << 24)
        + ((unsigned long)(unsigned char)bytes[1] << 16)
        + ((unsigned long)(unsigned char)bytes[2] << 8)
        + (unsigned char)bytes[3];
}


/*
 * @00011230: read a CMAP chunk, its length first, and bring its 8-bit
 * colour values down to the 6 bits of the DAC.
 */
void read_palette_chunk(unsigned char *palette, FILE *stream)
{
    unsigned long count = read_be_long(stream);
    unsigned int i;
    unsigned char value;

    for (i = 0; i < count; ) {
        value = fgetc(stream) / 4;
        palette[i++] = value;
    }
}


/*
 * @000112a0: read a BODY chunk, its length first, and unpack its runs. A
 * code up to 127 is followed by code + 1 plain bytes; a larger one by a
 * single byte that is repeated 257 - code times.
 */
void unpack_body_chunk(char *dst, FILE *stream)
{
    unsigned char code;
    unsigned int count;
    char value;
    unsigned long size = read_be_long(stream);
    char *p = dst;
    unsigned int left = size;

    while (left > 0) {
        code = fgetc(stream);
        if (code > 127) {
            count = 256 - code;
            left--;
            value = fgetc(stream);
            while (count <= 127) {      /* it ends by wrapping below 0 */
                *p++ = value;
                count--;
            }
        } else {
            while (code <= 127) {
                left--;
                *p++ = fgetc(stream);
                code--;
            }
        }
        left--;
    }
}


/*
 * @00011340: read a BMHD chunk of size bytes into the image_ variables and
 * skip what follows the compression.
 */
void read_image_header(FILE *stream, int size)
{
    image_width = fgetc(stream) << 8;
    image_width += fgetc(stream);
    image_height = fgetc(stream) << 8;
    image_height += fgetc(stream);
    image_x = fgetc(stream) << 8;
    image_x += fgetc(stream);
    image_y = fgetc(stream) << 8;
    image_y += fgetc(stream);
    image_planes = fgetc(stream);
    image_masking = fgetc(stream);
    image_compression = fgetc(stream);
    size -= BMHD_KNOWN;
    while (size-- != 0) {
        fgetc(stream);
    }
}


/*
 * @00011420: read the palette of an ILBM/PBM file. Returns 0, or -1 with a
 * message on the screen if the file is missing, is not one or has none.
 */
int load_ilbm_palette(unsigned char *palette, char *name)
{
    FILE *stream;
    unsigned char *colours;
    unsigned long skip;
    char form_size[ID_LEN + 1];
    char id[ID_LEN + 1];

    stream = fopen(name, "rb");
    if (stream == NULL) {
        printf("Couldn't open file %s", name);
        return -1;
    }
    if (strncmp(read_four_chars(id, stream), "FORM", ID_LEN) == 0) {
        colours = palette;      /* inferred: the registers need this copy */
        read_four_chars(form_size, stream);
        if (strncmp(read_four_chars(id, stream), "ILBM", ID_LEN) == 0) {
            fclose(stream);
            printf("Use IFFCONV to fix ILBM(Amiga) to PBM(256 colour)\n");
            return -1;
        }
        while (!feof(stream)) {
            read_four_chars(id, stream);
            if (strncmp(id, "BMHD", ID_LEN) == 0) {
                read_image_header(stream, read_be_long(stream));
            } else if (strncmp(id, "CMAP", ID_LEN) == 0) {
                read_palette_chunk(colours, stream);
                fclose(stream);
                return 0;
            } else {
                skip = (read_be_long(stream) + 1) & ~1;
                for (; skip != 0; skip--) {
                    fgetc(stream);
                }
            }
        }
        fclose(stream);
        printf("ILBM/PBM file doesn't seem to have a PALETTE chunk!\n");
        return -1;
    }
    fclose(stream);
    printf("%s is not an ILBM/PBM file", name);
    return -1;
}


/*
 * @00011610: read the picture of an ILBM/PBM file into dst. Returns 0, or
 * -1 with a message on the screen if the file is missing or is not one.
 */
int load_ilbm(char *dst, char *name)
{
    unsigned long size;
    unsigned long skip;
    FILE *stream;
    char form_size[ID_LEN + 1];
    char id[ID_LEN + 1];

    stream = fopen(name, "rb");
    if (stream == NULL) {
        printf("Couldn't open file %s", name);
        return -1;
    }
    if (strncmp(read_four_chars(id, stream), "FORM", ID_LEN) == 0) {
        read_four_chars(form_size, stream);
        if (strncmp(read_four_chars(id, stream), "ILBM", ID_LEN) == 0) {
            fclose(stream);
            printf("Use IFFCONV to fix ILBM(Amiga) to PBM(256 colour)\n");
            return -1;
        }
        while (!feof(stream)) {
            read_four_chars(id, stream);
            if (strncmp(id, "BMHD", ID_LEN) == 0) {
                read_image_header(stream, read_be_long(stream));
            } else if (strncmp(id, "BODY", ID_LEN) == 0) {
                unpack_body_chunk(dst, stream);
                fclose(stream);
                return 0;
            } else {
                size = (read_be_long(stream) + 1) & ~1;
                for (skip = size; skip != 0; skip--) {
                    fgetc(stream);
                }
            }
        }
        fclose(stream);
        printf("ILBM/PBM file doesn't seem to have a BODY chunk!\n");
        return -1;
    }
    fclose(stream);
    printf("%s is not an ILBM/PBM file", name);
    return -1;
}


/*
 * @000117d0: read the picture of an ILBM/PBM file into a screen buffer.
 * Returns what load_ilbm returns.
 */
int load_file_to_screen(int screen, char *name)
{
    return load_ilbm((char *)screen_buffer(screen), name);
}
