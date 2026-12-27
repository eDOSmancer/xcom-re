/* The large pictures of the high-resolution view: found, scaled to the window and darkened. See hd.h, ../HD_FORMAT.md. */
#include <SDL3/SDL.h>
#include <dirent.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "hd.h"

#define MASTER_X        10              /* pixels of a master for one of the original */
#define MASTER_Y        12
#define COLOURS         256
#define LEVELS          256
#define SPREAD          10.0            /* of the darkening table, in steps of brightness */
#define DIRECT_ENTRIES  4096
#define IS_LARGE(m)     ((m)->w * (m)->h > 1000000)    /* a whole screen */
#define KEPT_BYTES      (700u << 20)    /* more than this: what the last picture did not need goes */

const unsigned char *hd_palette;

FILE *dos_fopen(const char *name, const char *mode);

/* the darkening of all pictures of one file, measured on their own colours: parts of a figure must agree */
struct art_file {
    char name[600];
    double count[COLOURS];              /* pixels of each colour */
    unsigned short (*darker)[LEVELS][3];        /* [shade][brightness][red green blue]: factor, 0x8000 = 1 */
};

struct hd_master {
    uint64_t key;
    char *path;
    struct art_file *file;
    int w, h;                           /* of the picture */
    int left, top, across, down;        /* the part of it that is not empty */
    uint32_t *pixels;                   /* that part, loaded when needed; red in the lowest byte */
    int tone, has_mask;                 /* has_mask: 0 not known yet, else 1 or -1 */
    struct hd_master *tones;            /* the same picture in other tones */
    int state;                          /* 1: wanted, 2: loaded, -1: cannot be read */
    unsigned used;
};

struct variant {
    struct hd_master *master;
    int shade, phase_x, phase_y, w, h;
    unsigned used;
    int ready;
    struct hd_image image;
    struct variant *next;
};

static struct hd_master **masters;
static int master_count, master_room;
static struct variant *variants[DIRECT_ENTRIES], **missing;
static int missing_count, missing_room;
static unsigned now_used = 1;
static size_t kept_bytes;

static void throw_away(void);

/* ------------------------------------------------------------ which there are */

static int by_key(const void *a, const void *b)
{
    const struct hd_master *x = *(struct hd_master *const *)a, *y = *(struct hd_master *const *)b;

    return x->key < y->key ? -1 : x->key > y->key;
}

struct hd_master *hd_master_of(uint64_t key, int *height)
{
    struct hd_master wanted = {.key = key}, *p = &wanted, **found;

    found = master_count ? bsearch(&p, masters, master_count, sizeof *masters, by_key) : NULL;
    if (!found)
        return NULL;
    *height = (*found)->h / MASTER_Y;
    return *found;
}

static uint64_t look_key(uint64_t key, int look)
{
    return key ^ look * 0x9e3779b97f4a7c15ull;
}

/* the picture beside a master with what is hair (red) and what skin (green) */
static char *mask_name(const struct hd_master *m, char *name, int size)
{
    snprintf(name, size, "%.*s.mask", (int)strlen(m->path) - 4, m->path);
    return name;
}

struct hd_master *hd_master_look(uint64_t key, int look, int tone, int *height)
{
    struct hd_master *m = look ? hd_master_of(look_key(key, look), height) : NULL, *t;
    char name[1024];

    if (!m)
        m = hd_master_of(key, height);
    if (!m || !tone)
        return m;
    if (!m->has_mask)
        m->has_mask = access(mask_name(m, name, sizeof name), R_OK) ? -1 : 1;
    if (m->has_mask < 0)
        return m;
    for (t = m->tones; t; t = t->tones)
        if (t->tone == tone)
            return t;
    t = calloc(1, sizeof *t);
    t->key = m->key;
    t->path = m->path;
    t->file = m->file;
    t->w = m->w;
    t->h = m->h;
    t->tone = tone;
    t->tones = m->tones;
    return m->tones = t;
}

static unsigned char *whole_file(const char *name, long *size)
{
    FILE *f = dos_fopen(name, "rb");
    unsigned char *data;

    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    *size = ftell(f);
    rewind(f);
    data = malloc(*size + 1);
    data[*size] = 0xff;
    *size = fread(data, 1, *size, f);
    fclose(f);
    return data;
}

static int png_size(const char *path, int *w, int *h)
{
    unsigned char b[24] = {0};
    FILE *f = fopen(path, "rb");
    size_t n;

    if (!f)
        return 0;
    n = fread(b, 1, sizeof b, f);
    fclose(f);
    *w = b[18] << 8 | b[19];
    *h = b[22] << 8 | b[23];
    return n == sizeof b && !memcmp(b + 1, "PNG", 3) && *w && *h;
}

/* the pictures of the interception window: 0 whole, 1 its top and 2 its bottom around the pictures of UFOs, 3 to 10; 11 is 0
   without the colours that run (112 to 127), 12 the blue of 0 as it is where a button is pressed */
int hd_window_cell(const unsigned char *data, int number, unsigned char *pixels, unsigned char *mask)
{
    enum { ALL = 96, TOP = 15, UFO = 52, BOTTOM = 29, LINE = 160 };
    int rows = number == 1 ? TOP : number == 2 ? BOTTOM : number >= 3 && number <= 10 ? UFO : ALL;
    int at = number == 1 ? ALL : number == 2 ? ALL + TOP : number >= 3 && number <= 10 ? ALL + TOP + BOTTOM + (number - 3) * UFO : 0;

    for (int i = 0; i < rows * LINE; i++) {
        int c = data[at * LINE + i];

        mask[i] = number < 11 || (number == 11 ? c < 112 || c > 127 : c >= 80 && c <= 88);
        pixels[i] = !mask[i] ? 0 : number == 12 ? 168 - c : c;
    }
    return rows;
}

static struct hd_sprite *find_window(const unsigned char *data, long size, long number, int w, int h)
{
    static unsigned char pixels[160 * 96], mask[160 * 96];

    if (size != 88960 || number > 12 || hd_window_cell(data, number, pixels, mask) != h || w != 160)
        return NULL;
    return hd_find_pixels(pixels, number < 11 ? NULL : mask, w, h);
}

/* a picture that is not packed as the sprites are; NULL: the file is of another kind */
static struct hd_sprite *other_picture(const char *name, const unsigned char *data, long size, long number, int w, int h)
{
    const char *kind = strrchr(name, '.');
    const unsigned char *pixels = NULL;
    static unsigned char all[SCREEN_PIXELS + 2 * 0x10000], mask[SCREEN_PIXELS + 2 * 0x10000];
    long at = 0, i;

    if (strstr(name, "INTERWIN.DAT"))
        return find_window(data, size, number, w, h);
    if (kind && !strcmp(kind, ".DAT")) {                /* cells of one size, 0 is transparent */
        pixels = data + number * w * h;
        if ((number + 1) * w * h > size)
            return NULL;
        for (int i = 0; i < w * h; i++)
            mask[i] = pixels[i] != 0;
        return hd_find_pixels(pixels, mask, w, h);
    }
    if (number || w != SCREEN_WIDTH || h != SCREEN_HEIGHT)
        return NULL;
    if (size == SCREEN_PIXELS)
        return hd_find_pixels(data, NULL, w, h);
    memset(all, 0, sizeof all);                         /* words: tactical/port/unpack_picture.c */
    memset(mask, 0, sizeof mask);
    for (i = 0; i + 4 <= size;) {
        int what = data[i] | data[i + 1] << 8, bytes = 2 * (data[i + 2] | data[i + 3] << 8);

        i += 4;
        if (what != 0xfffe && what != 0xffff)
            return what == 0xfffd ? hd_find_pixels(all, mask, w, h) : NULL;
        if (at + bytes > (long)sizeof all || what == 0xfffe && i + bytes > size)
            return NULL;
        if (what == 0xfffe) {
            memcpy(all + at, data + i, bytes);
            memset(mask + at, 1, bytes);
            i += bytes;
        }
        at += bytes;
    }
    return i + 2 == size && data[i] == 0xfd && data[i + 1] == 0xff ? hd_find_pixels(all, mask, w, h) : NULL;
}

/* FOLDER/GROUP/FILE/NNN.png are the masters of picture NNN of GROUP/FILE in the game folder, those in .../lookN of a soldier with look N */
static void masters_in(const char *folder, struct art_file *file, int look, const unsigned char *data, long size,
                       const unsigned char *tab, long tab_size)
{
    char path[1024];
    struct dirent *e;
    DIR *d = opendir(folder);

    while (d && (e = readdir(d)) != NULL) {
        struct hd_master m = {.file = file};
        struct hd_sprite *s;
        unsigned at = 0;
        char *end;
        long number = strtol(e->d_name, &end, 10);

        snprintf(path, sizeof path, "%s/%s", folder, e->d_name);
        if (!look && !strncmp(e->d_name, "look", 4) && e->d_name[4] > '0' && e->d_name[4] <= '9' && !e->d_name[5])
            masters_in(path, file, e->d_name[4] - '0', data, size, tab, tab_size);
        if (end == e->d_name || strcmp(end, ".png"))
            continue;
        if (!png_size(path, &m.w, &m.h) || m.w % MASTER_X || m.h % MASTER_Y) {
            fprintf(stderr, "%s: not a picture of %d x %d for each pixel\n", path, MASTER_X, MASTER_Y);
            continue;
        }
        s = tab ? NULL : other_picture(file->name, data, size, number, m.w / MASTER_X, m.h / MASTER_Y);
        if (s) {
            m.key = look_key(hd_picture_key(s), look);
        } else {
            if (tab && 2 * number + 1 < tab_size)
                at = tab[2 * number] | tab[2 * number + 1] << 8;
            else if (number)
                continue;
            if ((long)at >= size || !(s = hd_unpack(data + at, data + size, m.w / MASTER_X))) {
                fprintf(stderr, "%s: does not fit the picture of the game\n", path);
                continue;
            }
            m.key = look_key(hd_picture_key(s), look);
            free(s->pixels);
            free(s);
        }
        m.path = strdup(path);
        if (master_count == master_room)
            masters = realloc(masters, (master_room = master_room ? 2 * master_room : 256) * sizeof *masters);
        masters[master_count] = malloc(sizeof m);
        *masters[master_count++] = m;
    }
    if (d)
        closedir(d);
}

static void masters_of_file(const char *folder, const char *group, const char *name)
{
    char path[1024], tab_name[600];
    struct art_file *file = calloc(1, sizeof *file);
    long size = 0, tab_size = 0;
    unsigned char *data, *tab;

    snprintf(file->name, sizeof file->name, "%s/%s", group, name);
    snprintf(tab_name, sizeof tab_name, "%.*s.TAB", (int)strcspn(file->name, "."), file->name);
    data = whole_file(file->name, &size);
    tab = whole_file(tab_name, &tab_size);
    snprintf(path, sizeof path, "%s/%s/%s", folder, group, name);
    if (data)
        masters_in(path, file, 0, data, size, tab, tab_size);
    for (int i = 0; tab && i + 1 < tab_size; i += 2) {
        long at = tab[i] | tab[i + 1] << 8;

        for (long k = at + 1; k < size && data[k] != 0xff; k++) {
            if (data[k] == 0xfe)
                k++;
            else
                file->count[data[k]]++;
        }
    }
    free(data);
    free(tab);
}

static void each_folder(const char *path, const char *group, void (*what)(const char *, const char *, const char *),
                        const char *top)
{
    DIR *d = opendir(path);
    struct dirent *e;

    while (d && (e = readdir(d)) != NULL)
        if (e->d_name[0] != '.')
            what(top, group ? group : e->d_name, e->d_name);
    if (d)
        closedir(d);
}

static void masters_of_group(const char *top, const char *group, const char *same)
{
    char path[1024];

    (void)same;
    snprintf(path, sizeof path, "%s/%s", top, group);
    each_folder(path, group, masters_of_file, top);
}

int hd_masters_open(const char *folder)
{
    int kept = 0;

    now_used++;
    throw_away();
    master_count = 0;                   /* the few bytes of an earlier look are not worth a free */
    if (folder && *folder)
        each_folder(folder, NULL, masters_of_group, folder);
    if (master_count)
        qsort(masters, master_count, sizeof *masters, by_key);
    for (int i = 0; i < master_count; i++)      /* the same picture in two files: one is enough */
        if (!i || masters[i]->key != masters[kept - 1]->key)
            masters[kept++] = masters[i];
    return master_count = kept;
}

/* ------------------------------------------------------------ darker */

/*
 * The game goes `shade` steps along the ramp of a colour, which takes away more
 * from dark colours than from bright ones and changes the hue a little. A master
 * has no ramps: for each brightness it gets the mean of what happens to the
 * colours of about that brightness in the pictures of its file.
 */
static void measure_darkening(struct art_file *f)
{
    unsigned short (*table)[LEVELS][3] = calloc(SHADE_BLACK + 1, sizeof *table);
    double level[COLOURS];

    for (int c = 0; c < COLOURS; c++) {
        const unsigned char *p = hd_palette + 3 * c;
        int top = p[0] > p[1] ? p[0] : p[1];

        level[c] = (top > p[2] ? top : p[2]) * 255 / 63.0;
    }
    for (int l = 0; l < LEVELS; l++) {
        double nearest = 1e9, weight[COLOURS];

        for (int c = 0; c < COLOURS; c++)
            if (f->count[c] && fabs(level[c] - l) < nearest)
                nearest = fabs(level[c] - l);
        for (int c = 0; c < COLOURS; c++) {
            double d = level[c] - l;

            weight[c] = f->count[c] ? f->count[c] * exp((nearest * nearest - d * d) / (2 * SPREAD * SPREAD)) : 0;
        }
        for (int s = 0; s <= SHADE_BLACK; s++)
            for (int k = 0; k < 3; k++) {
                double before = 0, after = 0;

                for (int c = 0; c < COLOURS; c++) {
                    int to = s >= SHADE_BLACK || c % 16 + s > 15 ? 15 : c + s;

                    before += weight[c] * hd_palette[3 * c + k];
                    after += weight[c] * hd_palette[3 * to + k];
                }
                table[s][l][k] = s == SHADE_BLACK ? 0 : before > 0 ? SDL_min(after / before, 1.9) * 0x8000
                                 : s ? 0 : 0x8000;
            }
    }
    f->darker = table;
}

/* ------------------------------------------------------------ scaled */

/*
 * Two soldiers with the same head: the hair and the skin of each are a little
 * lighter or darker, 5 steps each. The first tone is that of the picture.
 */
static void change_tone(struct hd_master *m, SDL_Surface *s)
{
    static const float hair_steps[5] = {1, 0.8f, 1.22f, 0.9f, 1.11f}, skin_steps[5] = {1, 0.88f, 1.08f, 0.94f, 1.04f};
    char name[1024];
    SDL_Surface *png = SDL_LoadPNG(mask_name(m, name, sizeof name));
    SDL_Surface *mask = png ? SDL_ConvertSurface(png, SDL_PIXELFORMAT_RGBA32) : NULL;
    float hair = hair_steps[m->tone / 5 % 5], skin = skin_steps[m->tone % 5];

    for (int y = 0; mask && mask->w == m->w && mask->h == m->h && y < m->h; y++) {
        unsigned char *p = (unsigned char *)s->pixels + y * s->pitch;
        const unsigned char *q = (const unsigned char *)mask->pixels + y * mask->pitch;

        for (int x = 0; x < m->w; x++, p += 4, q += 4) {
            float f = 1 + (hair - 1) * q[0] / 255 + (skin - 1) * q[1] / 255;

            for (int k = 0; k < 3 && (q[0] || q[1]); k++)
                p[k] = SDL_min(255, p[k] * f + 0.5f);
        }
    }
    SDL_DestroySurface(mask);
    SDL_DestroySurface(png);
}

static void load_master(struct hd_master *m)
{
    SDL_Surface *png = SDL_LoadPNG(m->path), *s = png ? SDL_ConvertSurface(png, SDL_PIXELFORMAT_RGBA32) : NULL;

    m->state = -1;
    if (s && s->w == m->w && s->h == m->h) {
        int l = m->w, r = 0, t = m->h, b = 0;

        if (m->tone)
            change_tone(m, s);
        for (int y = 0; y < m->h; y++) {
            const uint32_t *p = (const uint32_t *)((char *)s->pixels + y * s->pitch);
            int first = 0, last = m->w;

            while (first < last && !(p[first] >> 24))
                first++;
            while (last > first && !(p[last - 1] >> 24))
                last--;
            if (first < last)
                l = SDL_min(l, first), r = SDL_max(r, last), t = SDL_min(t, y), b = y + 1;
        }
        m->left = l;
        m->top = t;
        m->across = SDL_max(r - l, 0);
        m->down = SDL_max(b - t, 0);
        m->pixels = malloc(m->across * m->down * 4 + 4);
        for (int y = 0; y < m->down; y++)
            memcpy(m->pixels + y * m->across, (uint32_t *)((char *)s->pixels + (y + t) * s->pitch) + l, m->across * 4);
        m->state = 2;
    } else {
        fprintf(stderr, "%s: cannot be read\n", m->path);
    }
    SDL_DestroySurface(s);
    SDL_DestroySurface(png);
}

/* which pixels of a line make each new one, and how much of each */
struct filter { int n, reach; int *first; float *weight; };

static double cubic(double x)           /* Catmull and Rom */
{
    x = fabs(x);
    return x < 1 ? 1.5 * x * x * x - 2.5 * x * x + 1 : x < 2 ? -0.5 * x * x * x + 2.5 * x * x - 4 * x + 2 : 0;
}

/*
 * A line of `cells` original pixels with `per_cell` pixels of the master each
 * becomes one with `scale` pixels each, moved by `phase`. New pixels belong to
 * the cell when their middle is in it; the master goes on behind its edge, so
 * that two pictures cut at the same line meet without a gap.
 */
static struct filter make_filter(int cells, int per_cell, double scale, double phase, int *start)
{
    static int box = -1;
    struct filter f;
    double step = per_cell / scale, stretch = step > 1 ? step : 1;
    int from = (int)ceil(phase - 0.5), to = (int)ceil(cells * scale + phase - 0.5), size = cells * per_cell;

    if (box < 0)
        box = getenv("XCOM_HD_BOX") != NULL;    /* tests: plain means, exact for enlarged originals */
    f.n = to - from;
    f.reach = (int)ceil(4 * stretch) + 2;
    f.first = malloc(f.n * sizeof *f.first);
    f.weight = calloc(f.n * f.reach, sizeof *f.weight);
    for (int i = 0; i < f.n; i++) {
        double middle = (from + i + 0.5 - phase) * step, sum = 0;
        float *w = f.weight + i * f.reach;

        f.first[i] = (int)floor(middle - 2 * stretch);
        for (int k = 0; k < f.reach; k++) {
            double at = f.first[i] + k, part;

            if (box)
                part = SDL_max(0, SDL_min(at + 1, middle + step / 2) - SDL_max(at, middle - step / 2));
            else
                part = cubic((at + 0.5 - middle) / stretch);
            w[k] = part;
            sum += part;
        }
        for (int k = 0; k < f.reach; k++)
            w[k] /= sum;
    }
    for (int i = 0; i < f.n; i++)               /* at the edges: the last pixel again */
        for (int k = 0; k < f.reach; k++) {
            float *w = f.weight + i * f.reach;
            int at = f.first[i] + k;

            if (at < 0 && k + 1 < f.reach) {
                w[k + 1] += w[k];
                w[k] = 0;
            } else if (at >= size) {
                w[size - 1 - f.first[i]] += w[k];
                w[k] = 0;
            }
        }
    *start = from;
    return f;
}

struct scaling {
    struct variant *v;
    struct filter fx, fy;
    float *lines;
    uint32_t *out;
};

#define PORTION     64          /* lines that one thread takes at a time from a large picture */

static void narrow_lines(const struct scaling *z, int from_line, int to_line)
{
    const struct hd_master *m = z->v->master;
    const struct filter *fx = &z->fx;

    for (int y = from_line; m->pixels && y < to_line && y < m->down; y++) {
        const uint32_t *from = m->pixels + y * m->across;

        for (int x = 0; x < fx->n; x++) {
            float *to = z->lines + 4 * (y * fx->n + x), *w = fx->weight + x * fx->reach;

            for (int k = 0; k < fx->reach; k++) {
                int at = fx->first[x] + k - m->left;
                uint32_t c;
                float a;

                if (w[k] == 0 || at < 0 || at >= m->across || !((c = from[at]) >> 24))
                    continue;
                a = w[k] * (c >> 24) / 255;
                to[0] += a * (c & 255);
                to[1] += a * (c >> 8 & 255);
                to[2] += a * (c >> 16 & 255);
                to[3] += a;
            }
        }
    }
}

static void lower_lines(const struct scaling *z, int from_line, int to_line)
{
    const struct variant *v = z->v;
    const struct hd_master *m = v->master;
    const struct filter *fy = &z->fy;

    for (int y = from_line; y < to_line && y < fy->n; y++) {
        float *w = fy->weight + y * fy->reach;

        for (int x = 0; x < z->fx.n; x++) {
            float c[4] = {0};
            int alpha, level, value[3];

            for (int k = 0; k < fy->reach; k++) {
                int at = fy->first[y] + k - m->top;

                if (w[k] == 0 || at < 0 || at >= m->down)
                    continue;
                for (int i = 0; i < 4; i++)
                    c[i] += w[k] * z->lines[4 * (at * z->fx.n + x) + i];
            }
            alpha = SDL_clamp(c[3], 0, 1) * 255 + 0.5f;
            if (!alpha) {
                z->out[y * z->fx.n + x] = 0;
                continue;
            }
            for (int i = 0; i < 3; i++)
                value[i] = SDL_clamp(c[i] / c[3] + 0.5f, 0, 255);
            level = SDL_max(value[0], SDL_max(value[1], value[2]));
            if (v->shade)
                for (int i = 0; i < 3; i++)
                    value[i] = SDL_min(value[i] * m->file->darker[v->shade][level][i] + 0x4000 >> 15, 255);
            for (int i = 0; i < 3; i++)
                value[i] = (value[i] * alpha + 127) / 255;
            z->out[y * z->fx.n + x] = (uint32_t)alpha << 24 | value[0] << 16 | value[1] << 8 | value[2];
        }
    }
}

static struct scaling large;

static void narrow_portion(int i) { narrow_lines(&large, i * PORTION, (i + 1) * PORTION); }
static void lower_portion(int i) { lower_lines(&large, i * PORTION, (i + 1) * PORTION); }

/* parallel: NULL when this is itself one of the shared pieces of work */
static void make_variant(struct variant *v, void (*parallel)(void (*)(int), int))
{
    struct hd_master *m = v->master;
    struct hd_image *image = &v->image;
    struct scaling z = {.v = v};
    int left, top, l, r = 0, t, b = 0;

    z.fx = make_filter(m->w / MASTER_X, MASTER_X, (double)v->w / SCREEN_WIDTH, (double)v->phase_x / HD_PHASES, &left);
    z.fy = make_filter(m->h / MASTER_Y, MASTER_Y, (double)v->h / SCREEN_HEIGHT, (double)v->phase_y / HD_PHASES, &top);
    z.lines = calloc(z.fx.n * m->down + 1, 4 * sizeof *z.lines);
    z.out = malloc(z.fx.n * z.fy.n * sizeof *z.out);
    if (parallel) {
        large = z;
        parallel(narrow_portion, m->down / PORTION + 1);
        parallel(lower_portion, z.fy.n / PORTION + 1);
    } else {
        narrow_lines(&z, 0, m->down);
        lower_lines(&z, 0, z.fy.n);
    }
    l = z.fx.n, t = z.fy.n;
    for (int y = 0; y < z.fy.n; y++) {
        const uint32_t *p = z.out + y * z.fx.n;
        int first = 0, last = z.fx.n;

        while (first < last && !p[first])
            first++;
        while (last > first && !p[last - 1])
            last--;
        if (first < last)
            l = SDL_min(l, first), r = SDL_max(r, last), t = SDL_min(t, y), b = y + 1;
    }
    if (l < r) {                                /* only the part that shows is kept */
        image->x = left + l;
        image->y = top + t;
        image->w = r - l;
        image->h = b - t;
        image->pixels = malloc(image->w * image->h * sizeof *z.out);
        for (int y = t; y < b; y++)
            memcpy(image->pixels + (y - t) * image->w, z.out + y * z.fx.n + l, image->w * sizeof *z.out);
    }
    free(z.out);
    free(z.lines);
    free(z.fx.first), free(z.fx.weight), free(z.fy.first), free(z.fy.weight);
}

int hd_image_ready(struct hd_master *m, int shade, int phase_x, int phase_y, int w, int h, struct hd_image **image)
{
    unsigned at = ((uintptr_t)m / 16 * 31 + shade * 7919 + phase_x * 13 + phase_y * 17 + w * 5 + h) % DIRECT_ENTRIES;
    struct variant *v = variants[at];

    while (v && (v->master != m || v->shade != shade || v->phase_x != phase_x || v->phase_y != phase_y || v->w != w
                 || v->h != h))
        v = v->next;
    if (!v) {
        v = calloc(1, sizeof *v);
        *v = (struct variant){.master = m, .shade = shade, .phase_x = phase_x, .phase_y = phase_y, .w = w, .h = h,
                              .next = variants[at]};
        variants[at] = v;
        if (missing_count == missing_room)
            missing = realloc(missing, (missing_room = missing_room ? 2 * missing_room : 256) * sizeof *missing);
        missing[missing_count++] = v;
        if (shade && !m->file->darker)
            measure_darkening(m->file);
    }
    v->used = m->used = now_used;
    *image = &v->image;
    return v->ready;
}

/* unpacking a whole screen takes a tenth of a second: several at once while the game starts, not one by one when they open */
void hd_want_screens(int w, int h)
{
    struct hd_image *image;

    for (int k = 0; hd_screens && hd_screens[k]; k++)
        for (int i = 0; i < master_count; i++)
            if (IS_LARGE(masters[i]) && !strcmp(masters[i]->file->name, hd_screens[k]))
                hd_image_ready(masters[i], 0, 0, 0, w, h, &image);
}

static struct hd_master **to_load;

static void load_one(int i) { load_master(to_load[i]); }
static void make_one(int i) { if (!IS_LARGE(missing[i]->master)) make_variant(missing[i], NULL); }

static void throw_away(void)
{
    for (int i = 0; i < DIRECT_ENTRIES; i++)
        for (struct variant **p = &variants[i], *v; (v = *p) != NULL;) {
            if (v->used == now_used) {
                p = &v->next;
                continue;
            }
            kept_bytes -= v->image.w * v->image.h * 4;
            *p = v->next;
            free(v->image.pixels);
            free(v);
        }
    for (int i = 0; i < master_count; i++)
        for (struct hd_master *m = masters[i]; m; m = m->tones)
            if (m->state == 2 && m->used != now_used) {
                kept_bytes -= m->across * m->down * 4;
                free(m->pixels);
                m->pixels = NULL;
                m->state = 0;
            }
}

void hd_images_load(void (*parallel)(void (*)(int), int))
{
    int n = 0;

    if (missing_count) {
        to_load = realloc(to_load, missing_count * sizeof *to_load);
        for (int i = 0; i < missing_count; i++)
            if (!missing[i]->master->state) {
                missing[i]->master->state = 1;
                to_load[n++] = missing[i]->master;
            }
        parallel(load_one, n);
        parallel(make_one, missing_count);
        for (int i = 0; i < missing_count; i++)
            if (IS_LARGE(missing[i]->master))
                make_variant(missing[i], parallel);
        for (int i = 0; i < n; i++)
            kept_bytes += to_load[i]->state == 2 ? to_load[i]->across * to_load[i]->down * 4 : 0;
        for (int i = 0; i < missing_count; i++) {
            missing[i]->ready = 1;
            kept_bytes += missing[i]->image.w * missing[i]->image.h * 4;
        }
        for (int i = 0; i < n; i++)
            if (IS_LARGE(to_load[i]) && to_load[i]->state == 2) {       /* the picture in the size of the window is enough */
                kept_bytes -= to_load[i]->across * to_load[i]->down * 4;
                free(to_load[i]->pixels);
                to_load[i]->pixels = NULL;
                to_load[i]->state = 0;
            }
        missing_count = 0;
        if (kept_bytes > KEPT_BYTES)
            throw_away();
    }
    now_used++;
}
