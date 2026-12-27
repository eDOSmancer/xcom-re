/* What the two files with caught routines share: hd_hooks.c (the map, copies) and hd_panel.c (panel, screens, menus). */
#ifndef NATIVE_TACTICAL_HOOKS_H
#define NATIVE_TACTICAL_HOOKS_H

#include "../hd.h"

extern unsigned char *screen;
extern struct hd_surface hd_work;       /* the notes of the shadow screen */

/* the same drawing on `explained` */
#define ALSO_EXPLAINED(call) do { \
        unsigned char *real_screen = screen; \
        screen = hd_work.explained; \
        call; \
        screen = real_screen; \
    } while (0)

int hd_is_on_screen(const void *at);
void hd_is_drawn(struct hd_rect area);          /* something was drawn there */
void hd_explain(struct hd_rect area);           /* all that is there now has its notes */
void hd_cover(struct hd_rect area);             /* the same, and the notes from before go */
void hd_note_loose(struct hd_surface *s, struct hd_sprite *sprite, int x, int y, struct hd_rect clip);  /* no part of the map: smooth if it has no master */
void hd_fill(struct hd_surface *s, struct hd_rect area, int colour);

#endif
