/*
 * What the battle draws, noted for the high-resolution view (../hd.h). build.py
 * gives the routines of the game the names game_...; the ones here call them,
 * so the 320 x 200 picture is made as always. Then the same routine draws a
 * second time, into `explained`: whatever differs there from the real buffer
 * was drawn by a routine that is not caught here, and is shown enlarged.
 */
#include <string.h>
#include "hooks.h"
#include "../hd_shapes.h"
#pragma pack(push, 1)
#include "../../../tactical/include/types.h"
#pragma pack(pop)

#define VIEW_HEIGHT     144             /* rows of the map; the panel is below */
#define SPRITE_WIDTH    32
#define FULL_COLUMNS    32              /* the steps of port/scroll_view.c */
#define FULL_ROWS       16
#define FULL_DIAGONAL   16
#define FLASH_FRAMES    18              /* of play_dimmed_sprite_anim */
#define POINTER_SAVED   0xffff
#define FIRST_FALLING   264             /* pictures of a figure that falls */
#define FALLING_PICTURES 3
#define ENTRIES         80
#define POINTER_MOST    32              /* pixels each way */
#define POINTER_HEADER  12              /* bytes before its picture */

const int hd_in_this_program = 1;

/* the game's */
extern unsigned char battle_palette[];
extern struct entry14 entries[];
extern struct key_slot *drawn_item;     /* what draw_map_cell draws on the ground */
extern struct battle_item_kind item_kinds[];
extern unsigned char *floorob_pictures;
extern unsigned short *floorob_table;
extern short clip_left, clip_top, clip_right, clip_bottom;
extern short block_valid, block_x_start, block_x_end, block_y_start, block_y_end;
extern struct __attribute__((packed)) {
    unsigned short drawn;
    int x, y, width, height;
    unsigned char *write, pixels[1];    /* what was there before */
} cursor_save;                          /* where the pointer is in the screen of `mouse` */
extern struct {
    int buttons, x, y, unused[3], hotspot_x, hotspot_y, unused_2[5];
    unsigned char *sprite;
    unsigned short screen;
} mouse;

void game_clear_screen(int number);
void game_draw_tile_clipped(short x, short y, int data, int shade);
void game_draw_picture_clipped(short x, short y, unsigned char *data, short width);
void game_draw_sprite(void *target, void *sprite, int width);
void game_draw_view_window(void);
void game_draw_view_cells(short down, short right);
void game_copy_rect_to_screen(int left, int top, int right, int bottom);
void game_copy_screen_range(int to_screen, unsigned char *start, unsigned char *end);
void game_show_rectangle(int left, int top, int right, int bottom);
void game_save_block_from_screen(short top, short left, short bottom, short right);
void game_copy_block_to_screen(void);
void game_play_dimmed_sprite_anim(short amount);

struct hd_surface hd_work;
static struct hd_surface block, before_flash;           /* what the game puts aside */
static int flash_left;
static int only_in_block;               /* since the block was put aside, nothing was drawn beside it */
static const struct hd_rect map_view = {0, 0, SCREEN_WIDTH, VIEW_HEIGHT};

__attribute__((constructor)) static void set_palette(void)
{
    hd_palette = battle_palette;
}

void hd_start_again(void)
{
    hd_clear(&hd_work);
    hd_clear(&block);
}

static struct hd_rect clip_window(void)
{
    return (struct hd_rect){clip_left, clip_top, clip_right, clip_bottom};
}

static struct hd_rect block_area(void)
{
    return (struct hd_rect){block_x_start, block_y_start, block_x_end, block_y_end};
}

static void is_drawn(struct hd_rect a)
{
    struct hd_rect b = block_area();

    if (a.l < b.l || a.t < b.t || a.r > b.r || a.b > b.b)
        only_in_block = 0;
}

/* ------------------------------------------------------------ who is drawn */

static struct { int look, tone; } person;       /* of the parts that come next; 0: as painted */

/* the look is that of the portrait; the small difference follows from the name, so a soldier keeps it for life */
static void set_person(const struct battle_unit *unit)
{
    unsigned hash = 5381;

    person.look = person.tone = 0;
    if (hd_exact || !unit || unit->unit_kind < 0 || unit->unit_kind > KIND_XCOM_1)     /* the closed suit shows nobody */
        return;
    for (int i = 1; i < (int)sizeof unit->name && unit->name[i]; i++)
        hash = hash * 33 ^ (unsigned char)unit->name[i];
    person.look = unit->sprite_no & 3;
    person.tone = (hash ^ hash >> 15) % HD_TONES;
}

void game_draw_humanoid(struct battle_unit *unit, short y, short x, short walk_frame, short flags, short item_dy, short step_mode);
void draw_humanoid(struct battle_unit *unit, short y, short x, short walk_frame, short flags, short item_dy, short step_mode)
{
    set_person(unit);
    game_draw_humanoid(unit, y, x, walk_frame, flags, item_dy, step_mode);
    set_person(NULL);
}

/* turning and falling; between the pictures it draws the map, which sets the person anew */
static const struct battle_unit *falling;

void game_draw_map_entry(short index);
void draw_map_entry(short index)
{
    falling = entries[index].source;
    game_draw_map_entry(index);
    falling = NULL;
}

/* the picture belongs to the unit that falls, or to the dead one an item stands for */
static struct hd_sprite *of_person(struct hd_sprite *sprite, const unsigned char *data)
{
    const struct battle_unit *whose = NULL;

    if (!sprite || hd_exact)
        return sprite;
    if (person.look || person.tone)
        return hd_sprite_look(sprite, person.look, person.tone);
    if (falling && data >= (unsigned char *)falling->sprite_base && falling->sprite_table) {
        for (int i = 0; i < FALLING_PICTURES; i++)
            if (data == (unsigned char *)falling->sprite_base + falling->sprite_table[FIRST_FALLING + i])
                whose = falling;
    } else if (drawn_item && drawn_item->kind != -1 && drawn_item->bit_3 && floorob_table
               && data == floorob_pictures + floorob_table[item_kinds[drawn_item->kind].floorob_index]
               && drawn_item->rounds_or_fuse >= 0 && drawn_item->rounds_or_fuse < ENTRIES) {
        whose = entries[drawn_item->rounds_or_fuse].source;
    }
    if (whose) {
        set_person(whose);
        sprite = hd_sprite_look(sprite, person.look, person.tone);
        set_person(NULL);
    }
    return sprite;
}

/* ------------------------------------------------------------ sprites */

void draw_tile_clipped(short x, short y, int data, int shade)
{
    game_draw_tile_clipped(x, y, data, shade);
    if (!hd_on)
        return;
    ALSO_EXPLAINED(game_draw_tile_clipped(x, y, data, shade));
    hd_note(&hd_work, of_person(hd_find_sprite((unsigned char *)data, SPRITE_WIDTH), (unsigned char *)data), x, y, clip_window(), shade);
    is_drawn(clip_window());
}

void draw_picture_clipped(short x, short y, unsigned char *data, short width)
{
    game_draw_picture_clipped(x, y, data, width);
    if (!hd_on)
        return;
    ALSO_EXPLAINED(game_draw_picture_clipped(x, y, data, width));
    hd_note_loose(&hd_work, hd_find_sprite(data, width), x, y, clip_window());
    is_drawn(clip_window());
}

int hd_is_on_screen(const void *at)
{
    return (const unsigned char *)at >= screen && (const unsigned char *)at < screen + SCREEN_PIXELS;
}

void hd_note_loose(struct hd_surface *s, struct hd_sprite *sprite, int x, int y, struct hd_rect clip)
{
    if (!sprite || sprite->master || hd_exact)
        hd_note(s, sprite, x, y, clip, 0);
    else
        hd_note_picture(s, sprite->pixels, sprite->mask, sprite->w, sprite->h, x, y, clip);
}

/* the items of the panel; what was there before goes when the panel is drawn (hd_note_solid) */
void draw_sprite(void *target, void *sprite, int width)
{
    int at = (unsigned char *)target - screen;

    game_draw_sprite(target, sprite, width);
    if (!hd_on || !hd_is_on_screen(target))
        return;
    game_draw_sprite(hd_work.explained + at, sprite, width);
    hd_note_loose(&hd_work, hd_find_sprite(sprite, width), at % SCREEN_WIDTH, at / SCREEN_WIDTH, hd_whole);
    only_in_block = 0;
}

void hd_is_drawn(struct hd_rect area) { is_drawn(area); }

void hd_explain(struct hd_rect a)
{
    a = hd_cut(a, hd_whole);
    if (hd_is_empty(a))
        return;
    for (int y = a.t; y < a.b; y++)
        memcpy(hd_work.explained + y * SCREEN_WIDTH + a.l, screen + y * SCREEN_WIDTH + a.l, a.r - a.l);
    is_drawn(a);
}

void hd_cover(struct hd_rect a)
{
    hd_forget(&hd_work, hd_cut(a, hd_whole));
    hd_explain(a);
}

/* ------------------------------------------------------------ the map is drawn anew, or moved */

void draw_view_window(void)
{
    if (hd_on)
        hd_forget(&hd_work, map_view), only_in_block = 0;
    game_draw_view_window();
}

void draw_view_cells(short down, short right)
{
    if (hd_on)
        hd_forget(&hd_work, hd_cut(clip_window(), map_view)), is_drawn(clip_window());
    game_draw_view_cells(down, right);
}

static void scrolled(void (*game)(int), int rest, int right, int down)
{
    game(rest);
    if (!hd_on)
        return;
    ALSO_EXPLAINED(game(rest));
    only_in_block = 0;
    hd_scroll(&hd_work, right, down, map_view);
}

#define SCROLL(name, right, down) \
    void game_scroll_view_##name(int rest); \
    void scroll_view_##name(int rest) { scrolled(game_scroll_view_##name, rest, right, down); }

SCROLL(left, rest - FULL_COLUMNS, 0)
SCROLL(right, FULL_COLUMNS - rest, 0)
SCROLL(down, 0, FULL_ROWS - rest)
SCROLL(up, 0, rest - FULL_ROWS)
SCROLL(left_down, rest - FULL_DIAGONAL, (FULL_DIAGONAL - rest) / 2)
SCROLL(right_down, FULL_DIAGONAL - rest, (FULL_DIAGONAL - rest) / 2)
SCROLL(left_up, rest - FULL_DIAGONAL, (rest - FULL_DIAGONAL) / 2)
SCROLL(right_up, FULL_DIAGONAL - rest, (rest - FULL_DIAGONAL) / 2)

/* ------------------------------------------------------------ copies */

static struct hd_surface *surface(int number)
{
    return number == 0 ? &hd_shown : number == 1 ? &hd_work : NULL;
}

void clear_screen(int number)
{
    game_clear_screen(number);
    if (!hd_on || !surface(number))
        return;
    hd_clear(surface(number));
    hd_fill(surface(number), hd_whole, 0);      /* or the square pixels of letters would look out behind the smooth ones */
    only_in_block = 0;
}

/* called by copy_screen of ../crt.c when the game has copied */
void hd_copied(int from, int to)
{
    if (!hd_on || from == to || !surface(from) || !surface(to))
        return;
    hd_copy_surface(surface(to), surface(from));
    if (flash_left && --flash_left)     /* the game puts the map back itself before the next picture, without a call */
        hd_copy_notes(&hd_work, &before_flash, map_view);
}

void copy_rect_to_screen(int left, int top, int right, int bottom)
{
    game_copy_rect_to_screen(left, top, right, bottom);
    if (hd_on)
        hd_copy_notes(&hd_shown, &hd_work, (struct hd_rect){left, top, right, bottom});
}

void show_rectangle(int left, int top, int right, int bottom)
{
    game_show_rectangle(left, top, right, bottom);
    if (hd_on)
        hd_copy_notes(&hd_shown, &hd_work, (struct hd_rect){left, top, right + 1, bottom + 1});
}

void copy_screen_range(int to_screen, unsigned char *start, unsigned char *end)
{
    int is_shown = (short)to_screen != 0, length = (unsigned short)(end - start);
    int first = (start - (is_shown ? screen : VGA)) / SCREEN_WIDTH;

    game_copy_screen_range(to_screen, start, end);
    if (hd_on)
        hd_copy_notes(is_shown ? &hd_shown : &hd_work, is_shown ? &hd_work : &hd_shown,
                      (struct hd_rect){0, first, SCREEN_WIDTH, first + length / SCREEN_WIDTH});
    if (!is_shown)
        only_in_block = 0;
}

void save_block_from_screen(short top, short left, short bottom, short right)
{
    game_save_block_from_screen(top, left, bottom, right);
    if (!hd_on || !block_valid)
        return;
    hd_copy_surface(&block, &hd_work);
    only_in_block = 1;
}

void copy_block_to_screen(void)
{
    game_copy_block_to_screen();
    if (!hd_on || !block_valid)
        return;
    if (only_in_block)
        hd_copy_surface(&hd_work, &block);
    else
        hd_copy_notes(&hd_work, &block, block_area());
}

void play_dimmed_sprite_anim(short amount)
{
    if (hd_on) {
        hd_clear(&before_flash);
        hd_copy_notes(&before_flash, &hd_work, map_view);
        flash_left = FLASH_FRAMES;
    }
    if (hd_on) {                        /* before the first picture the game cuts the lower half off all colours of the map, on the screen itself */
        unsigned char change[256];

        for (int c = 0; c < 256; c++)
            change[c] = c & 0xf0;
        hd_change(&hd_shown, map_view, change);
        for (int i = 0; i < VIEW_HEIGHT * SCREEN_WIDTH; i++)
            hd_shown.explained[i] &= 0xf0;
    }
    game_play_dimmed_sprite_anim(amount);
    flash_left = 0;
}

/* ------------------------------------------------------------ the pointer */

/* all of it, also where it has by chance the colour of the map */
void hd_mark_pointer(unsigned char *unexplained)
{
    const unsigned char *p = mouse.sprite;
    int width, height, left, top;

    if (cursor_save.drawn != POINTER_SAVED || mouse.screen != 0 || !p)
        return;
    width = p[0] << 8 | p[1];
    height = p[2] << 8 | p[3];
    left = cursor_save.x ? 0 : width - cursor_save.width;       /* columns cut off by the edge of the screen */
    top = cursor_save.y ? 0 : height - cursor_save.height;
    if (cursor_save.x < 0 || cursor_save.y < 0 || cursor_save.x + cursor_save.width > SCREEN_WIDTH
        || cursor_save.y + cursor_save.height > SCREEN_HEIGHT || left < 0 || top < 0)
        return;
    for (int y = 0; y < cursor_save.height; y++)
        for (int x = 0; x < cursor_save.width; x++) {
            int c = p[POINTER_HEADER + (y + top) * width + x + left];
            int at = (cursor_save.y + y) * SCREEN_WIDTH + cursor_save.x + x;

            if (c && VGA[at] == c)
                unexplained[at] = 1;
        }
}

int hd_take_pointer(unsigned char *picture, struct hd_pointer *out)
{
    static unsigned char pixels[POINTER_MOST * POINTER_MOST];
    static struct hd_surface nowhere;
    const unsigned char *p = mouse.sprite, *under = cursor_save.pixels;
    unsigned char mask[POINTER_MOST * POINTER_MOST];
    int width, height;

    if (cursor_save.drawn != POINTER_SAVED || mouse.screen != 0 || !p)
        return 0;
    width = p[0] << 8 | p[1];
    height = p[2] << 8 | p[3];
    if (width <= 0 || height <= 0 || width > POINTER_MOST || height > POINTER_MOST || cursor_save.x < 0 || cursor_save.y < 0
        || cursor_save.x + cursor_save.width > SCREEN_WIDTH || cursor_save.y + cursor_save.height > SCREEN_HEIGHT)
        return 0;
    for (int y = 0; y < cursor_save.height; y++)
        memcpy(picture + (cursor_save.y + y) * SCREEN_WIDTH + cursor_save.x, under + y * cursor_save.width, cursor_save.width);
    memcpy(pixels, p + POINTER_HEADER, width * height);
    for (int i = 0; i < width * height; i++)
        mask[i] = pixels[i] != 0;
    nowhere.count = 0;
    hd_note_picture(&nowhere, pixels, mask, width, height, 0, 0, hd_whole);
    if (!nowhere.count)
        return 0;
    out->sprite = nowhere.items[0].sprite;
    out->x = mouse.x;
    out->y = mouse.y;
    out->hot_x = -mouse.hotspot_x;
    out->hot_y = -mouse.hotspot_y;
    return 1;
}
