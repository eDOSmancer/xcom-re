/*
 * The window, mouse and keyboard, through SDL. The picture is what the game has
 * in the video memory (320 x 200 numbers of colours), shown 4:3 in any window.
 */
#include <SDL3/SDL.h>
#include <stdlib.h>
#include <string.h>
#include "hd.h"

#define QUEUE           64
#define ASPECT_W        4
#define ASPECT_H        3
#define CLOSED          99              /* exit code: the player closed the window; the start command ends */
#define EXTENDED        0x100

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static SDL_FRect shown;                 /* where the picture is in the window */
static float pointer_x, pointer_y;      /* where the mouse is in it */

static struct { int x, y, buttons; } mouse_queue[QUEUE], mouse_now = {160, 199, 0};
static unsigned mouse_in, mouse_out;
static int keys[QUEUE];
static unsigned keys_in, keys_out;

/*
 * The game looks at the mouse 70 times a second and compares the buttons with
 * the last time. So each press and release is handed out on its own, or a
 * quick click would be lost.
 */
void input_mouse(int x, int y, int buttons)
{
    unsigned last = mouse_in - 1;

    if (mouse_in != mouse_out && mouse_queue[last % QUEUE].buttons == buttons
        && (mouse_in - mouse_out > 1 || mouse_now.buttons == buttons)) {
        mouse_queue[last % QUEUE].x = x;
        mouse_queue[last % QUEUE].y = y;
    } else if (mouse_in - mouse_out < QUEUE) {
        mouse_queue[mouse_in % QUEUE].x = x;
        mouse_queue[mouse_in % QUEUE].y = y;
        mouse_queue[mouse_in++ % QUEUE].buttons = buttons;
    }
}

void next_mouse(int *x, int *y, int *buttons)
{
    if (mouse_in != mouse_out) {
        mouse_now.x = mouse_queue[mouse_out % QUEUE].x;
        mouse_now.y = mouse_queue[mouse_out % QUEUE].y;
        mouse_now.buttons = mouse_queue[mouse_out++ % QUEUE].buttons;
    }
    *x = mouse_now.x;
    *y = mouse_now.y;
    *buttons = mouse_now.buttons;
}

void input_key(int code)
{
    if (keys_in - keys_out < QUEUE)
        keys[keys_in++ % QUEUE] = code;
}

int next_key(int take)
{
    if (keys_in == keys_out)
        return -1;
    return keys[(take ? keys_out++ : keys_out) % QUEUE];
}

void window_open(void)
{
    const char *size = getenv("XCOM_WINDOW");
    int w = 960, h = 720;

    if (clock_is_virtual && !getenv("XCOM_SHOW"))
        return;
    if (size)
        SDL_sscanf(size, "%dx%d", &w, &h);
    SDL_SetHint(SDL_HINT_APP_NAME, "X-COM");
    if (!SDL_Init(SDL_INIT_VIDEO)
        || !SDL_CreateWindowAndRenderer("X-COM", w, h, SDL_WINDOW_RESIZABLE
                                        | (getenv("XCOM_FULLSCREEN") ? SDL_WINDOW_FULLSCREEN : 0),
                                        &window, &renderer))
        fail("no window: %s", SDL_GetError());
    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING,
                                SCREEN_WIDTH, SCREEN_HEIGHT);
    if (!texture)
        fail("no picture: %s", SDL_GetError());
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
    SDL_StartTextInput(window);
}

void window_close(void)
{
    if (window)
        SDL_Quit();
    window = NULL;
}

static int extended_key(SDL_Scancode code)
{
    static const struct { SDL_Scancode key; int scan; } table[] = {
        {SDL_SCANCODE_UP, 0x48}, {SDL_SCANCODE_DOWN, 0x50}, {SDL_SCANCODE_LEFT, 0x4b},
        {SDL_SCANCODE_RIGHT, 0x4d}, {SDL_SCANCODE_HOME, 0x47}, {SDL_SCANCODE_END, 0x4f},
        {SDL_SCANCODE_PAGEUP, 0x49}, {SDL_SCANCODE_PAGEDOWN, 0x51}, {SDL_SCANCODE_INSERT, 0x52},
        {SDL_SCANCODE_DELETE, 0x53},
    };

    if (code >= SDL_SCANCODE_F1 && code <= SDL_SCANCODE_F10)
        return 0x3b + code - SDL_SCANCODE_F1;
    for (unsigned i = 0; i < SDL_arraysize(table); i++)
        if (table[i].key == code)
            return table[i].scan;
    return 0;
}

static void key_down(const SDL_KeyboardEvent *e)
{
    int scan;

    if (e->key == SDLK_F11) {
        if (!e->repeat)
            hd_switch();
    } else if (e->key == SDLK_RETURN && (e->mod & SDL_KMOD_ALT)) {
        if (!e->repeat)
            SDL_SetWindowFullscreen(window, !(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN));
    } else if (e->key == SDLK_RETURN || e->key == SDLK_KP_ENTER) {
        input_key('\r');
    } else if (e->key == SDLK_ESCAPE || e->key == SDLK_BACKSPACE || e->key == SDLK_TAB) {
        input_key(e->key);
    } else if ((scan = extended_key(e->scancode)) != 0) {
        input_key(EXTENDED + scan);
    }
}

/* letters as DOS had them (code page 437), for names of bases and soldiers */
static void text(const char *s)
{
    static const char letters[] = "ÇüéâäàåçêëèïîìÄÅÉæÆôöòûùÿÖÜ";
    const char *p = s;
    Uint32 c;

    while ((c = SDL_StepUTF8(&p, NULL)) != 0) {
        const char *q = letters;
        Uint32 d;

        if (c < 0x80) {
            input_key(c);
            continue;
        }
        for (int code = 0x80; (d = SDL_StepUTF8(&q, NULL)) != 0; code++)
            if (c == d)
                input_key(code);
    }
}

static void mouse(float wx, float wy, SDL_MouseButtonFlags flags)
{
    float x, y;

    SDL_RenderCoordinatesFromWindow(renderer, wx, wy, &x, &y);
    x = (x - shown.x) * SCREEN_WIDTH / (shown.w > 0 ? shown.w : 1);
    y = (y - shown.y) * SCREEN_HEIGHT / (shown.h > 0 ? shown.h : 1);
    pointer_x = SDL_clamp(x, 0, SCREEN_WIDTH);
    pointer_y = SDL_clamp(y, 0, SCREEN_HEIGHT);
    input_mouse(SDL_clamp((int)x, 0, SCREEN_WIDTH - 1), SDL_clamp((int)y, 0, SCREEN_HEIGHT - 1),
                (flags & SDL_BUTTON_LMASK ? 1 : 0) | (flags & SDL_BUTTON_RMASK ? 2 : 0));
}

static void events(void)
{
    SDL_Event e;

    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_EVENT_QUIT:
            sound_close();
            window_close();
            exit(CLOSED);
        case SDL_EVENT_KEY_DOWN:
            key_down(&e.key);
            break;
        case SDL_EVENT_TEXT_INPUT:
            text(e.text.text);
            break;
        case SDL_EVENT_MOUSE_MOTION:
            mouse(e.motion.x, e.motion.y, e.motion.state);
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
            mouse(e.button.x, e.button.y, SDL_GetMouseState(NULL, NULL));
            break;
        case SDL_EVENT_WINDOW_MOUSE_ENTER:      /* the game draws its own pointer */
            SDL_HideCursor();
            break;
        }
    }
}

/* the whole picture, enlarged by SDL */
static SDL_Texture *small_picture(void)
{
    static Uint32 pixels[SCREEN_WIDTH * SCREEN_HEIGHT];
    Uint32 colours[256];

    for (int i = 0; i < 256; i++) {
        Uint32 c = 0;

        for (int k = 0; k < 3; k++)
            c = c << 8 | dac[i][k] << 2 | dac[i][k] >> 4;
        colours[i] = c;
    }
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++)
        pixels[i] = colours[VGA[i]];
    SDL_UpdateTexture(texture, NULL, pixels, SCREEN_WIDTH * sizeof *pixels);
    return texture;
}

/* the picture in high resolution (hd.h), made for this size of the window; NULL: there is none now */
static SDL_Texture *large_picture(int w, int h)
{
    static SDL_Texture *large;
    static int large_w, large_h;
    const uint32_t *pixels;
    int changed;

    if (!hd_usable() || w < SCREEN_WIDTH || h < SCREEN_HEIGHT)
        return NULL;
    if (!large || large_w != w || large_h != h) {
        SDL_DestroyTexture(large);
        large = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, w, h);
        if (!large)
            return NULL;
        SDL_SetTextureScaleMode(large, SDL_SCALEMODE_NEAREST);
        large_w = w;
        large_h = h;
        changed = 1;
        pixels = hd_compose(hd_view(w, h), NULL);
    } else {
        pixels = hd_compose(hd_view(w, h), &changed);
    }
    if (changed)
        SDL_UpdateTexture(large, NULL, pixels, w * sizeof *pixels);
    return large;
}

/* the game's pointer, smooth and where the mouse really is, not at the next original pixel */
static void show_pointer(void)
{
    static SDL_Texture *arrow;
    static int arrow_w, arrow_h;
    int w, h, hot_x, hot_y;
    const uint32_t *pixels = hd_pointer_picture(shown.w, shown.h, &w, &h, &hot_x, &hot_y);
    SDL_FRect at;

    if (!pixels)
        return;
    if (!arrow || arrow_w != w || arrow_h != h) {
        SDL_DestroyTexture(arrow);
        arrow = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, w, h);
        if (!arrow)
            return;
        SDL_SetTextureScaleMode(arrow, SDL_SCALEMODE_NEAREST);
        SDL_SetTextureBlendMode(arrow, SDL_BLENDMODE_BLEND_PREMULTIPLIED);
        arrow_w = w;
        arrow_h = h;
    }
    SDL_UpdateTexture(arrow, NULL, pixels, w * sizeof *pixels);
    at = (SDL_FRect){(int)(shown.x + pointer_x * shown.w / SCREEN_WIDTH - hot_x),
                     (int)(shown.y + pointer_y * shown.h / SCREEN_HEIGHT - hot_y), w, h};
    SDL_SetRenderClipRect(renderer, &(SDL_Rect){shown.x, shown.y, shown.w, shown.h});
    SDL_RenderTexture(renderer, arrow, NULL, &at);
    SDL_SetRenderClipRect(renderer, NULL);
}

void window_show(void)
{
    SDL_Texture *picture;
    int w, h, is_large;

    if (!window)
        return;
    events();
    SDL_GetRenderOutputSize(renderer, &w, &h);
    shown.w = w * ASPECT_H < h * ASPECT_W ? w : h * ASPECT_W / ASPECT_H;
    shown.h = shown.w * ASPECT_H / ASPECT_W;
    shown.x = (int)((w - shown.w) / 2);
    shown.y = (int)((h - shown.h) / 2);
    picture = large_picture(shown.w, shown.h);
    is_large = picture != NULL;
    if (is_large) {                      /* one of its pixels for each of the window */
        shown.w = (int)shown.w;
        shown.h = (int)shown.h;
    } else {
        picture = small_picture();
    }
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, picture, NULL, &shown);
    if (is_large)
        show_pointer();
    SDL_RenderPresent(renderer);
}
