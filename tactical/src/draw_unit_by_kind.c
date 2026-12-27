#include "game.h"

/*
 * @00046d80: draw one unit record, choosing the drawing routine from the
 * record's kind byte (0 to 17). A unit of four cells is drawn with
 * four calls, quarter 0 to 3 (see walk_unit_to_cell). Afterwards a unit with
 * field 0x72 set gets its marker sprite, frame 4 + marker_frame, one row
 * down by height unless bit_0 is set.
 */
void draw_unit_by_kind(struct battle_unit *unit, short y, short x,
                       short walk_frame, short flags, short quarter)
{
    switch ((unsigned char)unit->unit_kind) {
    case KIND_XCOM_0:
    case KIND_XCOM_1:
    case KIND_XCOM_2:
        draw_humanoid(unit, y, x, walk_frame, flags, 0, 0);
        break;
    case KIND_TANK:
        draw_tank(unit, y, x, flags, quarter);
        break;
    case KIND_SECTOID:
        draw_humanoid(unit, y, x, walk_frame, flags, 5, 5);
        break;
    case KIND_SNAKEMAN:
        draw_snakeman(unit, y, x, walk_frame, flags);
        break;
    case KIND_ETHEREAL:
        draw_ethereal(unit, y, x, walk_frame, flags);
        break;
    case KIND_MUTON:
        draw_humanoid(unit, y, x, walk_frame, flags, 0, -2);
        break;
    case KIND_FLOATER:
        draw_floater(unit, y, x, walk_frame, flags);
        break;
    case KIND_CELATID:
        draw_celatid(unit, y, x, flags);
        break;
    case KIND_SILACOID:
        draw_silacoid(unit, y, x);
        break;
    case KIND_CHRYSSALID:
        draw_chryssalid(unit, y, x, walk_frame, flags);
        break;
    case KIND_REAPER:
    case KIND_SECTOPOD:
        draw_reaper((struct draw_record *)unit, y, x, walk_frame, flags,
                    quarter);
        break;
    case KIND_CYBERDISC:
        draw_cyberdisc(unit, y, x, quarter);
        break;
    case KIND_CIVILIAN_MAN:
    case KIND_CIVILIAN_WOMAN:
    case KIND_ZOMBIE:
        draw_civilian(unit, y, x, walk_frame, flags);
        break;
    }
    if (unit->damage_turns != 0) {
        if (unit->bit_0 == 0) {
            y += unit->height;
        }
        draw_indexed_sprite(4 + marker_frame, (int)smoke_pictures,
                            smoke_table, y, x, 0);
    }
}
