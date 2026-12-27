#include "game.h"

#define BLOCKED 0xff
#define SLOT_COUNT 170

/*
 * @0003bba0: walk through the walls and objects of a step from the cell
 * (x, y, z) to the neighbour (to_x, to_y) in the direction facing, 0 to 7.
 * What a unit with this move_mode pays for them is summed in step_cost.
 * A diagonal step looks at every cell it touches. DAT_000726bc becomes 1
 * for a craft door in the way and 2 for a door. A part with a key kind
 * (is_open) stays closed unless that item lies on the current level.
 * Returns 1 when the step is blocked.
 */
short check_step_walls(short y, short x, short z, short to_y, short to_x,
short facing, unsigned char move_mode)
{
    short blocked = 0;
    unsigned char *cell;
    struct mcd_rec *rec;
    struct key_slot *slot;
    short i;

    DAT_000726bc = 0;
    step_cost = 0;
    switch ((unsigned short)facing) {
    case 0:
        cell = cell_address(x, y, z);
        if (cell[2] != 0) {
            rec = &mcd_records[cell[2]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                DAT_000726bc = 1;
            }
            if (rec->door != 0) {
                DAT_000726bc = 2;
            }
        }
        break;
    case 1:
        cell = cell_address(x, y, z);
        if (cell[2] != 0) {
            rec = &mcd_records[cell[2]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                blocked = 1;
            }
        }
        cell = cell_address(x + 1, y, z);
        if (cell[1] != 0) {
            rec = &mcd_records[cell[1]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
        }
        if (cell[2] != 0) {
            rec = &mcd_records[cell[2]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
        }
        if (cell[3] != 0) {
            rec = &mcd_records[cell[3]];
            if (rec->big_wall != 0) {
                if (rec->tu_cost[move_mode] == BLOCKED) {
                    blocked = 1;
                } else {
                    step_cost += rec->tu_cost[move_mode];
                }
            }
        }
        cell = cell_address(to_x, to_y, z);
        if (cell[1] != 0) {
            rec = &mcd_records[cell[1]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                blocked = 1;
            }
        }
        cell = cell_address(to_x - 1, to_y, z);
        if (cell[3] != 0) {
            rec = &mcd_records[cell[3]];
            if (rec->big_wall != 0) {
                if (rec->tu_cost[move_mode] == BLOCKED) {
                    blocked = 1;
                } else {
                    step_cost += rec->tu_cost[move_mode];
                }
            }
        }
        break;
    case 2:
        cell = cell_address(to_x, to_y, z);
        if (cell[1] != 0) {
            rec = &mcd_records[cell[1]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                DAT_000726bc = 1;
            }
            if (rec->door != 0) {
                DAT_000726bc = 2;
            }
        }
        break;
    case 3:
        cell = cell_address(x, y + 1, z);
        if (cell[2] != 0) {
            rec = &mcd_records[cell[2]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                blocked = 1;
            }
        }
        if (cell[3] != 0) {
            rec = &mcd_records[cell[3]];
            if (rec->big_wall != 0) {
                if (rec->tu_cost[move_mode] == BLOCKED) {
                    blocked = 1;
                } else {
                    step_cost += rec->tu_cost[move_mode];
                }
            }
        }
        cell = cell_address(x + 1, y, z);
        if (cell[1] != 0) {
            rec = &mcd_records[cell[1]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
        }
        if (cell[3] != 0) {
            rec = &mcd_records[cell[3]];
            if (rec->big_wall != 0) {
                if (rec->tu_cost[move_mode] == BLOCKED) {
                    blocked = 1;
                } else {
                    step_cost += rec->tu_cost[move_mode];
                }
            }
        }
        cell = cell_address(to_x, to_y, z);
        if (cell[1] != 0) {
            rec = &mcd_records[cell[1]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                blocked = 1;
            }
        }
        if (cell[2] != 0) {
            rec = &mcd_records[cell[2]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                blocked = 1;
            }
        }
        break;
    case 4:
        cell = cell_address(to_x, to_y, z);
        if (cell[2] != 0) {
            rec = &mcd_records[cell[2]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                DAT_000726bc = 1;
            }
            if (rec->door != 0) {
                DAT_000726bc = 2;
            }
        }
        break;
    case 5:
        cell = cell_address(x, y, z);
        if (cell[1] != 0) {
            rec = &mcd_records[cell[1]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                blocked = 1;
            }
        }
        cell = cell_address(x, y + 1, z);
        if (cell[1] != 0) {
            rec = &mcd_records[cell[1]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                blocked = 1;
            }
        }
        if (cell[2] != 0) {
            rec = &mcd_records[cell[2]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
        }
        if (cell[3] != 0) {
            rec = &mcd_records[cell[3]];
            if (rec->big_wall != 0) {
                if (rec->tu_cost[move_mode] == BLOCKED) {
                    blocked = 1;
                } else {
                    step_cost += rec->tu_cost[move_mode];
                }
            }
        }
        cell = cell_address(x - 1, y, z);
        if (cell[3] != 0) {
            rec = &mcd_records[cell[3]];
            if (rec->big_wall != 0) {
                if (rec->tu_cost[move_mode] == BLOCKED) {
                    blocked = 1;
                } else {
                    step_cost += rec->tu_cost[move_mode];
                }
            }
        }
        cell = cell_address(to_x, to_y, z);
        if (cell[2] != 0) {
            rec = &mcd_records[cell[2]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                blocked = 1;
            }
        }
        break;
    case 6:
        cell = cell_address(x, y, z);
        if (cell[1] != 0) {
            rec = &mcd_records[cell[1]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                DAT_000726bc = 1;
            }
            if (rec->door != 0) {
                DAT_000726bc = 2;
            }
        }
        break;
    case 7:
        cell = cell_address(x, y, z);
        if (cell[1] != 0) {
            rec = &mcd_records[cell[1]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                blocked = 1;
            }
        }
        if (cell[2] != 0) {
            rec = &mcd_records[cell[2]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                blocked = 1;
            }
        }
        cell = cell_address(x - 1, y, current_z);
        if (cell[2] != 0) {
            rec = &mcd_records[cell[2]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
        }
        if (cell[3] != 0) {
            rec = &mcd_records[cell[3]];
            if (rec->big_wall != 0) {
                if (rec->tu_cost[move_mode] == BLOCKED) {
                    blocked = 1;
                } else {
                    step_cost += rec->tu_cost[move_mode];
                }
            }
        }
        cell = cell_address(x, y - 1, z);
        if (cell[1] != 0) {
            rec = &mcd_records[cell[1]];
            if (rec->tu_cost[move_mode] == BLOCKED) {
                blocked = 1;
            } else {
                step_cost += rec->tu_cost[move_mode];
            }
            if (rec->ufo_door != 0) {
                blocked = 1;
            }
        }
        if (cell[3] != 0) {
            rec = &mcd_records[cell[3]];
            if (rec->big_wall != 0) {
                if (rec->tu_cost[move_mode] == BLOCKED) {
                    blocked = 1;
                } else {
                    step_cost += rec->tu_cost[move_mode];
                }
            }
        }
        break;
    }
    if (DAT_000726bc != 0 && blocked == 0 && rec->is_open != 0) {
        slot = key_slots;
        blocked = 1;
        for (i = 0; i < SLOT_COUNT; i++, slot++) {
            if (slot->kind == rec->is_open
                    && slot->entry_index == current_index) {
                blocked = 0;
                break;
            }
        }
    }
    return blocked;
}
