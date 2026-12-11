typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipListRefreshNameRowsCard {
    s8 kind_00;
    u8 pad_01[0x0F];
} ShipListRefreshNameRowsCard;

typedef struct ShipListRefreshNameRowsList {
    s16 count_00;
    u8 pad_02[0x0E];
    ShipListRefreshNameRowsCard cards_10[8];
} ShipListRefreshNameRowsList;

/* Four 0x18-byte name buffers shared by both sides. */
extern char ship_list_name_rows[4][0x18];

extern void ship_party_panel_set_hidden(s32 mode);
extern char *ship_command_card_display_record(s32 index, ShipListRefreshNameRowsCard *card);
extern void string_centre_in_field(s32 width, char *destination, char *source);
extern void ship_party_slot_set_hidden(s8 slot, s32 hidden);
extern void ship_party_slot_set_label(s8 slot, void *value);
extern s8 ship_side_classify_card(s8 slot, ShipListRefreshNameRowsList *list, ShipListRefreshNameRowsCard *card);
extern void ship_party_slot_set_category(s8 slot, s8 kind);

void ship_list_refresh_name_rows(s32 mode, s32 index, ShipListRefreshNameRowsList *list, s32 flag)
{
    char (*names)[0x18] = ship_list_name_rows;
    s32 slot;
    s32 i = 0;
    ShipListRefreshNameRowsCard *card = list->cards_10;
    s8 kind;

    slot = list->count_00 + index * 4;
    slot = slot - 1;

    while (i < list->count_00) {
        if (mode == 1) {
            ship_party_panel_set_hidden(0);
            string_centre_in_field(0x10, names[i], ship_command_card_display_record(index, card));
            ship_party_slot_set_hidden(slot, 0);
            ship_party_slot_set_label(slot, names[i]);
            kind = ship_side_classify_card(slot, list, card);
            if ((kind == 2 || kind == 0) && flag == 0) {
                kind = -1;
            }
            ship_party_slot_set_category(slot, kind);
        } else {
            ship_party_panel_set_hidden(1);
            ship_party_slot_set_hidden(slot, 1);
        }
        card++;
        slot--;
        i++;
    }
}
