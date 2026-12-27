/*
 * Letters as smooth outlines: see hd_text.h. Once for each letter two shapes
 * are made on a fine grid, the letter and the dark edge around it: a full pixel
 * is a square, a half one the triangle towards its neighbours, two pixels that
 * touch at a corner get a bridge. A slight blur, cut at a half, rounds all
 * corners; the edge is what lies within a pixel of the letter. For each size of the window these are sampled into a picture of
 * cover and tone (which value, 1 to 5), and that is coloured when it is drawn.
 */
#include <math.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "hd_text.h"

#define GRID            12              /* points of the grid for a pixel */
#define BORDER          2               /* pixels around the letter */
#define BLUR            0.3             /* in pixels */
#define EDGE_BLUR       0.35
#define BRIDGE          0.45            /* half the width of a bridge */
#define EDGE_WIDTH      1.0             /* the dark ring around the letter */
#define NOT_BESIDE      0.2             /* only where the small letter has an edge, more or less */
#define DOT             0.42            /* a half pixel without neighbours */
#define RIM             0.68            /* the letter is 1 inside this, and 2 nearer to its edge */
#define SAMPLES         4               /* each way, for a pixel of the window */
#define PHASES          16              /* places between two pixels of the window */
#define TONES           64              /* steps from one value to the next */
#define LAST_VALUE      5
#define MOST_W          64              /* the words on the globe's buttons are one letter each */
#define MOST_H          32
#define KIND            0x6c657474      /* start of the keys */

enum { BODY = 1, HALF, QUARTER, EDGE, CORNER };

struct shape {
    int w, h, across, down;             /* in pixels, in points of the grid */
    int has_edge;
    float *letter, *cover, *corner;     /* corner: how much of the edge is the darker value */
};

struct rendered {
    int w, h, phase_x, phase_y;         /* the window it is for */
    int across, down, ready;
    unsigned char *pixels;              /* cover, tone and value of each */
    pthread_mutex_t lock;
    struct rendered *next;
};

struct letter {
    unsigned char *values;
    struct shape *shape;
    struct rendered *rendered;
};

/* ------------------------------------------------------------ the shape */

struct mask { int w, h; const unsigned char *full, *half, *quarter; };

static int is_in(const unsigned char *m, const struct mask *s, int x, int y)
{
    return x >= 0 && y >= 0 && x < s->w && y < s->h && m[y * s->w + x];
}

static float *polygons(const struct mask *s, int bridges)
{
    int across = (s->w + 2 * BORDER) * GRID, down = (s->h + 2 * BORDER) * GRID;
    float *out = calloc(across * down, sizeof *out);

    for (int y = 0; y < s->h; y++)
        for (int x = 0; x < s->w; x++) {
            int full = is_in(s->full, s, x, y), half = is_in(s->half, s, x, y), corners = 0;
            float leg = half ? 1 : is_in(s->quarter, s, x, y) ? 0.5f : 0;
            float *cell = out + (y + BORDER) * GRID * across + (x + BORDER) * GRID;

            if (!full && !leg)
                continue;
            for (int k = 0; k < 4 && !full; k++) {
                int dx = k & 1 ? 1 : -1, dy = k & 2 ? 1 : -1;
                int beside = is_in(s->full, s, x + dx, y) || half && is_in(s->half, s, x + dx, y);
                int above = is_in(s->full, s, x, y + dy) || half && is_in(s->half, s, x, y + dy);

                if (!beside || !above)
                    continue;
                corners++;
                for (int i = 0; i < GRID * GRID; i++) {
                    float u = (i % GRID + 0.5f) / GRID, v = (i / GRID + 0.5f) / GRID;

                    if ((dx > 0 ? 1 - u : u) + (dy > 0 ? 1 - v : v) < leg)
                        cell[i / GRID * across + i % GRID] = 1;
                }
            }
            for (int k = 0; k < 9 && half && !corners; k++) {   /* the end of a stroke: reaches out to its neighbours */
                int dx = k % 3 - 1, dy = k / 3 - 1;

                if (!is_in(s->full, s, x + dx, y + dy))
                    continue;
                for (int i = 0; i < 9 * GRID * GRID; i++) {
                    float u = (i % (3 * GRID) + 0.5f) / GRID - 1.5f, v = (i / (3 * GRID) + 0.5f) / GRID - 1.5f;
                    float along = (u * dx + v * dy) / (dx * dx + dy * dy);

                    if (along > 0 && along < 1 && hypotf(u - along * dx, v - along * dy) < BRIDGE)
                        cell[(i / (3 * GRID) - GRID) * across + i % (3 * GRID) - GRID] = 1;
                }
            }
            for (int i = 0; i < GRID * GRID; i++) {
                float u = (i % GRID + 0.5f) / GRID - 0.5f, v = (i / GRID + 0.5f) / GRID - 0.5f;

                if (full || half && !corners && u * u + v * v < DOT * DOT)
                    cell[i / GRID * across + i % GRID] = 1;
            }
            for (int dx = -1; dx <= 1 && bridges && full; dx += 2) {
                if (!is_in(s->full, s, x + dx, y + 1) || is_in(s->full, s, x + dx, y) || is_in(s->half, s, x + dx, y)
                    || is_in(s->full, s, x, y + 1) || is_in(s->half, s, x, y + 1))
                    continue;
                for (int i = 0; i < 9 * GRID * GRID; i++) {
                    int gx = i % (3 * GRID) - GRID, gy = i / (3 * GRID) - GRID / 2;
                    float u = ((gx + 0.5f) / GRID - 0.5f) * dx, v = (gy + 0.5f) / GRID - 0.5f, along = (u + v) / 2;

                    if (y == s->h - 1 || along < 0 || along > 1)
                        continue;
                    if (hypotf(u - along, v - along) < BRIDGE)
                        cell[gy * across + gx] = 1;
                }
            }
        }
    return out;
}

static void blur(float *f, int across, int down, double sigma)
{
    int reach = ceil(3 * sigma);
    float weight[4 * GRID], *line = malloc((across > down ? across : down) * sizeof *line), sum = 0;

    for (int i = -reach; i <= reach; i++)
        sum += weight[i + reach] = exp(-i * i / (2 * sigma * sigma));
    for (int turn = 0; turn < 2; turn++) {
        int n = turn ? down : across, others = turn ? across : down, step = turn ? across : 1, next = turn ? 1 : across;

        for (int k = 0; k < others; k++) {
            float *p = f + k * next;

            for (int i = 0; i < n; i++)
                line[i] = p[i * step];
            for (int i = 0; i < n; i++) {
                float v = 0;

                for (int d = -reach; d <= reach; d++)
                    if (i + d >= 0 && i + d < n)
                        v += weight[d + reach] * line[i + d];
                p[i * step] = v / sum;
            }
        }
    }
    free(line);
}

/* more than a half where the letter is nearer than EDGE_WIDTH */
static void ring(const struct shape *s)
{
    enum { REACH = 2 * GRID };
    unsigned char *aside = malloc(s->across * s->down);         /* how far the letter is in the same row */

    for (int y = 0; y < s->down; y++) {
        unsigned char *a = aside + y * s->across;
        int far = REACH;

        for (int x = 0; x < s->across; x++)
            a[x] = far = s->letter[y * s->across + x] > 0.5f ? 0 : far < REACH ? far + 1 : REACH;
        far = REACH;
        for (int x = s->across - 1; x >= 0; x--) {
            far = a[x] == 0 ? 0 : far < REACH ? far + 1 : REACH;
            a[x] = a[x] < far ? a[x] : far;
        }
    }
    for (int y = 0; y < s->down; y++)
        for (int x = 0; x < s->across; x++) {
            float *c = &s->cover[y * s->across + x], far;
            int least = REACH * REACH;

            for (int d = -REACH; d <= REACH; d++)
                if (y + d >= 0 && y + d < s->down) {
                    int a = aside[(y + d) * s->across + x];

                    least = a * a + d * d < least ? a * a + d * d : least;
                }
            far = sqrtf(least) / GRID;
            *c = *c < NOT_BESIDE ? 0 : fmaxf(0, fminf(1, 0.5f + (float)EDGE_WIDTH - far));
        }
    free(aside);
}

static struct shape *make_shape(const unsigned char *values, int w, int h)
{
    unsigned char m[5][MOST_W * MOST_H] = {{0}};
    struct shape *s = calloc(1, sizeof *s);
    int n;

    s->w = w;
    s->h = h;
    s->across = (w + 2 * BORDER) * GRID;
    s->down = (h + 2 * BORDER) * GRID;
    n = s->across * s->down;
    for (int i = 0; i < w * h; i++) {
        int v = values[i];

        if (v >= BODY && v <= QUARTER)
            m[v - BODY][i] = 1;
        m[3][i] = v >= BODY && v <= EDGE;       /* the edge goes on behind the letter */
        m[4][i] = v >= CORNER;
        s->has_edge |= v >= EDGE;
    }
    s->letter = polygons(&(struct mask){w, h, m[0], m[1], m[2]}, 1);
    blur(s->letter, s->across, s->down, BLUR * GRID);
    if (!s->has_edge)
        return s;
    s->cover = polygons(&(struct mask){w, h, m[3], m[4], m[4]}, 0);
    s->corner = calloc(n, sizeof *s->corner);
    for (int i = 0; i < n; i++) {
        int x = i % s->across / GRID - BORDER, y = i / s->across / GRID - BORDER;

        s->corner[i] = s->cover[i] && x >= 0 && y >= 0 && x < w && y < h && m[4][y * w + x];
    }
    blur(s->cover, s->across, s->down, EDGE_BLUR * GRID);
    blur(s->corner, s->across, s->down, EDGE_BLUR * GRID);
    for (int i = 0; i < n; i++)
        s->corner[i] = s->cover[i] > 0.01f ? fminf(1, 1.5f * s->corner[i] / s->cover[i]) : 0;
    ring(s);
    return s;
}

/* ------------------------------------------------------------ for one size of the window */

static float at(const float *f, const struct shape *s, float x, float y)
{
    int ix, iy;
    const float *p;

    x = (x + BORDER) * GRID - 0.5f;
    y = (y + BORDER) * GRID - 0.5f;
    if (x < 0 || y < 0 || x >= s->across - 1 || y >= s->down - 1)
        return 0;
    ix = x, iy = y;
    x -= ix, y -= iy;
    p = f + iy * s->across + ix;
    return (p[0] * (1 - x) + p[1] * x) * (1 - y) + (p[s->across] * (1 - x) + p[s->across + 1] * x) * y;
}

static void render(const struct shape *s, struct rendered *r)
{
    double sx = (double)r->w / SCREEN_WIDTH, sy = (double)r->h / SCREEN_HEIGHT;

    r->pixels = calloc(r->across * r->down, 2);
    for (int y = 0; y < r->down; y++)
        for (int x = 0; x < r->across; x++) {
            float tone = 0;
            int count = 0;

            for (int i = 0; i < SAMPLES * SAMPLES; i++) {
                float u = (x + (i % SAMPLES + 0.5) / SAMPLES - (double)r->phase_x / PHASES) / sx;
                float v = (y + (i / SAMPLES + 0.5) / SAMPLES - (double)r->phase_y / PHASES) / sy;
                float letter = at(s->letter, s, u, v);

                if (letter > 0.5f) {
                    tone += letter > RIM ? BODY : HALF - 0.3f;
                    count++;
                } else if (s->has_edge && at(s->cover, s, u, v) > 0.5f) {
                    tone += EDGE + at(s->corner, s, u, v);
                    count++;
                }
            }
            if (count) {
                unsigned char *p = r->pixels + 2 * (y * r->across + x);

                p[0] = count * 255 / (SAMPLES * SAMPLES);
                p[1] = s->has_edge ? fminf((tone / count - BODY) * TONES + 0.5f, 255) : 0;
            }
        }
}

/* where the letter begins in the window, and the part of a pixel that is left */
static int place(int at, int size, int full, int *phase)
{
    int n = (at * size * PHASES + full / 2) / full;

    *phase = n % PHASES;
    return n / PHASES;
}

static struct rendered *find_rendered(const struct hd_item *item, const struct hd_target *t, int make, int *left, int *top)
{
    struct letter *l = item->sprite->data;
    struct rendered *r;
    int phase_x, phase_y;

    *left = place(item->x + SCREEN_WIDTH, t->w, SCREEN_WIDTH, &phase_x) - t->w;         /* never below 0 */
    *top = place(item->y + SCREEN_HEIGHT, t->h, SCREEN_HEIGHT, &phase_y) - t->h;
    for (r = l->rendered; r; r = r->next)
        if (r->w == t->w && r->h == t->h && r->phase_x == phase_x && r->phase_y == phase_y)
            return r;
    if (!make)
        return NULL;
    r = calloc(1, sizeof *r);
    r->w = t->w;
    r->h = t->h;
    r->phase_x = phase_x;
    r->phase_y = phase_y;
    r->across = item->sprite->w * t->w / SCREEN_WIDTH + 2;
    r->down = item->sprite->h * t->h / SCREEN_HEIGHT + 2;
    pthread_mutex_init(&r->lock, NULL);
    r->next = l->rendered;
    return l->rendered = r;
}

static void prepare(const struct hd_item *item, const struct hd_target *t)
{
    struct letter *l = item->sprite->data;
    int left, top;

    if (!l->shape)
        l->shape = make_shape(l->values, item->sprite->w, item->sprite->h);
    find_rendered(item, t, 1, &left, &top);
}

static void draw(const struct hd_item *item, const struct hd_target *t)
{
    const struct letter *l = item->sprite->data;
    uint32_t tones[(LAST_VALUE - BODY) * TONES + 1];
    struct rendered *r;
    int left, top, x0, x1, y0, y1;

    if (hd_exact) {
        hd_squares(t, item, l->values, item->sprite->w, item->shade);
        return;
    }
    r = find_rendered(item, t, 0, &left, &top);
    if (!r)
        return;
    pthread_mutex_lock(&r->lock);
    if (!r->ready)
        render(l->shape, r), r->ready = 1;
    pthread_mutex_unlock(&r->lock);
    for (int i = 0; i <= (LAST_VALUE - BODY) * TONES; i++) {
        int v = item->shade + BODY + i / TONES, f = i % TONES;
        uint32_t a = t->colours[v & 255], b = t->colours[v + (f != 0) & 255], c = 0;

        for (int k = 0; k < 24; k += 8)
            c |= ((a >> k & 255) * (TONES - f) + (b >> k & 255) * f + TONES / 2) / TONES << k;
        tones[i] = c;
    }
    x0 = t->column[t->clip.l], x1 = t->column[t->clip.r];
    y0 = t->row[t->clip.t], y1 = t->row[t->clip.b];
    x0 = x0 > left ? x0 : left;
    y0 = y0 > top ? y0 : top;
    x1 = x1 < left + r->across ? x1 : left + r->across;
    y1 = y1 < top + r->down ? y1 : top + r->down;
    for (int y = y0; y < y1; y++) {
        const unsigned char *p = r->pixels + 2 * ((y - top) * r->across + x0 - left);
        uint32_t *to = t->pixels + y * t->w + x0;

        for (int x = x0; x < x1; x++, p += 2, to++) {
            uint32_t c = tones[p[1]], d = *to, out = 0;

            if (!p[0])
                continue;
            for (int k = 0; k < 24; k += 8)
                out |= ((c >> k & 255) * p[0] + (d >> k & 255) * (255 - p[0]) + 127) / 255 << k;
            *to = out;
        }
    }
}

void hd_note_glyph(struct hd_surface *s, const unsigned char *glyph, int w, int h, int x, int y, struct hd_rect clip,
                   int colour)
{
    struct hd_sprite *sprite;

    if (w > MOST_W || h > MOST_H)
        return;
    sprite = hd_drawn_sprite(hd_key(KIND + (w << 8 | h), glyph, w * h), w, h);
    if (!sprite->draw) {
        struct letter *l = calloc(1, sizeof *l);

        l->values = malloc(w * h);
        memcpy(l->values, glyph, w * h);
        sprite->data = l;
        sprite->prepare = prepare;
        sprite->draw = draw;
    }
    hd_note_drawn(s, sprite, x, y, clip, colour);
}
