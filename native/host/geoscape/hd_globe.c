/*
 * The globe, drawn again for every pixel of the window: see hd_globe.h.
 *
 * Each pixel is taken back to its place on the sphere. Which of the 666
 * polygons of WORLD.DAT lie there follows from a grid on the six faces of a
 * cube, made once; later polygons cover earlier ones, as in the game. The
 * colours of a kind of land are those of its picture in TEXTURE.DAT, in the
 * same amounts, spread by noise that is fixed to the globe. The edges of the
 * polygons are moved by the same noise by less than half an original pixel.
 */
#pragma GCC target("fpmath=sse")
#pragma GCC optimize("fast-math")
#include <emmintrin.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../hd_shapes.h"
#include "hd_globe.h"

#define TURN            2880            /* longitudes, 1/8 degree */
#define UNIT            (2 * M_PI / TURN)
#define CENTRE_X        128             /* of the disc: the middle of this pixel */
#define CENTRE_Y        100
#define LAND_SHIFT      0.25            /* the game rounds the corners of the land down, the marks to the nearest */
#define VIEW_W          256
#define POLYGONS        666
#define KINDS           13
#define TEXTURE         32              /* pixels each way */
#define NEAR_ZOOM       180             /* the pictures of the land for three zooms */
#define MID_ZOOM        450
#define BORDER_ZOOM     90              /* from above this on */
#define BORDER_COLOUR   0xa2
#define BORDER_WIDTH    0.75
#define MOST_BORDERS    1000
#define SEA             208             /* where day turns to night; 15 shades each way */
#define SEA_STEPS       15.5
#define SEA_FADE        90
#define SHINE           0x5080d0        /* of the sea, below the sun */
#define FINE_WINDOW     0.14            /* original pixels for one of the window: 7 or more for each */
#define CELLS           128             /* of the grid, each way on a face */
#define COARSE          8               /* of them, looked through first */
#define SNAPSHOTS       8               /* views that are remembered */
#define VOLUME          64              /* the noise */
#define FINE            3.7             /* the second noise, against the first */
#define GRAIN           1.9             /* original pixels for one step of the first noise */
#define RAGGED          0.45            /* the edges of the land, original pixels */
#define GROWN           0.3             /* no gaps between neighbours */
#define SOFT            1.6             /* from one kind of land to another */
#define ROWS            32              /* the colours of a kind: which ramp */
#define TONES           64              /* how bright */
#define BANDS           9               /* day to night */
#define LIGHT_STEPS     1024
#define NO_SPOT         -1
#define REGIONS         11              /* draw_cities */
#define CITY            3
#define SLOTS           50              /* draw_slot_markers */
#define KIND_LANDED     6
#define PARTS           8               /* of a pixel, for the places of marks */
#define MARK            7               /* pixels each way around a mark */
#define CITY_SHAPE      4
#define CITY_RIM        0xe
#define CITY_MIDDLE     0xb
#define MARK_KIND       0x6d61726b      /* start of the keys */

/* the game's */
extern short globe_radius, globe_tilt, globe_rotation, time_longitude, detail_layers;
extern short place_spots[][6][10][4];   /* region, kind of place; longitude, latitude, size */
extern short globe_lines[], marker_colour[], marker_shape[];
extern unsigned char *texture_data, *location, *craftlist;
extern struct __attribute__((packed)) { short corner[4][2], kind, unused; } *world_recs;
void setup_globe_angles(void);

typedef struct { float x, y, z; } vec;

static float dot(vec a, vec b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

static vec to_unit(double lon, double lat)
{
    return (vec){cos(lat * UNIT) * sin(lon * UNIT), cos(lat * UNIT) * cos(lon * UNIT), sin(lat * UNIT)};
}

static vec unit_cross(vec a, vec b)
{
    vec c = {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    float n = sqrtf(dot(c, c));

    return n > 0 ? (vec){c.x / n, c.y / n, c.z / n} : (vec){0, 0, 0};
}

/* ------------------------------------------------------------ polygons */

/* the edges as planes through the middle of the globe; hollow: the last two meet in a corner that points inwards */
static struct polygon { vec edge[4]; int count, hollow, kind; } polygons[POLYGONS];
static int polygon_count;
static unsigned cell_start[6 * CELLS * CELLS + 1];
static unsigned short *cell_list;

/* how far inside, in radians */
static float inside(const struct polygon *p, vec v)
{
    float d = dot(p->edge[0], v);
    int plain = p->hollow ? p->count - 2 : p->count;

    for (int i = 1; i < plain; i++) {
        float e = dot(p->edge[i], v);

        d = d < e ? d : e;
    }
    if (p->hollow) {
        float e = dot(p->edge[p->count - 2], v), f = dot(p->edge[p->count - 1], v);

        e = e > f ? e : f;
        d = d < e ? d : e;
    }
    return d;
}

static void make_polygons(void)
{
    polygon_count = 0;
    for (int i = 0; i < POLYGONS; i++) {
        struct polygon *p = &polygons[polygon_count];
        vec corner[4], middle = {0, 0, 0}, edge[4];
        int n = 0, all = world_recs[i].corner[3][0] == -1 ? 3 : 4, sign[4], positive = 0, inward = -1;

        for (int k = 0; k < all; k++) {
            vec v = to_unit(world_recs[i].corner[k][0], world_recs[i].corner[k][1]);

            if (n && dot(v, corner[n - 1]) > 0.9999999f || k == all - 1 && n && dot(v, corner[0]) > 0.9999999f)
                continue;
            corner[n++] = v;
            middle.x += v.x, middle.y += v.y, middle.z += v.z;
        }
        if (n < 3)
            continue;
        for (int k = 0; k < n; k++)
            edge[k] = unit_cross(corner[k], corner[(k + 1) % n]);
        for (int k = 0; k < n; k++) {           /* the turn at each corner */
            sign[k] = dot(edge[(k + n - 1) % n], corner[(k + 1) % n]) > 0;
            positive += sign[k];
        }
        if (n == 4 && (positive == 1 || positive == 3))
            for (int k = 0; k < n; k++)
                if (sign[k] == (positive == 1))
                    inward = k;
        for (int k = 0; k < n; k++) {
            vec e = edge[inward < 0 ? k : (inward + 1 + k) % n];        /* those at the corner `inward` come last */

            if (2 * positive < n)
                e = (vec){-e.x, -e.y, -e.z};
            p->edge[k] = e;
        }
        p->count = n;
        p->hollow = inward >= 0;
        p->kind = world_recs[i].kind;
        polygon_count++;
    }
}

static vec on_face(int face, double u, double v)
{
    double n = 1 / sqrt(1 + u * u + v * v);
    double s = face & 1 ? -n : n;

    return face < 2 ? (vec){s, u * n, v * n} : face < 4 ? (vec){u * n, s, v * n} : (vec){u * n, v * n, s};
}

static void make_cells(void)
{
    const double margin = 3.0 / BORDER_ZOOM;    /* 3 original pixels on the smallest globe */
    unsigned room = 1 << 18, n = 0;

    cell_list = malloc(room * sizeof *cell_list);
    for (int face = 0; face < 6; face++)
        for (int cy = 0; cy < CELLS; cy++) {
            static unsigned short near[CELLS / COARSE][POLYGONS];
            static int near_count[CELLS / COARSE];

            for (int b = 0; cy % COARSE == 0 && b < CELLS / COARSE; b++) {
                vec v = on_face(face, (b + 0.5) * COARSE * 2 / CELLS - 1, (cy + COARSE / 2.0) * 2 / CELLS - 1);

                near_count[b] = 0;
                for (int i = 0; i < polygon_count; i++)
                    if (inside(&polygons[i], v) > -(COARSE * M_SQRT2 / CELLS + margin))
                        near[b][near_count[b]++] = i;
            }
            for (int cx = 0; cx < CELLS; cx++) {
                vec v = on_face(face, (cx + 0.5) * 2 / CELLS - 1, (cy + 0.5) * 2 / CELLS - 1);
                unsigned from = n;

                if (n + POLYGONS > room)
                    cell_list = realloc(cell_list, (room *= 2) * sizeof *cell_list);
                cell_start[(face * CELLS + cy) * CELLS + cx] = n;
                for (int i = 0; i < near_count[cx / COARSE]; i++) {
                    float d = inside(&polygons[near[cx / COARSE][i]], v);

                    if (d > M_SQRT2 / CELLS + margin)
                        n = from;               /* covers all of the cell */
                    if (d > -(M_SQRT2 / CELLS + margin))
                        cell_list[n++] = near[cx / COARSE][i];
                }
            }
        }
    cell_start[6 * CELLS * CELLS] = n;
}

static int cell_of(vec v)
{
    float ax = fabsf(v.x), ay = fabsf(v.y), az = fabsf(v.z), a, b, m;
    int face, cx, cy;

    if (ax >= ay && ax >= az)
        face = v.x < 0, m = ax, a = v.y, b = v.z;
    else if (ay >= az)
        face = 2 + (v.y < 0), m = ay, a = v.x, b = v.z;
    else
        face = 4 + (v.z < 0), m = az, a = v.x, b = v.y;
    m = CELLS / 2 / m;
    cx = a * m + CELLS / 2;
    cy = b * m + CELLS / 2;
    cx = cx >= CELLS ? CELLS - 1 : cx;
    cy = cy >= CELLS ? CELLS - 1 : cy;
    return (face * CELLS + cy) * CELLS + cx;
}

/* ------------------------------------------------------------ noise */

/* four values for each place, each evenly spread over 0 to 255: two for the colours, two more for the edges */
static uint32_t volume[VOLUME][VOLUME][VOLUME];

static int by_value(const void *a, const void *b)
{
    float x = **(float *const *)a, y = **(float *const *)b;

    return x < y ? -1 : x > y;
}

static void make_volume(void)
{
    enum { ALL = VOLUME * VOLUME * VOLUME };
    float *field = malloc(ALL * sizeof *field), *next = malloc(ALL * sizeof *next), *sum = malloc(ALL * sizeof *sum);
    float **order = malloc(ALL * sizeof *order);
    static const int step[3] = {1, VOLUME, VOLUME * VOLUME};
    uint32_t seed = 1;

    memset(volume, 0, sizeof volume);
    for (int channel = 0; channel < 4; channel++) {
        memset(sum, 0, ALL * sizeof *sum);
        for (int size = 1; size <= 4; size *= 2) {      /* coarse and fine together */
            double square = 0;

            for (int i = 0; i < ALL; i++) {
                seed = seed * 1664525 + 1013904223;
                field[i] = (int)(seed >> 8) / 8388608.0 - 1;
            }
            for (int pass = 0; pass < 3 * size * size; pass++) {        /* soften, round the edges of the cube */
                int s = step[pass % 3];

                for (int i = 0; i < ALL; i++) {
                    int at = i / s % VOLUME, before = at ? i - s : i + s * (VOLUME - 1);
                    int after = at < VOLUME - 1 ? i + s : i - s * (VOLUME - 1);

                    next[i] = (field[before] + 2 * field[i] + field[after]) / 4;
                }
                float *t = field;
                field = next;
                next = t;
            }
            for (int i = 0; i < ALL; i++)
                square += field[i] * field[i];
            square = sqrt(square / ALL);
            for (int i = 0; i < ALL; i++)
                sum[i] += field[i] / square * (channel == 0 ? 1.0 : size);
        }
        for (int i = 0; i < ALL; i++)
            order[i] = &sum[i];
        qsort(order, ALL, sizeof *order, by_value);
        for (int i = 0; i < ALL; i++)
            volume[0][0][order[i] - sum] |= (uint32_t)(i / (ALL / 256)) << 8 * channel;
    }
    free(field);
    free(next);
    free(sum);
    free(order);
}

/* the four values at a place, 0 to 255 * 128 */
static __m128i noise(float x, float y, float z)
{
    int ix = floorf(x), iy = floorf(y), iz = floorf(z);
    __m128i fx = _mm_set1_epi16((x - ix) * 32767), fy = _mm_set1_epi16((y - iy) * 32767), fz = _mm_set1_epi16((z - iz) * 32767);
    const __m128i zero = _mm_setzero_si128();
    __m128i plane[2];
    int x0 = ix & VOLUME - 1, x1 = ix + 1 & VOLUME - 1;

    for (int k = 0; k < 2; k++) {
        const uint32_t *r0 = volume[iz + k & VOLUME - 1][iy & VOLUME - 1], *r1 = volume[iz + k & VOLUME - 1][iy + 1 & VOLUME - 1];
        __m128i a = _mm_unpacklo_epi8(_mm_unpacklo_epi32(_mm_cvtsi32_si128(r0[x0]), _mm_cvtsi32_si128(r1[x0])), zero);
        __m128i b = _mm_unpacklo_epi8(_mm_unpacklo_epi32(_mm_cvtsi32_si128(r0[x1]), _mm_cvtsi32_si128(r1[x1])), zero);
        __m128i row, other;

        a = _mm_slli_epi16(a, 6);
        b = _mm_slli_epi16(b, 6);
        row = _mm_add_epi16(a, _mm_slli_epi16(_mm_mulhi_epi16(_mm_sub_epi16(b, a), fx), 1));
        other = _mm_unpackhi_epi64(row, row);
        plane[k] = _mm_add_epi16(row, _mm_slli_epi16(_mm_mulhi_epi16(_mm_sub_epi16(other, row), fy), 1));
    }
    return _mm_add_epi16(plane[0], _mm_slli_epi16(_mm_mulhi_epi16(_mm_sub_epi16(plane[1], plane[0]), fz), 1));
}

#define FULL (255 * 64)                 /* the largest value of `noise` */

/* ------------------------------------------------------------ colours */

/* [kind][row][tone][band], for the palette and the zoom of `made_for` */
static uint32_t land[KINDS][ROWS][TONES][BANDS + 1];
static uint32_t sea[2 * 16 * 16 + 1];
static uint64_t made_for;
static unsigned char even[256];         /* a mean of two evenly spread values, evenly spread again */
static float band_of[LIGHT_STEPS + 1];  /* from the cosine of the distance to the longitude of noon */

static int brightness(uint32_t c) { return (c >> 16 & 255) * 3 + (c >> 8 & 255) * 6 + (c & 255); }

static void make_colours(const uint32_t *colours, int zoom)
{
    for (int kind = 0; kind < KINDS; kind++) {
        const unsigned char *picture = texture_data + (kind + zoom * KINDS) * TEXTURE * TEXTURE;
        int amount[256] = {0}, ramp_amount[16] = {0}, order[16], ramps = 0;
        double bright[16] = {0};
        static uint32_t sharp[ROWS][TONES][BANDS + 1];

        for (int i = 0; i < TEXTURE * TEXTURE; i++)
            amount[picture[i]]++;
        for (int c = 0; c < 256; c++)
            ramp_amount[c >> 4] += amount[c], bright[c >> 4] += amount[c] * (double)brightness(colours[c]);
        for (int r = 0; r < 16; r++)
            if (ramp_amount[r]) {
                int at = ramps++;

                for (bright[r] /= ramp_amount[r]; at > 0 && bright[order[at - 1]] > bright[r]; at--)
                    order[at] = order[at - 1];
                order[at] = r;
            }
        for (int row = 0; row < ROWS; row++) {
            int r = 0, sum = ramp_amount[order[0]], want = (row * 2 + 1) * TEXTURE * TEXTURE / (2 * ROWS), sorted[16];

            while (sum <= want && r < ramps - 1)
                sum += ramp_amount[order[++r]];
            r = order[r];
            for (int i = 0; i < 16; i++) {      /* the colours of the ramp from dark to bright */
                int at = i;

                for (; at > 0 && brightness(colours[sorted[at - 1]]) > brightness(colours[r * 16 + i]); at--)
                    sorted[at] = sorted[at - 1];
                sorted[at] = r * 16 + i;
            }
            for (int tone = 0; tone < TONES; tone++) {
                /* between the middles of the steps, so that it has no steps */
                double place = (tone + 0.5) / TONES * ramp_amount[r], before = 0, last = -1;
                int a = -1, b = -1;
                double part = 0;

                for (int i = 0; i < 16; i++) {
                    double middle = before + amount[sorted[i]] / 2.0;

                    if (!amount[sorted[i]])
                        continue;
                    a = b, b = sorted[i];
                    if (middle >= place) {
                        part = last < 0 ? 1 : (place - last) / (middle - last);
                        break;
                    }
                    before += amount[sorted[i]];
                    last = middle;
                    part = 1;
                }
                a = a < 0 ? b : a;
                for (int band = 0; band <= BANDS; band++) {
                    int k = band < BANDS ? band : BANDS - 1;

                    sharp[row][tone][band] = hd_mix(colours[a + k & 255], colours[b + k & 255], part * 256);
                }
            }
        }
        for (int row = 0; row < ROWS; row++)    /* no hard edge between two ramps */
            for (int i = 0; i < TONES * (BANDS + 1); i++) {
                int tone = i / (BANDS + 1), k = i % (BANDS + 1);
                uint32_t up = sharp[row ? row - 1 : 0][tone][k], down = sharp[row < ROWS - 1 ? row + 1 : row][tone][k];

                land[kind][row][tone][k] = hd_mix(sharp[row][tone][k], hd_mix(up, down, 128), 128);
            }
    }
    for (int i = 0; i <= 2 * 16 * 16; i++) {
        double c = SEA - 16 + i / 16.0;

        sea[i] = hd_between(colours, c < SEA - 16 ? SEA - 16 : c > SEA + 15 ? SEA + 15 : c);
    }
}

static void make_light(void)
{
    /* the middles of the bands of lon_band; the dark side is the mirror image */
    static const float at[] = {440, 550, 630, 685, 720};

    for (int i = 0; i <= LIGHT_STEPS; i++) {
        double d = acos(i * 2.0 / LIGHT_STEPS - 1) / UNIT, near = d > 720 ? 1440 - d : d, band = 0;

        for (int k = 0; k < 4; k++)
            if (near > at[k])
                band = k + fmin(1, (near - at[k]) / (at[k + 1] - at[k]));
        band_of[i] = d > 720 ? 8 - band : band;
    }
    for (int i = 0; i < 256; i++) {             /* the sum of 0.45 and 0.55 of two even values: nearly a triangle */
        double x = i / 255.0;

        even[i] = 255 * (x < 0.5 ? 2 * x * x : 1 - 2 * (1 - x) * (1 - x));
    }
}

/* ------------------------------------------------------------ the globe */

struct snapshot {
    short radius, tilt, rotation, noon, has_borders;    /* the view */
    short unused;
    float m[3][3];                      /* from the screen (right, down, to the viewer) to the globe */
    vec sun;
    int zoom, border_count;
    struct { float x0, y0, x1, y1; } *border;
};

static int on_screen(const struct snapshot *g, vec v, double *x, double *y)
{
    *x = (g->m[0][0] * v.x + g->m[1][0] * v.y + g->m[2][0] * v.z) * g->radius;
    *y = (g->m[0][1] * v.x + g->m[1][1] * v.y + g->m[2][1] * v.z) * g->radius;
    return g->m[0][2] * v.x + g->m[1][2] * v.y + g->m[2][2] * v.z >= 0;
}

static void find_borders(struct snapshot *g)
{
    const short *p = globe_lines;
    vec last = {0, 0, 0};

    g->border_count = 0;
    while (*p != -2 && g->border_count < MOST_BORDERS) {
        int is_new = *p == -1;
        vec from = last, to;
        double x0, y0, x1, y1;

        if (is_new) {
            from = to_unit(p[1], p[2]);
            p += 3;
        }
        last = to = to_unit(p[0], p[1]);
        p += 2;
        if (!on_screen(g, from, &x0, &y0) || !on_screen(g, to, &x1, &y1))
            continue;
        g->border[g->border_count].x0 = x0 + CENTRE_X + 0.5 - LAND_SHIFT;
        g->border[g->border_count].y0 = y0 + CENTRE_Y + 0.5 - LAND_SHIFT;
        g->border[g->border_count].x1 = x1 + CENTRE_X + 0.5 - LAND_SHIFT;
        g->border[g->border_count++].y1 = y1 + CENTRE_Y + 0.5 - LAND_SHIFT;
    }
}

static void set_view(struct snapshot *g)
{
    double t = globe_tilt * UNIT, r = globe_rotation * UNIT, ct = cos(t), st = sin(t), cr = cos(r), sr = sin(r);
    vec sun = to_unit(time_longitude, 0);

    g->radius = globe_radius;
    g->tilt = globe_tilt;
    g->rotation = globe_rotation;
    g->noon = time_longitude;
    g->has_borders = detail_layers != 0 && globe_radius > BORDER_ZOOM;
    g->zoom = globe_radius < NEAR_ZOOM ? 2 : globe_radius < MID_ZOOM ? 1 : 0;
    g->sun = sun;
    /* project_point turned round */
    g->m[0][0] = cr, g->m[0][1] = -st * sr, g->m[0][2] = -ct * sr;
    g->m[1][0] = sr, g->m[1][1] = st * cr, g->m[1][2] = ct * cr;
    g->m[2][0] = 0, g->m[2][1] = ct, g->m[2][2] = -st;
}

static void globe_prepare(const struct hd_item *item, const struct hd_target *t)
{
    const struct snapshot *g = item->sprite->data;
    uint64_t key = hd_key(g->zoom, t->colours, 256 * sizeof *t->colours);

    if (key == made_for)
        return;
    make_colours(t->colours, g->zoom);
    made_for = key;
}

/* the colour of the land at v, and how much of the pixel is land, 0 to 256; is_plain: no coast near */
static uint32_t land_at(const struct snapshot *g, vec v, float light, float pixel, int *amount, int *is_plain)
{
    unsigned cell = cell_of(v), from = cell_start[cell], to = cell_start[cell + 1];
    float scale = exp2f(roundf(log2f(g->radius / GRAIN))), most = -9, left = 1, r = 0, green = 0, b = 0, all = 0;
    float ragged = RAGGED * 2 / FULL / g->radius, rough = ragged * 0.6f, band = 0;
    short n[8], fine[8];
    vec w;
    int row = -1, tone = 0, k = 0, part = 0, value;

    *amount = 0;
    *is_plain = 1;
    if (from == to)
        return 0;
    _mm_storeu_si128((__m128i *)n, noise(v.x * scale, v.y * scale, v.z * scale));
    _mm_storeu_si128((__m128i *)fine, noise(v.y * scale * FINE + 11.3f, v.z * scale * FINE + 5.1f, v.x * scale * FINE + 23.7f));
    w = (vec){v.x + (n[2] - FULL / 2) * ragged + (fine[2] - FULL / 2) * rough,
              v.y + (n[3] - FULL / 2) * ragged + (fine[3] - FULL / 2) * rough,
              v.z + (n[1] - FULL / 2) * ragged + (fine[1] - FULL / 2) * rough};
    while (to-- > from && left > 0.02f) {
        const struct polygon *p = &polygons[cell_list[to]];
        float d = inside(p, w) * g->radius + GROWN, cover;
        uint32_t c;

        most = d > most ? d : most;
        cover = d / SOFT + 0.35f;
        if (d < -pixel)
            continue;
        cover = cover > 1 ? 1 : cover < 0.02f ? 0.02f : cover;
        if (row < 0) {                          /* the noise is the same for all kinds */
            float cosine, height = fabsf(v.z), across = sqrtf(1 - v.z * v.z + 1e-6f), pull;

            value = (n[0] * 115 + fine[0] * 141) / (FULL * 256 / 255);
            tone = even[value < 0 ? 0 : value > 255 ? 255 : value] * TONES / 256;
            value = (n[1] * 100 + fine[1] * 156) / (FULL * 256 / 255);
            row = even[value < 0 ? 0 : value > 255 ? 255 : value] * ROWS / 256;
            cosine = light / across;
            cosine = cosine < -1 ? -1 : cosine > 1 ? 1 : cosine;
            band = band_of[(int)((cosine + 1) * (LIGHT_STEPS / 2))];
            /* near the poles it is neither day nor night */
            pull = height < 0.84f ? 0 : height < 0.899f ? (height - 0.84f) / 0.059f : height < 0.985f ? 1 + (height - 0.899f) / 0.086f
                   : 2 + (height - 0.985f) / 0.0136f;
            band = band < 4 ? fminf(4, band + pull) : fmaxf(4, band - pull);
            k = band;
            part = (band - k) * 256;
        }
        c = hd_mix(land[p->kind % KINDS][row][tone][k], land[p->kind % KINDS][row][tone][k + 1], part);
        cover *= left;
        left -= cover;
        all += cover;
        r += (c >> 16 & 255) * cover, green += (c >> 8 & 255) * cover, b += (c & 255) * cover;
    }
    *is_plain = fabsf(most) > 3 * pixel;
    if (all == 0)
        return 0;
    most = most / pixel + 0.5f;
    *amount = most <= 0 ? 0 : most >= 1 ? 256 : most * 256;
    return (uint32_t)(r / all) << 16 | (uint32_t)(green / all) << 8 | (uint32_t)(b / all);
}

static void draw_borders(const struct snapshot *g, const struct hd_target *t)
{
    float sx = (float)SCREEN_WIDTH / t->w, sy = (float)SCREEN_HEIGHT / t->h, pixel = (sx + sy) / 2;
    const struct hd_rect a = t->clip;

    for (int i = 0; i < g->border_count; i++) {
        float x0 = g->border[i].x0, y0 = g->border[i].y0, x1 = g->border[i].x1, y1 = g->border[i].y1;
        float dx = x1 - x0, dy = y1 - y0, length = dx * dx + dy * dy, l, r, top, b;
        int from_x, to_x, from_y, to_y;

        l = fmaxf(fminf(x0, x1) - 1, a.l), r = fminf(fmaxf(x0, x1) + 1, a.r);
        top = fmaxf(fminf(y0, y1) - 1, a.t), b = fminf(fmaxf(y0, y1) + 1, a.b);
        if (l >= r || top >= b)
            continue;
        from_x = fmaxf(l / sx, t->column[a.l]), to_x = fminf(r / sx + 1, t->column[a.r]);
        from_y = fmaxf(top / sy, t->row[a.t]), to_y = fminf(b / sy + 1, t->row[a.b]);
        for (int y = from_y; y < to_y; y++)
            for (int x = from_x; x < to_x; x++) {
                float u = (x + 0.5f) * sx - x0, v = (y + 0.5f) * sy - y0, along = length > 0 ? (u * dx + v * dy) / length : 0, cover;

                along = along < 0 ? 0 : along > 1 ? 1 : along;
                u -= along * dx, v -= along * dy;
                cover = (BORDER_WIDTH / 2 - sqrtf(u * u + v * v)) / pixel + 0.5f;
                if (cover > 0)
                    t->pixels[y * t->w + x] = hd_mix(t->pixels[y * t->w + x], t->colours[BORDER_COLOUR], cover > 1 ? 230 : cover * 230);
            }
    }
}

/* the same for all pixels of a view */
struct looking { const struct snapshot *g; float pixel, scale; vec shine; };

/* what is at x, y (original pixels from the middle of the disc), with how much of the pixel is on the globe in the highest byte */
static uint32_t globe_at(const struct looking *look, float x, float y, int *is_plain)
{
    const struct snapshot *g = look->g;
    float radius = g->radius, rim = radius + 0.5f, square = x * x + y * y, u, v, s, z, light, edge = 1, glow;
    uint32_t c, over;
    int amount, at;
    vec p;

    *is_plain = 0;
    if (square > (rim + look->pixel) * (rim + look->pixel))
        return 0;
    if (square > (rim - 3 * look->pixel) * (rim - 3 * look->pixel)) {
        edge = (rim - sqrtf(square)) / look->pixel + 0.5f;
        if (edge <= 0)
            return 0;
    }
    u = (x + (float)LAND_SHIFT) / radius, v = (y + (float)LAND_SHIFT) / radius;
    s = u * u + v * v;
    if (s > 0.99999f) {
        s = sqrtf(0.99999f / s);
        u *= s, v *= s;
        s = 0.99999f;
    }
    z = sqrtf(1 - s);
    p.x = g->m[0][0] * u + g->m[0][1] * v + g->m[0][2] * z;
    p.y = g->m[1][0] * u + g->m[1][1] * v + g->m[1][2] * z;
    p.z = g->m[2][0] * u + g->m[2][1] * v + g->m[2][2] * z;
    light = dot(p, g->sun);
    over = land_at(g, p, light, look->pixel, &amount, is_plain);
    if (edge != 1)
        *is_plain = 0;
    if (amount < 256) {
        short wave[8];

        s = -light * SEA_FADE;
        s = s < -(float)SEA_STEPS ? -(float)SEA_STEPS : s > (float)SEA_STEPS ? (float)SEA_STEPS : s;
        _mm_storeu_si128((__m128i *)wave, noise(p.x * look->scale, p.y * look->scale, p.z * look->scale));
        s += (wave[1] - FULL / 2) * (0.9f / FULL);
        at = (s + 16) * 16;
        c = sea[at < 0 ? 0 : at > 2 * 16 * 16 ? 2 * 16 * 16 : at];
        glow = dot(p, look->shine);
        if (glow > 0.8f && light > 0) {
            glow = (glow - 0.8f) * 5;
            c = hd_mix(c, SHINE, glow * glow * fminf(light * 4, 1) * 60);
        }
        over = hd_mix(c, over, amount);
    }
    return over & 0xffffff | (uint32_t)(edge < 1 ? edge * 255 : 255) << 24;
}

static void globe_draw(const struct hd_item *item, const struct hd_target *t)
{
    const struct snapshot *g = item->sprite->data;
    float sx = (float)SCREEN_WIDTH / t->w, sy = (float)SCREEN_HEIGHT / t->h, n;
    struct looking look = {g, (sx + sy) / 2, g->radius / 7.0f, {g->sun.x + g->m[0][2], g->sun.y + g->m[1][2], g->sun.z + g->m[2][2]}};
    int x0 = t->column[t->clip.l], x1 = t->column[t->clip.r], y0 = t->row[t->clip.t], y1 = t->row[t->clip.b];
    /* in large windows two pixels each way are one, except at coasts: nothing in the land is so small */
    int step = look.pixel < FINE_WINDOW ? 2 : 1;

    look.shine.x += 1e-6f;              /* half way from the sun to the viewer */
    n = sqrtf(dot(look.shine, look.shine));
    look.shine = (vec){look.shine.x / n, look.shine.y / n, look.shine.z / n};
    for (int yy = y0; yy < y1; yy += step)
        for (int xx = x0; xx < x1; xx += step) {
            int is_plain = 0, down = yy + step <= y1 ? step : 1, across = xx + step <= x1 ? step : 1;
            uint32_t c = 0;

            if (step > 1)
                c = globe_at(&look, (xx + across / 2.0f) * sx - CENTRE_X - 0.5f, (yy + down / 2.0f) * sy - CENTRE_Y - 0.5f, &is_plain);
            for (int k = 0; k < down * across; k++) {
                int px = xx + k % across, py = yy + k / across, plain;
                uint32_t *to = &t->pixels[py * t->w + px];

                if (!is_plain)
                    c = globe_at(&look, (px + 0.5f) * sx - CENTRE_X - 0.5f, (py + 0.5f) * sy - CENTRE_Y - 0.5f, &plain);
                *to = c >> 24 == 255 ? c & 0xffffff : hd_mix(*to, c & 0xffffff, c >> 24);
            }
        }
    if (g->has_borders)
        draw_borders(g, t);
}

void hd_note_globe(struct hd_surface *s)
{
    static struct hd_sprite views[SNAPSHOTS];
    static unsigned next;
    static int ready;
    struct snapshot now = {0};

    if (!ready) {
        ready = 1;
        make_polygons();
        make_cells();
        make_volume();
        make_light();
    }
    setup_globe_angles();                       /* the game does it next; it gives time_longitude */
    set_view(&now);
    for (int i = 0; i < SNAPSHOTS; i++)
        if (views[i].draw && !memcmp(views[i].data, &now, offsetof(struct snapshot, unused))) {
            hd_note_drawn(s, &views[i], 0, 0, (struct hd_rect){0, 0, VIEW_W, SCREEN_HEIGHT}, 0);
            return;
        }
    struct hd_sprite *view = &views[next++ % SNAPSHOTS];

    if (!view->data) {
        view->data = calloc(1, sizeof now);
        ((struct snapshot *)view->data)->border = malloc(MOST_BORDERS * sizeof *now.border);
    }
    now.border = ((struct snapshot *)view->data)->border;
    if (now.has_borders)
        find_borders(&now);
    memcpy(view->data, &now, sizeof now);
    view->w = SCREEN_WIDTH;
    view->h = SCREEN_HEIGHT;
    view->number = hd_new_number();
    view->prepare = globe_prepare;
    view->draw = globe_draw;
    hd_note_drawn(s, view, 0, 0, (struct hd_rect){0, 0, VIEW_W, SCREEN_HEIGHT}, 0);
}

/* ------------------------------------------------------------ marks */

struct mark { int shape; float x, y; };         /* from the corner of its box */

/* how far outside of the mark, in original pixels; the shapes are those of marker_glyphs, 3 x 3 pixels */
static float outside(int shape, float x, float y)
{
    float ax = fabsf(x), ay = fabsf(y), big = ax > ay ? ax : ay, small = ax < ay ? ax : ay;

    switch (shape) {
    case 0:                             /* an upright cross */
        return fmaxf(big - 1.6f, small - 0.42f);
    case 1:                             /* a slanting one */
        return fmaxf((ax + ay) * (float)M_SQRT1_2 - 1.95f, fabsf(ax - ay) * (float)M_SQRT1_2 - 0.42f);
    case 2:                             /* a square */
        return fabsf(big - 1.15f) - 0.4f;
    case 3:                             /* one on its corner */
        return fabsf((ax + ay) * (float)M_SQRT1_2 - 1.05f) - 0.38f;
    default:                            /* a city: round */
        return sqrtf(x * x + y * y) - 1.55f;
    }
}

static void mark_draw(const struct hd_item *item, const struct hd_target *t)
{
    const struct mark *m = item->sprite->data;
    float sx = (float)SCREEN_WIDTH / t->w, sy = (float)SCREEN_HEIGHT / t->h, pixel = (sx + sy) / 2;

    for (int yy = t->row[t->clip.t]; yy < t->row[t->clip.b]; yy++)
        for (int xx = t->column[t->clip.l]; xx < t->column[t->clip.r]; xx++) {
            float x = (xx + 0.5f) * sx - item->x - m->x, y = (yy + 0.5f) * sy - item->y - m->y;
            float far = outside(m->shape, x, y), cover = 0.5f - far / pixel, halo = 0.45f - far;
            uint32_t *to = &t->pixels[yy * t->w + xx];

            if (halo > 0 && m->shape != CITY_SHAPE)     /* a thin shadow, or it is lost on bright land */
                *to = hd_mix(*to, 0, fminf(halo / 0.45f, 1) * 110);
            if (cover <= 0)
                continue;
            *to = hd_mix(*to, t->colours[item->shade], cover > 1 ? 256 : cover * 256);
            if (m->shape == CITY_SHAPE) {
                cover = (0.75f - sqrtf(x * x + y * y)) / pixel + 0.5f;
                if (cover > 0)
                    *to = hd_mix(*to, t->colours[CITY_MIDDLE], cover > 1 ? 256 : cover * 256);
            }
        }
}

static void note_mark(struct hd_surface *s, int shape, int lon, int lat, int colour)
{
    const struct hd_rect view = {0, 0, VIEW_W + 1, SCREEN_HEIGHT};
    struct snapshot g;
    struct hd_sprite *sprite;
    double x, y;
    int px, py, key[3];

    set_view(&g);
    if (!on_screen(&g, to_unit(lon, lat), &x, &y))
        return;
    x += CENTRE_X + 0.5 - LAND_SHIFT;
    y += CENTRE_Y + 0.5 - LAND_SHIFT;
    if (x < -MARK || y < -MARK || x > VIEW_W + MARK || y > SCREEN_HEIGHT + MARK)
        return;
    px = floor(x * PARTS + 0.5);
    py = floor(y * PARTS + 0.5);
    key[0] = shape, key[1] = px & PARTS - 1, key[2] = py & PARTS - 1;
    sprite = hd_drawn_sprite(hd_key(MARK_KIND, key, sizeof key), MARK, MARK);
    if (!sprite->draw) {
        struct mark *m = malloc(sizeof *m);

        *m = (struct mark){shape, MARK / 2 + (float)key[1] / PARTS, MARK / 2 + (float)key[2] / PARTS};
        sprite->data = m;
        sprite->draw = mark_draw;
    }
    hd_note_drawn(s, sprite, (px >> 3) - MARK / 2, (py >> 3) - MARK / 2, view, colour);
}

void hd_note_cities(struct hd_surface *s)
{
    for (int region = 0; region < REGIONS; region++)
        for (int spot = 0; spot < 10 && region != 1 && region != 2; spot++) {
            const short *place = place_spots[region][CITY][spot];

            if (place[0] == NO_SPOT)
                break;
            note_mark(s, CITY_SHAPE, place[0], place[1], CITY_RIM);
        }
}

void hd_note_markers(struct hd_surface *s, int colour_offset)
{
    for (int i = 0; i < SLOTS; i++) {
        const unsigned char *slot = location + 20 * i, *unit = craftlist + 104 * slot[1];
        int kind = slot[0];

        if (!kind || slot[16] & 1 || kind == 2 && unit[100] & 1)
            continue;
        if (kind == 1 && !*(const short *)(unit + 12))
            kind = KIND_LANDED;
        note_mark(s, marker_shape[kind], *(const short *)(slot + 2), *(const short *)(slot + 4), marker_colour[kind] + colour_offset);
    }
}
