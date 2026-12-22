typedef signed int s32;

typedef struct ShipCardKindResultCodeEntry {
    char pad_00[0x20];
    s32 field_20;
} ShipCardKindResultCodeEntry;

extern s32 ship_party_menu_active;
extern s32 ship_card_kind_results[];
extern ShipCardKindResultCodeEntry *ship_route_entry;
extern s32 ship_route_entry_index;

extern s32 ship_match_row_byte_3f_or_57(s32 arg0, s32 arg1);
extern s32 ship_match_row_byte_3a_or_52(s32 arg0, s32 arg1);

/*
 * Maps the kind of slot ship_route_entry_index's card on the given side to the
 * result code ship_view_figures stores; 0 while ship_party_menu_active is set.
 */
s32 ship_card_kind_result_code(s32 arg0, s32 arg1) {
    s32 mode;
    s32 result;

    if (ship_party_menu_active == 1) {
        return 0;
    }

    if (arg0 != 0) {
        ShipCardKindResultCodeEntry *entry = ship_route_entry;
        if (entry == 0) {
            return 0;
        }
        if (entry->field_20 != arg1) {
            return 0;
        }
    }

    mode = ship_match_row_byte_3a_or_52(arg0, ship_route_entry_index);
    result = 0;
    switch (mode) {
    case 4:
        /* {6, 7, 8, 9} by the card's sub-kind byte */
        result = ship_card_kind_results[ship_match_row_byte_3f_or_57(arg0, ship_route_entry_index)];
        break;
    case 5:
        result = 3;
        break;
    case 1:
    case 2:
        result = 4;
        break;
    case 3:
    case 6:
        result = 2;
        break;
    case 0:
        result = 5;
        break;
    case 7:
        result = 10;
        break;
    }

    return result;
}
