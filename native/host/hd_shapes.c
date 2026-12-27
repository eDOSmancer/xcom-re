/*
 * Pictures, boxes and lines made by program: see hd_shapes.h.
 *
 * A small picture becomes a large one in this way: around each point of the
 * window the 16 nearest pixels vote with their distance; pixels of about the
 * same colour vote together, and the point gets the mean colour of the
 * strongest group. So edges stay sharp and become round lines instead of
 * stairs, while the dots of a shaded area melt into one another.
 *
 * A picture with a master shows that. The program that calls does not say
 * which palette its pictures are for, and fades them; so the master is compared
 * with the small picture: how bright is it where that has colour c, how bright
 * is c now? Backgrounds in the 16 colours that each screen sets anew have a
 * grey master: white is the first of them, black the last.
 */
#include <math.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "hd_shapes.h"

#define NEAR            0.55            /* of the votes, in pixels */
#define ALIKE           28.0            /* colours, 0 to 255 */
#define AROUND          4               /* pixels each way */
#define SAMPLES         2               /* each way, for a pixel of the window */
#define LARGE           (120 * 80)      /* pictures from this size on are kept when they are done */
#define KEPT            8
#define BLOCK_W         16              /* as in hd_compose.c */
#define BLOCK_H         8
#define BLOCKS          (SCREEN_WIDTH / BLOCK_W * SCREEN_HEIGHT / BLOCK_H)
#define PASSING         256             /* hd_note_passing */
#define TRANSPARENT     256
#define PALETTES        6               /* tables of alike colours that are kept */
#define GREY_FIRST      224             /* the colours of the backgrounds */
#define GREY_LAST       239
#define MOSTLY_GREY     0.9
#define SPOTS           64              /* places of the same picture in a window */
#define MOST_FACTOR     1.4             /* a master is not made brighter than this */
#define PICTURE_KIND    0x70696374      /* start of the keys */
#define SQUARES_KIND    0x73717561
#define BUTTON_KIND     0x62757474
#define FRAME_KIND      0x6672616d
#define LINE_KIND       0x6c696e65
#define FRAME_WIDTH     5
#define BUTTON_EDGE     2
#define SHEEN           0.3             /* a button is a little lighter above, in steps of the palette */

uint32_t hd_mix(uint32_t a, uint32_t b, int part)
{
    uint32_t rb = (a & 0xff00ff) * (256 - part) + (b & 0xff00ff) * part + 0x800080;
    uint32_t g = (a & 0xff00) * (256 - part) + (b & 0xff00) * part + 0x8000;

    return rb >> 8 & 0xff00ff | g >> 8 & 0xff00;
}

uint32_t hd_between(const uint32_t *colours, double colour)
{
    int c = (int)colour - (colour < 0);

    return hd_mix(colours[c & 255], colours[c + 1 & 255], (colour - c) * 256);
}

/* ------------------------------------------------------------ alike colours */

struct alike { uint64_t key; unsigned used; float of[256][256]; };

static struct alike *tables[PALETTES];
static unsigned now_used;

static struct alike *alike_for(const uint32_t *colours, int make)
{
    uint64_t key = hd_key(1, colours, 256 * sizeof *colours);
    struct alike *oldest = NULL;
    int at = 0;

    for (int i = 0; i < PALETTES; i++) {
        if (tables[i] && tables[i]->key == key) {
            if (make)
                tables[i]->used = ++now_used;
            return tables[i];
        }
        if (!tables[i] || !oldest && !i || oldest && tables[i]->used < oldest->used)
            oldest = tables[i], at = i;
        if (!tables[i])
            break;
    }
    if (!make)
        return NULL;
    if (!tables[at])
        tables[at] = malloc(sizeof **tables);
    tables[at]->key = key;
    tables[at]->used = ++now_used;
    for (int a = 0; a < 256; a++)
        for (int b = 0; b <= a; b++) {
            float d = 0;

            for (int k = 0; k < 24; k += 8) {
                int v = (int)(colours[a] >> k & 255) - (int)(colours[b] >> k & 255);

                d += v * v;
            }
            tables[at]->of[a][b] = tables[at]->of[b][a] = expf(-d / (2 * ALIKE * ALIKE));
        }
    return tables[at];
}

/* ------------------------------------------------------------ pictures */

struct picture {
    int w, h;
    unsigned char *pixels, *mask;
    unsigned char used[256];
    struct hd_sprite *known;            /* the same one with its master; NULL: none is looked for */
    int is_grey;                        /* the master of a background */
    struct spot { int x, y, w, h, left, top; struct hd_image *image; } spots[SPOTS];     /* where it is shown, and the image for that */
    int next_spot;
    const struct hd_master *measured;
    double mean[3];                     /* of the master, over the pixels of the small picture; */
    int amount[256];                    /* and how many pixels it has of each colour */
};

/* the votes along one direction for each sample of the window from `from` on */
struct votes { int first; float weight[AROUND]; };

static struct votes *make_votes(int from, int count, double size, int origin)
{
    struct votes *v = malloc((count * SAMPLES + 1) * sizeof *v);

    for (int i = 0; i < count * SAMPLES; i++) {
        double u = (from + (i + 0.5) / SAMPLES) / size - origin - 0.5;

        v[i].first = floor(u) - AROUND / 2 + 1;
        for (int k = 0; k < AROUND; k++) {
            double d = v[i].first + k - u;

            v[i].weight[k] = exp(-d * d / (2 * NEAR * NEAR));
        }
    }
    return v;
}

static int pixel_of(const struct picture *p, int x, int y)
{
    x = x < 0 ? 0 : x >= p->w ? p->w - 1 : x;
    y = y < 0 ? 0 : y >= p->h ? p->h - 1 : y;
    return p->mask && !p->mask[y * p->w + x] ? TRANSPARENT : p->pixels[y * p->w + x];
}

/* the part of the window from x0, y0 to x1, y1 (its pixels) of a picture at x, y (original pixels) into `out`, with alpha */
static void smooth(const struct picture *p, const struct hd_target *t, const struct alike *alike, int x, int y, int x0, int y0,
                   int x1, int y1, uint32_t *out, int stride)
{
    struct votes *across = make_votes(x0, x1 - x0, (double)t->w / SCREEN_WIDTH, x);
    struct votes *down = make_votes(y0, y1 - y0, (double)t->h / SCREEN_HEIGHT, y);

    for (int oy = 0; oy < y1 - y0; oy++)
        for (int ox = 0; ox < x1 - x0; ox++) {
            float sum[4] = {0};

            for (int s = 0; s < SAMPLES * SAMPLES; s++) {
                const struct votes *a = &across[ox * SAMPLES + s % SAMPLES], *d = &down[oy * SAMPLES + s / SAMPLES];
                int group[AROUND * AROUND], groups = 0, best = 0;
                float votes[AROUND * AROUND], most = 0, all = 0;
                float c[3] = {0};

                if (a->first >= 0 && d->first >= 0 && a->first + AROUND <= p->w && d->first + AROUND <= p->h && !p->mask) {
                    const unsigned char *q = p->pixels + d->first * p->w + a->first;
                    uint32_t rows[AROUND];

                    for (int k = 0; k < AROUND; k++)
                        memcpy(&rows[k], q + k * p->w, 4);
                    if (rows[0] == rows[1] && rows[0] == rows[2] && rows[0] == rows[3] && rows[0] == q[0] * 0x01010101u) {
                        uint32_t v = t->colours[q[0]];

                        sum[0] += v & 255, sum[1] += v >> 8 & 255, sum[2] += v >> 16 & 255, sum[3]++;
                        continue;
                    }
                }
                for (int j = 0; j < AROUND; j++)
                    for (int i = 0; i < AROUND; i++) {
                        int v = pixel_of(p, a->first + i, d->first + j), g = 0;

                        while (g < groups && group[g] != v)
                            g++;
                        if (g == groups)
                            group[groups] = v, votes[groups++] = 0;
                        votes[g] += a->weight[i] * d->weight[j];
                    }
                for (int g = 0; g < groups && groups > 1; g++) {
                    float n = 0;

                    if (group[g] == TRANSPARENT)
                        n = votes[g];
                    else
                        for (int k = 0; k < groups; k++)
                            if (group[k] != TRANSPARENT)
                                n += votes[k] * alike->of[group[g]][group[k]];
                    if (n > most)
                        most = n, best = g;
                }
                if (group[best] == TRANSPARENT)
                    continue;
                for (int k = 0; k < groups; k++)
                    if (group[k] != TRANSPARENT) {
                        float n = votes[k] * alike->of[group[best]][group[k]];
                        uint32_t v = t->colours[group[k]];

                        c[0] += n * (v & 255), c[1] += n * (v >> 8 & 255), c[2] += n * (v >> 16 & 255);
                        all += n;
                    }
                for (int k = 0; k < 3; k++)
                    sum[k] += c[k] / all;
                sum[3]++;
            }
            out[oy * stride + ox] = (uint32_t)(sum[3] * 255 / (SAMPLES * SAMPLES) + 0.5f) << 24
                                    | (uint32_t)(sum[2] / (SAMPLES * SAMPLES) + 0.5f) << 16
                                    | (uint32_t)(sum[1] / (SAMPLES * SAMPLES) + 0.5f) << 8
                                    | (uint32_t)(sum[0] / (SAMPLES * SAMPLES) + 0.5f);
        }
    free(across);
    free(down);
}

/* large pictures that are done, block by block as they were needed */
static struct kept {
    const struct picture *picture;
    uint64_t colours;
    int x, y, w, h;
    unsigned used;
    uint32_t *pixels;
    unsigned char ready[BLOCKS];        /* no two threads work at the same block */
} kept[KEPT];

static uint64_t colours_key(const struct picture *p, const uint32_t *colours)
{
    uint32_t those[256];

    for (int i = 0; i < 256; i++)
        those[i] = p->used[i] ? colours[i] : 0;
    return hd_key(2, those, sizeof those);
}

static struct kept *find_kept(const struct hd_item *item, const struct hd_target *t, int make)
{
    const struct picture *p = item->sprite->data;
    uint64_t key;
    struct kept *k, *oldest = kept;

    if (p->w * p->h < LARGE || item->change)
        return NULL;
    key = colours_key(p, t->colours);
    for (k = kept; k < kept + KEPT; k++) {
        if (k->picture == p && k->colours == key && k->x == item->x && k->y == item->y && k->w == t->w && k->h == t->h) {
            if (make)
                k->used = ++now_used;
            return k;
        }
        if (k->used < oldest->used)
            oldest = k;
    }
    if (!make)
        return NULL;
    if (oldest->w * oldest->h != t->w * t->h) {
        free(oldest->pixels);
        oldest->pixels = malloc(t->w * t->h * sizeof *oldest->pixels);
        oldest->w = oldest->h = 0;
        if (!oldest->pixels)
            return NULL;
    }
    *oldest = (struct kept){p, key, item->x, item->y, t->w, t->h, ++now_used, oldest->pixels, {0}};
    return oldest;
}

static int has_master(const struct picture *p)
{
    return p->known && p->known->master && !hd_palette && !hd_exact;
}

static struct spot *find_spot(struct picture *p, const struct hd_item *item, const struct hd_target *t)
{
    for (int i = 0; i < SPOTS; i++) {
        struct spot *s = &p->spots[i];

        if (s->x == item->x && s->y == item->y && s->w == t->w && s->h == t->h)
            return s;
    }
    return NULL;
}

/* before the threads: where it is in the window, and is the image there */
static void master_prepare(const struct hd_item *item, const struct hd_target *t)
{
    struct picture *p = item->sprite->data;
    int64_t at_x = (int64_t)(item->x + SCREEN_WIDTH) * t->w * HD_PHASES / SCREEN_WIDTH;         /* never below 0 */
    int64_t at_y = (int64_t)(item->y + SCREEN_HEIGHT) * t->h * HD_PHASES / SCREEN_HEIGHT;
    struct spot *s = find_spot(p, item, t);

    if (!s)
        s = &p->spots[p->next_spot++ % SPOTS];
    *s = (struct spot){item->x, item->y, t->w, t->h, at_x / HD_PHASES - t->w, at_y / HD_PHASES - t->h, NULL};
    hd_image_ready(p->known->master, 0, at_x % HD_PHASES, at_y % HD_PHASES, t->w, t->h, &s->image);
}

/* in the threads: the image is loaded now */
static void measure(struct picture *p, const struct hd_image *m, const struct hd_target *t)
{
    static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

    pthread_mutex_lock(&lock);
    if (p->measured != p->known->master) {
        memset(p->amount, 0, sizeof p->amount);
        memset(p->mean, 0, sizeof p->mean);
        for (int i = 0; i < p->w * p->h; i++) {
            int x = (i % p->w + 0.5) * t->w / SCREEN_WIDTH - m->x, y = (i / p->w + 0.5) * t->h / SCREEN_HEIGHT - m->y;
            uint32_t c;

            if (p->mask && !p->mask[i] || x < 0 || y < 0 || x >= m->w || y >= m->h || (c = m->pixels[y * m->w + x]) >> 24 != 255)
                continue;
            for (int k = 0; k < 3; k++)
                p->mean[k] += c >> 8 * k & 255;
            p->amount[p->pixels[i]]++;
        }
        __atomic_store_n(&p->measured, p->known->master, __ATOMIC_RELEASE);
    }
    pthread_mutex_unlock(&lock);
}

static void put(const struct hd_target *t, int x, int y, int n, const uint32_t *from);

static void master_draw(const struct hd_item *item, const struct hd_target *t)
{
    struct picture *p = item->sprite->data;
    const struct spot *s = find_spot(p, item, t);
    const struct hd_image *m = s ? s->image : NULL;
    int x0 = t->column[t->clip.l], x1 = t->column[t->clip.r], y0 = t->row[t->clip.t], y1 = t->row[t->clip.b];
    uint32_t value[3][256], row[256];
    double now[3] = {0};

    if (!m || !m->pixels)
        return;
    if (__atomic_load_n(&p->measured, __ATOMIC_ACQUIRE) != p->known->master)
        measure(p, m, t);
    for (int c = 0; c < 256; c++)
        for (int k = 0; k < 3; k++)
            now[k] += (double)p->amount[c] * (t->colours[c] >> 8 * k & 255);
    for (int k = 0; k < 3; k++) {
        double factor = p->mean[k] > 0 ? now[k] / p->mean[k] : 0;

        factor = factor > MOST_FACTOR ? MOST_FACTOR : factor;
        for (int v = 0; v < 256; v++)
            if (p->is_grey) {
                value[k][v] = (hd_between(t->colours, GREY_LAST - v * (GREY_LAST - GREY_FIRST) / 255.0) >> 8 * k & 255) << 8 * k;
            } else {
                int c = v * factor + 0.5;

                value[k][v] = (c > 255 ? 255 : c) << 8 * k;
            }
    }
    x0 = x0 > s->left + m->x ? x0 : s->left + m->x;
    y0 = y0 > s->top + m->y ? y0 : s->top + m->y;
    x1 = x1 < s->left + m->x + m->w ? x1 : s->left + m->x + m->w;
    y1 = y1 < s->top + m->y + m->h ? y1 : s->top + m->y + m->h;
    for (int y = y0; y < y1; y++)
        for (int x = x0; x < x1; x += 256) {
            const uint32_t *from = m->pixels + (y - s->top - m->y) * m->w + x - s->left - m->x;
            int n = x1 - x < 256 ? x1 - x : 256;

            for (int i = 0; i < n; i++)
                row[i] = from[i] & 0xff000000 | value[2][from[i] >> 16 & 255] | value[1][from[i] >> 8 & 255] | value[0][from[i] & 255];
            put(t, x, y, n, row);
        }
}

static void picture_prepare(const struct hd_item *item, const struct hd_target *t)
{
    uint32_t changed[256];

    if (has_master(item->sprite->data)) {
        master_prepare(item, t);
        return;
    }
    if (item->change) {
        for (int c = 0; c < 256; c++)
            changed[c] = t->colours[hd_change_table(item->change)[c]];
        alike_for(changed, 1);
        return;
    }
    alike_for(t->colours, 1);
    find_kept(item, t, 1);
}

static void put(const struct hd_target *t, int x, int y, int n, const uint32_t *from)
{
    uint32_t *to = t->pixels + y * t->w + x;

    for (; n > 0; n--, from++, to++)
        if (*from >> 24 == 255) {
            *to = *from & 0xffffff;
        } else if (*from >> 24) {               /* the colours have their alpha in them */
            uint32_t under = hd_mix(*to, 0, (*from >> 24) + 1);

            *to = under + (*from & 0xffffff);
        }
}

static void squares_draw(const struct hd_item *item, const struct hd_target *t)
{
    const struct picture *p = item->sprite->data;

    for (int y = t->clip.t; y < t->clip.b; y++)
        for (int x = t->clip.l; x < t->clip.r; x++) {
            int at = (y - item->y) * p->w + x - item->x;
            uint32_t c = t->colours[p->pixels[at]];

            for (int yy = t->row[y]; (!p->mask || p->mask[at]) && yy < t->row[y + 1]; yy++)
                for (int xx = t->column[x]; xx < t->column[x + 1]; xx++)
                    t->pixels[yy * t->w + xx] = c;
        }
}

static void picture_draw(const struct hd_item *item, const struct hd_target *t)
{
    const struct picture *p = item->sprite->data;
    int x0 = t->column[t->clip.l], x1 = t->column[t->clip.r], y0 = t->row[t->clip.t], y1 = t->row[t->clip.b];
    struct alike *alike;
    struct kept *k;

    if (hd_exact) {
        squares_draw(item, t);
        return;
    }
    if (has_master(p)) {
        master_draw(item, t);
        return;
    }
    alike = alike_for(t->colours, 0);
    if (!alike || x0 >= x1 || y0 >= y1)
        return;
    k = find_kept(item, t, 0);
    if (k) {
        int bx = t->clip.l / BLOCK_W, by = t->clip.t / BLOCK_H, b = by * (SCREEN_WIDTH / BLOCK_W) + bx;

        if (!k->ready[b]) {
            struct hd_rect all = hd_cut((struct hd_rect){bx * BLOCK_W, by * BLOCK_H, (bx + 1) * BLOCK_W, (by + 1) * BLOCK_H},
                                        (struct hd_rect){item->x, item->y, item->x + p->w, item->y + p->h});
            int l = t->column[all.l], top = t->row[all.t];

            smooth(p, t, alike, item->x, item->y, l, top, t->column[all.r], t->row[all.b], k->pixels + top * t->w + l, t->w);
            k->ready[b] = 1;
        }
        for (int y = y0; y < y1; y++)
            put(t, x0, y, x1 - x0, k->pixels + y * t->w + x0);
    } else {
        uint32_t *out = malloc((x1 - x0) * (y1 - y0) * sizeof *out);

        smooth(p, t, alike, item->x, item->y, x0, y0, x1, y1, out, x1 - x0);
        for (int y = y0; y < y1; y++)
            put(t, x0, y, x1 - x0, out + (y - y0) * (x1 - x0));
        free(out);
    }
}

static uint64_t pixels_key(uint64_t kind, const unsigned char *pixels, const unsigned char *mask, int w, int h)
{
    uint64_t key = hd_key(kind + (w << 16 | h), pixels, w * h);

    return mask ? hd_key(key, mask, w * h) : key;
}

static void fill_picture(struct hd_sprite *sprite, int is_smooth, const unsigned char *pixels, const unsigned char *mask, int w, int h)
{
    struct picture *p = calloc(1, sizeof *p);
    int grey = 0;

    p->w = w;
    p->h = h;
    p->pixels = malloc(w * h);
    memcpy(p->pixels, pixels, w * h);
    if (mask) {
        p->mask = malloc(w * h);
        memcpy(p->mask, mask, w * h);
    }
    for (int i = 0; i < w * h; i++)
        if (!mask || mask[i]) {
            p->used[pixels[i]] = 1;
            grey += pixels[i] >= GREY_FIRST && pixels[i] <= GREY_LAST;
        }
    p->is_grey = w * h == SCREEN_PIXELS && grey > w * h * MOSTLY_GREY;
    sprite->w = w;
    sprite->h = h;
    sprite->data = p;
    sprite->prepare = is_smooth ? picture_prepare : NULL;
    sprite->draw = is_smooth ? picture_draw : squares_draw;
}

static void note_pixels(struct hd_surface *s, int is_smooth, const unsigned char *pixels, const unsigned char *mask, int w, int h,
                        int x, int y, struct hd_rect clip)
{
    uint64_t key = pixels_key(is_smooth ? PICTURE_KIND : SQUARES_KIND, pixels, mask, w, h);
    struct hd_sprite *sprite = hd_drawn_sprite(key, w, h);

    if (!sprite->draw) {
        fill_picture(sprite, is_smooth, pixels, mask, w, h);
        if (is_smooth && !hd_palette)
            ((struct picture *)sprite->data)->known = hd_find_pixels(pixels, mask, w, h);
    }
    hd_note_drawn(s, sprite, x, y, clip, 0);
}

void hd_note_picture(struct hd_surface *s, const unsigned char *pixels, const unsigned char *mask, int w, int h, int x, int y,
                     struct hd_rect clip)
{
    note_pixels(s, 1, pixels, mask, w, h, x, y, clip);
}

void hd_note_squares(struct hd_surface *s, const unsigned char *pixels, const unsigned char *mask, int w, int h, int x, int y,
                     struct hd_rect clip)
{
    note_pixels(s, 0, pixels, mask, w, h, x, y, clip);
}

void hd_note_passing(struct hd_surface *s, int is_smooth, const unsigned char *pixels, const unsigned char *mask, int w, int h,
                     int x, int y, struct hd_rect clip)
{
    static struct hd_sprite last[PASSING];
    static unsigned next;
    uint64_t key = pixels_key(is_smooth ? PICTURE_KIND : SQUARES_KIND, pixels, mask, w, h);
    struct hd_sprite *sprite = NULL;

    for (int i = 0; i < PASSING && !sprite; i++)
        if (last[i].draw && last[i].key == key)
            sprite = &last[i];
    if (!sprite) {
        struct picture *old;

        sprite = &last[next++ % PASSING];
        old = sprite->data;
        if (old) {
            for (int i = 0; i < KEPT; i++)
                if (kept[i].picture == old)
                    kept[i].picture = NULL;
            free(old->pixels);
            free(old->mask);
            free(old);
        }
        sprite->key = key;
        sprite->number = hd_new_number();
        fill_picture(sprite, is_smooth, pixels, mask, w, h);
    }
    hd_note_drawn(s, sprite, x, y, clip, 0);
}

/* ------------------------------------------------------------ boxes */

/* the colour of the small picture at x, y of a box; -1: none of its own */
static int ring_colour(int is_frame, int w, int h, int x, int y, int colour)
{
    int right = w - 1 - x, below = h - 1 - y, left_or_above = x < y ? x : y, right_or_below = right < below ? right : below;
    int ring = left_or_above < right_or_below ? left_or_above : right_or_below;

    if (is_frame)
        return ring >= FRAME_WIDTH ? -1 : ring < 2 ? colour + 2 - ring : colour + ring - 2;
    if (ring >= BUTTON_EDGE)
        return colour + 2;
    /* the game draws a ring in one go: above and to the right, down, back below, up; the corner belongs to the next side */
    if (y == ring && x < w - 1 - ring || x == ring && y > ring && y < h - 1 - ring || x == ring && y == h - 1 - ring)
        return colour + ring;
    return colour + 4 - ring;
}

static void box_draw(const struct hd_item *item, const struct hd_target *t)
{
    int is_frame = item->sprite->data != NULL, w = item->sprite->w, h = item->sprite->h;
    double sx = (double)SCREEN_WIDTH / t->w, sy = (double)SCREEN_HEIGHT / t->h;

    if (hd_exact) {
        for (int y = t->clip.t; y < t->clip.b; y++)
            for (int x = t->clip.l; x < t->clip.r; x++) {
                int c = ring_colour(is_frame, w, h, x - item->x, y - item->y, item->shade);

                for (int yy = t->row[y]; c >= 0 && yy < t->row[y + 1]; yy++)
                    for (int xx = t->column[x]; xx < t->column[x + 1]; xx++)
                        t->pixels[yy * t->w + xx] = t->colours[c & 255];
            }
        return;
    }
    for (int yy = t->row[t->clip.t]; yy < t->row[t->clip.b]; yy++) {
        double y = (yy + 0.5) * sy - item->y, above = y, below = h - y, by = above < below ? above : below;
        double inside = item->shade + 2 + SHEEN * (y / h - 0.5) * 2;
        uint32_t of_row = hd_between(t->colours, inside);

        for (int xx = t->column[t->clip.l]; xx < t->column[t->clip.r]; xx++) {
            double x = (xx + 0.5) * sx - item->x, right = w - x, bx = x < right ? x : right, d = bx < by ? bx : by;
            uint32_t *to = t->pixels + yy * t->w + xx;

            if (is_frame) {
                double from_middle = fabs(d - FRAME_WIDTH / 2.0), part;

                if (d >= FRAME_WIDTH)
                    continue;
                part = from_middle / (FRAME_WIDTH / 2.0);
                *to = hd_between(t->colours, item->shade + 2.4 * part * part);
            } else {
                double dark, light;

                *to = of_row;
                if (d < BUTTON_EDGE) {
                    /* on which side of the diagonal through the corners below left and above right */
                    double to_light = x < above ? x : above, to_dark = right < below ? right : below, mitre;

                    light = item->shade + d * 0.9;
                    dark = item->shade + 4 - d * 0.9;
                    mitre = (to_dark - to_light) / sx * 0.7 + 0.5;
                    mitre = mitre < 0 ? 0 : mitre > 1 ? 1 : mitre;
                    *to = hd_between(t->colours, light * mitre + dark * (1 - mitre));
                }
            }
        }
    }
}

static void note_box(struct hd_surface *s, struct hd_rect box, int colour, int is_frame)
{
    static char yes;
    struct hd_sprite *sprite;

    if (hd_is_empty(box))
        return;
    sprite = hd_drawn_sprite(hd_key(is_frame ? FRAME_KIND : BUTTON_KIND, (short[]){box.r - box.l, box.b - box.t}, 4),
                             box.r - box.l, box.b - box.t);
    sprite->draw = box_draw;
    sprite->data = is_frame ? &yes : NULL;
    hd_note_drawn(s, sprite, box.l, box.t, hd_whole, colour);
}

void hd_note_button(struct hd_surface *s, struct hd_rect box, int colour) { note_box(s, box, colour, 0); }
void hd_note_frame(struct hd_surface *s, struct hd_rect box, int colour) { note_box(s, box, colour, 1); }

/* ------------------------------------------------------------ lines */

struct line { double x0, y0, x1, y1, width; };          /* from the corner of its box */

static void line_draw(const struct hd_item *item, const struct hd_target *t)
{
    const struct line *l = item->sprite->data;
    double size_x = (double)t->w / SCREEN_WIDTH, size_y = (double)t->h / SCREEN_HEIGHT;
    double x0 = (item->x + l->x0) * size_x, y0 = (item->y + l->y0) * size_y;
    double dx = (l->x1 - l->x0) * size_x, dy = (l->y1 - l->y0) * size_y, length = dx * dx + dy * dy;
    double half = l->width * (size_x + size_y) / 4;

    for (int y = t->row[t->clip.t]; y < t->row[t->clip.b]; y++)
        for (int x = t->column[t->clip.l]; x < t->column[t->clip.r]; x++) {
            double u = x + 0.5 - x0, v = y + 0.5 - y0, along = length > 0 ? (u * dx + v * dy) / length : 0, cover;

            along = along < 0 ? 0 : along > 1 ? 1 : along;
            cover = half + 0.5 - hypot(u - along * dx, v - along * dy);
            if (cover > 0)
                t->pixels[y * t->w + x] = hd_mix(t->pixels[y * t->w + x], t->colours[item->shade], cover > 1 ? 256 : cover * 256);
        }
}

void hd_note_line(struct hd_surface *s, int x0, int y0, int x1, int y1, double width, int colour, struct hd_rect clip)
{
    int l = (x0 < x1 ? x0 : x1) - 1, top = (y0 < y1 ? y0 : y1) - 1, w = abs(x1 - x0) + 3, h = abs(y1 - y0) + 3;
    struct line line = {x0 - l + 0.5, y0 - top + 0.5, x1 - l + 0.5, y1 - top + 0.5, width};
    struct hd_sprite *sprite = hd_drawn_sprite(hd_key(LINE_KIND, &line, sizeof line), w, h);

    if (!sprite->draw) {
        sprite->data = malloc(sizeof line);
        memcpy(sprite->data, &line, sizeof line);
        sprite->draw = line_draw;
    }
    hd_note_drawn(s, sprite, l, top, clip, colour);
}
