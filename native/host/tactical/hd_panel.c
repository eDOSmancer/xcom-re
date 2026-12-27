/*
 * The panel below the map, its bars and numbers, the menus and the other
 * screens of the battle, noted for the high-resolution view as in hd_hooks.c.
 * Whole screens and boxes have masters where there is one. Bars, frames and
 * letters are drawn anew for the size of the window from what the game asked
 * for, in the colours and places of the game.
 */
#include <stdlib.h>
#include <string.h>
#include "hooks.h"
#include "../hd_shapes.h"
#include "../hd_text.h"
#pragma pack(push, 1)
#include "../../../tactical/include/types.h"
#pragma pack(pop)

#define RINGS           8               /* of the frames of menus and messages */
#define MOST_RINGS      10
#define FILL_KIND       0x66696c6c      /* start of the keys */
#define RINGS_KIND      0x72696e67
#define BOX_FRAME       5               /* draw_box */
#define DIGIT_W         3               /* the small numbers of the panel */
#define DIGIT_H         5
#define DIGIT_STEP      4
#define SMALL_W         8               /* letters */
#define SMALL_H         9
#define LARGE           16
#define LETTER_STEP     3               /* a value v of a letter is the colour `colour` + 3 v */
#define LETTER_VALUES   6
#define LEVEL_BASE      9               /* mirrored colours: 2 * colour + 9 - old */
#define BARS            4
#define BAR_LONGEST     101

extern unsigned char *load_buffer, frame_styles[][9], ring_shades[8], small_digit_font[], *detblob_tiles, *spicon_bitmaps,
                     *medibits;
extern void *unibord_pck;
extern unsigned long status_band_pattern[];
extern short pattern_step, number_box_count, box_fill_colour, reserve_mode, shade_phase, overlay_head, overlay_count, show_unit_marks;
extern struct screen_rect click_boxes[];
extern struct overlay_entry overlay_ring[];
extern struct battle_unit *current_unit;

const char *const hd_screens[] = {"UFOGRAPH/ICONS.PCK", "UFOGRAPH/TAC00.SCR", "UFOGRAPH/TAC01.SCR", "UFOGRAPH/SCANBORD.PCK",
                                   "UFOGRAPH/MEDIBORD.PCK", "UFOGRAPH/DETBORD.PCK", NULL};

/* ------------------------------------------------------------ areas of one colour, frames of rings */

static void draw_fill(const struct hd_item *item, const struct hd_target *t)
{
    for (int y = t->row[t->clip.t]; y < t->row[t->clip.b]; y++)
        for (int x = t->column[t->clip.l]; x < t->column[t->clip.r]; x++)
            t->pixels[y * t->w + x] = t->colours[item->shade];
}

void hd_fill(struct hd_surface *s, struct hd_rect a, int colour)
{
    struct hd_sprite *sprite;

    a = hd_cut(a, hd_whole);
    if (hd_is_empty(a))
        return;
    sprite = hd_drawn_sprite(hd_key(FILL_KIND, (short[]){a.r - a.l, a.b - a.t}, 4), a.r - a.l, a.b - a.t);
    sprite->draw = draw_fill;
    hd_note_drawn(s, sprite, a.l, a.t, hd_whole, colour);
}

struct rings { unsigned char count, colour[MOST_RINGS]; };      /* from outside; the last one is the inside */

static void draw_rings(const struct hd_item *item, const struct hd_target *t)
{
    const struct rings *r = item->sprite->data;
    double sx = (double)SCREEN_WIDTH / t->w, sy = (double)SCREEN_HEIGHT / t->h;
    int w = item->sprite->w, h = item->sprite->h;

    for (int yy = t->row[t->clip.t]; yy < t->row[t->clip.b]; yy++) {
        double y = (yy + 0.5) * sy - item->y, by = y < h - y ? y : h - y;

        for (int xx = t->column[t->clip.l]; xx < t->column[t->clip.r]; xx++) {
            double x = (xx + 0.5) * sx - item->x, bx = x < w - x ? x : w - x, d = (bx < by ? bx : by) - 0.5;
            int ring = d <= 0 ? 0 : d >= r->count - 1 ? r->count - 1 : (int)d, next = ring + 1 < r->count ? ring + 1 : ring;

            t->pixels[yy * t->w + xx] = hd_mix(t->colours[r->colour[ring]], t->colours[r->colour[next]],
                                               d <= 0 || next == ring ? 0 : (d - ring) * 256);
        }
    }
}

/* the squares as they are on the screen now: for the tests, and for what is made of upright lines */
static void note_as_it_is(struct hd_rect a)
{
    static unsigned char pixels[SCREEN_PIXELS];
    int w;

    a = hd_cut(a, hd_whole);
    w = a.r - a.l;
    if (hd_is_empty(a))
        return;
    for (int y = a.t; y < a.b; y++)
        memcpy(pixels + (y - a.t) * w, screen + y * SCREEN_WIDTH + a.l, w);
    hd_note_passing(&hd_work, 0, pixels, NULL, w, a.b - a.t, a.l, a.t, hd_whole);
}

static void note_rings(struct hd_rect a, const unsigned char *colours, int count, int inside)
{
    struct rings r = {.count = count + 1};
    struct hd_sprite *sprite;

    hd_cover(a);
    if (hd_exact) {
        note_as_it_is(a);
        return;
    }
    memcpy(r.colour, colours, count);
    r.colour[count] = inside;
    sprite = hd_drawn_sprite(hd_key(hd_key(RINGS_KIND, (short[]){a.r - a.l, a.b - a.t}, 4), &r, sizeof r), a.r - a.l, a.b - a.t);
    if (!sprite->draw) {
        sprite->data = malloc(sizeof r);
        memcpy(sprite->data, &r, sizeof r);
        sprite->draw = draw_rings;
    }
    hd_note_drawn(&hd_work, sprite, a.l, a.t, hd_whole, 0);
}

void game_draw_nested_frame(short y, short x, short height, short width, unsigned char style);
void draw_nested_frame(short y, short x, short height, short width, unsigned char style)
{
    game_draw_nested_frame(y, x, height, width, style);
    if (!hd_on)
        return;
    if (y + height >= SCREEN_HEIGHT)
        height = SCREEN_HEIGHT - 1 - y;
    if (x + width >= SCREEN_WIDTH)
        width = SCREEN_WIDTH - 1 - x;
    note_rings((struct hd_rect){x, y, x + width + 1, y + height + 1}, frame_styles[style], RINGS, frame_styles[style][RINGS]);
}

/* a line of the menu of actions */
void game_draw_ring_panel(unsigned char page, unsigned char fill);
void draw_ring_panel(unsigned char page, unsigned char fill)
{
    enum { LEFT = 24, TOP = 160, HEIGHT = 40, WIDTH = 272 };

    game_draw_ring_panel(page, fill);
    if (hd_on)
        note_rings((struct hd_rect){LEFT, TOP - page * HEIGHT, LEFT + WIDTH, TOP - page * HEIGHT + HEIGHT}, ring_shades, RINGS, fill);
}

/* ------------------------------------------------------------ whole screens, boxes with the picture of the messages */

void game_draw_box(int top, int left, int height, int width, unsigned char colour);
void draw_box(int top, int left, int height, int width, unsigned char colour)
{
    struct hd_rect a = {left, top, left + width, top + height};
    struct hd_rect inside = {a.l + BOX_FRAME, a.t + BOX_FRAME, a.r - BOX_FRAME, a.b - BOX_FRAME};

    game_draw_box(top, left, height, width, colour);
    if (!hd_on)
        return;
    hd_cover(a);
    if (hd_exact) {
        note_as_it_is(a);
        return;
    }
    hd_note(&hd_work, hd_find_pixels(load_buffer, NULL, SCREEN_WIDTH, SCREEN_HEIGHT), 0, 0, inside, 0);
    hd_note_frame(&hd_work, a, colour);
}

void game_unpack_picture(void *packed, void *target);
void unpack_picture(void *packed, void *target)
{
    static unsigned char pixels[SCREEN_PIXELS + 0x20000], drawn[SCREEN_PIXELS + 0x20000], mask[SCREEN_PIXELS];
    struct hd_sprite *sprite;
    struct hd_rect lines = {0, SCREEN_HEIGHT, SCREEN_WIDTH, 0};

    game_unpack_picture(packed, target);
    if (!hd_on || target != screen)
        return;
    game_unpack_picture(packed, hd_work.explained);
    memset(pixels, 0, SCREEN_PIXELS);           /* on black and on white: what differs is transparent */
    memset(drawn, 0xff, SCREEN_PIXELS);
    game_unpack_picture(packed, pixels);
    game_unpack_picture(packed, drawn);
    for (int i = 0; i < SCREEN_PIXELS; i++) {
        mask[i] = pixels[i] == drawn[i];
        if (mask[i])
            lines.t = lines.t < i / SCREEN_WIDTH ? lines.t : i / SCREEN_WIDTH, lines.b = i / SCREEN_WIDTH + 1;
    }
    sprite = hd_find_pixels(pixels, mask, SCREEN_WIDTH, SCREEN_HEIGHT);
    hd_is_drawn(lines);
    if (sprite->master || hd_exact)
        hd_note_solid(&hd_work, sprite, 0, 0, lines);
    else if (hd_forget_under(&hd_work, sprite, 0, 0, lines), packed == unibord_pck)
        hd_note_squares(&hd_work, pixels, mask, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, lines);
    else
        hd_note_picture(&hd_work, pixels, mask, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, lines);
}

/* ------------------------------------------------------------ letters and numbers */

/* values 1 to 5 of a letter are colours: what the game makes of them goes into the change of the item */
static void note_letter(const unsigned char *glyph, int w, int h, const unsigned char *target, int step, int colour)
{
    int at = target - screen, n = hd_work.count;
    unsigned char change[256];

    hd_is_drawn((struct hd_rect){at % SCREEN_WIDTH, at / SCREEN_WIDTH, at % SCREEN_WIDTH + w, at / SCREEN_WIDTH + h});
    for (int v = 0; v < 256; v++)
        change[v] = v < LETTER_VALUES ? step * v + colour : v;
    hd_note_glyph(&hd_work, glyph, w, h, at % SCREEN_WIDTH, at / SCREEN_WIDTH, hd_whole, 0);
    if (hd_work.count > n)
        hd_work.items[n].change = hd_change_number(change);
}

#define LETTER(name, w, h) \
    void game_##name(void *glyph, void *target, int colour); \
    void name(void *glyph, void *target, int colour) \
    { \
        game_##name(glyph, target, colour); \
        if (!hd_on || !hd_is_on_screen(target)) \
            return; \
        game_##name(glyph, hd_work.explained + ((unsigned char *)target - screen), colour); \
        note_letter(glyph, w, h, target, LETTER_STEP, colour); \
    }

LETTER(draw_small_glyph, SMALL_W, SMALL_H)
LETTER(draw_large_glyph, LARGE, LARGE)

void game_draw_small_number(short value, unsigned char colour, unsigned char *target);
void draw_small_number(short value, unsigned char colour, unsigned char *target)
{
    int is_begun = 0;

    game_draw_small_number(value, colour, target);
    if (!hd_on || !hd_is_on_screen(target))
        return;
    game_draw_small_number(value, colour, hd_work.explained + (target - screen));
    for (int unit = 100; unit; unit /= 10) {
        int digit = value / unit % 10;
        unsigned char ink[DIGIT_W * DIGIT_H];

        is_begun |= digit || unit == 1;
        if (!is_begun)
            continue;
        for (int i = 0; i < DIGIT_W * DIGIT_H; i++)
            ink[i] = small_digit_font[digit * DIGIT_W * DIGIT_H + i] != 0;
        note_letter(ink, DIGIT_W, DIGIT_H, target, 0, colour);
        target += DIGIT_STEP;
    }
}

/* ------------------------------------------------------------ the panel */

/* notes made after others go below these: the numbers of a box are written by the routine that draws the box */
static void put_below(int first, int from)
{
    int n = hd_work.count - from;
    struct hd_item *moved = malloc(n * sizeof *moved + 1);

    memcpy(moved, hd_work.items + from, n * sizeof *moved);
    memmove(hd_work.items + first + n, hd_work.items + first, (from - first) * sizeof *moved);
    memcpy(hd_work.items + first, moved, n * sizeof *moved);
    free(moved);
}

void game_unpack_rle_rows(unsigned char *target, signed char *packed, short width);
void unpack_rle_rows(unsigned char *target, signed char *packed, short width)      /* the badge of the rank */
{
    int at = target - screen;

    game_unpack_rle_rows(target, packed, width);
    if (!hd_on || !hd_is_on_screen(target))
        return;
    game_unpack_rle_rows(hd_work.explained + at, packed, width);
    hd_note_loose(&hd_work, hd_find_sprite((unsigned char *)packed, width), at % SCREEN_WIDTH, at / SCREEN_WIDTH, hd_whole);
    hd_is_drawn(hd_whole);
}

/* bars of three lines: a frame as long as the highest value, in it the value, and over that the stunned part */
void game_draw_unit_bars(void);
void draw_unit_bars(void)
{
    enum { START = 0xe7ea, STEP = 0x500 };
    const struct battle_unit *u = current_unit;
    const unsigned char most[BARS] = {u->max_time_units, u->max_energy, u->max_health, 100};
    const unsigned char value[BARS] = {u->time_units, u->energy, u->health, u->morale};
    static const unsigned char frame[BARS] = {0x47, 0x15, 0x25, 0xc5}, colour[BARS] = {0x40, 0x10, 0x20, 0xc0};

    game_draw_unit_bars();
    if (!hd_on)
        return;
    for (int i = 0; i < BARS; i++) {
        int at = START + i * STEP, x = at % SCREEN_WIDTH, y = at / SCREEN_WIDTH;
        int length = most[i] < BAR_LONGEST ? most[i] : BAR_LONGEST, filled = value[i] < BAR_LONGEST ? value[i] : BAR_LONGEST;
        int stunned = i != 2 ? 0 : u->stun < u->health ? u->stun : u->health;
        struct hd_rect a = {x, y, x + BAR_LONGEST + 1, y + 3};

        for (int k = a.t; k < a.b; k++)
            memcpy(hd_work.explained + k * SCREEN_WIDTH + a.l, screen + k * SCREEN_WIDTH + a.l, a.r - a.l);
        hd_fill(&hd_work, (struct hd_rect){x, y, x + length, y + 1}, frame[i]);
        hd_fill(&hd_work, (struct hd_rect){x, y + 2, x + length, y + 3}, frame[i]);
        if (length < BAR_LONGEST)
            hd_fill(&hd_work, (struct hd_rect){x + length, y, x + length + 1, y + 3}, frame[i]);
        hd_fill(&hd_work, (struct hd_rect){x, y + 1, x + filled, y + 2}, colour[i]);
        hd_fill(&hd_work, (struct hd_rect){x, y + 1, x + (stunned < BAR_LONGEST ? stunned : BAR_LONGEST), y + 2}, 4);
        hd_is_drawn(a);
    }
}

/* the red boxes with the numbers of the aliens in sight */
void game_draw_number_boxes(void);
void draw_number_boxes(void)
{
    enum { LEFT = 300, TOP = 128, STEP = 12, W = 15, H = 11, BORDER = 15 };
    int first = hd_work.count, from;

    game_draw_number_boxes();
    if (!hd_on)
        return;
    from = hd_work.count;
    for (int i = 0; i < number_box_count; i++) {
        struct hd_rect a = {LEFT, TOP - i * STEP, LEFT + W, TOP - i * STEP + H};

        hd_fill(&hd_work, a, BORDER);
        hd_fill(&hd_work, (struct hd_rect){a.l + 1, a.t + 1, a.r - 1, a.b - 1}, box_fill_colour);
        hd_explain(a);
    }
    put_below(first, from);
}

void game_draw_status_band(void);
void draw_status_band(void)
{
    enum { AT = 0xdc30, W = 224, H = 24 };
    struct hd_rect a = {AT % SCREEN_WIDTH, AT / SCREEN_WIDTH, AT % SCREEN_WIDTH + W, AT / SCREEN_WIDTH + H};
    unsigned char pattern[W * H], colour[4];
    int first, from;

    if (hd_on)
        hd_forget(&hd_work, a);
    first = hd_work.count;
    memcpy(colour, &status_band_pattern[pattern_step], sizeof colour);
    game_draw_status_band();
    if (!hd_on)
        return;
    from = hd_work.count;
    for (int i = 0; i < W * H; i++)
        pattern[i] = colour[i % 4];
    hd_note_passing(&hd_work, 0, pattern, NULL, W, H, a.l, a.t, hd_whole);
    hd_explain(a);
    put_below(first, from);
}

/* ------------------------------------------------------------ mirrored colours: a button that is pressed or chosen */

static void mirror(struct hd_surface *s, struct hd_rect a, int level)
{
    unsigned char change[256];

    a = hd_cut(a, hd_whole);
    for (int c = 0; c < 256; c++)
        change[c] = level - c;
    hd_change(s, a, change);
    for (int y = a.t; y < a.b; y++)
        for (int x = a.l; x < a.r; x++)
            s->explained[y * SCREEN_WIDTH + x] = change[s->explained[y * SCREEN_WIDTH + x]];
}

static void mirror_box(struct hd_surface *s, int number)
{
    const struct screen_rect *box = &click_boxes[number];

    mirror(s, (struct hd_rect){box->left, box->top, box->right, box->bottom}, (unsigned char)box->shade * 2 + LEVEL_BASE);
}

void game_shade_buffer_rect(short index);
void shade_buffer_rect(short index)
{
    game_shade_buffer_rect(index);
    if (hd_on)
        mirror_box(&hd_work, index);
}

void game_shade_screen_rect(short index);
void shade_screen_rect(short index)
{
    game_shade_screen_rect(index);
    if (hd_on)
        mirror_box(&hd_shown, index);
}

/* the chosen one of the four buttons that keep time units back */
void game_darken_mode_block(void);
void darken_mode_block(void)
{
    enum { W = 28, H = 11 };
    int at = reserve_mode == 0 ? 0xdd71 : reserve_mode == 1 ? 0xdd8e : reserve_mode == 2 ? 0xec8e : 0xec71;
    int x = at % SCREEN_WIDTH, y = at / SCREEN_WIDTH;

    game_darken_mode_block();
    if (hd_on)
        mirror(&hd_work, (struct hd_rect){x, y, x + W, y + H}, 2 * (reserve_mode == 0 ? 0x43 : 0x22) + 6);
}

/* ------------------------------------------------------------ buttons with a text */

static void note_button(struct hd_rect a, int colour)
{
    unsigned char change[256];
    int n;

    hd_cover(a);
    n = hd_work.count;
    hd_note_button(&hd_work, a, colour);
    for (int c = 0; c < 256; c++)           /* the battle goes in steps of 2 where the world map goes in steps of 1 */
        change[c] = colour + 2 * (c - colour);
    if (hd_work.count > n)
        hd_work.items[n].change = hd_change_number(change);
}

void game_draw_button(short top, short left, short height, short width, unsigned char shade, char *text);
void draw_button(short top, short left, short height, short width, unsigned char shade, char *text)
{
    struct hd_rect a = {left, top, left + width, top + height};

    if (hd_on)
        note_button(a, shade);          /* first, the text goes over it */
    game_draw_button(top, left, height, width, shade, text);
    if (hd_on)
        hd_explain(a);
}

void game_draw_option_box(short *data, short y, short x, short colour);
void draw_option_box(short *data, short y, short x, short colour)
{
    int count = data[0], chosen = data[1];
    struct hd_rect marked = {0, 0, 0, 0}, a;

    for (int i = 0; i < count && hd_on; i++) {
        const short *p = data + 2 + 4 * i;

        a = (struct hd_rect){p[2] + x, p[0] + y, p[2] + x + p[3], p[0] + y + p[1]};
        note_button(a, colour);
        if (i == chosen)
            marked = a;
    }
    game_draw_option_box(data, y, x, colour);
    if (!hd_on)
        return;
    if (!hd_is_empty(marked))
        mirror(&hd_work, marked, 2 * colour + LEVEL_BASE);
    for (int i = 0; i < count; i++) {
        const short *p = data + 2 + 4 * i;

        hd_explain((struct hd_rect){p[2] + x, p[0] + y, p[2] + x + p[3], p[0] + y + p[1]});
    }
}

/* ------------------------------------------------------------ the page of a unit, the devices */

/* its bars are upright lines all over the lined background: squares are what they are */
void game_draw_stat_page(struct entry14 *entry);
void draw_stat_page(struct entry14 *entry)
{
    enum { LEFT = 170, TOP = 31, BOTTOM = 199 };
    struct hd_rect bars = {LEFT, TOP, SCREEN_WIDTH, BOTTOM};

    game_draw_stat_page(entry);
    if (!hd_on)
        return;
    hd_cover(bars);
    note_as_it_is(bars);
}

/* small pictures whose colour 0 is transparent */
static void note_cell(unsigned char *target, const unsigned char *pixels, int w, int h)
{
    unsigned char mask[64 * 64];
    int at = target - screen;

    if (!hd_on || !hd_is_on_screen(target))
        return;
    for (int i = 0; i < w * h; i++)
        mask[i] = pixels[i] != 0;
    for (int i = 0; i < w * h; i++)
        if (mask[i] && at + i / w * SCREEN_WIDTH + i % w < SCREEN_PIXELS)
            hd_work.explained[at + i / w * SCREEN_WIDTH + i % w] = pixels[i];
    hd_note_loose(&hd_work, hd_find_pixels(pixels, mask, w, h), at % SCREEN_WIDTH, at / SCREEN_WIDTH, hd_whole);
    hd_is_drawn(hd_whole);
}

void game_copy_tile_transparent(char *target, unsigned char index);
void copy_tile_transparent(char *target, unsigned char index)          /* launch, psi */
{
    enum { W = 32, H = 24 };

    game_copy_tile_transparent(target, index);
    note_cell((unsigned char *)target, spicon_bitmaps + index * W * H, W, H);
}

void game_draw_tile_masked(char *target, short tile);
void draw_tile_masked(char *target, short tile)                         /* motion scanner */
{
    enum { SIZE = 16 };

    game_draw_tile_masked(target, tile);
    note_cell((unsigned char *)target, detblob_tiles + tile * SIZE * SIZE, SIZE, SIZE);
}

void game_copy_grid_to_screen(unsigned char map, unsigned char shade);
void copy_grid_to_screen(unsigned char map, unsigned char shade)        /* medi-kit: a part of the body, red when it is wounded */
{
    enum { W = 52, H = 58, AT = 0x4a1f, WOUNDED = 0x20 };
    unsigned char pixels[W * H];

    game_copy_grid_to_screen(map, shade);
    for (int i = 0; i < W * H; i++) {
        pixels[i] = medibits[map * W * H + i];
        if (pixels[i] && shade)
            pixels[i] = (pixels[i] & 0xf) + WOUNDED + shade_phase;
    }
    note_cell(screen + AT, pixels, W, H);
}

/* ------------------------------------------------------------ shots: 3 x 3 pixels and their shadow, many a unit */

void game_draw_unit_marks(short row, short col, short key3, short key4, short key5, short key6);
void draw_unit_marks(short row, short col, short key3, short key4, short key5, short key6)
{
    enum { UNSET = 0xfe, LEFT_OUT = 0xfd };
    static unsigned char probe[2][SCREEN_PIXELS];
    unsigned char *real = screen, *pixels, *mask;
    struct hd_rect a = {SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0};
    int is_here = 0, w;

    game_draw_unit_marks(row, col, key3, key4, key5, key6);
    if (!hd_on || show_unit_marks)              /* a thrown thing: drawn as a sprite */
        return;
    for (int i = 0; i < overlay_count && !is_here; i++) {
        const struct overlay_entry *e = &overlay_ring[i];

        is_here = e->key_00 == key6 && e->key_0c == key4 && e->key_0a == key3 && e->key_08 == key5;
    }
    if (!is_here)
        return;
    screen = hd_work.explained;
    game_draw_unit_marks(row, col, key3, key4, key5, key6);
    for (int turn = 0; turn < 2; turn++) {      /* on two grounds: what is the same on both was drawn */
        memset(probe[turn], turn ? LEFT_OUT : UNSET, SCREEN_PIXELS);
        screen = probe[turn];
        game_draw_unit_marks(row, col, key3, key4, key5, key6);
    }
    screen = real;
    for (int i = 0; i < SCREEN_PIXELS; i++)
        if (probe[0][i] == probe[1][i]) {
            int x = i % SCREEN_WIDTH, y = i / SCREEN_WIDTH;

            a.l = x < a.l ? x : a.l, a.r = x >= a.r ? x + 1 : a.r;
            a.t = y < a.t ? y : a.t, a.b = y >= a.b ? y + 1 : a.b;
        }
    if (hd_is_empty(a))
        return;
    w = a.r - a.l;
    pixels = malloc(2 * w * (a.b - a.t));
    mask = pixels + w * (a.b - a.t);
    for (int y = a.t; y < a.b; y++)
        for (int x = a.l; x < a.r; x++) {
            int i = y * SCREEN_WIDTH + x, to = (y - a.t) * w + x - a.l;

            mask[to] = probe[0][i] == probe[1][i];
            pixels[to] = mask[to] ? probe[0][i] : 0;
        }
    hd_note_passing(&hd_work, 1, pixels, mask, w, a.b - a.t, a.l, a.t, hd_whole);
    hd_is_drawn(a);
    free(pixels);
}
