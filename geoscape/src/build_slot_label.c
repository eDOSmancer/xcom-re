#include <string.h>

#include "game.h"

/*
 * @0003a8d0: write the label of a location slot to slot_label: the name
 * of its craft type with a dash, the name of its base, or the text for its
 * kind, followed by the number of the slot. A base has a name of its own
 * and gets no number. The label stays empty for other kinds.
 */
void build_slot_label(short index)
{
    struct slot_entry *entry;
    short kind;

    entry = &location[index];
    slot_label[0] = '\0';
    switch (entry->kind) {
    case 1:
        strcpy(slot_label, game_text[236]);
        strcat(slot_label, format_decimal(entry->value));
        break;
    case 2:     /* a craft */
        kind = craftlist[entry->unit].kind;
        strcpy(slot_label, game_text[unit_kind_table[kind].text_index]);
        strcat(slot_label, "-");
        strcat(slot_label, format_decimal(entry->value));
        break;
    case 3:     /* a base */
        strcpy(slot_label, baselist[entry->unit].name);
        break;
    case 4:
        strcpy(slot_label, game_text[391]);
        strcat(slot_label, format_decimal(entry->value));
        break;
    case 5:
        strcpy(slot_label, game_text[392]);
        strcat(slot_label, format_decimal(entry->value));
        break;
    case 6:
        strcpy(slot_label, game_text[393]);
        strcat(slot_label, format_decimal(entry->value));
        break;
    case 7:
        strcpy(slot_label, game_text[394]);
        strcat(slot_label, format_decimal(entry->value));
        break;
    case 8:
        strcpy(slot_label, game_text[395]);
        strcat(slot_label, format_decimal(entry->value));
        break;
    }
}
