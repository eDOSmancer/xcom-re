/*
 * The high-resolution view. The game keeps drawing its 320 x 200 pictures; the
 * drawing routines also note here which sprite went where, and the window is
 * put together from these notes with large pictures (masters, HD_FORMAT.md).
 *
 *      hd_records.c    the notes, one list for each screen buffer
 *      hd_masters.c    the large pictures: which there are, scaled, darkened
 *      hd_compose.c    notes + masters -> the picture of the window
 *      hd_text.c       letters
 *      hd_shapes.c     pictures without squares, buttons, frames, lines
 *      tactical/       what the battle draws: the routines caught by build.py
 *      geoscape/       the same for the world map program, and its globe
 */
#ifndef NATIVE_HD_H
#define NATIVE_HD_H

#include <stdio.h>
#include "host.h"

#define SCREEN_PIXELS   (SCREEN_WIDTH * SCREEN_HEIGHT)
#define SHADE_BLACK     16              /* from here on everything is black */

struct hd_rect { short l, t, r, b; };   /* r and b are not part of it */

struct hd_item;
struct hd_target;

/* one picture of the game, unpacked: which one it is follows from its pixels, not from its address */
struct hd_sprite {
    uint64_t key;                       /* of the packed bytes */
    int w, h;                           /* its cell; h: only the rows that are used, or those of the master */
    unsigned char *pixels, *mask;       /* mask: 0 where the screen stays as it is */
    struct hd_master *master;           /* NULL: none, the original is shown enlarged */
    short look, tone;                   /* of the soldier it belongs to: hd_sprite_look */
    unsigned number;
    /* pictures made by program instead of a master (letters, buttons, the globe): `draw` runs in several threads */
    void (*prepare)(const struct hd_item *, const struct hd_target *);     /* before, in one thread; or NULL */
    void (*draw)(const struct hd_item *, const struct hd_target *);        /* only inside target->clip */
    void *data;                         /* theirs */
    int *filled;                        /* hd_note_solid */
};

/* where a `draw` writes to: the picture of the window, or a part of it */
struct hd_target {
    uint32_t *pixels;                   /* XRGB */
    int w, h;
    const int *column, *row;            /* where each original pixel begins, 321 and 201 of them */
    const uint32_t *colours;            /* the palette of the moment, 256; after the change of the item */
    struct hd_rect clip;                /* in original pixels */
};

struct hd_item {
    struct hd_sprite *sprite;
    short x, y;                         /* its upper left corner */
    struct hd_rect clip;
    short shade;                        /* with `draw`: a number of its own, 0 to 255 */
    short change;                       /* of hd_change: what the game did to the colours afterwards; 0: nothing */
};

/* a buffer of the game, and what is known of it */
struct hd_surface {
    unsigned char explained[SCREEN_PIXELS];     /* the picture the notes would give: where the real one differs, it is shown */
    struct hd_item *items;              /* in the order they were drawn */
    int count, room;
};

static inline int hd_is_empty(struct hd_rect a) { return a.l >= a.r || a.t >= a.b; }

extern int hd_on;                       /* notes are made and used */
extern struct hd_surface hd_shown;      /* what is in the video memory */
extern const struct hd_rect hd_whole;

/* hd_records.c */
struct hd_sprite *hd_find_sprite(const unsigned char *packed, int width);
struct hd_sprite *hd_unpack(const unsigned char *packed, const unsigned char *end, int width);
uint64_t hd_picture_key(const struct hd_sprite *s);     /* the same for the same picture, however it is packed */
void hd_sprites_again(void);             /* the masters are others */
struct hd_sprite *hd_find_pixels(const unsigned char *pixels, const unsigned char *mask, int w, int h);        /* of a picture that is not packed */
/* the same picture as another person: its master in the folder lookN (1 to 3), and one of HD_TONES slight differences of hair and skin */
struct hd_sprite *hd_sprite_look(struct hd_sprite *s, int look, int tone);
void hd_forget_under(struct hd_surface *s, struct hd_sprite *sprite, int x, int y, struct hd_rect clip);    /* what the picture hides */
void hd_note_solid(struct hd_surface *s, struct hd_sprite *sprite, int x, int y, struct hd_rect clip);     /* what it covers whole goes from the list */
void hd_note(struct hd_surface *s, struct hd_sprite *sprite, int x, int y, struct hd_rect clip, int shade);
struct hd_sprite *hd_drawn_sprite(uint64_t key, int w, int h);     /* the one of this key; new: `draw` is still NULL */
unsigned hd_new_number(void);           /* for a sprite that is not in the table */
uint64_t hd_key(uint64_t start, const void *bytes, int count);
void hd_note_drawn(struct hd_surface *s, struct hd_sprite *sprite, int x, int y, struct hd_rect clip, int value);
/* the game has turned each colour c of the area into change[c] */
void hd_change(struct hd_surface *s, struct hd_rect area, const unsigned char change[256]);
const unsigned char *hd_change_table(int number);
int hd_change_number(const unsigned char change[256]);          /* for the field `change` of an item */
void hd_forget(struct hd_surface *s, struct hd_rect area);      /* the area is about to be drawn over */
void hd_clear(struct hd_surface *s);
void hd_copy_surface(struct hd_surface *to, const struct hd_surface *from);
void hd_copy_notes(struct hd_surface *to, const struct hd_surface *from, struct hd_rect area);
void hd_scroll(struct hd_surface *s, int right, int down, struct hd_rect area);
struct hd_rect hd_cut(struct hd_rect a, struct hd_rect b);

/* hd_masters.c */
struct hd_image { int x, y, w, h; uint32_t *pixels; };  /* alpha multiplied in; x, y: from the whole pixel left of the corner */
extern const unsigned char *hd_palette;         /* that of the masters, 6 bits a value; the program sets it */
int hd_masters_open(const char *folder);        /* how many there are; again: looks once more */
struct hd_master *hd_master_of(uint64_t picture_key, int *height);
int hd_window_cell(const unsigned char *interwin, int number, unsigned char *pixels, unsigned char *mask);   /* its rows, of 160 */
#define HD_TONES        25              /* 5 of the hair times 5 of the skin; 0: as painted */
struct hd_master *hd_master_look(uint64_t picture_key, int look, int tone, int *height);
int hd_image_ready(struct hd_master *m, int shade, int phase_x, int phase_y, int w, int h, struct hd_image **image);
void hd_images_load(void (*parallel)(void (*)(int), int));      /* what hd_image_ready found missing */
#define HD_PHASES       (8 * 9 * 5 * 7)         /* a place between two pixels, as a part of this */

/* hd_compose.c */
struct hd_view;
struct hd_pointer { struct hd_sprite *sprite; int x, y, hot_x, hot_y; };        /* its place in original pixels; hot: the point that points, in its picture */
extern int hd_exact;                    /* test: every `draw` makes the squares of the small picture (hd_squares) */
void hd_squares(const struct hd_target *t, const struct hd_item *item, const unsigned char *pixels, int width, int add);
void hd_open(void);
void hd_switch(void);                   /* F11 */
int hd_usable(void);                    /* the masters fit what is shown now */
struct hd_view *hd_view(int w, int h);  /* the one for this size */
const uint32_t *hd_compose(struct hd_view *v, int *changed);    /* XRGB, w x h, from hd_shown and the video memory */
/* the pointer of the last hd_compose as a picture for this size of the window, colours with the alpha multiplied in; NULL: none */
const uint32_t *hd_pointer_picture(int w, int h, int *across, int *down, int *hot_x, int *hot_y);
void hd_shot(const char *name, int w, int h);
void hd_speed(int w, int h);
void hd_check(double seconds, int w, int h);

/* what only the battle has */
void hd_mark_pointer(unsigned char *unexplained) __attribute__((weak));
/* the pointer taken out of a copy of the video memory; 0: there is none now */
extern const char *const hd_screens[] __attribute__((weak));      /* files of whole screens, made ready with the first picture; NULL at the end */
void hd_want_screens(int w, int h);
int hd_take_pointer(unsigned char *picture, struct hd_pointer *out) __attribute__((weak));
void hd_copied(int from, int to) __attribute__((weak));         /* copy_screen has copied */
void hd_start_again(void) __attribute__((weak));
extern const int hd_in_this_program __attribute__((weak));

#endif
