#include "game.h"

#define SLOT_COUNT 50
#define SCREEN_STRIDE 320 /* bytes per row of the shadow screen */
#define VIEW_W 257 /* columns of the map view */
#define VIEW_H 200 /* rows of the screen */
#define VIEW_X 128 /* screen column of projected x = 0 */
#define VIEW_Y 100 /* screen row of projected y = 0 */
#define NO_POINT (-10000) /* projection result for a point that is not shown */
#define UNIT_FLAG_ACTIVE 1
#define KIND_ALT 6 /* drawn in place of kind 1 when its unit has no altitude */

/*
 * @000413a0: draws a marker for each slot on the shadow screen: a 3x3 glyph
 * around the slot's projected point, in the colour of its kind. Unused and
 * flagged slots are skipped, and so is a kind 2 slot whose unit is active.
 * colour_offset is added to every colour and is toggled at the end.
 */
void draw_slot_markers(void)
{
    short slot;
    short kind;
    short unit;
    short hidden;
    struct point16 pos;
    short x;
    short y;
    unsigned char *glyph;
    short colour;
    short wx;
    short shape;
    short wy;

    for (slot = 0; slot < SLOT_COUNT; slot++) {
        if (location[slot].kind != 0
            && location[slot].is_hidden == 0) {
            unit = location[slot].unit;
            kind = location[slot].kind;
            hidden = 0;
            if (kind == 2
                && craftlist[unit].is_at_base) {
                hidden = 1;
            }
            if (hidden == 0) {
                wx = location[slot].longitude;
                wy = location[slot].latitude;
                pos = project_point_rounded(wx, wy);
                if (pos.x != NO_POINT) {
                    pos.x += VIEW_X;
                    pos.y += VIEW_Y;
                    if (pos.x < VIEW_W && pos.x >= 0
                        && pos.y < VIEW_H && pos.y >= 0) {
                        if (location[slot].kind == 1
                            && craftlist[unit].altitude == 0) {
                            kind = KIND_ALT;
                        }
                        colour = marker_colour[kind] + colour_offset;
                        shape = marker_shape[kind];
                        glyph = &marker_glyphs[shape * 9];
                        for (x = pos.x - 1; x < pos.x + 2; x++) {
                            for (y = pos.y - 1; y < pos.y + 2; y++) {
                                if (x >= 0 && x < VIEW_W && y >= 0
                                    && y < VIEW_H && *glyph != 0) {
                                    shadow_cursor = shadow_screen
                                        + x + SCREEN_STRIDE * y;
                                    *shadow_cursor = colour;
                                }
                                glyph++;
                            }
                        }
                    }
                }
            }
        }
    }
    colour_offset = (colour_offset == 0);
}
