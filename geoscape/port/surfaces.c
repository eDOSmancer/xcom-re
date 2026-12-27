/* flags: -4r -oaxet -s */
#include <string.h>
#include "game.h"
#include "text.h"

/*
 * Drawing into pictures of 320 bytes a line, in C. The original is a module
 * in assembly (0x126a6 to 0x12f2b). A picture is found through the slot of
 * a surface_area in surface_table; slot 0 is the screen.
 *
 * Several routines share three subroutines of the original (00012e88 clips
 * a rectangle to the area, 000129bb, 00012d75, 00012dd3 and 00012e33 call
 * it for the different kinds of arguments): they used the stack frame of
 * their caller. Here they are clip_rect and the small readers; there is no
 * address tag on them, they are tested in their callers.
 */

#define LINE            320             /* bytes in a line of a picture */
#define CURSOR_HEIGHT   0x20            /* lines of the mouse cursor */
#define NOTHING         (-1)
#define MOUSE_POLLING   (-1)            /* the timer reads the mouse */
#define NO_POSITION     (-1)
#define BE_HEADER       12              /* bytes before the pixels */
#define WIDE_HEADER     0x14            /* the same, low-byte-first sizes */
#define COLOURS         16
#define LOW_NIBBLE      0x0f
#define HIGH_NIBBLE     0xf0


/*
 * @000127d0: stop the timer interrupt from polling the mouse and take the
 * cursor off the screen, so that it is not drawn into a picture being
 * copied. Only 000126a6 calls it. All registers and flags were kept.
 */
void suspend_mouse(void)
{
    mouse_polling = 0;
    erase_mouse_cursor();
}


/*
 * @000127e6: undo suspend_mouse. The remembered pointer position becomes
 * unknown, so that the next tick draws the cursor again.
 */
void resume_mouse(void)
{
    last_mouse_x = NO_POSITION;
    last_mouse_y = NO_POSITION;
    mouse_polling = MOUSE_POLLING;
}


/* what is left of a rectangle after it was cut to its area */
struct clip {
    int x;                      /* where it starts in the area */
    int y;
    int width;                  /* NOTHING if nothing of it is inside */
    int height;
    int skip_x;                 /* columns and lines cut off at the start */
    int skip_y;
    int row_gap;                /* columns of a source row not used */
};


/*
 * Cut the span from start of the given length to 0 .. limit. Returns 0 if
 * nothing is left. Counts like the original, with unsigned comparisons
 * where it has them.
 */
static int clip_span(int *start, int *length, int *skip, int limit)
{
    int end;
    int room;

    end = *start + *length;
    if (end <= 0) {
        return 0;
    }
    if ((unsigned)end <= (unsigned)*start) {
        *skip = *length - end;
        *length = end;
        *start = 0;
    }
    room = limit - *start;
    if (room <= 0) {
        return 0;
    }
    if ((unsigned)room <= (unsigned)*length) {
        *length = room;
    }
    return 1;
}


/*
 * (00012e88 in the original) cut a rectangle to an area of the given size;
 * 0 if no part of it is inside.
 */
static int clip_rect(struct clip *clip, int x, int y, int width, int height,
                     int area_width, int area_height)
{
    clip->x = x;
    clip->y = y;
    clip->width = width;
    clip->height = height;
    clip->skip_x = 0;
    clip->skip_y = 0;
    clip->row_gap = width;
    if (clip_span(&clip->x, &clip->width, &clip->skip_x, area_width)) {
        clip->row_gap -= clip->width;
        if (clip_span(&clip->y, &clip->height, &clip->skip_y, area_height)) {
            return 1;
        }
    }
    clip->width = NOTHING;
    clip->height = NOTHING;
    return 0;
}


/* a 16-bit number of a picture header, stored with the high byte first */
static unsigned be16(const unsigned char *at)
{
    return (at[0] << 8) | at[1];
}


/*
 * @000126a6: copy a rectangle of width by height bytes from one area to
 * another, without clipping. Where the destination is the screen the mouse
 * cursor is taken off for exactly the lines that it covers. Nothing calls
 * it (dead).
 *
 * original bug: a height of 0 copies 4G lines; a height of 65536 or more
 * makes the line counter wrap at 16 bits.
 */
void copy_area(struct surface *source, int source_x, int source_y,
               int width, int height, struct surface *target,
               int target_x, int target_y)
{
    unsigned char *from;
    unsigned char *to;
    int first_line;
    int line;
    int cursor_top;

    to = surface_table[target->slot].buffer
        + (target_y + target->top) * LINE + target_x + target->left;
    from = surface_table[source->slot].buffer
        + (source_y + source->top) * LINE + source_x + source->left;
    if (target->slot != 0) {
        for (line = height; line != 0; line--) {
            memcpy(to, from, width);
            from += LINE;
            to += LINE;
        }
        return;
    }
    first_line = target_y + target->top;
    cursor_top = mouse_y + cursor_hotspot_y - first_line;
    if (cursor_top != 0 && (unsigned)cursor_top >= (unsigned)-CURSOR_HEIGHT) {
        suspend_mouse();
    }
    for (line = 0; ; line++) {
        cursor_top = mouse_y + cursor_hotspot_y - first_line;
        if (cursor_top == line) {
            suspend_mouse();
        }
        if ((unsigned)line >= (unsigned)height) {
            if ((unsigned)(cursor_top + CURSOR_HEIGHT) >= (unsigned)height) {
                resume_mouse();
            }
            break;
        }
        if (cursor_top + CURSOR_HEIGHT == line) {
            resume_mouse();
        }
        memcpy(to, from, width);
        from += LINE;
        to += LINE;
    }
}


/*
 * @00012805: copy a rectangle of width by height bytes from one area to
 * another, without clipping, keeping only the low 4 bits of each byte. The
 * source has half as many lines as the target: each of its lines serves two
 * lines of the target, and in the lines where the source line number is
 * even the bytes first go through shade_table. The target slot is a signed
 * number here. Nothing calls it (dead).
 *
 * original bug: a width or a height of 0 repeats 4G times.
 */
void copy_area_shaded(struct surface *source, int source_x,
                      int source_y, int width, int height,
                      struct surface *target, int target_x,
                      int target_y)
{
    unsigned char *from;
    unsigned char *to;
    unsigned char shade_line;
    unsigned source_line;
    int line;
    int column;
    unsigned char pixel;

    source_line = source_y + source->top;
    shade_line = (unsigned char)source_line;
    from = surface_table[source->slot].buffer + (source_line >> 1) * LINE
        + source_x + source->left;
    to = surface_table[(short)target->slot].buffer
        + (target_y + target->top) * LINE + target_x + target->left;
    for (line = height; line != 0; line--) {
        for (column = 0; column < width; column++) {
            pixel = from[column];
            if ((shade_line & 1) == 0) {
                pixel = shade_table[pixel];
            }
            to[column] = pixel & LOW_NIBBLE;
        }
        shade_line++;
        if ((shade_line & 1) == 0) {
            from += LINE;
        }
        to += LINE;
    }
}


/*
 * @000128bf: fill a rectangle of the area with one colour, cut to the
 * area. The fields of the area are signed numbers here. Nothing calls it
 * (dead).
 */
void fill_rect(struct surface *area, int x, int y, int width, int height,
               int colour)
{
    struct clip clip;
    unsigned char *to;
    int line;

    if (!clip_rect(&clip, x, y, width, height, (short)area->width,
                   (short)area->height)) {
        return;
    }
    to = surface_table[(short)area->slot].buffer
        + (clip.y + (short)area->top) * LINE + clip.x + (short)area->left;
    for (line = clip.height; line != 0; line--) {
        memset(to, colour, clip.width);
        to += LINE;
    }
}


/*
 * @00012917: draw the outline of a rectangle of the area in one colour,
 * cut to the area; an edge that lies outside is not drawn. The fields of
 * the area are signed numbers here. Nothing calls it (dead).
 */
void draw_frame(struct surface *area, int x, int y, int width,
                int height, int colour)
{
    struct clip clip;
    unsigned char *to;
    unsigned char *side;
    int line;

    if (!clip_rect(&clip, x, y, width, height, (short)area->width,
                   (short)area->height)) {
        return;
    }
    to = surface_table[(short)area->slot].buffer
        + (clip.y + (short)area->top) * LINE + clip.x + (short)area->left;
    if (clip.skip_y == 0) {
        memset(to, colour, clip.width);
    }
    if ((unsigned)height <= (unsigned)(clip.skip_y + clip.height)
        && (unsigned)height > 1) {
        memset(to + (clip.height - 1) * LINE, colour, clip.width);
    }
    if (clip.skip_x == 0) {
        side = to;
        for (line = clip.height; line != 0; line--) {
            *side = (unsigned char)colour;
            side += LINE;
        }
    }
    if ((unsigned)width <= (unsigned)(clip.skip_x + clip.width)
        && (unsigned)width > 1) {
        side = to + clip.width - 1;
        for (line = clip.height; line != 0; line--) {
            *side = (unsigned char)colour;
            side += LINE;
        }
    }
}


/*
 * Where the picture of a sprite goes and what is left of it. The header of
 * the sprite gives its size, as signed numbers with the high byte first.
 * Returns 0 if nothing is inside the area.
 */
static int clip_picture(struct clip *clip, const struct surface *area,
                        int x, int y, const unsigned char *picture)
{
    return clip_rect(clip, x, y, (short)be16(picture),
                     (short)be16(picture + 2), area->width, area->height);
}


/*
 * @00012a0c: draw a sprite: a picture of one byte a pixel after 12 bytes of
 * header (width and height with the high byte first), where 0 is
 * transparent. Cut to the area. Nothing calls it (dead).
 */
void draw_clipped_sprite(struct surface *area, int x, int y,
                 unsigned char *picture)
{
    struct clip clip;
    unsigned char *from;
    unsigned char *to;
    int line;
    int column;

    if (!clip_picture(&clip, area, x, y, picture)) {
        return;
    }
    from = picture + BE_HEADER + clip.skip_y * be16(picture) + clip.skip_x;
    to = surface_table[area->slot].buffer + (clip.y + area->top) * LINE
        + clip.x + area->left;
    for (line = clip.height; line != 0; line--) {
        for (column = 0; column < clip.width; column++) {
            if (from[column] != 0) {
                to[column] = from[column];
            }
        }
        from += clip.width + clip.row_gap;
        to += LINE;
    }
}


/*
 * @00012d1d: the same for a sprite with a header of 20 bytes, whose width
 * and height are in the words at 2 and 4 (low byte first). Nothing calls
 * it (dead).
 *
 * original bug: the offset of the first line to show is calculated in 16
 * bits, so a sprite of 64K or more is wrong.
 */
void draw_wide_sprite(struct surface *area, int x, int y,
                      unsigned char *picture)
{
    struct clip clip;
    unsigned char *from;
    unsigned char *to;
    unsigned short *size;
    int line;
    int column;

    size = (unsigned short *)picture;
    if (!clip_rect(&clip, x, y, size[1], size[2], area->width,
                   area->height)) {
        return;
    }
    from = picture + WIDE_HEADER
        + ((clip.skip_y * size[1]) & 0xffff) + clip.skip_x;
    to = surface_table[area->slot].buffer + (clip.y + area->top) * LINE
        + clip.x + area->left;
    for (line = clip.height; line != 0; line--) {
        for (column = 0; column < clip.width; column++) {
            if (from[column] != 0) {
                to[column] = from[column];
            }
        }
        from += clip.width + clip.row_gap;
        to += LINE;
    }
}


/* pixel `index` of a line of 4-bit pixels: the first is the high half */
static unsigned nibble(const unsigned char *line, int index)
{
    unsigned char pair;

    pair = line[(unsigned)index >> 1];
    if ((index & 1) == 0) {
        pair >>= 4;
    }
    return pair & LOW_NIBBLE;
}


/*
 * The common part of draw_glyph and draw_glyph_mirrored: copy the 16
 * colours, cut the picture to the area and draw it. Each pixel of the
 * picture is a number 0 to 15 that colours[] turns into a colour, 0 being
 * transparent. A picture has 4 bits a pixel, a line is (width + 1) / 2
 * bytes after a header of 12 bytes. mirrored draws it back to front.
 */
static void draw_colour_picture(struct surface *area, int x, int y,
                                unsigned char *picture, unsigned char *colours,
                                int mirrored)
{
    struct clip clip;
    unsigned char *to;
    unsigned char *from;
    int stride;
    int index;
    int line;
    int column;
    unsigned char colour;

    memcpy(glyph_colours, colours, COLOURS);
    if (!clip_picture(&clip, area, x, y, picture)) {
        return;
    }
    stride = (be16(picture) + 1) >> 1;
    from = picture + BE_HEADER + clip.skip_y * stride;
    to = surface_table[area->slot].buffer + (clip.y + area->top) * LINE
        + clip.x + area->left;
    for (line = clip.height; line != 0; line--) {
        for (column = 0; column < clip.width; column++) {
            if (mirrored) {
                index = (short)be16(picture) - clip.skip_x - 1 - column;
            } else {
                index = clip.skip_x + column;
            }
            colour = glyph_colours[nibble(from, index)];
            if (colour != 0) {
                to[column] = colour;
            }
        }
        from += stride;
        to += LINE;
    }
}


/*
 * @00012a6b: draw a picture of 4-bit pixels (a letter), through a table of
 * 16 colours that is also kept in glyph_colours. Cut to the area.
 */
void draw_glyph(struct surface *surface, int x, int y, unsigned char *glyph,
                unsigned char *colours)
{
    draw_colour_picture((struct surface *)surface, x, y, glyph, colours,
                        0);
}


/* @00012afa: the same, mirrored. Nothing calls it (dead). */
void draw_glyph_mirrored(struct surface *area, int x, int y,
                         unsigned char *glyph, unsigned char *colours)
{
    draw_colour_picture(area, x, y, glyph, colours, 1);
}


/*
 * The common part of draw_pairs and draw_pairs_mirrored: copy the 16
 * colours (unused), cut a picture of 4-bit pixels to the area and put its
 * pixels into a picture of two lines to the byte: the target has half as
 * many lines as the area, and the high half of each byte is for the lines
 * of even number, the low half for the lines of odd number. The picture
 * is not transparent. The numbers of the pixels go to the target as they
 * are, without a table.
 *
 * The original counted the line in a byte that no other routine reads, at
 * glyph_line (0x61da9 in GEOSCAPE.EXE, 0x71c45 in TACTICAL.EXE); here it
 * is a variable.
 */
static void draw_half_lines(struct surface *area, int x, int y,
                            unsigned char *picture, unsigned char *colours,
                            int mirrored)
{
    struct clip clip;
    unsigned char *to;
    unsigned char *from;
    unsigned char parity;
    int stride;
    int index;
    int line;
    int column;
    unsigned char pixel;

    memcpy(glyph_colours, colours, COLOURS);
    if (!clip_picture(&clip, area, x, y, picture)) {
        return;
    }
    parity = (unsigned char)(clip.y + area->top);
    stride = (be16(picture) + 1) >> 1;
    from = picture + BE_HEADER + clip.skip_y * stride;
    to = surface_table[area->slot].buffer
        + (((unsigned)(clip.y + area->top) >> 1) * LINE) + clip.x
        + area->left;
    for (line = clip.height; line != 0; line--) {
        for (column = 0; column < clip.width; column++) {
            if (mirrored) {
                index = (short)be16(picture) - clip.skip_x - 1 - column;
            } else {
                index = clip.skip_x + column;
            }
            pixel = (unsigned char)nibble(from, index);
            if ((parity & 1) == 0) {
                to[column] = (pixel << 4) | (to[column] & LOW_NIBBLE);
            } else {
                to[column] = pixel | (to[column] & HIGH_NIBBLE);
            }
        }
        from += stride;
        parity++;
        if ((parity & 1) == 0) {
            to += LINE;
        }
    }
}


/*
 * @00012b8d: draw a picture of 4-bit pixels half a line high: see
 * draw_half_lines. Nothing calls it (dead).
 */
void draw_pairs(struct surface *area, int x, int y,
                unsigned char *picture, unsigned char *colours)
{
    draw_half_lines(area, x, y, picture, colours, 0);
}


/* @00012c53: the same, mirrored. Nothing calls it (dead). */
void draw_pairs_mirrored(struct surface *area, int x, int y,
                         unsigned char *picture, unsigned char *colours)
{
    draw_half_lines(area, x, y, picture, colours, 1);
}
