/*
 * What the world map program draws, noted for the high-resolution view (../hd.h),
 * as tactical/hd_hooks.c does it for the battle: build.py gives the routines of
 * the game the names game_...; the ones here call them and note what they drew.
 *
 * `work.explained` is the picture that the notes give. Many screens also put
 * pixels into the shadow screen themselves (bars, tables, small maps). They are
 * found by comparing: `settle` makes a note of what is there and not explained,
 * before anything is noted that lies over it. What is left at the end, the
 * window shows as squares.
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "../hd.h"
#include "../hd_shapes.h"
#include "../hd_text.h"
#include "hd_globe.h"

#define SMALL_W         8
#define SMALL_H         9
#define LARGE_SIZE      16
#define SHARP_S         0xe1            /* draw_text_centred */
#define FONT_SHARP_S    0x9e
#define PANEL_X         257             /* the side panel of the globe */
#define PANEL_W         63
#define PANEL_SHADE     247             /* its buttons, as draw_button would have them */
#define PANEL_BUTTONS   5               /* those that are pressed; the sixth is as large */
#define PANEL_KEY       0x1f1           /* a pressed pixel is this minus the old one */
#define VIEW_W          256             /* of the globe */
#define TOO_MANY        4000            /* items: something is drawn again and again, start anew */
#define MONTHS          12
#define SHADES_W        13              /* draw_shaded_block */
#define SHADES_H        14
#define LINK_W          160             /* a window of the interception */
#define LINK_H          96
#define LINK_ZONES      7
#define WAVES_KIND      0x77617665      /* key of a drawn sprite */
#define POINTER_SAVED   0xffff
#define POINTER_HEADER  12
#define POINTER_MOST    (64 * 64)

const int hd_in_this_program = 1;

/* the game's */
extern unsigned char *shadow_screen, *picture_buffer, *geobord_picture, *small_font;
extern unsigned char char_width[];
extern short text_centre_x, colour_offset, link_count;
extern unsigned char toggles_pages_1_3[16], toggles_page_6[5], toggles_pages_2_4_5[17];
extern void *interwin_data;
extern struct { short line_from, line_to, column_from, column_to; } link_hit_zones[LINK_ZONES];
extern struct __attribute__((packed)) { short top, left, bottom, right, shade; } button_boxes[];
extern struct __attribute__((packed)) { short top, unused_1, left, unused_2; } link_window_pos[][4];
extern struct __attribute__((packed)) {
    unsigned short drawn;
    int x, y, width, height;
    void *write;
    unsigned char pixels[1];
} cursor_save;                          /* where the pointer is in the screen of `mouse`, and what is below it */
extern struct {
    int buttons, x, y, unused_1[3], hotspot_x, hotspot_y, unused_2[5];
    unsigned char *sprite;
    unsigned short screen;
} mouse;

void game_clear_screen(int number);
void game_draw_small_glyph(void *glyph, void *target, int colour);
void game_draw_large_glyph(void *glyph, void *target, int colour);
void game_draw_text_centred(unsigned char *text, unsigned char colour, short y, short x);
void game_draw_sprite(void *target, void *sprite, int width);
void game_unpack_picture(void *packed, void *target);
void game_copy_picture_to_buffer(unsigned long *picture);
void game_draw_box(int top, int left, int height, int width, unsigned char colour);
void game_draw_button(short top, short left, short height, short width, unsigned char shade, char *text);
void game_invert_button_box(short entry);
void game_reverse_box_pixels(short index);
void game_darken_rect(short row, short height, short top, short x, short width);
void game_show_rectangle(int left, int top, int right, int bottom);
void game_draw_shaded_block(unsigned char *src, unsigned char shade, short row, short column, short invert);
void game_draw_stats_panel(void);
void game_refresh_globe_layers(void);
void game_draw_cities(void);
void game_draw_slot_markers(void);
void game_draw_graph(int step, unsigned short columns, unsigned short rows, unsigned short width, unsigned short height, short left,
                     short bottom, short page);
void game_line_setup(short x0, short y0, short x1, short y1);
void game_draw_link_window(void *link, short window);

static struct hd_surface work;          /* the shadow screen */
static int globe_is_drawn;              /* no comparing now: its pixels are explained at the end */
static struct hd_rect link_window;      /* being drawn; empty: none */
static const struct hd_rect globe_view = {0, 0, PANEL_X, SCREEN_HEIGHT};

/* a black screen is something, too: without it the small picture shines through below smooth letters */
static void black(struct hd_surface *s)
{
    static const unsigned char pixels[SCREEN_PIXELS];

    hd_clear(s);
    hd_note_squares(s, pixels, NULL, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, hd_whole);
}

void hd_start_again(void)
{
    black(&work);
}

/* the same drawing on `explained` */
#define ALSO_EXPLAINED(call) do { \
        unsigned char *real = shadow_screen; \
        shadow_screen = work.explained; \
        call; \
        shadow_screen = real; \
    } while (0)

/* the picture is as it should be here, whatever drew it */
static void explained(struct hd_rect a)
{
    a = hd_cut(a, hd_whole);
    for (int y = a.t; y < a.b && a.l < a.r; y++)
        memcpy(work.explained + y * SCREEN_WIDTH + a.l, shadow_screen + y * SCREEN_WIDTH + a.l, a.r - a.l);
}

/* notes the pixels of the area that nothing explains */
static void note_rest(struct hd_rect a, int is_smooth)
{
    static unsigned char pixels[SCREEN_PIXELS], mask[SCREEN_PIXELS];
    struct hd_rect r = {SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0};
    int w, all = 1;

    for (int y = a.t; y < a.b; y++) {
        const unsigned char *p = shadow_screen + y * SCREEN_WIDTH, *q = work.explained + y * SCREEN_WIDTH;

        if (!memcmp(p + a.l, q + a.l, a.r - a.l))
            continue;
        r.t = r.t < y ? r.t : y;
        r.b = y + 1;
        for (int x = a.l; x < a.r; x++)
            if (p[x] != q[x]) {
                r.l = r.l < x ? r.l : x;
                r.r = r.r > x ? r.r : x + 1;
            }
    }
    if (hd_is_empty(r))
        return;
    w = r.r - r.l;
    for (int y = r.t; y < r.b; y++)
        for (int x = r.l; x < r.r; x++) {
            int from = y * SCREEN_WIDTH + x, to = (y - r.t) * w + x - r.l;

            mask[to] = shadow_screen[from] != work.explained[from];
            pixels[to] = mask[to] ? shadow_screen[from] : 0;
            all &= mask[to];
        }
    if (all)
        hd_forget(&work, r);
    hd_note_passing(&work, is_smooth, pixels, all ? NULL : mask, w, r.b - r.t, r.l, r.t, hd_whole);
    explained(r);
}

/* the whole area as one smooth picture: it is all new, also where it has the old colours */
static void note_all(struct hd_rect a)
{
    static unsigned char pixels[SCREEN_PIXELS];
    int w = a.r - a.l;

    for (int y = a.t; y < a.b; y++)
        memcpy(pixels + (y - a.t) * w, shadow_screen + y * SCREEN_WIDTH + a.l, w);
    hd_forget(&work, a);
    hd_note_passing(&work, 1, pixels, NULL, w, a.b - a.t, a.l, a.t, hd_whole);
    explained(a);
}

static void note_window(struct hd_rect a);

/* before a note in this area: is there something below it that has none? */
static void settle(struct hd_rect a)
{
    a = hd_cut(a, hd_whole);
    if (globe_is_drawn || hd_is_empty(a))
        return;
    if (!hd_is_empty(link_window)) {
        note_window(link_window);
        link_window.r = link_window.l;
    }
    for (int y = a.t; y < a.b; y++)
        if (memcmp(shadow_screen + y * SCREEN_WIDTH + a.l, work.explained + y * SCREEN_WIDTH + a.l, a.r - a.l)) {
            note_rest(hd_whole, link_window.t < link_window.b);
            return;
        }
}

/* where an address of the shadow screen is; 0 when it is none */
static int place(const void *target, int *x, int *y)
{
    int at = (const unsigned char *)target - shadow_screen;

    *x = at % SCREEN_WIDTH;
    *y = at / SCREEN_WIDTH;
    return at >= 0 && at < SCREEN_PIXELS;
}

/* ------------------------------------------------------------ letters */

static void glyph(void (*game)(void *, void *, int), void *picture, void *target, int colour, int w, int h)
{
    int x, y;

    if (hd_on && place(target, &x, &y) && y + h <= SCREEN_HEIGHT) {
        settle((struct hd_rect){x, y, x + w, y + h});
        game(picture, work.explained + y * SCREEN_WIDTH + x, colour);
        hd_note_glyph(&work, picture, w, h, x, y, hd_whole, colour);
    }
    game(picture, target, colour);
}

void draw_small_glyph(void *picture, void *target, int colour)
{
    glyph(game_draw_small_glyph, picture, target, colour, SMALL_W, SMALL_H);
}

void draw_large_glyph(void *picture, void *target, int colour)
{
    glyph(game_draw_large_glyph, picture, target, colour, LARGE_SIZE, LARGE_SIZE);
}

/* the names on the globe; the routine draws its letters itself */
void draw_text_centred(unsigned char *text, unsigned char colour, short y, short x)
{
    if (hd_on) {
        int width = 0, centre = text_centre_x;

        for (const unsigned char *p = text; *p; p++)
            if (*p > 0x1f)
                width += char_width[*p == SHARP_S ? FONT_SHARP_S : *p];
        settle((struct hd_rect){centre - width / 2, y, centre + width, y + SMALL_H});
        ALSO_EXPLAINED(game_draw_text_centred(text, colour, y, x));
        text_centre_x = centre;
        width = centre - width / 2;
        for (const unsigned char *p = text; *p; p++) {
            int c = *p == SHARP_S ? FONT_SHARP_S : *p;

            if (c > ' ')
                hd_note_glyph(&work, small_font + (c - '!') * SMALL_W * SMALL_H, SMALL_W, SMALL_H, width, y,
                              (struct hd_rect){0, 0, VIEW_W, SCREEN_HEIGHT}, colour - 1);
            width += char_width[c];
        }
    }
    game_draw_text_centred(text, colour, y, x);
}

/* ------------------------------------------------------------ pictures */

void draw_sprite(void *target, void *sprite, int width)
{
    int x, y;

    if (hd_on && place(target, &x, &y)) {
        struct hd_sprite *s = hd_find_sprite(sprite, width);

        int rows = s ? s->h : 0;

        while (rows > 0 && !memchr(s->mask + (rows - 1) * s->w, 1, s->w))       /* a master may have more than the picture */
            rows--;
        if (rows && y + rows <= SCREEN_HEIGHT) {
            settle((struct hd_rect){x, y, x + s->w, y + rows});
            game_draw_sprite(work.explained + y * SCREEN_WIDTH + x, sprite, width);
            hd_note_picture(&work, s->pixels, s->mask, s->w, s->h, x, y, hd_whole);
        }
    }
    game_draw_sprite(target, sprite, width);
}

/* the packed pictures have holes, through which the screen stays as it is: found by unpacking on two grounds */
void unpack_picture(void *packed, void *target)
{
    static unsigned char a[2 * SCREEN_PIXELS], b[2 * SCREEN_PIXELS];

    if (hd_on && target == shadow_screen) {
        struct hd_rect r = {SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0};
        int all = 1;

        memset(a, 0, sizeof a);
        memset(b, 1, sizeof b);
        game_unpack_picture(packed, a);
        game_unpack_picture(packed, b);
        for (int i = 0; i < SCREEN_PIXELS; i++)
            if (a[i] == b[i]) {
                int x = i % SCREEN_WIDTH, y = i / SCREEN_WIDTH;

                r = (struct hd_rect){x < r.l ? x : r.l, y < r.t ? y : r.t, x >= r.r ? x + 1 : r.r, y + 1};
            }
        if (!hd_is_empty(r)) {
            settle(r);
            for (int i = 0; i < SCREEN_PIXELS; i++) {
                b[i] = a[i] == b[i];
                a[i] = b[i] ? a[i] : 0;
                all &= b[i];
            }
            if (all)
                hd_forget(&work, r);
            hd_note_picture(&work, a, all ? NULL : b, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, r);
            game_unpack_picture(packed, work.explained);
        }
    }
    game_unpack_picture(packed, target);
}

/* the buttons of the side panel are part of its picture; their words are letters of one colour, 246, and half of it, 247 */
static void panel_button(const unsigned char *picture, struct hd_rect r)
{
    unsigned char word[PANEL_W * 40] = {0};
    int w = r.r - r.l - 4, h = r.b - r.t - 4, any = 0;

    hd_note_button(&work, r, PANEL_SHADE);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            int c = picture[(r.t + 2 + y) * SCREEN_WIDTH + r.l + 2 + x];

            if (c == PANEL_SHADE - 1 || c == PANEL_SHADE)
                word[y * w + x] = c - PANEL_SHADE + 2, any = 1;
        }
    if (any)
        hd_note_glyph(&work, word, w, h, r.l + 2, r.t + 2, hd_whole, PANEL_SHADE - 2);
}

static const struct hd_rect time_buttons[6] = {
    {257, 112, 288, 125}, {289, 112, 320, 125}, {257, 126, 288, 139}, {289, 126, 320, 139}, {257, 140, 288, 153}, {289, 140, 320, 153}
};

void copy_picture_to_buffer(unsigned long *picture)
{
    game_copy_picture_to_buffer(picture);
    if (!hd_on)
        return;
    hd_clear(&work);
    memcpy(work.explained, picture, SCREEN_PIXELS);
    hd_note_picture(&work, (unsigned char *)picture, NULL, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, hd_whole);
    if ((unsigned char *)picture != geobord_picture || hd_exact)
        return;
    for (int i = 0; i < PANEL_BUTTONS + 1; i++)
        panel_button(geobord_picture, (struct hd_rect){PANEL_X, 12 * i, SCREEN_WIDTH, 12 * i + 11});
    hd_note_button(&work, (struct hd_rect){PANEL_X, 72, SCREEN_WIDTH, 111}, PANEL_SHADE);       /* the clock */
    for (int i = 0; i < 6; i++)
        panel_button(geobord_picture, time_buttons[i]);
}

void clear_screen(int number)
{
    game_clear_screen(number);
    if (hd_on && (number == 0 || number == 1))
        black(number ? &work : &hd_shown);
}

/* the arrows of the lists */
void draw_shaded_block(unsigned char *src, unsigned char shade, short row, short column, short invert)
{
    game_draw_shaded_block(src, shade, row, column, invert);
    if (hd_on)
        note_all((struct hd_rect){column, row, column + SHADES_W, row + SHADES_H});
}

/* ------------------------------------------------------------ boxes and buttons */

void draw_box(int top, int left, int height, int width, unsigned char colour)
{
    struct hd_rect box = {left, top, left + width, top + height};

    game_draw_box(top, left, height, width, colour);
    if (!hd_on)
        return;
    ALSO_EXPLAINED(game_draw_box(top, left, height, width, colour));
    hd_forget(&work, box);
    hd_note_picture(&work, picture_buffer, NULL, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0,
                    (struct hd_rect){left + 4, top + 4, left + width - 4, top + height - 4});
    hd_note_frame(&work, box, colour);
}

void draw_button(short top, short left, short height, short width, unsigned char shade, char *text)
{
    if (hd_on) {
        struct hd_rect box = {left, top, left + width, top + height};

        settle(box);
        hd_forget(&work, box);
        hd_note_button(&work, box, shade);
        for (int y = 0; y < height; y++)
            for (int x = 0; x < width; x++) {
                int right = width - 1 - x, below = height - 1 - y, c = shade + 2, at = (top + y) * SCREEN_WIDTH + left + x;
                int ring = x < y ? x : y, other = right < below ? right : below;

                ring = ring < other ? ring : other;
                if (ring < 2)
                    c = y == ring && x < width - 1 - ring || x == ring && y > ring ? shade + ring : shade + 4 - ring;
                if (at >= 0 && at < SCREEN_PIXELS)
                    work.explained[at] = c;
            }
    }
    game_draw_button(top, left, height, width, shade, text);
}

/* a pressed button: the colours of an area are turned round */
static void turned(struct hd_surface *s, struct hd_rect a, int sum)
{
    unsigned char change[256];

    for (int c = 0; c < 256; c++)
        change[c] = sum - c;
    a = hd_cut(a, hd_whole);
    hd_change(s, a, change);
    for (int y = a.t; y < a.b; y++)
        for (int x = a.l; x < a.r; x++)
            s->explained[y * SCREEN_WIDTH + x] = change[s->explained[y * SCREEN_WIDTH + x]];
}

static void box_turned(struct hd_surface *s, int i)
{
    if (hd_on)
        turned(s, (struct hd_rect){button_boxes[i].left, button_boxes[i].top, button_boxes[i].right, button_boxes[i].bottom},
               2 * (button_boxes[i].shade & 255) + 4);
}

void invert_button_box(short entry)     /* in the video memory */
{
    game_invert_button_box(entry);
    box_turned(&hd_shown, entry);
}

void reverse_box_pixels(short index)
{
    game_reverse_box_pixels(index);
    box_turned(&work, index);
}

/* the buttons of the side panel are turned round without a call */
static void look_for_turned(struct hd_rect a)
{
    for (int y = a.t; y < a.b; y++)
        for (int x = a.l; x < a.r; x++) {
            int at = y * SCREEN_WIDTH + x;

            if (shadow_screen[at] != (unsigned char)(PANEL_KEY - work.explained[at]))
                return;
        }
    turned(&work, a, PANEL_KEY);
}

void draw_stats_panel(void)
{
    game_draw_stats_panel();
    for (int i = 0; hd_on && i < 6; i++)
        look_for_turned(time_buttons[i]);
}

/* the chosen line of a list */
void darken_rect(short row, short height, short top, short x, short width)
{
    int first = row * height + top;
    unsigned char change[256];

    if (hd_on)
        settle((struct hd_rect){x, first, x + width, first + height});
    game_darken_rect(row, height, top, x, width);
    if (!hd_on)
        return;
    ALSO_EXPLAINED(game_darken_rect(row, height, top, x, width));
    for (int c = 0; c < 256; c++)
        change[c] = c < 0xe0 || c > 0xef ? c : c - 10 < 0xe0 ? 0xe0 : c - 10;
    hd_change(&work, (struct hd_rect){x, first, x + width, first + height}, change);
}

/* ------------------------------------------------------------ the globe */

void refresh_globe_layers(void)
{
    if (hd_on) {
        if (!hd_exact)
            hd_note_globe(&work);
        globe_is_drawn = 1;
    }
    game_refresh_globe_layers();
    globe_is_drawn = 0;
    if (hd_on && hd_exact)
        note_rest(globe_view, 0);
    if (hd_on)
        explained(globe_view);
}

void draw_cities(void)
{
    if (hd_on && !hd_exact)
        hd_note_cities(&work);
    game_draw_cities();
}

void draw_slot_markers(void)
{
    int offset = colour_offset;

    game_draw_slot_markers();
    if (!hd_on)
        return;
    if (hd_exact)
        note_rest(globe_view, 0);
    else
        hd_note_markers(&work, offset);
    explained(globe_view);
}

/* ------------------------------------------------------------ graphs */

static struct { short x0, y0, x1, y1; } graph_line[17 * MONTHS];
static int graph_lines, in_graph;

void line_setup(short x0, short y0, short x1, short y1)
{
    if (in_graph && graph_lines < 17 * MONTHS) {
        if (!graph_lines)
            settle(hd_whole);           /* the grid */
        graph_line[graph_lines].x0 = x0, graph_line[graph_lines].y0 = y0;
        graph_line[graph_lines].x1 = x1, graph_line[graph_lines++].y1 = y1;
    }
    game_line_setup(x0, y0, x1, y1);
}

void draw_graph(int step, unsigned short columns, unsigned short rows, unsigned short width, unsigned short height, short left,
                short bottom, short page)
{
    static const struct hd_rect inside = {125, 49, 316, 176};   /* as the routine cuts its lines */
    const unsigned char *on = page == 6 ? toggles_page_6 : page == 1 || page == 3 ? toggles_pages_1_3 : toggles_pages_2_4_5;
    int entries = page == 6 ? 5 : page == 1 || page == 3 ? 16 : 17, line = 0;

    graph_lines = 0;
    in_graph = hd_on && !hd_exact;
    game_draw_graph(step, columns, rows, width, height, left, bottom, page);
    if (!in_graph)
        return;
    in_graph = 0;
    for (int i = 0; i < entries; i++)
        for (int k = 0; on[i] && k < columns - 1 && line < graph_lines; k++, line++)
            hd_note_line(&work, graph_line[line].x0, graph_line[line].y0, graph_line[line].x1, graph_line[line].y1, 1.2,
                         8 + 8 * (i + 1), inside);
    if (graph_lines)
        explained(inside);
}

/* ------------------------------------------------------------ the interception */

/* The waves in the round glass: rings around a point, two pixels for each of the 16 colours that run, in a wedge. The numbers
   are measured in the picture (all of its pixels agree). */
#define RING_X          41.5
#define RING_Y          82.6
#define RING_FIRST      67.7            /* radius where the first colour begins */
#define RUNNING         0x70
#define RUNNING_COUNT   16
#define WEDGE_L         3
#define WEDGE_R         80
#define WEDGE_T         3
#define WEDGE_B         76
#define CORNER          12              /* the button that makes the window small lies over it */
#define WEDGE_SIDE      41.5            /* half its width at the top of the window */
#define JUMP            90              /* between two colours, all channels: here the wave begins anew */

static double wave_at(double x, double y) { return (RING_FIRST - hypot(x - RING_X, y - RING_Y)) / 2; }

static void waves_draw(const struct hd_item *item, const struct hd_target *t)
{
    double sx = (double)SCREEN_WIDTH / t->w, sy = (double)SCREEN_HEIGHT / t->h, pixel = (sx + sy) / 2;

    for (int yy = t->row[t->clip.t]; yy < t->row[t->clip.b]; yy++)
        for (int xx = t->column[t->clip.l]; xx < t->column[t->clip.r]; xx++) {
            double x = (xx + 0.5) * sx - item->x + WEDGE_L, y = (yy + 0.5) * sy - item->y + WEDGE_T;
            double in = (WEDGE_SIDE - y / 2 - fabs(x - RING_X)) * 0.894 / pixel + 0.5, wave, part;
            uint32_t *to = &t->pixels[yy * t->w + xx], a, b;
            int c, far = 0;

            if (in <= 0 || x < CORNER && y < CORNER)
                continue;
            wave = wave_at(x, y) - 0.5 + RUNNING_COUNT;
            c = floor(wave);
            part = wave - c;
            a = t->colours[RUNNING + c % RUNNING_COUNT];
            b = t->colours[RUNNING + (c + 1) % RUNNING_COUNT];
            for (int k = 0; k < 24; k += 8)
                far += abs((int)(a >> k & 255) - (int)(b >> k & 255));
            if (far > JUMP) {                   /* a sharp edge */
                part = (part - 0.5) * 2 / pixel + 0.5;
                part = part < 0 ? 0 : part > 1 ? 1 : part;
            }
            *to = hd_mix(*to, hd_mix(a, b, part * 256), in < 1 ? in * 256 : 256);
        }
}

/* `cell` of hd_window_cell, where the window has its colours */
static void note_cell(struct hd_rect a, int cell, struct hd_rect part, unsigned char *is_known)
{
    static unsigned char pixels[LINK_W * LINK_H], mask[LINK_W * LINK_H];
    int rows = hd_window_cell(interwin_data, cell, pixels, mask), top = cell >= 3 && cell <= 10 ? 15 : 0;

    for (int y = part.t; y < part.b; y++)
        for (int x = part.l; x < part.r; x++)
            if (mask[(y - top) * LINK_W + x] && pixels[(y - top) * LINK_W + x] != shadow_screen[(a.t + y) * SCREEN_WIDTH + a.l + x])
                return;
    for (int y = part.t; is_known && y < part.b; y++)
        for (int x = part.l; x < part.r; x++)
            is_known[y * LINK_W + x] |= mask[(y - top) * LINK_W + x];
    hd_note_picture(&work, pixels, cell < 11 ? NULL : mask, LINK_W, rows, a.l, a.t + top,
                    (struct hd_rect){a.l + part.l, a.t + part.t, a.l + part.r, a.t + part.b});
}

/* the window before words and small pictures come into it */
static void note_window(struct hd_rect a)
{
    static unsigned char pixels[LINK_W * LINK_H], mask[LINK_W * LINK_H];
    const unsigned char *data = interwin_data;
    struct hd_sprite *waves;
    int is_plan = 1, any = 0;

    note_all(a);
    if (hd_exact || a.r - a.l != LINK_W || a.b - a.t != LINK_H)
        return;
    for (int y = 0; y < 15; y++)
        is_plan &= !memcmp(shadow_screen + (a.t + y) * SCREEN_WIDTH + a.l, data + (LINK_H + y) * LINK_W, LINK_W);
    if (is_plan) {                              /* a UFO on squared paper */
        for (int cell = 3; cell <= 10; cell++)
            note_cell(a, cell, (struct hd_rect){0, 15, LINK_W, 15 + 52}, NULL);
        return;
    }
    memset(mask, 0, sizeof mask);
    for (int i = -1; i < LINK_ZONES; i++) {     /* everything but the buttons; the buttons */
        struct hd_rect part = {0, 0, LINK_W, LINK_H};

        if (i >= 0)
            part = (struct hd_rect){link_hit_zones[i].column_from, link_hit_zones[i].line_from, link_hit_zones[i].column_to, link_hit_zones[i].line_to};
        if (i < 0) {
            unsigned char cell[LINK_W * LINK_H], cell_mask[LINK_W * LINK_H];

            hd_window_cell(data, 11, cell, cell_mask);
            hd_note_picture(&work, cell, cell_mask, LINK_W, LINK_H, a.l, a.t, a);
            for (int k = 0; k < LINK_W * LINK_H; k++)
                mask[k] = cell_mask[k] && cell[k] == shadow_screen[(a.t + k / LINK_W) * SCREEN_WIDTH + a.l + k % LINK_W];
        } else {
            note_cell(a, 12, part, mask);
        }
    }
    waves = hd_drawn_sprite(hd_key(WAVES_KIND, "", 1), WEDGE_R - WEDGE_L, WEDGE_B - WEDGE_T);
    waves->draw = waves_draw;
    hd_note_drawn(&work, waves, a.l + WEDGE_L, a.t + WEDGE_T, hd_whole, 0);
    for (int y = 0; y < LINK_H; y++)
        for (int x = 0; x < LINK_W; x++) {
            int i = y * LINK_W + x, c = shadow_screen[(a.t + y) * SCREEN_WIDTH + a.l + x];

            if (y < WEDGE_B && x < WEDGE_R && data[i] >= RUNNING && data[i] < RUNNING + RUNNING_COUNT)
                mask[i] = c == data[i];
            mask[i] = !mask[i];
            pixels[i] = mask[i] ? c : 0;
            any |= mask[i];
        }
    if (any)
        hd_note_passing(&work, 1, pixels, mask, LINK_W, LINK_H, a.l, a.t, hd_whole);
}

void draw_link_window(void *link, short window)
{
    int l = link_window_pos[link_count][window].left, t = link_window_pos[link_count][window].top;
    struct hd_rect all = hd_cut((struct hd_rect){l, t, l + LINK_W, t + LINK_H}, hd_whole);

    if (hd_on)
        link_window = all;
    game_draw_link_window(link, window);
    if (!hd_on)
        return;
    settle(all);
    link_window = (struct hd_rect){0, 0, 0, 0};
}

/* ------------------------------------------------------------ copies */

/* called by copy_screen of ../crt.c when the game has copied */
void hd_copied(int from, int to)
{
    if (!hd_on || from == to || from < 0 || from > 1 || to < 0 || to > 1)
        return;
    if (from == 0) {
        hd_copy_surface(&work, &hd_shown);
        return;
    }
    for (int i = 0; i < PANEL_BUTTONS; i++)
        look_for_turned((struct hd_rect){PANEL_X, 12 * i, SCREEN_WIDTH, 12 * i + 11});
    if (work.count > TOO_MANY)
        black(&work);
    hd_copy_surface(&hd_shown, &work);
}

void show_rectangle(int left, int top, int right, int bottom)
{
    game_show_rectangle(left, top, right, bottom);
    if (hd_on)
        hd_copy_notes(&hd_shown, &work, (struct hd_rect){left, top, right + 1, bottom + 1});
}

/* ------------------------------------------------------------ the pointer */

/* its picture; NULL: it is not in the video memory */
static const unsigned char *pointer_picture(int *width, int *height)
{
    const unsigned char *p = mouse.sprite;

    if (cursor_save.drawn != POINTER_SAVED || mouse.screen != 0 || !p)
        return NULL;
    *width = p[0] << 8 | p[1];
    *height = p[2] << 8 | p[3];
    if (*width * *height <= 0 || *width * *height > POINTER_MOST || cursor_save.x < 0 || cursor_save.y < 0
        || cursor_save.x + cursor_save.width > SCREEN_WIDTH || cursor_save.y + cursor_save.height > SCREEN_HEIGHT)
        return NULL;
    return p + POINTER_HEADER;
}

/* all of it, also where it has by chance the colour of the screen; only when hd_take_pointer is not used */
void hd_mark_pointer(unsigned char *unexplained)
{
    int width, height, left, top;
    const unsigned char *p = pointer_picture(&width, &height);

    if (!p)
        return;
    left = cursor_save.x ? 0 : width - cursor_save.width;       /* columns cut off by the edge of the screen */
    top = cursor_save.y ? 0 : height - cursor_save.height;
    for (int y = 0; y < cursor_save.height && left >= 0 && top >= 0; y++)
        for (int x = 0; x < cursor_save.width; x++) {
            int c = p[(y + top) * width + x + left], at = (cursor_save.y + y) * SCREEN_WIDTH + cursor_save.x + x;

            if (c && VGA[at] == c)
                unexplained[at] = 1;
        }
}

int hd_take_pointer(unsigned char *picture, struct hd_pointer *out)
{
    static struct hd_surface nowhere;
    static unsigned char mask[POINTER_MOST];
    int width, height;
    const unsigned char *p = pointer_picture(&width, &height);

    if (!p)
        return 0;
    for (int y = 0; y < cursor_save.height; y++)
        memcpy(picture + (cursor_save.y + y) * SCREEN_WIDTH + cursor_save.x, cursor_save.pixels + y * cursor_save.width,
               cursor_save.width);
    for (int i = 0; i < width * height; i++)
        mask[i] = p[i] != 0;
    nowhere.count = 0;
    hd_note_picture(&nowhere, p, mask, width, height, 0, 0, hd_whole);
    if (!nowhere.count)
        return 0;
    *out = (struct hd_pointer){nowhere.items[0].sprite, mouse.x, mouse.y, -mouse.hotspot_x, -mouse.hotspot_y};
    return 1;
}
