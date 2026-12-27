#include <i86.h>
#include <stdio.h>

/* Library function with a known address in this program. */
extern FILE *fopen(const char *name, const char *mode); /* @000479fd */
extern FILE __near __iob[]; /* @000690e8: stdin, stdout, stderr, ... */

/* Shared structs, enums and typedefs. */

#ifndef NULL
#define NULL ((void *)0)
#endif

/* what a list screen is asked to show or to make */
struct request {
    short unk_00;
    short kind;     /* +2: index into kind_table */
    short unk_04;
    short text;     /* +6: number of a free text, 0 for none */
};

/* where a window goes on the screen */
struct window_pos {
    short top;
    short unk_02;
    short left;
    short unk_06;
};


/* A point in space, or a direction scaled by 1024. */
struct point3 {
    short x;
    short y;
    short z;
};

/* 124-byte unit record of the tactical program (uniref.dat); the same struct as in its types.h */
#pragma pack(1)
struct battle_unit {
    signed char unit_kind;
    char armour_worn;
    int sprite_base;
    unsigned short *sprite_table; /* table handed to draw_indexed_sprite */
    unsigned char facing;
    unsigned char move_mode;
    unsigned char time_units;
    unsigned char health;
    unsigned char stun;
    unsigned char energy;
    unsigned char reactions;
    unsigned char load_limit;
    char armour_values[5];
    unsigned char base_accuracy;
    unsigned char turn_offset;
    unsigned char max_time_units;
    unsigned char max_health;
    unsigned char max_energy;
    char unk_1c[9];
    unsigned char psi_skill;
    char unk_26[2];
    unsigned char soldier_index;
    unsigned char anim_frame;
    unsigned char rank;
    char unk_2b;
    unsigned char aggression;
    char energy_shift;
    unsigned char field_2e;
    signed char height;
    char unk_30;
    unsigned char stand_height;
    unsigned char kneel_height;
    unsigned char base_height;
    char radius;
    unsigned char left_hand;
    unsigned char right_hand;
    char armour_kind;
    unsigned char strike_accuracy;
    unsigned char psi_strength;
    unsigned char morale;
    unsigned char morale_loss_rate;
    unsigned char morale_state;
    unsigned char walk_step;
    unsigned char walk_phase;
    unsigned char wounds[6];
    unsigned char route_pos;
    unsigned char route_index;
    char unk_47[2];
    unsigned char memory_turns;
    unsigned char plan;
    char unk_4b;
    short missions;
    short kills;
    unsigned char reactions_xp;
    unsigned char firing_xp;
    unsigned char melee_xp;
    unsigned char throwing_xp;
    unsigned char psi_xp;
    unsigned char morale_xp;
    char name[25];
    unsigned char is_raised;
    unsigned char move_done;
    unsigned char has_turret;
    char damage_turns;
    unsigned char is_female;
    unsigned char sprite_no;
    unsigned char attack_index;
    unsigned char shots_left;
    char unk_77;
    unsigned int bit_0 : 1;      /* +78: the flags are one 32-bit word */
    unsigned int bit_1 : 1;
    unsigned int bit_2 : 1;
    unsigned int bit_3 : 1;
    unsigned int is_marked : 1;
    unsigned int bit_5 : 1;
    unsigned int is_kneeling : 1;
    unsigned int bit_7 : 1;
    unsigned int unk_8 : 24;
};
#pragma pack()

/* 14-byte position entry of the tactical program (unipos.dat) */
#pragma pack(1)
struct entry14 {
    signed char y;        /* a place on the map: row, column, level */
    signed char x;
    signed char level;
    unsigned char field_03;
    struct battle_unit *source;  /* the unit it stands for */
    unsigned char turns_counted;
    unsigned char side;
    unsigned int taken_over : 1;      /* +0a: the flags are one 32-bit word */
    unsigned int is_active : 1;      /* 1 marks a level that counts */
    unsigned int in_group : 1;   /* one of four neighbouring entries */
    unsigned int part : 2;       /* which of the four, 0 to 3 */
    unsigned int bit_5 : 1;
    unsigned int bit_6 : 1;
    unsigned int bit_7 : 1;
    unsigned int unk_8 : 24;
};
#pragma pack()

/* 16-byte object slot of the tactical program (obposref.dat) */
#pragma pack(1)
struct key_slot {
    signed char kind;
    signed char cell[3];
    signed char entry_index;  /* -1: no key */
    signed char field_05;
    short key;
    signed char flag_08;
    signed char field_09[3];
    unsigned int is_marked : 1;      /* +0c */
    unsigned int is_flagged : 1;
    unsigned int is_shown : 1;
    unsigned int bit_3 : 1;
    unsigned int unk_4 : 28;
};
#pragma pack()


/* 68-byte record of soldier.dat. Offsets and widths come from the code; the names follow the known save format. */
struct soldier_rec {
    short rank;
    short base;
    short craft;
    short craft_before;         /* craft before the soldier was wounded */
    short missions;
    short kills;
    short recovery_days;
    short value;
    char name[25];
    unsigned char transfer_base;
    unsigned char initial[11];  /* +0x2a: time units, health, energy, reactions, strength, firing, throwing, ... */
    unsigned char gained[9];    /* +0x35: improvement of the same abilities */
    unsigned char armour;
    unsigned char psi_gain;
    unsigned char in_psi_lab;
    unsigned char promoted;
    unsigned char female;
    unsigned char look;
};

/* 292-byte record of base.dat. Offsets and widths come from the code; the names follow the known save format. */
struct base_rec {
    char name[16];
    short detection[3];
    signed char module[6][6];         /* +0x16: facility on each square */
    unsigned char days_left[6][6];    /* +0x3a: days until it is built */
    unsigned char engineers;
    unsigned char scientists;
    unsigned short stores[96];        /* +0x60: stock of each item */
    unsigned int unused : 1;          /* +0x120: 1 when there is no base here */
    unsigned int unk_120 : 31;
};

/* 350-byte record of bprod.dat, one per base: 35 production projects. */
struct production_rec {
    int hours_left[35];
    short engineers[35];
    short ordered[35];
    short made[35];
};

/* 8-byte record of transfer.dat. Offsets and widths come from the code; the names follow the known save format. */
struct transfer_rec {
    unsigned char from_base;
    unsigned char to_base;
    unsigned char hours_left;
    unsigned char kind;
    short item;
    unsigned short quantity;
};

/* 28-byte record of the table at unit_kind_table; the words at 0 and 6 are known. */
struct entry_1c {
    short text_index;
    short field_02;
    short weapon_pods;
    short max_speed;
    short acceleration;
    short fuel_capacity;
    short damage_capacity;
    short field_0e;
    short field_10;
    short field_12;
    short weapon_range;
    short weapon_power;
    short cargo_space;
    short hwp_capacity;
};

/* 26-byte record: copied whole to cursor_target by start_mouse. */
#pragma pack(1)
struct mouse_setup {
    int field_00[6];
    short field_18;
};
#pragma pack()

/* One palette set: 16 colours of 3 bytes (red, green, blue). */
struct palette_set {
    unsigned char rgb[48];
};

/* 20-byte record of the table at location, one per slot. */
struct slot_entry {
    unsigned char kind;
    unsigned char unit; /* +0x01: index into the unit table at craftlist */
    short longitude;
    short latitude;
    short travel_time;
    short move_remainder;
    short value;
    char unk_0c[2];
    unsigned char transfer_state;
    char unk_0f;
    unsigned int is_hidden : 1; /* +0x10 */
    unsigned int is_detached : 1; /* set by detach_slot */
    unsigned int bit_2 : 1;
    unsigned int bit_3 : 1;
    unsigned int bit_4 : 1;
    unsigned int bit_5 : 1;
    unsigned int bit_6 : 1;
    unsigned int bit_7 : 1;
    unsigned int unk_8 : 24;
};

/* 104-byte record of the table at craftlist. */
struct unit_rec {
    signed char kind; /* +0x00: index into unit_kind_table */
    signed char weapon_1;
    short rounds_1;
    unsigned char active; /* +0x04: set to 1 by detach_slot */
    signed char weapon_2;
    short rounds_2;
    short field_08;
    short damage;
    short altitude;
    short speed;
    short slot;
    short link;
    short longitude;
    short latitude;
    short fuel;
    short base_slot;
    short mission_part;
    short region;
    short cell_col;
    short cell_row;
    short group;
    short reload_countdown;
    short speed_countdown;
    short work_state;
    unsigned char carried_items[56]; /* +0x2c: a list of bytes */
    unsigned int is_at_base : 1; /* +0x64: in service */
    unsigned int is_detached : 1;
    unsigned int is_waiting_stock : 1;
    unsigned int bit_3 : 1;
    unsigned int bit_4 : 1;
    unsigned int bit_5 : 1;
    unsigned int bit_6 : 1;
    unsigned int bit_7 : 1;
    unsigned int unk_8 : 24;
};

struct link_rec {
    short flag;           /* set to 1 when a unit leaves its link */
    short craft_kind;
    short field_04;
    short target_slot;
    short field_08;
    short craft_slot;
    short field_0c;
    short is_expanded;
    short field_10;
    short win_top;
    short win_left;
    short text_id;
    short text_steps_left;
    short field_1a;
    short distance;
    short field_1e;
    short field_20;
    short craft_speed;
    short field_24[2][15];
    short weapon_kind[2];
    short reload_wait[2];
    short countdown;
    short anim_frame;
    short field_6c;
    short field_6e;
    short field_70;
    short field_72;
    short field_74;
    struct unit_rec *p76;   /* +0x76: the craft */
    struct entry_1c *p7a;   /* +0x7a: its type */
    struct rec18 *p7e[2];   /* +0x7e: its weapons */
    struct unit_rec *p86;   /* +0x86: the unit it follows */
    struct entry_1c *p8a;   /* +0x8a: the type of that unit */
};

/* One turn of the globe, in 1/8 degree. */
#define LON_UNITS 2880

/* Entries in the region table regions. */
#define REGION_COUNT 34

/* 10-byte region record of the table at regions (34 of them). */
struct region_rec {
    short x_lo;     /* +0: x range; lo > hi means the range wraps */
    short x_hi;     /* +2 */
    short y_lo;     /* +4 */
    short y_hi;     /* +6 */
    short code;     /* +8: returned for a point inside */
};

/* from newsound.c */
typedef struct {
    char *sound;
    unsigned short sndlen;
    short *IsPlaying;
    short frequency;
} SNDSTRUC; /* 12 bytes */

/* from newsound.c */
typedef struct {
    unsigned int edi;
    unsigned int esi;
    unsigned int ebp;
    unsigned int Res;
    unsigned int ebx;
    unsigned int edx;
    unsigned int ecx;
    unsigned int eax;
    unsigned short Flags;
    unsigned short es;
    unsigned short ds;
    unsigned short fs;
    unsigned short gs;
    unsigned short ip;
    unsigned short cs;
    unsigned short sp;
    unsigned short ss;
} RMC_BLK; /* 50 bytes */

/* 22-byte record of the table at research_table. */
struct table22 {
    short count;             /* +0x00 */
    unsigned char item_02;
    unsigned char first_03;
    unsigned char second_04;
    unsigned char slot_05;
    unsigned char kind_06;   /* 3 for the records used here */
    unsigned char id_07;     /* 0x22 to 0x31 */
    unsigned char points;    /* +0x08 */
    char unk_09;
    union {
        unsigned char flags_0a;      /* the low byte of the bit fields */
        struct {
            unsigned int bit_0a : 1; /* +0x0a */
            unsigned int unk_0a : 31;
        };
    };
    unsigned int bit_0e : 1; /* +0x0e: start value of bit_12 */
    unsigned int unk_0e : 31;
    union {
        unsigned char flags_12;      /* the low byte of the bit fields */
        struct {
            unsigned int bit_12 : 1; /* +0x12 */
            unsigned int unk_12 : 31;
        };
    };
};

/* from newsound.c */
struct CONFIG {
    unsigned short Card;
    unsigned short BasePort;
    unsigned short Irq;
    unsigned short Dma;
    unsigned short MusicCard;
    unsigned short Reserved1;
    unsigned short Reserved2;
}; /* 14 bytes */

/* 7-byte record of the sound effect patch table at Patches. */
#pragma pack(1)
struct PATCH {
    short FxNum;   /* sound effect number the patch applies to, -1 ends the table */
    char *Name;
    unsigned char Num;   /* the effect to play in its place */
};
#pragma pack()

/* 20-byte entry of the table at DAT_00062e9e: a long at 0 and a word at 10. */
struct weight_entry {
    unsigned long quantity;
    char unk_04[6];
    unsigned short unit_cost;
    char unk_0c[8];
};

/* Where a point of the globe is drawn; result of project_globe_point. */
struct globe_point {
    short x;     /* from the centre of the globe, horizontal */
    short y;     /* from the centre of the globe, vertical */
    short front; /* 1 when the point faces the viewer, -1 when it is behind */
};

/* A name on the globe: entry of the table at map_labels. */
struct map_label {
    short lon;
    short lat;
    short name; /* index into game_text */
};

/* 20-byte entry of the table at purchase_table: a kind, and for kind 0 the
 * index of the word of the unit record to change. */
struct kind_entry20 {
    unsigned char kind;
    unsigned char index;
    char unk_02[4];
    int buy_price;
    int sell_price;          /* +0x0a: shown and paid by the sale screen */
    unsigned char hours_left;  /* hours left */
    char unk_0f;
    unsigned short quantity;
    unsigned char is_listed;
    char unk_13;
};

/* Record of 0x36 (54) bytes, one per kind; see kind_table. */
struct kind_info {
    unsigned char unk_00[0x14];
    unsigned char sprite;        /* +0x14: index in the sprite table */
    char unk_15;
    unsigned char damage;
    char unk_17;
    unsigned char span_x;
    unsigned char span_y;
    unsigned char ammo_1;
    unsigned char ammo_2;
    unsigned char ammo_3;
    char unk_1d[2];
    signed char damage_type;        /* +0x1f: index of a text */
    unsigned char auto_accuracy;
    unsigned char snap_accuracy;
    unsigned char aimed_accuracy;
    unsigned char auto_cost;
    unsigned char snap_cost;
    unsigned char aimed_cost;
    unsigned char rounds;      /* copied to flag_08 of a key_slot */
    unsigned char unk_27[7];
    unsigned char is_weapon;
    char unk_2f[2];
    unsigned char is_ammo;      /* zero: field_26 is not used */
    unsigned char unk_32[4];
};

/* Where an object was put on the grid of geodata_block. */
struct placed_entry {
    unsigned char id;
    unsigned char x10; /* x times 10 */
    unsigned char y10; /* y times 10 */
};

/* One record of the 59-byte object table at 0x65440. */
struct object_shape {
    unsigned char width;  /* cells the object covers */
    unsigned char height;
    unsigned char height_levels;
    unsigned char group;  /* 0 or 1: which entry of geodata_block.placed */
    char unk_04[55];
};

/* 0x5c-byte geodata block at geodata_block: two words, then the cell table from +0x0c to its end. */
struct geodata {
    short width;      /* first factor of the cell count */
    short height;      /* second factor of the cell count */
    short levels;
    short craft_id;         /* +0x06: id of the object placed last, group 0 */
    short ufo_id;         /* +0x08: id of the object placed last, other groups */
    short pass;             /* +0x0a: pass that run_geodata_pass made last */
    unsigned char cell[36]; /* +0x0c: value of each cell, 0xff while not yet set */
    unsigned char flags[36]; /* +0x30: one byte for each cell */
    unsigned char placed_count;    /* +0x54: objects placed */
    struct placed_entry placed[2]; /* +0x55: by group */
    char unk_5b;
};

/* 4-byte entry of the table at mark_pos: a pair of words. */
struct entry_04 {
    short x;
    short y;
};

/* One entry of the table at places: a longitude range, a latitude range, a value. */
struct region_entry {
    short x_lo; /* longitude range start; the range wraps when this is past field_02 */
    short x_hi; /* longitude range end */
    short y_lo; /* latitude range start */
    short y_hi; /* latitude range end */
    short code; /* value returned for the entry */
};

/* Position as two 16-bit coordinates, returned in eax by pick_random_spot. */
struct point16 {
    short x;
    short y;
};

/* What the player chose at the first start. */
struct settings {
    short language;             /* 0 English, 1 German, 2 French */
    short first_start;          /* 1 while the first start is not done */
};

/* One of the seven parts of a 56-byte mission record: 8 bytes. */
struct mission_part {
    short claim_state;             /* -1 marks a free part, see advance_mission */
    short units_spawned;
    unsigned short progress;    /* progress of the part, raised by advance_mission */
    unsigned short claimed_by;
};

/* 56-byte record of missions.dat (alien_missions), one per mission. */
struct mission_rec {
    struct mission_part part[7];
};

/* 40-byte summary written to missdat/saveinfo.dat. Only these fields are set; the rest is not written. */
struct save_info {
    short in_use;             /* always 0 */
    unsigned char name;     /* always 0 */
    char unk_03[25];
    short year;
    short month;
    short day;
    short hours;
    short minutes;
    short field_26;             /* always 0 */
};

/* 288-byte record of project.dat, one per base. Only the offsets of the used bytes are known. */
struct project_rec {
    short entry[96];                  /* +0x00: one word for each of 96 entries (unk_00 is entry[0]) */
    unsigned char scientists[96];         /* +0xc0: one byte for each of 96 entries */
};

/* 20-byte record of the world table at world_recs (geodata/world.dat). Only the first word is used here; the table ends at -1. */
struct world_rec {
    short lon0;     /* corner 0; -1: end of the list */
    short lat0;
    short lon1;
    short lat1;
    short lon2;
    short lat2;
    short lon3;     /* -1: the polygon has three corners */
    short lat3;
    short shade;
    char unk_12[2];
};


struct entry_08 {
    short field_00;
    short kind;   /* index into kind_text_id and kind_wrap_width */
    short field_04;
    unsigned short text_id;   /* text id, index into game_text */
};

/* 10-byte box of the screen; button_boxes holds box_count of them. */
struct box_rec {
    short top;          /* inclusive */
    short left;         /* inclusive */
    short bottom;       /* exclusive */
    short right;        /* exclusive */
    short shade;
};
/* Record passed to the sheet drawer: the kind at +2, the text id at +6. */
struct sheet_rec {
    char unk_00[2];
    short kind;             /* +2: index into kind_lines */
    char unk_04[2];
    unsigned short text;    /* +6: text id, index into game_text */
};

/* 8-byte entry of kind_lines, one per kind. */
struct kind_line {
    short text;             /* index into game_text */
    short value;
    short text2;            /* 0: the second row is not drawn */
    short value2;
};


/* 12-byte record of astore.dat; the first three bytes are known. */
struct astore_rec {
    unsigned char first;
    unsigned char second;
    unsigned char base;
    char unk_03[8];
    unsigned char field_0b;
};

/* 12-byte record of font_table. */
struct font {
    int *offsets;          /* where each of the 83 glyphs starts in data */
    unsigned char *data;   /* the .mcc file */
    char unk_08[2];
    unsigned short height; /* of the tallest glyph */
};

/*
 * A rectangle of a picture buffer that drawing is done in: the buffer
 * (index into the table of screens), and where the rectangle lies in it.
 */
struct surface {
    unsigned short slot;
    unsigned short left;
    unsigned short top;
    unsigned short width;
    unsigned short height;
};

/* One entry of the information screens: 12 bytes, 116 of them. */
struct info_entry {
    unsigned char group;     /* +0x00: the list that shows the entry */
    char unk_01;
    short value;             /* +0x02: index into a table chosen by the group */
    unsigned char rank;      /* +0x04: order in the list */
    unsigned char picture;   /* +0x05: number NN of geograph/upNN.spk, 0 = none */
    unsigned short text;     /* +0x06: index into game_text */
    union {
        unsigned char flags;         /* +0x08: the low byte of the bit fields */
        struct {
            unsigned int bit_0 : 1;  /* listed from the start */
            unsigned int listed : 1;
            unsigned int unk_2 : 30;
        };
    };
};

/* 16-byte record of facil.dat. */
struct facility_rec {
    short text_index;        /* +0x00: index into game_text */
    short cost;              /* +0x02 */
    unsigned char build_days; /* +0x04 */
    unsigned char upkeep;    /* +0x05 */
    char unk_06[2];
    short size;              /* +0x08 */
    unsigned char hit_percent;  /* +0x0a: 0 to 70 in the table */
    char unk_0b;
    unsigned int size_code : 2; /* +0x0c: which picture size, 0 to 2 */
    unsigned int buildable : 1; /* shown in the build list; set to 1 - bit_3 at 0x22570 */
    unsigned int bit_3 : 1;
    unsigned int unk_4 : 28;
};

/* Record passed to draw_caption; same layout as sheet_rec. */
struct caption_rec {
    char unk_00[2];
    short number;            /* +2: above 99 the caption comes from DAT_0006ae20, else from DAT_0006b230 */
    char unk_04[2];
    unsigned short text;     /* +6: index into game_text */
};

/* 18-byte record of the table at store_items; only the first word is used here. */
struct rec18 {
    short text_index;        /* index into game_text */
    short range;             /* the first rows are the craft weapons */
    short accuracy;
    short damage;
    short field_08;
    short reload_time;       /* Cannon 2, Stingray 15, Fusion Ball 25 */
    short rounds;
    short reload_amount;
    unsigned char linked;
    char unk_11;
};

struct column_ref {
    int *offsets;      /* 83 offsets, each one relative to base */
    int base;          /* added to every offset: the address of the .mcc data */
    char unk_08[2];
    unsigned short max_value; /* +0x0a: largest 16-bit value, from font_max_height */
};


struct stat_row {
    char unk_00[2];
    short field_02;   /* index into unit_kind_table */
    char unk_04[2];
    unsigned short field_06;  /* text id, index into game_text */
    char unk_08[4];
};

/* One cell of the globe table: four shorts. The first is -1 when the entry is empty. */
/* 8-byte entry of the table at place_spots: a box on the globe. */
struct spot_rec {
    short lon;          /* 1/8 degree; -1: the entry is not used */
    short lat;
    short lon_range;    /* the box reaches this far from lon */
    short lat_range;
};

/* 36-byte record of diplom.dat; 16 of them. Only the fields used by balance_diplom_records are named. */
struct diplom_rec {
    short name;          /* text of the country */
    short in_project;
    short month[12];     /* one value for each month, this month last */
    short funding_change;   /* set to 0 when field_1a is below zero */
    short is_leaving;
    unsigned short base_value;   /* the base of field_1a */
    short limit;
};

/* 18-byte record of product.dat: the items that can be made. */
struct item_rec {
    int unit_cost;
    unsigned short engineer_hours;
    short work_space;
    unsigned char sub_08[3];
    unsigned char sub_0b[3];
    unsigned char graphic_id;
    unsigned char unk_0f;
    unsigned char flag_10;
    unsigned char unk_11;
};


struct table18 {
    short word;
    char unk_02[16];
};


/* 18-byte record of the table at store_items, one per entry. */
struct kind_stat_row {
    short name;      /* +0x00: index into game_text */
    short range;  /* +0x02: printed as a number */
    short field_04;
    short field_06;  /* +0x06: printed as a number */
    short field_08;
    short reload_time;  /* +0x0a: printed as a number */
    short rounds;
    short reload_amount;
    short field_10;
};

/* Entry of xbase_marks, written by mark_units_near_bases. */
struct base_mark {
    short found; /* 1: a base was found */
    short slot;  /* its number in location */
};

/* one row of the animation table at 0x637b4 (0x34 bytes) */
struct anim_row {
    short limit;       /* +0x00: the counter at which the row ends */
    short arg[8];      /* +0x02 */
    short altitude[8]; /* +0x12 */
    short percent[8];  /* +0x22 */
    short last;        /* +0x32 */
};



/* Result of step_toward: the new position and a remainder. */

/* where a flying craft is after one step */
struct step_result {
    short lon;
    short lat;
    unsigned int code;  /* 0, 0x1518 or 0x1d88: meaning not known */
};

struct screen_point {
    short x;
    short y;
};

/* 8-byte rectangle of the screen, one for each unit, at link_hit_zones. */
struct rect_rec {
    short y0;
    short y1;
    short x0;
    short x1;
};
struct zone_rec {
    short line_from;   /* added to the top edge of the link */
    short line_to;     /* exclusive */
    short column_from; /* added to its left edge */
    short column_to;   /* exclusive */
};

/* 8-byte record of the table at mission_waves, one per wave of a mission. */
struct wave_rec {
    short unit_kind;        /* +0: kind of the unit that comes */
    short unit_count;
    short path;             /* +4: row of unit_routes */
    unsigned short delay;   /* +6: time to the wave, varied at random */
};
/* 20 bytes of text input, read as five dwords or as bytes. */


/* One pair of the table at DAT_00063aac; a code of -1 marks no entry. */


struct know_rec {
    unsigned char field_00[12][7];
    unsigned char field_54[8];
    unsigned char field_5c[7];
};

#pragma pack(1)
struct lease_rec {
    short field_00;   /* 0: free; run_purchase_screen writes 0x24 */
    int price;        /* the buy_price of the entry */
};
#pragma pack()

/* What the player chose at the first start. */



/* A place for one of the crew, counted from the corner of the craft. */
struct map_place {
    unsigned char x;
    unsigned char y;
    unsigned char level;
};

/* A place on the map of a battle without a level. */
struct cell_point {
    unsigned char y;
    unsigned char x;
};

/* 39-byte template of a unit: the start values for a battle_unit. */
struct unit_template {
    unsigned char unit_kind;
    unsigned char field_01;
    unsigned char move_mode;
    unsigned char field_03;
    unsigned char time_units;
    unsigned char health;
    unsigned char energy;
    unsigned char reactions;
    unsigned char load_limit;
    unsigned char base_accuracy;
    unsigned char turn_offset;
    unsigned char field_0b;
    unsigned char front_armour;
    unsigned char left_armour;
    unsigned char right_armour;
    unsigned char rear_armour;
    unsigned char under_armour;
    unsigned char field_11;
    unsigned char field_12;
    unsigned char field_13;
    unsigned char unk_14[1];
    unsigned char field_15;
    unsigned char field_16;
    unsigned char field_17;
    unsigned char stand_height;
    unsigned char kneel_height;
    unsigned char field_1a;
    unsigned char field_1b;
    unsigned char field_1c;
    unsigned char field_1d;
    unsigned char field_1e;
    unsigned char field_1f;
    unsigned char field_20;
    unsigned char unk_21[1];
    unsigned char field_22;
    unsigned char is_large;
    unsigned char unk_24[2];
    unsigned char field_26;
};

struct crew_row {              /* one kind of unit in one kind of battle */
    unsigned char kind;          /* +0x00: kind of the craft or place */
    unsigned char rank;          /* +0x01: 1 to 8, second index of rank_template */
    unsigned char low_count;     /* +0x02: units on the low difficulties */
    unsigned char high_count;    /* +0x03: units on the highest one */
    unsigned char extra_count;   /* +0x04: limit of a roll added to it */
    unsigned char chance_percent;      /* +0x05: compared with a roll of 0 to 99, sets unk_2b */
    unsigned char items[3][5];   /* +0x06: what a unit carries, by set; 0: nothing */
};

struct placed_item_row {       /* an object that may lie in a craft */
    unsigned char kind;          /* +0x00: kind of the craft */
    unsigned char item;          /* +0x01: index in kind_table */
    unsigned char chance;        /* +0x02: compared with a roll of 0 to 99 */
    unsigned char x;             /* +0x03: from the corner of the craft */
    unsigned char y;             /* +0x04 */
    unsigned char level;         /* +0x05 */
};

/* What the player chose at the first start. */

struct link_ptr_a {
    char unk_00[2];
    short field_02;
    char unk_04[2];
    short field_06;
    char unk_08[4];
    short field_0c;
    char unk_0e[2];
    short field_10;
    char unk_12[2];
    short field_14;
    unsigned short roll_limit;    /* limit of the roll */
};

struct link_ptr_b {
    unsigned char field_00;
    char unk_01;
    short field_02;
    char unk_04[2];
    short field_06;
    char unk_08[2];
    short damage;             /* damage taken */
    char unk_0c[2];
    short field_0e;
    char unk_10[2];
    short field_12;             /* -1 when the link lets go */
};

struct link_ptr_c {
    char unk_00[2];
    short field_02;
    short field_04;
    short field_06;
    char unk_08[4];
    short max_damage;             /* limit of the damage */
};

/* One line of the text draw_text lays out. */
struct text_line {
    unsigned short small;  /* nonzero: small font, else the large one */
    short x;               /* left edge */
    short count;           /* characters to draw */
    short skip;            /* characters skipped after them (space, newline) */
};

struct score_line {
    short count;
    short points;
};

/* The block that goes to the battle and comes back, missdat/mission.dat */
struct mission_state {
    unsigned short mission_data[10]; /* things brought back, by kind */
    short mission_mode; /* kind of battle, 0 to 5 */
    struct score_line mission_score[13];
    short field_4a; /* +0x4a */
    unsigned char second_slot; /* slot in location */
    unsigned char first_slot; /* slot in location */
    unsigned char mission_outcome; /* result of the battle, 0 to 3 */
    unsigned char is_crash_site; /* +0x4f: the target slot has kind 5 */
    short module_counts[6][6]; /* for each 10 by 10 cells of a base */
    unsigned char item_known[16]; /* items 0x22 to 0x31, 1 = researched */
    short saved_language;
};

