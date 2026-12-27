/* The notes of the high-resolution view: see hd.h. */
#include <stdlib.h>
#include <string.h>
#include "hd.h"

#define SKIP_CODE       0xfe            /* packed pictures: tactical/port/packed_pictures.c */
#define END_CODE        0xff
#define MOST_ROWS       200
#define MOST_ITEMS      60000           /* never reached: a full view has about 2000 */
#define MOST_CHANGES    2000
#define FNV_START       0xcbf29ce484222325ull
#define FNV_PRIME       0x100000001b3ull

const struct hd_rect hd_whole = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
struct hd_surface hd_shown;

static struct hd_sprite **table;        /* by key, open addressing */
static unsigned table_size, sprite_count, last_number;

struct hd_rect hd_cut(struct hd_rect a, struct hd_rect b)
{
    a.l = a.l > b.l ? a.l : b.l;
    a.t = a.t > b.t ? a.t : b.t;
    a.r = a.r < b.r ? a.r : b.r;
    a.b = a.b < b.b ? a.b : b.b;
    return a;
}

/* ------------------------------------------------------------ sprites */

/* the pixels of a packed picture; NULL when it is none (`end`: of the file, or NULL) */
struct hd_sprite *hd_unpack(const unsigned char *packed, const unsigned char *end, int width)
{
    struct hd_sprite *s;
    int most = width * MOST_ROWS, at = *packed++ * width, last = 0;

    if (width <= 0 || width > SCREEN_WIDTH)
        return NULL;
    s = calloc(1, sizeof *s);
    s->pixels = calloc(2, most);
    s->mask = s->pixels + most;
    while ((!end || packed < end) && *packed != END_CODE) {
        if (*packed == SKIP_CODE) {
            at += packed[1];
            packed += 2;
        } else if (at < most) {
            s->pixels[at] = *packed++;
            s->mask[at++] = 1;
            last = at;
        } else {
            free(s->pixels);
            free(s);
            return NULL;
        }
    }
    s->w = width;
    s->h = (last + width - 1) / width;
    return s;
}

uint64_t hd_picture_key(const struct hd_sprite *s)
{
    uint64_t h = FNV_START ^ s->w;

    for (int i = 0; i < s->w * s->h; i++)
        if (s->mask[i])
            h = (h ^ (uint64_t)(i << 8 | s->pixels[i])) * FNV_PRIME;
    return h;
}

static uint64_t packed_key(const unsigned char *p, int width)
{
    uint64_t h = (FNV_START ^ width) * FNV_PRIME;

    for (h = (h ^ *p++) * FNV_PRIME; *p != END_CODE; p++) {
        h = (h ^ *p) * FNV_PRIME;
        if (*p == SKIP_CODE)
            h = (h ^ *++p) * FNV_PRIME;
    }
    return h;
}

static void put_in_table(struct hd_sprite *s)
{
    unsigned i = s->key % table_size;

    while (table[i])
        i = (i + 1) % table_size;
    table[i] = s;
}

static void find_master(struct hd_sprite *s);

static void make_room(void)
{
    if (2 * (sprite_count + 1) > table_size) {
        struct hd_sprite **old = table;
        unsigned n = table_size;

        table_size = n ? 2 * n : 1024;
        table = calloc(table_size, sizeof *table);
        for (unsigned i = 0; i < n; i++)
            if (old[i])
                put_in_table(old[i]);
        free(old);
    }
}

static struct hd_sprite *look_up(uint64_t key)
{
    for (unsigned i = table_size ? key % table_size : 0; table_size && table[i]; i = (i + 1) % table_size)
        if (table[i]->key == key)
            return table[i];
    return NULL;
}

struct hd_sprite *hd_find_sprite(const unsigned char *packed, int width)
{
    uint64_t key = packed_key(packed, width);
    struct hd_sprite *s = look_up(key);

    if (s)
        return s;
    make_room();
    s = hd_unpack(packed, NULL, width);
    if (!s)
        return NULL;
    s->key = key;
    sprite_count++;
    s->number = ++last_number;
    find_master(s);
    put_in_table(s);
    return s;
}

uint64_t hd_key(uint64_t start, const void *bytes, int count)
{
    const unsigned char *p = bytes;

    for (start = (FNV_START ^ start) * FNV_PRIME; count-- > 0; p++)
        start = (start ^ *p) * FNV_PRIME;
    return start;
}

unsigned hd_new_number(void) { return ++last_number; }

struct hd_sprite *hd_drawn_sprite(uint64_t key, int w, int h)
{
    struct hd_sprite *s = look_up(key);

    if (s)
        return s;
    make_room();
    s = calloc(1, sizeof *s);
    s->key = key;
    s->w = w;
    s->h = h;
    sprite_count++;
    s->number = ++last_number;
    put_in_table(s);
    return s;
}

static void find_master(struct hd_sprite *s)
{
    int height = 0;

    s->master = hd_master_look(hd_picture_key(s), s->look, s->tone, &height);
    if (height > s->h && height <= MOST_ROWS)
        s->h = height;                  /* the master covers its whole cell */
}

struct hd_sprite *hd_find_pixels(const unsigned char *pixels, const unsigned char *mask, int w, int h)
{
    uint64_t key = hd_key(hd_key(w, pixels, w * h), mask, mask ? w * h : 0);
    struct hd_sprite *s = look_up(key);

    if (s)
        return s;
    s = hd_drawn_sprite(key, w, h);
    s->pixels = malloc(2 * w * h);
    s->mask = s->pixels + w * h;
    memcpy(s->pixels, pixels, w * h);
    if (mask)
        memcpy(s->mask, mask, w * h);
    else
        memset(s->mask, 1, w * h);
    find_master(s);
    return s;
}

struct hd_sprite *hd_sprite_look(struct hd_sprite *s, int look, int tone)
{
    struct { uint64_t key; int look, tone; } of = {s->key, look, tone};
    struct hd_sprite *other;
    uint64_t key;

    if (!look && !tone)
        return s;
    key = hd_key(3, &of, sizeof of);
    other = look_up(key);
    if (other)
        return other;
    other = hd_drawn_sprite(key, s->w, s->h);
    other->pixels = s->pixels;
    other->mask = s->mask;
    other->look = look;
    other->tone = tone;
    find_master(other);
    return other;
}

void hd_sprites_again(void)
{
    for (unsigned i = 0; i < table_size; i++)
        if (table[i] && !table[i]->draw)
            find_master(table[i]);
}

/* ------------------------------------------------------------ lists */

static struct hd_item *new_item(struct hd_surface *s)
{
    if (s->count == s->room) {
        if (s->count >= MOST_ITEMS)
            s->count = 0;
        else
            s->items = realloc(s->items, (s->room = s->room ? 2 * s->room : 1024) * sizeof *s->items);
    }
    return &s->items[s->count++];
}

void hd_note(struct hd_surface *s, struct hd_sprite *sprite, int x, int y, struct hd_rect clip, int shade)
{
    struct hd_item item = {sprite, x, y, clip, shade < 0 ? 0 : shade > SHADE_BLACK ? SHADE_BLACK : shade, 0};

    if (!sprite)
        return;
    item.clip = hd_cut(hd_cut(clip, hd_whole), (struct hd_rect){x, y, x + sprite->w, y + sprite->h});
    if (!hd_is_empty(item.clip))
        *new_item(s) = item;
}

/* is the picture without a hole in this part of the screen? From the sums of the mask above and left of each pixel. */
static int is_solid(struct hd_sprite *p, int x, int y, struct hd_rect r)
{
    int across = p->w + 1;

    if (!p->filled) {
        p->filled = calloc(across * (p->h + 1), sizeof *p->filled);
        for (int v = 0; v < p->h; v++)
            for (int u = 0; u < p->w; u++)
                p->filled[(v + 1) * across + u + 1] = p->mask[v * p->w + u] + p->filled[v * across + u + 1]
                                                      + p->filled[(v + 1) * across + u] - p->filled[v * across + u];
    }
    if (r.l < x || r.t < y || r.r > x + p->w || r.b > y + p->h)
        return 0;
    return p->filled[(r.b - y) * across + r.r - x] - p->filled[(r.t - y) * across + r.r - x]
           - p->filled[(r.b - y) * across + r.l - x] + p->filled[(r.t - y) * across + r.l - x] == (r.r - r.l) * (r.b - r.t);
}

void hd_forget_under(struct hd_surface *s, struct hd_sprite *sprite, int x, int y, struct hd_rect clip)
{
    int kept = 0;

    clip = hd_cut(clip, hd_whole);
    for (int i = 0; i < s->count; i++) {
        const struct hd_item *item = &s->items[i];
        struct hd_rect in = hd_cut(item->clip, clip);
        int is_inside = !memcmp(&in, &item->clip, sizeof in);

        if (!is_inside || !(item->sprite == sprite && item->x == x && item->y == y) && !is_solid(sprite, x, y, in))
            s->items[kept++] = *item;
    }
    s->count = kept;
}

void hd_note_solid(struct hd_surface *s, struct hd_sprite *sprite, int x, int y, struct hd_rect clip)
{
    hd_forget_under(s, sprite, x, y, clip);
    hd_note(s, sprite, x, y, clip, 0);
}

void hd_note_drawn(struct hd_surface *s, struct hd_sprite *sprite, int x, int y, struct hd_rect clip, int value)
{
    int n = s->count;

    hd_note(s, sprite, x, y, clip, 0);
    if (s->count > n)
        s->items[n].shade = value & 255;
}

/* the changes of colours that occur, each once; two after each other are one of their own */
static unsigned char (*changes)[256];
static int change_count;

int hd_change_number(const unsigned char change[256])
{
    int i;

    for (i = 0; i < 256 && change[i] == i; i++)
        ;
    if (i == 256)                       /* the second mirroring undoes the first */
        return 0;
    for (i = 0; i < change_count; i++)
        if (!memcmp(changes[i], change, 256))
            return i + 1;
    if (change_count == MOST_CHANGES)
        return 0;
    if (!changes)
        changes = malloc(MOST_CHANGES * sizeof *changes);
    memcpy(changes[change_count++], change, 256);
    return change_count;
}

const unsigned char *hd_change_table(int number)
{
    return changes[number - 1];
}

void hd_change(struct hd_surface *s, struct hd_rect area, const unsigned char change[256])
{
    struct hd_surface inside = {.count = 0};
    int n = s->count;

    area = hd_cut(area, hd_whole);
    for (int i = 0; i < n; i++) {
        struct hd_item item = s->items[i];
        unsigned char both[256];

        item.clip = hd_cut(item.clip, area);
        if (hd_is_empty(item.clip))
            continue;
        for (int c = 0; c < 256; c++)
            both[c] = change[item.change ? changes[item.change - 1][c] : c];
        item.change = hd_change_number(both);
        *new_item(&inside) = item;
    }
    hd_forget(s, area);
    for (int i = 0; i < inside.count; i++)
        *new_item(s) = inside.items[i];
    free(inside.items);
}

/* the area is about to be filled anew: what lies there goes, of the rest up to four pieces stay */
void hd_forget(struct hd_surface *s, struct hd_rect area)
{
    static struct hd_item *old;
    static int old_room;
    int n = s->count;

    if (!n)
        return;
    if (n > old_room)
        old = realloc(old, (old_room = 2 * n) * sizeof *old);
    if (n)
        memcpy(old, s->items, n * sizeof *old);
    s->count = 0;
    for (int i = 0; i < n; i++) {
        struct hd_rect r = old[i].clip, in = hd_cut(r, area);
        const struct hd_rect pieces[4] = {
            {r.l, r.t, r.r, in.t}, {r.l, in.b, r.r, r.b}, {r.l, in.t, in.l, in.b}, {in.r, in.t, r.r, in.b}
        };

        if (hd_is_empty(in)) {
            *new_item(s) = old[i];
            continue;
        }
        for (int k = 0; k < 4; k++)
            if (!hd_is_empty(pieces[k])) {
                old[i].clip = pieces[k];
                *new_item(s) = old[i];
            }
    }
}

void hd_clear(struct hd_surface *s)
{
    s->count = 0;
    memset(s->explained, 0, sizeof s->explained);
}

void hd_copy_surface(struct hd_surface *to, const struct hd_surface *from)
{
    if (to->room < from->count)
        to->items = realloc(to->items, (to->room = from->room) * sizeof *to->items);
    to->count = from->count;
    if (from->count)
        memcpy(to->items, from->items, from->count * sizeof *to->items);
    memcpy(to->explained, from->explained, sizeof to->explained);
}

void hd_copy_notes(struct hd_surface *to, const struct hd_surface *from, struct hd_rect area)
{
    area = hd_cut(area, hd_whole);
    if (hd_is_empty(area))
        return;
    for (int y = area.t; y < area.b; y++)
        memcpy(to->explained + y * SCREEN_WIDTH + area.l, from->explained + y * SCREEN_WIDTH + area.l, area.r - area.l);
    hd_forget(to, area);
    for (int i = 0; i < from->count; i++) {
        struct hd_item item = from->items[i];

        item.clip = hd_cut(item.clip, area);
        if (!hd_is_empty(item.clip))
            *new_item(to) = item;
    }
}

void hd_scroll(struct hd_surface *s, int right, int down, struct hd_rect area)
{
    int n = s->count, k = 0;
    struct hd_item *old = malloc(n * sizeof *old + 1);

    if (n)
        memcpy(old, s->items, n * sizeof *old);
    s->count = 0;
    for (; k < n; k++) {
        struct hd_item item = old[k];
        struct hd_rect inside = hd_cut(item.clip, area);

        if (item.clip.b > area.b) {             /* the part below the view does not move */
            item.clip.t = item.clip.t > area.b ? item.clip.t : area.b;
            *new_item(s) = item;
        }
        if (hd_is_empty(inside))
            continue;
        item.clip = hd_cut((struct hd_rect){inside.l + right, inside.t + down, inside.r + right, inside.b + down}, area);
        item.x += right;
        item.y += down;
        if (!hd_is_empty(item.clip))
            *new_item(s) = item;
    }
    free(old);
}
