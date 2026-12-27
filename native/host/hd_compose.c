/* The picture of the window, put together from the notes: see hd.h. No graphics card is needed. */
#include <SDL3/SDL.h>
#include <emmintrin.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "hd.h"

#define BLOCK_W         16              /* the picture is made again block by block, only where something changed */
#define BLOCK_H         8
#define ACROSS          (SCREEN_WIDTH / BLOCK_W)
#define DOWN            (SCREEN_HEIGHT / BLOCK_H)
#define BLOCKS          (ACROSS * DOWN)
#define EXACT_PHASES    10              /* so many places between two pixels are kept exactly, else eighths */
#define THREADS         6
#define CLOSED_IN       5               /* of 8 neighbours */

int hd_on, hd_exact;

struct hd_view {
    int w, h;
    uint32_t *pixels;
    uint64_t made_from[BLOCKS];
    int column[SCREEN_WIDTH + 1], row[SCREEN_HEIGHT + 1];       /* where each original pixel begins */
    struct hd_view *next;
    int asked;                          /* hd_want_screens done */
};

/* an item as it is drawn into the view of the moment */
struct placed { const struct hd_item *item; struct hd_image *image; int x, y, prepared; };

static struct hd_view *views;
static struct hd_view *view;            /* that is made now */
static struct placed *placed;
static int placed_room;
static int *lists, list_room, list_start[BLOCKS + 1];   /* the items of each block */
static unsigned char unexplained[SCREEN_PIXELS], picture[SCREEN_PIXELS];       /* picture: the video memory without the pointer */
static struct hd_pointer pointer;
static int is_pointer;
static uint32_t colours[256];
static unsigned char block_changed[BLOCKS];
static int all_items;                   /* test: also those without a master, where the enlarged picture would do */
static int spread = -1;

/* ------------------------------------------------------------ helpers that share the work */

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t start_work = PTHREAD_COND_INITIALIZER, work_done = PTHREAD_COND_INITIALIZER;
static void (*work)(int);
static int work_count, work_next, work_left, helpers;

static void take_work(void)
{
    while (work_next < work_count) {
        int i = work_next++;

        pthread_mutex_unlock(&lock);
        work(i);
        pthread_mutex_lock(&lock);
        if (--work_left == 0)
            pthread_cond_signal(&work_done);
    }
}

static void *helper(void *nothing)
{
    pthread_mutex_lock(&lock);
    for (;;) {
        take_work();
        pthread_cond_wait(&start_work, &lock);
    }
    return nothing;
}

static void parallel(void (*what)(int), int count)
{
    if (spread < 0) {
        const char *n = getenv("XCOM_HD_THREADS");

        spread = SDL_clamp(n ? atoi(n) : SDL_GetNumLogicalCPUCores() / 2, 1, 16);
        spread = n ? spread : SDL_min(spread, THREADS);
        for (; helpers < spread - 1; helpers++) {
            pthread_t t;

            if (pthread_create(&t, NULL, helper, NULL))
                break;
        }
    }
    if (count <= 0)
        return;
    pthread_mutex_lock(&lock);
    work = what;
    work_next = 0;
    work_count = work_left = count;
    if (count > 1)
        pthread_cond_broadcast(&start_work);
    take_work();
    while (work_left)
        pthread_cond_wait(&work_done, &lock);
    work_count = 0;
    pthread_mutex_unlock(&lock);
}

/* ------------------------------------------------------------ pixels */

static void fill_row(uint32_t *to, int n, uint32_t c)
{
    while (n-- > 0)
        *to++ = c;
}

/* colours with their alpha multiplied in, over what is there */
static void blend_row(uint32_t *to, const uint32_t *from, int n)
{
    const __m128i zero = _mm_setzero_si128(), half = _mm_set1_epi16(128), full = _mm_set1_epi32(255);

    for (; n >= 4; n -= 4, to += 4, from += 4) {
        __m128i s = _mm_loadu_si128((const __m128i *)from), alpha = _mm_srli_epi32(s, 24), d, low, high, a;

        if (_mm_movemask_epi8(_mm_cmpeq_epi32(alpha, full)) == 0xffff) {
            _mm_storeu_si128((__m128i *)to, s);
            continue;
        }
        if (_mm_movemask_epi8(_mm_cmpeq_epi32(alpha, zero)) == 0xffff)
            continue;
        d = _mm_loadu_si128((const __m128i *)to);
        a = _mm_sub_epi32(full, alpha);
        a = _mm_or_si128(a, _mm_slli_epi32(a, 16));
        low = _mm_add_epi16(_mm_mullo_epi16(_mm_unpacklo_epi8(d, zero), _mm_unpacklo_epi32(a, a)), half);
        high = _mm_add_epi16(_mm_mullo_epi16(_mm_unpackhi_epi8(d, zero), _mm_unpackhi_epi32(a, a)), half);
        low = _mm_srli_epi16(_mm_add_epi16(low, _mm_srli_epi16(low, 8)), 8);
        high = _mm_srli_epi16(_mm_add_epi16(high, _mm_srli_epi16(high, 8)), 8);
        _mm_storeu_si128((__m128i *)to, _mm_adds_epu8(s, _mm_packus_epi16(low, high)));
    }
    for (; n > 0; n--, to++, from++) {
        uint32_t s = *from, a = 255 - (s >> 24), out = 0;

        for (int k = 0; k < 24; k += 8) {
            uint32_t c = (*to >> k & 255) * a + 128;

            c = (c + (c >> 8) >> 8) + (s >> k & 255);
            out |= (c > 255 ? 255 : c) << k;
        }
        *to = out;
    }
}

/*
 * What the game does to colours by their numbers (mirror them, cut off the
 * lower half), done to the free colours of a master: each is moved as the
 * colours of the palette near it are, but only those that stay in their ramp.
 * Kept as a cube of SIDE points each way.
 */
#define SIDE            17
#define SHIFTS          8
#define NEAR_COLOUR     14.0
struct shift { int number; unsigned used; uint32_t colours[256]; float by[SIDE][SIDE][SIDE][3]; };

static struct shift shifts[SHIFTS];
static unsigned shift_use;

static struct shift *find_shift(int number)
{
    for (int i = 0; i < SHIFTS; i++)
        if (shifts[i].number == number && !memcmp(shifts[i].colours, colours, sizeof colours))
            return &shifts[i];
    return NULL;
}

static void shift_for(int number)
{
    const unsigned char *change = hd_change_table(number);
    struct shift *s = find_shift(number);

    if (!s) {
        s = shifts;
        for (int i = 1; i < SHIFTS; i++)
            if (shifts[i].used < s->used)
                s = &shifts[i];
        s->number = number;
        memcpy(s->colours, colours, sizeof colours);
        for (int i = 0; i < SIDE * SIDE * SIDE; i++) {
            int at[3] = {i / SIDE / SIDE, i / SIDE % SIDE, i % SIDE};
            double sum = 0, by[3] = {0}, nearest = 1e9, d[256];

            for (int c = 0; c < 256; c++) {
                d[c] = change[c] / 16 == c / 16 ? 0 : 1e9;
                for (int k = 0; k < 3 && d[c] < 1e9; k++) {
                    double v = at[k] * 256.0 / (SIDE - 1) - (int)(colours[c] >> 16 - 8 * k & 255);

                    d[c] += v * v;
                }
                nearest = SDL_min(nearest, d[c]);
            }
            for (int c = 0; c < 256; c++) {
                double part = d[c] < 1e9 ? SDL_exp((nearest - d[c]) / (2 * NEAR_COLOUR * NEAR_COLOUR)) : 0;

                sum += part;
                for (int k = 0; k < 3 && part > 0; k++)
                    by[k] += part * ((int)(colours[change[c]] >> 16 - 8 * k & 255) - (int)(colours[c] >> 16 - 8 * k & 255));
            }
            for (int k = 0; k < 3; k++)
                s->by[at[0]][at[1]][at[2]][k] = sum > 0 ? by[k] / sum : 0;
        }
    }
    s->used = ++shift_use;
}

static const uint32_t *changed_row(int number, const uint32_t *from, int n)
{
    static __thread uint32_t row[SCREEN_WIDTH * 32];
    const struct shift *s = find_shift(number);

    for (int i = 0; s && i < n && i < (int)SDL_arraysize(row); i++) {
        int alpha = from[i] >> 24, cell[3], out = 0;
        float in[3], value[3], c[3];

        row[i] = from[i];
        if (!alpha)
            continue;
        for (int k = 0; k < 3; k++) {
            c[k] = SDL_min(255.0f, (from[i] >> 16 - 8 * k & 255) * 255.0f / alpha);
            in[k] = c[k] * (SIDE - 1) / 256;
            cell[k] = in[k];
            in[k] -= cell[k];
        }
        for (int k = 0; k < 3; k++)
            value[k] = 0;
        for (int j = 0; j < 8; j++) {
            float part = (j & 1 ? in[0] : 1 - in[0]) * (j & 2 ? in[1] : 1 - in[1]) * (j & 4 ? in[2] : 1 - in[2]);
            const float *by = s->by[cell[0] + (j & 1)][cell[1] + (j >> 1 & 1)][cell[2] + (j >> 2)];

            for (int k = 0; k < 3; k++)
                value[k] += part * by[k];
        }
        for (int k = 0; k < 3; k++)
            out = out << 8 | (int)(SDL_clamp(c[k] + value[k], 0, 255) * alpha / 255 + 0.5f);
        row[i] = (uint32_t)alpha << 24 | out;
    }
    return s ? row : from;
}

static struct hd_rect block_area(int i)
{
    int x = i % ACROSS * BLOCK_W, y = i / ACROSS * BLOCK_H;

    return (struct hd_rect){x, y, x + BLOCK_W, y + BLOCK_H};
}

/* original pixels, each a rectangle of one colour */
static void enlarge_row(const unsigned char *colour, const unsigned char *mask, int shade, const unsigned char *change, int y, int l, int r)
{
    int top = view->row[y], bottom = view->row[y + 1];

    if (top == bottom)
        return;
    for (int x = l; x < r; x++, colour++, mask++) {
        int c = *colour;

        if (!*mask)
            continue;
        if (shade)
            c = shade >= SHADE_BLACK || c % 16 + shade > 15 ? 15 : c + shade;
        if (change)
            c = change[c];
        for (int yy = top; yy < bottom; yy++)
            fill_row(view->pixels + yy * view->w + view->column[x], view->column[x + 1] - view->column[x], colours[c]);
    }
}

/* the bytes of a small picture as squares; 0 is transparent, `add` goes to the others */
void hd_squares(const struct hd_target *t, const struct hd_item *item, const unsigned char *pixels, int width, int add)
{
    for (int y = t->clip.t; y < t->clip.b; y++)
        for (int x = t->clip.l; x < t->clip.r; x++) {
            int v = pixels[(y - item->y) * width + x - item->x];

            for (int yy = t->row[y]; v && yy < t->row[y + 1]; yy++)
                fill_row(t->pixels + yy * t->w + t->column[x], t->column[x + 1] - t->column[x], t->colours[v + add & 255]);
        }
}

/* a picture made by program */
static void draw_item(const struct hd_item *item, struct hd_rect clip)
{
    struct hd_target t = {view->pixels, view->w, view->h, view->column, view->row, colours, clip};
    const unsigned char *change = item->change ? hd_change_table(item->change) : NULL;
    uint32_t changed[256];

    if (change) {
        for (int c = 0; c < 256; c++)
            changed[c] = colours[change[c]];
        t.colours = changed;
    }
    item->sprite->draw(item, &t);
}

static void make_block(int i)
{
    static const unsigned char all[BLOCK_W] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
    struct hd_rect area = block_area(i);

    if (!block_changed[i])
        return;
    /* below everything: if a gap is left between masters, it has about the right colour */
    for (int y = area.t; y < area.b; y++)
        enlarge_row(picture + y * SCREEN_WIDTH + area.l, all, 0, NULL, y, area.l, area.r);
    if (list_start[i] == list_start[i + 1])
        return;
    for (int k = list_start[i]; k < list_start[i + 1]; k++) {
        const struct placed *p = &placed[lists[k]];
        struct hd_rect r = hd_cut(p->item->clip, area);
        const struct hd_sprite *s = p->item->sprite;

        if (s->draw) {
            draw_item(p->item, r);
        } else if (p->image) {
            int x0 = SDL_max(view->column[r.l], p->x + p->image->x), y0 = SDL_max(view->row[r.t], p->y + p->image->y);
            int x1 = SDL_min(view->column[r.r], p->x + p->image->x + p->image->w);
            int y1 = SDL_min(view->row[r.b], p->y + p->image->y + p->image->h);

            for (int y = y0; y < y1 && x0 < x1; y++) {
                const uint32_t *from = p->image->pixels + (y - p->y - p->image->y) * p->image->w + x0 - p->x - p->image->x;

                blend_row(view->pixels + y * view->w + x0, p->item->change ? changed_row(p->item->change, from, x1 - x0) : from, x1 - x0);
            }
        } else {
            for (int y = r.t; y < r.b; y++) {
                int at = (y - p->item->y) * s->w + r.l - p->item->x;

                enlarge_row(s->pixels + at, s->mask + at, p->item->shade, p->item->change ? hd_change_table(p->item->change) : NULL,
                            y, r.l, r.r);
            }
        }
    }
    for (int y = area.t; y < area.b; y++)
        enlarge_row(picture + y * SCREEN_WIDTH + area.l, unexplained + y * SCREEN_WIDTH + area.l, 0, NULL, y, area.l, area.r);
}

/* ------------------------------------------------------------ what goes where */

/*
 * The pixels that the notes do not explain. A few pixels of a menu or a bullet
 * have by chance the colour that was there before: they count as well when most
 * of their neighbours do.
 */
static void find_unexplained(void)
{
    unsigned char before[SCREEN_PIXELS];

    memcpy(picture, VGA, sizeof picture);
    is_pointer = !hd_exact && hd_take_pointer && hd_take_pointer(picture, &pointer);
    for (int i = 0; i < SCREEN_PIXELS; i++)
        unexplained[i] = picture[i] != hd_shown.explained[i];
    if (hd_mark_pointer && !is_pointer)
        hd_mark_pointer(unexplained);
    for (int turn = 0; turn < 2; turn++) {
        memcpy(before, unexplained, sizeof before);
        for (int y = 1; y < SCREEN_HEIGHT - 1; y++)
            for (int x = 1; x < SCREEN_WIDTH - 1; x++) {
                const unsigned char *p = before + y * SCREEN_WIDTH + x, *a = p - SCREEN_WIDTH, *b = p + SCREEN_WIDTH;

                if (!*p && a[-1] + a[0] + a[1] + p[-1] + p[1] + b[-1] + b[0] + b[1] >= CLOSED_IN)
                    unexplained[y * SCREEN_WIDTH + x] = 1;
            }
    }
}

/* whole pixel and place between two pixels (in HD_PHASES) of `at` original pixels of `size` in `full` */
static int place(int at, int size, int full, int *phase)
{
    int n = at * size, whole = (n >= 0 ? n : n - full + 1) / full, rest = n - whole * full;
    int a = full, b = size;

    while (b) {
        int t = a % b;

        a = b;
        b = t;
    }
    if (full / a <= EXACT_PHASES && HD_PHASES % (full / a) == 0) {
        *phase = rest * HD_PHASES / full;
    } else {
        int eighth = (rest * 8 + full / 2) / full;

        whole += eighth / 8;
        *phase = eighth % 8 * (HD_PHASES / 8);
    }
    return whole;
}

static uint64_t mix(uint64_t h, uint64_t v)
{
    h = (h ^ v) * 0x9e3779b97f4a7c15ull;
    return h ^ h >> 29;
}

int hd_usable(void)
{
    if (!hd_on || !&hd_in_this_program)
        return 0;
    return !hd_palette || !memcmp(hd_palette, dac, sizeof dac);     /* NULL: all there is follows the palette */
}

static void place_items(void)
{
    static unsigned char has_master[BLOCKS];
    int n = hd_usable() ? hd_shown.count : 0, total = 0;

    memset(has_master, all_items && n, sizeof has_master);
    if (n > placed_room)
        placed = realloc(placed, (placed_room = 2 * n) * sizeof *placed);
#define EACH_BLOCK(b, clip) \
    for (int by = (clip).t / BLOCK_H; by <= ((clip).b - 1) / BLOCK_H; by++) \
        for (int bx = (clip).l / BLOCK_W, b = by * ACROSS + bx; bx <= ((clip).r - 1) / BLOCK_W; bx++, b++)
    for (int i = 0; i < n; i++)
        if (hd_shown.items[i].sprite->master || hd_shown.items[i].sprite->draw)
            EACH_BLOCK(b, hd_shown.items[i].clip)
                has_master[b] = 1;
    memset(list_start, 0, sizeof list_start);
    for (int i = 0; i < n; i++)
        EACH_BLOCK(b, hd_shown.items[i].clip)
            if (has_master[b])
                list_start[b + 1]++, total++;
    if (total > list_room)
        lists = realloc(lists, (list_room = 2 * total) * sizeof *lists);
    for (int b = 0; b < BLOCKS; b++)
        list_start[b + 1] += list_start[b];
    for (int i = 0; i < n; i++) {
        const struct hd_item *item = &hd_shown.items[i];

        placed[i] = (struct placed){.item = item};
        EACH_BLOCK(b, item->clip)
            if (has_master[b])
                lists[list_start[b]++] = i;
    }
    for (int b = BLOCKS; b > 0; b--)
        list_start[b] = list_start[b - 1];
    list_start[0] = 0;
}

/* the large pictures the changed blocks need */
static void want_images(void)
{
    const struct hd_target t = {view->pixels, view->w, view->h, view->column, view->row, colours, hd_whole};

    for (int b = 0; b < BLOCKS; b++) {
        if (!block_changed[b])
            continue;
        for (int k = list_start[b]; k < list_start[b + 1]; k++) {
            struct placed *p = &placed[lists[k]];
            int phase_x, phase_y;

            if (p->item->sprite->prepare && !p->prepared)
                p->item->sprite->prepare(p->item, &t), p->prepared = 1;

            if (p->image || !p->item->sprite->master)
                continue;
            if (p->item->change)
                shift_for(p->item->change);
            p->x = place(p->item->x, view->w, SCREEN_WIDTH, &phase_x);
            p->y = place(p->item->y, view->h, SCREEN_HEIGHT, &phase_y);
            hd_image_ready(p->item->sprite->master, p->item->shade, phase_x, phase_y, view->w, view->h, &p->image);
        }
    }
    if (!view->asked)
        hd_want_screens(view->w, view->h);
    view->asked = 1;
    hd_images_load(parallel);
}

struct hd_view *hd_view(int w, int h)
{
    struct hd_view *v;

    for (v = views; v; v = v->next)
        if (v->w == w && v->h == h)
            return v;
    v = calloc(1, sizeof *v);
    v->w = w;
    v->h = h;
    v->pixels = calloc(w * h, sizeof *v->pixels);
    if (!v->pixels)
        fail("no memory for a picture of %d x %d", w, h);
    for (int i = 0; i <= SCREEN_WIDTH; i++)
        v->column[i] = SDL_clamp((2 * i * w + SCREEN_WIDTH - 1) / (2 * SCREEN_WIDTH), 0, w);
    for (int i = 0; i <= SCREEN_HEIGHT; i++)
        v->row[i] = SDL_clamp((2 * i * h + SCREEN_HEIGHT - 1) / (2 * SCREEN_HEIGHT), 0, h);
    v->next = views;
    views = v;
    return v;
}

const uint32_t *hd_compose(struct hd_view *v, int *changed)
{
    uint64_t base = 1;
    int count = 0;

    view = v;
    for (int i = 0; i < 256; i++) {
        uint32_t c = 0;

        for (int k = 0; k < 3; k++)
            c = c << 8 | dac[i][k] << 2 | dac[i][k] >> 4;
        colours[i] = c;
        base = mix(base, c);
    }
    find_unexplained();
    place_items();
    for (int b = 0; b < BLOCKS; b++) {
        struct hd_rect area = block_area(b);
        uint64_t h = base, words[4];

        for (int y = area.t; y < area.b; y++) {
            memcpy(words, picture + y * SCREEN_WIDTH + area.l, BLOCK_W);
            memcpy(words + 2, unexplained + y * SCREEN_WIDTH + area.l, BLOCK_W);
            h = mix(mix(mix(mix(h, words[0]), words[1]), words[2]), words[3]);
        }
        for (int k = list_start[b]; k < list_start[b + 1]; k++) {
            const struct hd_item *item = placed[lists[k]].item;
            struct hd_rect r = hd_cut(item->clip, area);

            h = mix(h, (uint64_t)item->sprite->number << 40 | (uint64_t)(item->shade & 255) << 32
                    | (uint16_t)item->x << 16 | (uint16_t)item->y);
            memcpy(words, &r, sizeof r);
            h = mix(h, words[0]);
            if (item->change)
                h = mix(h, hd_key(0, hd_change_table(item->change), 256));
        }
        block_changed[b] = h != v->made_from[b];
        count += block_changed[b];
        v->made_from[b] = h;
    }
    if (count) {
        want_images();
        parallel(make_block, BLOCKS);
    }
    if (changed)
        *changed = count;
    return v->pixels;
}

/* ------------------------------------------------------------ on and off, tests */

static void look_for_masters(void)
{
    int n = hd_masters_open(getenv("XCOM_MASTERS"));

    fprintf(stderr, "high resolution: %d masters\n", n);
    for (struct hd_view *v = views; v; v = v->next)
        memset(v->made_from, 0, sizeof v->made_from);
    hd_sprites_again();
}

void hd_open(void)
{
    const char *on = getenv("XCOM_HD"), *folder = getenv("XCOM_MASTERS");

    if (!&hd_in_this_program)
        return;
    all_items = hd_exact = getenv("XCOM_HD_ALL") != NULL;
    hd_on = on ? atoi(on) != 0 : folder && *folder;
    if (hd_on)
        look_for_masters();
}

void hd_switch(void)
{
    if (!&hd_in_this_program)
        return;
    hd_on = !hd_on;
    if (hd_on) {                        /* nothing was noted meanwhile: the notes grow again with what is drawn */
        hd_clear(&hd_shown);
        hd_start_again();
        look_for_masters();
    }
}

/* drawn on black and on white: the difference is what shines through */
const uint32_t *hd_pointer_picture(int w, int h, int *across, int *down, int *hot_x, int *hot_y)
{
    static uint32_t *made;
    uint32_t *strip;
    static struct hd_sprite *of;
    static int made_w, made_h, row_at[SCREEN_HEIGHT + 1], column_at[SCREEN_WIDTH + 1];
    static uint32_t made_colours[256];
    const struct hd_sprite *s = pointer.sprite;

    if (!is_pointer || !s->draw)
        return NULL;
    *across = (s->w + 2) * w / SCREEN_WIDTH + 1;
    *down = (s->h + 2) * h / SCREEN_HEIGHT + 1;
    *hot_x = (2 * pointer.hot_x + 3) * w / (2 * SCREEN_WIDTH);
    *hot_y = (2 * pointer.hot_y + 3) * h / (2 * SCREEN_HEIGHT);
    if (made && of == s && made_w == w && made_h == h && !memcmp(made_colours, colours, sizeof colours))
        return made;
    of = pointer.sprite;
    made_w = w;
    made_h = h;
    memcpy(made_colours, colours, sizeof colours);
    for (int i = 0; i <= SCREEN_WIDTH; i++)
        column_at[i] = SDL_min(i * w / SCREEN_WIDTH, *across);
    for (int i = 0; i <= SCREEN_HEIGHT; i++)
        row_at[i] = SDL_min(i * h / SCREEN_HEIGHT, *down);
    made = realloc(made, *across * *down * 4);
    strip = malloc(2 * w * *down * 4);
    for (int turn = 0; turn < 2; turn++) {
        struct hd_item item = {.sprite = of, .x = 1, .y = 1, .clip = {1, 1, 1 + s->w, 1 + s->h}};
        struct hd_target t = {strip + turn * w * *down, w, h, column_at, row_at, colours, item.clip};

        fill_row(t.pixels, w * *down, turn ? 0xffffff : 0);
        if (s->prepare)
            s->prepare(&item, &t);
        s->draw(&item, &t);
    }
    for (int i = 0; i < *across * *down; i++) {
        uint32_t dark = strip[i / *across * w + i % *across], light = strip[(i / *across + *down) * w + i % *across];
        int through = (int)(light >> 8 & 255) - (int)(dark >> 8 & 255);

        made[i] = (uint32_t)(255 - SDL_max(through, 0)) << 24 | dark & 0xffffff;
    }
    free(strip);
    return made;
}

/* for pictures in files; the window draws the pointer itself, where the mouse is */
static void add_pointer(uint32_t *pixels, int w, int h)
{
    int across, down, hot_x, hot_y;
    const uint32_t *p = hd_pointer_picture(w, h, &across, &down, &hot_x, &hot_y);
    int left = (2 * pointer.x + 1) * w / (2 * SCREEN_WIDTH) - hot_x, top = (2 * pointer.y + 1) * h / (2 * SCREEN_HEIGHT) - hot_y;

    for (int y = 0; p && y < down; y++) {
        int l = SDL_max(0, -left), r = SDL_min(across, w - left);

        if (top + y >= 0 && top + y < h && l < r)
            blend_row(pixels + (top + y) * w + left + l, p + y * across + l, r - l);
    }
}

void hd_shot(const char *name, int w, int h)
{
    const uint32_t *made = hd_compose(hd_view(w, h), NULL);
    uint32_t *pixels = malloc(w * h * sizeof *pixels);
    SDL_Surface *s;

    memcpy(pixels, made, w * h * sizeof *pixels);
    add_pointer(pixels, w, h);
    s = SDL_CreateSurfaceFrom(w, h, SDL_PIXELFORMAT_XRGB8888, pixels, w * 4);
    SDL_Surface *rgb = SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGB24);

    if (!rgb || !SDL_SavePNG(rgb, name))
        fprintf(stderr, "cannot write %s: %s\n", name, SDL_GetError());
    SDL_DestroySurface(rgb);
    SDL_DestroySurface(s);
    free(pixels);
}

/* how long the whole picture takes when all of it changed, as when scrolling */
void hd_speed(int w, int h)
{
    enum { TURNS = 40 };
    struct hd_view *v = hd_view(w, h);
    uint64_t start, first, most = 0, sum = 0;
    int with_master = 0;

    memset(v->made_from, 0, sizeof v->made_from);
    start = SDL_GetTicksNS();
    hd_compose(v, NULL);
    first = SDL_GetTicksNS() - start;
    for (int i = 0; i < TURNS; i++) {
        uint64_t t;

        memset(v->made_from, 0, sizeof v->made_from);
        start = SDL_GetTicksNS();
        hd_compose(v, NULL);
        t = SDL_GetTicksNS() - start;
        sum += t;
        most = SDL_max(most, t);
    }
    for (int i = 0; i < hd_shown.count; i++)
        with_master += hd_shown.items[i].sprite->master != NULL;
    printf("%d x %d, %d threads, %d sprites (%d large): %.1f ms, slowest %.1f, the first time %.1f\n", w, h, spread,
           hd_shown.count, with_master, sum / 1e6 / TURNS, most / 1e6, first / 1e6);
}

/*
 * Is the picture the enlarged small one? It must be with no masters (and
 * XCOM_HD_ALL) and with masters that are enlarged originals (XCOM_HD_BOX, a size
 * of 5 x 6 or 10 x 12 per pixel), there but for the darkening. One line for each
 * look, with how many original pixels differ and by how much.
 */
void hd_check(double at, int w, int h)
{
    enum { WRITTEN = 12, FAR = 64 };
    static int looks, written;
    struct hd_view *v = hd_view(w, h);
    int differ = 0, far = 0, most = 0, extra = 0, worst = 0;

    hd_compose(v, NULL);
    for (int i = 0; i < SCREEN_PIXELS; i++) {
        int x = i % SCREEN_WIDTH, y = i / SCREEN_WIDTH, d = 0;

        for (int yy = v->row[y]; yy < v->row[y + 1]; yy++)
            for (int xx = v->column[x]; xx < v->column[x + 1]; xx++)
                for (int k = 0; k < 24; k += 8)
                    d = SDL_max(d, abs((int)(v->pixels[yy * w + xx] >> k & 255) - (int)(colours[VGA[i]] >> k & 255)));
        differ += d != 0;
        far += d >= FAR;
        extra += unexplained[i] && y < 144;
        if (d > most)
            most = d, worst = i;
    }
    printf("%4d %8.3f s: %5d pixels differ, %5d by %d or more, most %3d at %d,%d; %5d not explained, %d sprites\n", ++looks, at,
           differ, far, FAR, most, worst % SCREEN_WIDTH, worst / SCREEN_WIDTH, extra, hd_shown.count);
    if (far && written < WRITTEN) {
        char name[32];

        SDL_snprintf(name, sizeof name, "hdcheck%04d.png", looks);
        hd_shot(name, w, h);
        written++;
    }
}
